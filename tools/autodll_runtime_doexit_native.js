'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
const stubs = [];
const handlers = Memory.alloc(0x10);
const lockIndex = Memory.alloc(4);
const unlockIndex = Memory.alloc(4);
const exitCode = Memory.alloc(4);
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

const terminateProcess = new NativeCallback((_process, code) => {
  event('terminate:' + (code >>> 0));
  return 1;
}, 'int', ['pointer', 'uint32'], 'stdcall');
const runTable = new NativeCallback((begin, end) => {
  if (begin.equals(base.add(0x901C)) && end.equals(base.add(0x9020))) {
    event('table1;final0;final1');
  } else if (begin.equals(base.add(0x9024)) &&
             end.equals(base.add(0x9028))) {
    event('table2;flush0;flush1');
  } else {
    event('table:unexpected');
  }
  return 0;
}, 'uint32', ['pointer', 'pointer'], 'mscdecl');
const handler0 = new NativeCallback(() => event('handler0'),
                                    'void', [], 'mscdecl');
const handler1 = new NativeCallback(() => event('handler1'),
                                    'void', [], 'mscdecl');
const handler2 = new NativeCallback(() => event('handler2'),
                                    'void', [], 'mscdecl');
const handler3 = new NativeCallback(() => event('handler3'),
                                    'void', [], 'mscdecl');

keepAlive.push(terminateProcess, runTable, handler0, handler1, handler2,
               handler3);
handlers.writePointer(handler0);
handlers.add(4).writePointer(handler1);
handlers.add(8).writePointer(handler2);
handlers.add(12).writePointer(handler3);

const getCurrentProcess = new NativeCallback(() => ptr(0x11111111),
                                             'pointer', [], 'stdcall');
keepAlive.push(getCurrentProcess);

function patchCapturedArgument(target, storage) {
  const original = target.readByteArray(5);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  const address = storage.toUInt32();
  const instructions = [
    0x8b, 0x44, 0x24, 0x04,
    0xa3, address & 0xff, (address >>> 8) & 0xff,
    (address >>> 16) & 0xff, (address >>> 24) & 0xff,
  ];
  instructions.push(0xc3);
  Memory.patchCode(stub, instructions.length,
                   code => code.writeByteArray(instructions));
  const jump = stub.toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    jump & 0xff, (jump >>> 8) & 0xff,
    (jump >>> 16) & 0xff, (jump >>> 24) & 0xff,
  ]));
  return original;
}

function patchRangeCallback(target, callback) {
  const original = target.readByteArray(5);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  const displacement = ptr(callback).toUInt32() - stub.add(10).toUInt32();
  Memory.patchCode(stub, 14, code => code.writeByteArray([
    0xff, 0x74, 0x24, 0x04,
    0x50,
    0xe8,
    displacement & 0xff, (displacement >>> 8) & 0xff,
    (displacement >>> 16) & 0xff, (displacement >>> 24) & 0xff,
    0x83, 0xc4, 0x08,
    0xc3,
  ]));
  const jump = stub.toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    jump & 0xff, (jump >>> 8) & 0xff,
    (jump >>> 16) & 0xff, (jump >>> 24) & 0xff,
  ]));
  return original;
}

function patchExitSequence(target, storage, resume) {
  const original = target.readByteArray(8);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  const address = storage.toUInt32();
  const resumeAddress = resume.toUInt32();
  Memory.patchCode(stub, 14, code => code.writeByteArray([
    0x8b, 0x45, 0x08,
    0xa3, address & 0xff, (address >>> 8) & 0xff,
    (address >>> 16) & 0xff, (address >>> 24) & 0xff,
    0x68,
    resumeAddress & 0xff, (resumeAddress >>> 8) & 0xff,
    (resumeAddress >>> 16) & 0xff, (resumeAddress >>> 24) & 0xff,
    0xc3,
  ]));
  const addedStub = stub.toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 8, code => code.writeByteArray([
    0x68,
    addedStub & 0xff, (addedStub >>> 8) & 0xff,
    (addedStub >>> 16) & 0xff, (addedStub >>> 24) & 0xff,
    0xc3, 0x90, 0x90,
  ]));
  return original;
}

function patchConstantCallSequence(target, storage, value, resume) {
  const original = target.readByteArray(8);
  const stub = Memory.alloc(Process.pageSize);
  stubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  const address = storage.toUInt32();
  const resumeAddress = resume.toUInt32();
  Memory.patchCode(stub, 16, code => code.writeByteArray([
    0xc7, 0x05,
    address & 0xff, (address >>> 8) & 0xff,
    (address >>> 16) & 0xff, (address >>> 24) & 0xff,
    value & 0xff, (value >>> 8) & 0xff,
    (value >>> 16) & 0xff, (value >>> 24) & 0xff,
    0x68,
    resumeAddress & 0xff, (resumeAddress >>> 8) & 0xff,
    (resumeAddress >>> 16) & 0xff, (resumeAddress >>> 24) & 0xff,
    0xc3,
  ]));
  const stubAddress = stub.toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 8, code => code.writeByteArray([
    0x68,
    stubAddress & 0xff, (stubAddress >>> 8) & 0xff,
    (stubAddress >>> 16) & 0xff, (stubAddress >>> 24) & 0xff,
    0xc3, 0x90, 0x90,
  ]));
  return original;
}

const lockSequenceTarget = base.add(0x16B3);
const unlockTarget = base.add(0x28DF);
const rangeTarget = base.add(0x1625);
const exitSequenceTarget = base.add(0x1749);
const lockBytes = patchConstantCallSequence(lockSequenceTarget, lockIndex, 8,
                                             base.add(0x16BB));
const unlockBytes = patchCapturedArgument(unlockTarget, unlockIndex);
const rangeBytes = patchRangeCallback(rangeTarget, runTable);
const exitBytes = patchExitSequence(exitSequenceTarget, exitCode,
                                    base.add(0x1764));

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

const getProcessSlot = base.add(0x703C);
const terminateSlot = base.add(0x7038);
const previousGetProcess = replaceSlot(getProcessSlot, getCurrentProcess);
const previousTerminate = replaceSlot(terminateSlot, terminateProcess);
const doExit = new NativeFunction(base.add(0x16A7), 'void',
                                  ['int', 'int', 'int'], 'mscdecl');
keepAlive.push(doExit);

function run(vector) {
  trace = '';
  base.add(0xA178).writeS32(vector.alreadyExiting);
  base.add(0xA174).writeS32(0);
  base.add(0xA170).writeU8(0);
  const count = vector.handlerCount >>> 0;
  for (let index = 0; index < 4; index += 1) {
    const present = index < count && (vector.handlerMask & (1 << index)) !== 0;
    if (present) {
      const callback = [handler0, handler1, handler2, handler3][index];
      handlers.add(index * 4).writePointer(callback);
    } else {
      handlers.add(index * 4).writePointer(ptr(0));
    }
  }
  base.add(0xA944).writePointer(handlers.add(count * 4));
  base.add(0xA948).writePointer(handlers);

  lockIndex.writeU32(0xffffffff);
  unlockIndex.writeU32(0xffffffff);
  exitCode.writeU32(0xffffffff);
  doExit(7, vector.terminateQuickly, vector.retainCaller);
  let observed = '';
  if (lockIndex.readU32() !== 0xffffffff) {
    observed += 'lock:' + lockIndex.readU32() + ';';
  }
  observed += trace;
  if (unlockIndex.readU32() !== 0xffffffff) {
    observed += 'unlock:' + unlockIndex.readU32() + ';';
  }
  if (exitCode.readU32() !== 0xffffffff) {
    observed += 'exit:' + exitCode.readU32() + ';';
  }
  return vector.name + '|' + observed +
      'state=' + base.add(0xA178).readS32() + ':' +
      base.add(0xA174).readS32() + ':' +
      base.add(0xA170).readU8() + ';' +
      'cursor=' + ((base.add(0xA944).readPointer().toUInt32() -
                    handlers.toUInt32()) >> 2) + ';';
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n trace=' + trace});
} finally {
  lockSequenceTarget.writeByteArray(lockBytes);
  unlockTarget.writeByteArray(unlockBytes);
  rangeTarget.writeByteArray(rangeBytes);
  exitSequenceTarget.writeByteArray(exitBytes);
  replaceSlot(getProcessSlot, previousGetProcess);
  replaceSlot(terminateSlot, previousTerminate);
}
