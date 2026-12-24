'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const getModuleSlot = base.add(0x7034);
const getProcedureSlot = base.add(0x7030);
const exitProcessSlot = base.add(0x702c);
let trace = '';
let recording = false;
let moduleFound = false;
let procedureFound = false;

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

const getModule = new NativeCallback(name => {
  if (recording) trace += 'module:' + name.readUtf8String() + ';';
  return moduleFound ? ptr(0x12345678) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const getProcedure = new NativeCallback((moduleHandle, name) => {
  if (recording) {
    trace += 'module-value:' + moduleHandle.toUInt32() + ';';
    trace += 'procedure:' + name.readUtf8String() + ';';
  }
  return procedureFound ? corExit : ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const corExit = new NativeCallback(code => {
  if (recording) trace += 'managed:' + (code >>> 0) + ';';
}, 'void', ['uint32'], 'stdcall');

const exitStub = Memory.alloc(Process.pageSize);
Memory.protect(exitStub, Process.pageSize, 'rwx');
exitStub.writeByteArray([
  0x8b, 0x44, 0x24, 0x08,       // mov eax, [esp + 8] caller return
  0x89, 0x04, 0x24,             // mov [esp], eax
  0x8b, 0x44, 0x24, 0x04,       // mov eax, [esp + 4] exit code
  0x50,                         // push eax
  0xe8, 0, 0, 0, 0,             // call recording callback
  0x83, 0xc4, 0x04,             // add esp, 4
  0xc2, 0x04, 0x00,             // ret 4
]);
const exitRecord = new NativeCallback(code => {
  if (recording) trace += 'exit:' + (code >>> 0) + ';';
}, 'void', ['uint32'], 'mscdecl');
const exitRelative = ptr(exitRecord).toUInt32() - exitStub.add(17).toUInt32();
exitStub.add(13).writeS32(exitRelative);

const keepAlive = [getModule, getProcedure, corExit, exitRecord, exitStub];
const previousModule = replaceSlot(getModuleSlot, getModule);
const previousProcedure = replaceSlot(getProcedureSlot, getProcedure);
const previousExit = replaceSlot(exitProcessSlot, exitStub);

try {
  const rows = vectors.map(vector => {
    trace = '';
    moduleFound = vector.moduleFound !== 0;
    procedureFound = vector.procedureFound !== 0;
    recording = true;
    new NativeFunction(base.add(0x15e3), 'void', ['uint32'], 'mscdecl')(
        vector.code >>> 0);
    recording = false;
    return 'name=' + vector.name + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  replaceSlot(getModuleSlot, previousModule);
  replaceSlot(getProcedureSlot, previousProcedure);
  replaceSlot(exitProcessSlot, previousExit);
}
