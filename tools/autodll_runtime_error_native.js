'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const shutdownSlot = base.add(0xa12c);
const diagnosticSlot = base.add(0xa130);
const exitSlot = base.add(0x9064);
const stubs = [];
let trace = '';
let recording = false;

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

const banner = new NativeCallback(() => {
  if (recording) trace += 'banner;';
}, 'void', [], 'mscdecl');
const message = new NativeCallback(value => {
  if (recording) trace += 'message:' + (value >>> 0) + ';';
}, 'void', ['uint32'], 'mscdecl');
const exitRecord = new NativeCallback(code => {
  if (recording) trace += 'exit:' + (code >>> 0) + ';';
}, 'void', ['uint32'], 'mscdecl');

function patchNoArgumentTarget(target, callback) {
  const original = target.readByteArray(5);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  const relative = ptr(callback).toUInt32() - stub.add(5).toUInt32();
  Memory.patchCode(stub, 6, code => code.writeByteArray([
    0xe8,
    relative & 0xff,
    (relative >>> 8) & 0xff,
    (relative >>> 16) & 0xff,
    (relative >>> 24) & 0xff,
    0xc3,
  ]));
  const jump = stub.toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    jump & 0xff,
    (jump >>> 8) & 0xff,
    (jump >>> 16) & 0xff,
    (jump >>> 24) & 0xff,
  ]));
  return original;
}

function patchStandardCallTarget(target, callback) {
  const original = target.readByteArray(5);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  stub.writeByteArray([
    0xff, 0x74, 0x24, 0x04,       // push dword [esp + 4]
    0xe8, 0, 0, 0, 0,             // call cdecl callback
    0x83, 0xc4, 0x04,             // add esp, 4
    0xc2, 0x04, 0x00,             // ret 4
  ]);
  const relative = ptr(callback).toUInt32() - stub.add(9).toUInt32();
  Memory.patchCode(stub, 14, code => code.writeByteArray([
    0xff, 0x74, 0x24, 0x04,
    0xe8,
    relative & 0xff,
    (relative >>> 8) & 0xff,
    (relative >>> 16) & 0xff,
    (relative >>> 24) & 0xff,
    0x83, 0xc4, 0x04,
    0xc2, 0x04, 0x00,
  ]));
  const jump = stub.toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    jump & 0xff,
    (jump >>> 8) & 0xff,
    (jump >>> 16) & 0xff,
    (jump >>> 24) & 0xff,
  ]));
  return original;
}

const bannerTarget = base.add(0x2808);
const messageTarget = base.add(0x2691);
const bannerBytes = patchNoArgumentTarget(bannerTarget, banner);
const messageBytes = patchStandardCallTarget(messageTarget, message);

const exitStub = Memory.alloc(Process.pageSize);
stubs.push(exitStub);
Memory.protect(exitStub, Process.pageSize, 'rwx');
exitStub.writeByteArray([
  0x8b, 0x44, 0x24, 0x04,       // mov eax, [esp + 4]
  0x50,                         // push eax
  0xe8, 0, 0, 0, 0,             // call recording callback
  0x83, 0xc4, 0x04,             // add esp, 4
  0x8b, 0x44, 0x24, 0x08,       // mov eax, [esp + 8] original return
  0x89, 0x04, 0x24,             // mov [esp], eax
  0x83, 0xc4, 0x08,             // discard copied code and return address
  0xc3,                         // return to the cdecl caller
]);
const exitRelative = ptr(exitRecord).toUInt32() - exitStub.add(10).toUInt32();
Memory.patchCode(exitStub, 24, code => code.writeByteArray([
  0x8b, 0x44, 0x24, 0x04,
  0x50,
  0xe8,
  exitRelative & 0xff,
  (exitRelative >>> 8) & 0xff,
  (exitRelative >>> 16) & 0xff,
  (exitRelative >>> 24) & 0xff,
  0x83, 0xc4, 0x04,
  0x8b, 0x44, 0x24, 0x08,
  0x89, 0x04, 0x24,
  0x83, 0xc4, 0x08,
  0xc3,
]));
const previousExit = replaceSlot(exitSlot, exitStub);

try {
  const rows = vectors.map(vector => {
    trace = '';
    shutdownSlot.writeU32(vector.shutdownMode >>> 0);
    diagnosticSlot.writeU32(vector.diagnosticMode >>> 0);
    recording = true;
    new NativeFunction(base.add(0x15b0), 'void', ['uint32'], 'mscdecl')(
        vector.message >>> 0);
    recording = false;
    return 'name=' + vector.name + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  bannerTarget.writeByteArray(bannerBytes);
  messageTarget.writeByteArray(messageBytes);
  replaceSlot(exitSlot, previousExit);
}
