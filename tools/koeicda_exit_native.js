'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let trace = '';

function findImport(dllName, procedureName) {
  const nt = base.add(base.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = base.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    if (base.add(nameRva).readUtf8String().toLowerCase() !==
        dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = base.add(lookupRva || firstThunkRva);
    const iat = base.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = base.add((thunk & 0x7fffffff) + 2).readUtf8String();
      if (name === procedureName) return iat.add(index * 4);
    }
  }
  throw new Error('missing import ' + dllName + '!' + procedureName);
}

function replaceImport(dllName, procedureName, replacement) {
  const slot = findImport(dllName, procedureName);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const handlers = [];
for (let index = 0; index < 4; index += 1) {
  handlers.push(new NativeCallback(() => {
    trace += 'handler' + index + ';';
  }, 'void', [], 'mscdecl'));
}

const lock = new NativeCallback(number => {
  trace += 'lock:' + (number >>> 0) + ';';
}, 'void', ['int'], 'mscdecl');
const unlock = new NativeCallback(number => {
  trace += 'unlock:' + (number >>> 0) + ';';
}, 'void', ['int'], 'mscdecl');
const getCurrentProcess = new NativeCallback(() => {
  trace += 'get-process;';
  return ptr(0x12345678);
}, 'pointer', [], 'stdcall');
const terminateProcess = new NativeCallback((process, code) => {
  trace += 'terminate:';
  trace += process.toUInt32() === 0x12345678 ? 'current:' : 'other:';
  trace += (code >>> 0) + ';';
  return 1;
}, 'int', ['pointer', 'uint'], 'stdcall');
const exitCapture = Memory.alloc(8);
const exitStub = Memory.alloc(Process.pageSize);
Memory.protect(exitStub, Process.pageSize, 'rwx');
exitStub.writeByteArray([0x8b, 0x44, 0x24, 0x04, 0xa3]);
exitStub.add(5).writeU32(exitCapture.toUInt32());
exitStub.add(9).writeByteArray([0xc7, 0x05]);
exitStub.add(11).writeU32(exitCapture.add(4).toUInt32());
exitStub.add(15).writeU32(1);
// Restore the CRT exception chain and doexit's callee-saved registers, then
// perform the native SEH epilogue directly to the cdecl caller.
exitStub.add(19).writeByteArray([
  0x8b, 0x4d, 0xf0,                   // mov ecx, [ebp - 0x10]
  0x64, 0x89, 0x0d, 0, 0, 0, 0,     // mov fs:[0], ecx
  0x8b, 0x7d, 0xd0,                   // mov edi, [ebp - 0x30]
  0x8b, 0x75, 0xd4,                   // mov esi, [ebp - 0x2c]
  0x8b, 0x5d, 0xd8,                   // mov ebx, [ebp - 0x28]
  0x8b, 0x4d, 0x04,                   // mov ecx, [ebp + 4]
  0x8b, 0xe5,                         // mov esp, ebp
  0x5d,                               // pop ebp
  0x51,                               // push ecx
  0xc3                                // ret
]);
const noRuntimeModule = new NativeCallback(() => ptr(0), 'pointer',
    ['pointer'], 'stdcall');
const earlyTerminator = new NativeCallback(() => {
  trace += 'early;';
}, 'void', [], 'mscdecl');
const lateTerminator = new NativeCallback(() => {
  trace += 'late;';
}, 'void', [], 'mscdecl');

keepAlive.push(...handlers, lock, unlock, getCurrentProcess, terminateProcess,
               exitCapture, exitStub, noRuntimeModule, earlyTerminator,
               lateTerminator);
replaceImport('KERNEL32.dll', 'GetCurrentProcess', getCurrentProcess);
replaceImport('KERNEL32.dll', 'TerminateProcess', terminateProcess);
replaceImport('KERNEL32.dll', 'GetModuleHandleA', noRuntimeModule);
replaceImport('KERNEL32.dll', 'ExitProcess', exitStub);
Interceptor.replace(base.add(0x27d4), lock);
Interceptor.replace(base.add(0x271f), unlock);
Memory.protect(base.add(0x8000), Process.pageSize, 'rw-');
base.add(0x801c).writePointer(earlyTerminator);
base.add(0x8020).writePointer(ptr(0));
base.add(0x8024).writePointer(lateTerminator);
base.add(0x8028).writePointer(ptr(0));
Interceptor.flush();

const performExit = new NativeFunction(
    base.add(0x14e2), 'void', ['uint', 'int', 'int'], 'mscdecl');
keepAlive.push(performExit);
const modeSlot = base.add(0x8960);
const startedSlot = base.add(0x895c);
const retainedSlot = base.add(0x8958);
const handlerBegin = Memory.alloc(16);
const handlerCursorSlot = base.add(0x9124);
const handlerBeginSlot = base.add(0x9128);
keepAlive.push(handlerBegin);

try {
  const rows = vectors.map(vector => {
    trace = '';
    exitCapture.writeU32(0);
    exitCapture.add(4).writeU32(0);
    const values = [];
    for (let index = 0; index < 4; index += 1) {
      values.push((vector.handlerMask & (1 << index)) !== 0 ?
          ptr(handlers[index]) : ptr(0));
    }
    handlerBegin.writePointer(values[0]);
    handlerBegin.add(4).writePointer(values[1]);
    handlerBegin.add(8).writePointer(values[2]);
    handlerBegin.add(12).writePointer(values[3]);
    handlerBeginSlot.writePointer(handlerBegin);
    handlerCursorSlot.writePointer(handlerBegin.add(16));
    modeSlot.writeU32(vector.terminationMode >>> 0);
    startedSlot.writeU32(0);
    retainedSlot.writeU8(0xa5);

    try {
      performExit(vector.code, vector.skipHandlers, vector.retainLock);
    } catch (error) {
      throw new Error('vector ' + vector.name + ' trace=' + trace +
          ' capture=' + exitCapture.readU32() + ',' +
          exitCapture.add(4).readU32() + ': ' +
          (error.stack || String(error)));
    }
    if (exitCapture.add(4).readU32() !== 0) {
      modeSlot.writeU32(1);
      trace += 'exit:' + exitCapture.readU32() + ';';
    }
    const cursor = handlerCursorSlot.readPointer();
    return 'name=' + vector.name + ' trace=' + trace + ' mode=' +
        modeSlot.readU32() + ' started=' + startedSlot.readU32() +
        ' retained=' + retainedSlot.readU8() + ' cursor=' +
        cursor.sub(handlerBegin).toInt32() / 4;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
