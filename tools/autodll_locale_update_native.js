'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const stubs = [];
let trace = '';
let recording = false;
let updateResult = 0;

const acquire = new NativeCallback(index => {
  if (recording) trace += 'acquire:' + (index >>> 0) + ';';
}, 'void', ['uint32'], 'mscdecl');
const update = new NativeCallback(() => {
  if (recording) trace += 'update;';
  return ptr(updateResult);
}, 'pointer', [], 'mscdecl');
const release = new NativeCallback(index => {
  if (recording) trace += 'release:' + (index >>> 0) + ';';
}, 'void', ['uint32'], 'mscdecl');

function patchCdeclArgumentTarget(target, callback) {
  const original = target.readByteArray(5);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  stub.writeByteArray([
    0xff, 0x74, 0x24, 0x04,       // push dword [esp + 4]
    0xe8, 0, 0, 0, 0,             // call cdecl callback
    0x83, 0xc4, 0x04,             // add esp, 4
    0xc3,                         // return
  ]);
  const relative = ptr(callback).toUInt32() - stub.add(9).toUInt32();
  Memory.patchCode(stub, 13, code => code.writeByteArray([
    0xff, 0x74, 0x24, 0x04,
    0xe8,
    relative & 0xff,
    (relative >>> 8) & 0xff,
    (relative >>> 16) & 0xff,
    (relative >>> 24) & 0xff,
    0x83, 0xc4, 0x04,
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

const acquireTarget = base.add(0x2994);
const updateTarget = base.add(0x2b87);
const releaseTarget = base.add(0x28df);
const acquireBytes = patchCdeclArgumentTarget(acquireTarget, acquire);
const updateBytes = patchNoArgumentTarget(updateTarget, update);
const releaseBytes = patchCdeclArgumentTarget(releaseTarget, release);

try {
  const rows = vectors.map(vector => {
    trace = '';
    updateResult = vector.result >>> 0;
    recording = true;
    const result = new NativeFunction(
        base.add(0x2c48), 'uint32', [], 'mscdecl')();
    recording = false;
    return 'name=' + vector.name + ' trace=' + trace +
           ' result=' + (result >>> 0);
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  acquireTarget.writeByteArray(acquireBytes);
  updateTarget.writeByteArray(updateBytes);
  releaseTarget.writeByteArray(releaseBytes);
}
