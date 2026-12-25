'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
const record = Memory.alloc(0x8c);
keepAlive.push(record);
let current = null;
let trace = '';
let recording = false;
let activeThreadId = 0;

function traced(name, result) {
  if (recording && Process.getCurrentThreadId() === activeThreadId) {
    trace += name + ':' + (result >>> 0) + ';';
  }
}

function append(text) {
  if (recording && Process.getCurrentThreadId() === activeThreadId) {
    trace += text;
  }
}

function patchJump(target, callback) {
  const stub = Memory.alloc(Process.pageSize);
  keepAlive.push(stub);
  const relative = ptr(callback).toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    relative & 0xff,
    (relative >>> 8) & 0xff,
    (relative >>> 16) & 0xff,
    (relative >>> 24) & 0xff,
  ]));
}

function replaceSlot(slot, callback) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

function recordText() {
  return Array.from(new Uint8Array(record.readByteArray(8)), value =>
    value.toString(16).padStart(2, '0')).join('');
}

const queryVersion = new NativeCallback(version => {
  traced('ver', current.queryResult);
  if (current.queryResult === 0) return 0;
  version.writeByteArray(new Uint8Array(0x94));
  version.add(4).writeU32(5);
  version.add(8).writeU32(1);
  version.add(12).writeU32(2600);
  version.add(16).writeU32(2);
  return 1;
}, 'int32', ['pointer'], 'stdcall');
const heap = new NativeCallback(argument => {
  traced('heap', argument + (current.heapResult << 8));
  return current.heapResult >>> 0;
}, 'uint32', ['uint32'], 'mscdecl');
const thread = new NativeCallback(() => {
  traced('thread', current.threadResult); return current.threadResult >>> 0;
}, 'uint32', [], 'mscdecl');
const destroyHeap = new NativeCallback(() => { append('destroy-heap;'); },
                                       'void', [], 'mscdecl');
const checks = new NativeCallback(() => { append('checks;'); },
                                  'void', [], 'mscdecl');
const commandLine = new NativeCallback(() => {
  append('command;');
  return ptr(current.commandLineResult === 0 ? 0 : 0x11110000);
}, 'pointer', [], 'stdcall');
const environment = new NativeCallback(() => {
  append('environment;');
  return ptr(current.environmentResult === 0 ? 0 : 0x22220000);
}, 'pointer', [], 'mscdecl');
const io = new NativeCallback(() => {
  traced('io', current.ioResult); return current.ioResult | 0;
}, 'int32', [], 'mscdecl');
const commandLineInitializer = new NativeCallback(() => {
  traced('arguments', current.commandLineResult); return current.commandLineResult | 0;
}, 'int32', [], 'mscdecl');
const environmentTable = new NativeCallback(() => {
  traced('environment-table', current.environmentResult);
  return current.environmentResult | 0;
}, 'int32', [], 'mscdecl');
const initializers = new NativeCallback(argument => {
  traced('initializers', argument + (current.initializerResult << 8));
  return current.initializerResult >>> 0;
}, 'uint32', ['uint32'], 'mscdecl');
const destroyIo = new NativeCallback(() => { append('destroy-io;'); },
                                     'void', [], 'mscdecl');
const terminateThread = new NativeCallback(() => { append('terminate-thread;'); },
                                            'void', [], 'mscdecl');
const notifyEmpty = new NativeCallback(() => {
  append('notify-empty;'); return 1;
}, 'uint32', [], 'mscdecl');
const allocate = new NativeCallback((count, size) => {
  traced('allocate', count + (size << 8));
  return current.allocationResult === 0 ? ptr(0) : record;
}, 'pointer', ['uint32', 'uint32'], 'mscdecl');
const freeBlock = new NativeCallback(() => { append('free;'); },
                                     'void', ['pointer'], 'mscdecl');
const initializeRecord = new NativeCallback(data => {
  append('record;'); data.writeByteArray(new Uint8Array(0x8c).fill(0xaa));
}, 'void', ['pointer'], 'mscdecl');
const currentThreadId = new NativeCallback(() => {
  append('thread-id;'); return current.threadId >>> 0;
}, 'uint32', [], 'stdcall');
const setThread = new NativeCallback((index, value) => {
  traced('set', index + (value.isNull() ? 0 : 65));
  return current.setResult >>> 0;
}, 'uint32', ['uint32', 'pointer'], 'stdcall');
const cleanupRecord = new NativeCallback(() => { append('cleanup;'); },
                                         'void', ['pointer'], 'mscdecl');

keepAlive.push(queryVersion, heap, thread, destroyHeap, checks, commandLine,
    environment, io, commandLineInitializer, environmentTable, initializers, destroyIo,
    terminateThread, notifyEmpty, allocate, freeBlock, initializeRecord,
    currentThreadId, setThread, cleanupRecord);
replaceSlot(base.add(0x7028), queryVersion);
replaceSlot(base.add(0x7024), commandLine);
replaceSlot(base.add(0x7018), currentThreadId);
replaceSlot(base.add(0xa184), setThread);
patchJump(base.add(0x22a8), heap);
patchJump(base.add(0x19aa), thread);
patchJump(base.add(0x22f9), destroyHeap);
patchJump(base.add(0x2206), checks);
patchJump(base.add(0x20e4), environment);
patchJump(base.add(0x1bc5), io);
patchJump(base.add(0x2042), commandLineInitializer);
patchJump(base.add(0x1e0f), environmentTable);
patchJump(base.add(0x163d), initializers);
patchJump(base.add(0x1dc3), destroyIo);
patchJump(base.add(0x1793), terminateThread);
patchJump(base.add(0x177b), notifyEmpty);
patchJump(base.add(0x1b0a), allocate);
patchJump(base.add(0x1a99), freeBlock);
patchJump(base.add(0x17b0), initializeRecord);
patchJump(base.add(0x197b), cleanupRecord);
Interceptor.flush();

try {
  const runStartup = new NativeFunction(
      base.add(0x134b), 'int32', ['pointer', 'uint32', 'pointer'], 'mscdecl');
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    record.writeByteArray(new Uint8Array(0x8c));
    base.add(0xa138).writeU32(0);
    base.add(0xa144).writeU32(0);
    base.add(0xa148).writeU32(0);
    base.add(0xa13c).writeU32(0);
    base.add(0xa140).writeU32(0);
    base.add(0xa954).writePointer(ptr(0));
    base.add(0xa124).writePointer(ptr(0));
    base.add(0xa120).writeS32(vector.startupCount | 0);
    base.add(0xa174).writeU32(vector.shutdownState);
    base.add(0x9068).writeS32(7);
    activeThreadId = Process.getCurrentThreadId();
    recording = true;
    const result = runStartup(ptr(0), vector.reason >>> 0, ptr(0));
    recording = false;
    return 'name=' + vector.name + ' result=' + result + ' trace=' + trace +
        ' platform=' + base.add(0xa138).readU32() +
        ' major=' + base.add(0xa144).readU32() +
        ' minor=' + base.add(0xa148).readU32() +
        ' build=' + base.add(0xa13c).readU32() +
        ' composed=' + base.add(0xa140).readU32() +
        ' ref=' + base.add(0xa120).readS32() +
        ' shutdown=' + base.add(0xa174).readU32() +
        ' command=' + (base.add(0xa954).readPointer().isNull() ? 0 : 1) +
        ' environment=' + (base.add(0xa124).readPointer().isNull() ? 0 : 1) +
        ' record=' + recordText();
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
}
