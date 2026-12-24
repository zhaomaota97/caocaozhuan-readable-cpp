'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const leaveCriticalSectionSlot = base.add(0x709c);
const enterCriticalSectionSlot = base.add(0x70a0);
const deleteCriticalSectionSlot = base.add(0x7070);
const getProcAddressSlot = base.add(0x7030);
const getModuleHandleSlot = base.add(0x7034);
const setLastErrorSlot = base.add(0x7044);
const rtlUnwindSlot = base.add(0x70bc);
const closeHandleSlot = base.add(0xa188);
const runtimeHandle = base.add(0x9068);
const lockTableBase = base.add(0x91c0);
const lockStorageBase = base.add(0xa2a0);
const heapType = base.add(0xa138);
const cachedInitializeSpin = base.add(0xa408);
const keepAlive = [];
let currentBuffer = null;
let events = '';
let rtlFields = [0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff];
let initializationPattern = '';
let initializationIndex = 0;
let allocationCursor = 0x300;
let allocationFails = false;
let lastError = null;
let traceReleaseCalls = false;
let resolveModuleSucceeds = true;
let resolveProcSucceeds = true;
let initializeSpinResult = 1;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function addEvent(value) {
  events += value + ';';
}

function offsetOf(pointer) {
  if (pointer.isNull()) return 0xffffffff;
  return pointer.sub(currentBuffer).toInt32() >>> 0;
}

function pointerAt(offset) {
  return offset === 0xffffffff ? ptr(0) : currentBuffer.add(offset);
}

function lockPointerText(pointer) {
  if (pointer.isNull()) return 'ffffffff';
  for (let index = 0; index < 36; index += 1) {
    if (pointer.equals(lockStorageBase.add(index * 0x18))) {
      return 'storage:' + index.toString();
    }
  }
  return hex32(offsetOf(pointer));
}

function callWithPatchedPointer(slot, replacement, operation) {
  Memory.protect(slot, Process.pointerSize, 'rwx');
  const original = slot.readPointer();
  slot.writePointer(replacement);
  try {
    return operation();
  } finally {
    slot.writePointer(original);
  }
}

const leaveCriticalSection = new NativeCallback(section => {
  addEvent('leave:' + lockPointerText(section));
}, 'void', ['pointer'], 'stdcall');
const enterCriticalSection = new NativeCallback(section => {
  addEvent('enter:' + lockPointerText(section));
}, 'void', ['pointer'], 'stdcall');
const initializeCriticalSection = new NativeCallback((section, spinCount) => {
  const succeeds = initializationIndex < initializationPattern.length &&
                   initializationPattern[initializationIndex++] === '1';
  addEvent('initialize:' + lockPointerText(section) + ':' +
           hex32(spinCount) + ':' + (succeeds ? '1' : '0'));
  return succeeds ? 1 : 0;
}, 'uint32', ['pointer', 'uint32'], 'mscdecl');
const deleteCriticalSection = new NativeCallback(section => {
  addEvent('delete:' + lockPointerText(section));
}, 'void', ['pointer'], 'stdcall');
const freeLockStorage = new NativeCallback(allocation => {
  addEvent('free:' + lockPointerText(allocation));
}, 'void', ['pointer'], 'mscdecl');
const allocateLockStorage = new NativeCallback(size => {
  if (allocationFails) {
    addEvent('allocate:' + hex32(size) + ':ffffffff');
    return ptr(0);
  }
  const allocation = currentBuffer.add(allocationCursor);
  addEvent('allocate:' + hex32(size) + ':' + hex32(allocationCursor));
  allocationCursor += 0x20;
  return allocation;
}, 'pointer', ['uint32'], 'mscdecl');
const getLastError = new NativeCallback(() => lastError, 'pointer', [],
                                        'mscdecl');
const invalidParameter = new NativeCallback(parameter => {
  addEvent('invalid:' + hex32(parameter));
}, 'void', ['uint32'], 'mscdecl');
const unwindLockInitialization = new NativeCallback((disposition, frame) => {
  addEvent('cleanup');
}, 'void', ['int32', 'pointer'], 'mscdecl');
const closeHandle = new NativeCallback(handle => {
  addEvent('close:' + hex32(handle));
  return 1;
}, 'uint32', ['uint32'], 'stdcall');
const rtlUnwind = new NativeCallback((targetFrame, targetIp, record, value) => {
  const ipText = targetIp.equals(base.add(0x4358))
                     ? 'continuation' : hex32(offsetOf(targetIp));
  addEvent('rtl-unwind:' + hex32(offsetOf(targetFrame)) + ':' +
           ipText + ':' + hex32(offsetOf(record)) + ':' +
           hex32(offsetOf(value)));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
const raiseExceptionAddress = Process.getModuleByName('kernel32.dll')
    .getExportByName('RaiseException');
const getModuleHandle = new NativeCallback(name => {
  addEvent('module:' + name.readUtf8String());
  return resolveModuleSucceeds ? currentBuffer.add(0x800) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const initializeSpin = new NativeCallback((section, spinCount) => {
  addEvent('spin:' + lockPointerText(section) + ':' + hex32(spinCount));
  return initializeSpinResult;
}, 'uint32', ['pointer', 'uint32'], 'stdcall');
const getProcAddress = new NativeCallback((module, name) => {
  addEvent('proc:' + hex32(offsetOf(module)) + ':' + name.readUtf8String());
  return resolveProcSucceeds ? initializeSpin : ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const setLastError = new NativeCallback(error => {
  lastError.writeU32(error);
  addEvent('last-error:' + hex32(error));
}, 'void', ['uint32'], 'stdcall');
const initializeWithoutSpin = new NativeCallback((section, spinCount) => {
  addEvent('fallback:' + lockPointerText(section) + ':' + hex32(spinCount));
  return 2;
}, 'uint32', ['pointer', 'uint32'], 'stdcall');
const raiseSpinStub = Memory.alloc(64);
Memory.protect(raiseSpinStub, 64, 'rwx');
const raiseSpinCode = new Uint8Array(41);
raiseSpinCode.set([0xff, 0x74, 0x24, 0x08, 0xff, 0x74, 0x24, 0x08,
                   0xb8], 0);
new DataView(raiseSpinCode.buffer).setUint32(
    9, ptr(initializeSpin).toUInt32(), true);
raiseSpinCode.set([0xff, 0xd0, 0xb8], 13);
new DataView(raiseSpinCode.buffer).setUint32(
    16, raiseExceptionAddress.toUInt32(), true);
raiseSpinCode.set([0xff, 0xd0, 0x6a, 0x00, 0x6a, 0x00, 0x6a, 0x00,
                   0x68, 0x17, 0x00, 0x00, 0xc0, 0xff, 0xd0,
                   0x83, 0xc4, 0x10, 0xc2, 0x08, 0x00], 20);
raiseSpinStub.writeByteArray(raiseSpinCode);
keepAlive.push(leaveCriticalSection, enterCriticalSection,
               initializeCriticalSection, deleteCriticalSection,
               freeLockStorage, allocateLockStorage, getLastError,
               invalidParameter, unwindLockInitialization, closeHandle,
               rtlUnwind, getModuleHandle, getProcAddress, setLastError,
               initializeSpin, initializeWithoutSpin);

Interceptor.replace(base.add(0x3d20), initializeCriticalSection);
Interceptor.replace(base.add(0x1a99), freeLockStorage);
Interceptor.replace(base.add(0x3e52), allocateLockStorage);
Interceptor.replace(base.add(0x48b3), getLastError);
Interceptor.replace(base.add(0x15b0), invalidParameter);
Interceptor.replace(base.add(0x4382), unwindLockInitialization);
Interceptor.replace(base.add(0x3d10), initializeWithoutSpin);
Interceptor.attach(base.add(0x28df), {
  onEnter(args) {
    if (!traceReleaseCalls) return;
    const index = args[0].toInt32() >>> 0;
    const section = lockTableBase.add(index * 8).readPointer();
    addEvent('leave:' + lockPointerText(section));
  },
});
Memory.protect(deleteCriticalSectionSlot, Process.pointerSize, 'rwx');
const originalDeleteCriticalSection = deleteCriticalSectionSlot.readPointer();
deleteCriticalSectionSlot.writePointer(deleteCriticalSection);
Memory.protect(enterCriticalSectionSlot, Process.pointerSize, 'rwx');
const originalEnterCriticalSection = enterCriticalSectionSlot.readPointer();
enterCriticalSectionSlot.writePointer(enterCriticalSection);

const operations = {
  dummy: 0x12a0,
  releaseLock8Primary: 0x161c,
  releaseLock13Primary: 0x1966,
  releaseLock12Primary: 0x1972,
  releaseLock4A: 0x1aec,
  releaseLock4B: 0x1bb4,
  releaseLock10: 0x298b,
  releaseLock8B: 0x2a9f,
  releaseLock12B: 0x2c7a,
  releaseLock13B: 0x313e,
  releaseLock4C: 0x3e1d,
  releaseLock4D: 0x4a24,
  releaseLock4E: 0x4ad6,
};

function lockStateText() {
  let text = 'locks=';
  let first = true;
  for (let index = 0; index < 36; index += 1) {
    const section = lockTableBase.add(index * 8).readPointer();
    if (section.isNull()) continue;
    if (!first) text += ',';
    first = false;
    text += index.toString() + ':' + lockPointerText(section) + ':' +
            hex32(lockTableBase.add(index * 8 + 4).readU32());
  }
  if (first) text += 'none';
  return text;
}

function callOperation(operation) {
  if (operation === 'dummy') {
    new NativeFunction(base.add(0x12a0), 'void', [], 'mscdecl')();
  } else if (operation.startsWith('setLock:')) {
    const fields = operation.slice(8).split(':');
    const index = parseInt(fields[0], 16) >>> 0;
    const offset = parseInt(fields[1], 16) >>> 0;
    lockTableBase.add(index * 8).writePointer(pointerAt(offset));
  } else if (operation.startsWith('setLockFlags:')) {
    const fields = operation.slice(13).split(':');
    const index = parseInt(fields[0], 16) >>> 0;
    lockTableBase.add(index * 8 + 4).writeU32(parseInt(fields[1], 16) >>> 0);
  } else if (operation.startsWith('releaseIndexed:')) {
    const index = parseInt(operation.slice(15), 16) >>> 0;
    callWithPatchedPointer(leaveCriticalSectionSlot, leaveCriticalSection,
        () => new NativeFunction(base.add(0x28df), 'void', ['uint32'],
                                 'mscdecl')(index));
  } else if (operation === 'acquireLock8') {
    new NativeFunction(base.add(0x1613), 'void', [], 'mscdecl')();
  } else if (operation.startsWith('acquireIndexed:')) {
    const index = parseInt(operation.slice(15), 16) >>> 0;
    traceReleaseCalls = lockTableBase.add(index * 8).readPointer().isNull();
    try {
      new NativeFunction(base.add(0x2994), 'void', ['uint32'], 'mscdecl')(
          index);
    } finally {
      traceReleaseCalls = false;
    }
  } else if (operation.startsWith('initializeLockSlot:')) {
    const index = parseInt(operation.slice(19), 16) >>> 0;
    traceReleaseCalls = true;
    try {
      return new NativeFunction(base.add(0x28f4), 'uint32', ['uint32'],
                                'mscdecl')(
          index);
    } finally {
      traceReleaseCalls = false;
    }
  } else if (operation.startsWith('setAllocFail:')) {
    allocationFails = operation.slice(13) !== '0';
  } else if (operation.startsWith('setHeapType:')) {
    heapType.writeU32(parseInt(operation.slice(12), 16) >>> 0);
  } else if (operation.startsWith('setResolved:')) {
    cachedInitializeSpin.writePointer(
        operation.slice(12) === '0' ? ptr(0) : initializeSpin);
  } else if (operation.startsWith('setResolveModule:')) {
    resolveModuleSucceeds = operation.slice(17) !== '0';
  } else if (operation.startsWith('setResolveProc:')) {
    resolveProcSucceeds = operation.slice(15) !== '0';
  } else if (operation.startsWith('setInitSpinResult:')) {
    initializeSpinResult = parseInt(operation.slice(18), 16) >>> 0;
  } else if (operation.startsWith('setInitSpinRaise:')) {
    if (operation.slice(17) !== '0') {
      cachedInitializeSpin.writePointer(raiseSpinStub);
    }
  } else if (operation.startsWith('callInitSpin:')) {
    const fields = operation.slice(13).split(':');
    const sectionOffset = parseInt(fields[0], 16) >>> 0;
    const spinCount = parseInt(fields[1], 16) >>> 0;
    Interceptor.revert(base.add(0x3d20));
    try {
      return callWithPatchedPointer(getModuleHandleSlot, getModuleHandle,
          () => callWithPatchedPointer(getProcAddressSlot, getProcAddress,
              () => callWithPatchedPointer(setLastErrorSlot, setLastError,
                  () => new NativeFunction(base.add(0x3d20), 'uint32',
                      ['pointer', 'uint32'], 'stdcall')(
                          pointerAt(sectionOffset), spinCount))));
    } finally {
      Interceptor.replace(base.add(0x3d20), initializeCriticalSection);
    }
  } else if (operation === 'initLockTable') {
    initializationPattern = '';
    initializationIndex = 0;
  } else if (operation.startsWith('initLockTable:')) {
    initializationPattern = operation.slice(14);
    initializationIndex = 0;
  } else if (operation === 'initializeLockTable') {
    return new NativeFunction(base.add(0x2841), 'uint32', [], 'mscdecl')();
  } else if (operation === 'destroyLockTable') {
    new NativeFunction(base.add(0x288a), 'void', [], 'mscdecl')();
  } else if (Object.prototype.hasOwnProperty.call(operations, operation)) {
    callWithPatchedPointer(leaveCriticalSectionSlot, leaveCriticalSection,
        () => new NativeFunction(base.add(operations[operation]), 'void', [],
                                 'mscdecl')());
  } else if (operation.startsWith('setRtl:')) {
    rtlFields = operation.slice(7).split(':').map(
        value => parseInt(value, 16) >>> 0);
  } else if (operation === 'rtlUnwind') {
    callWithPatchedPointer(rtlUnwindSlot, rtlUnwind,
        () => new NativeFunction(base.add(0x609e), 'void',
            ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall')(
                pointerAt(rtlFields[0]), pointerAt(rtlFields[1]),
                pointerAt(rtlFields[2]), pointerAt(rtlFields[3])));
  } else if (operation.startsWith('setHandle:')) {
    runtimeHandle.writeU32(parseInt(operation.slice(10), 16) >>> 0);
  } else if (operation === 'closeRuntimeHandle') {
    callWithPatchedPointer(closeHandleSlot, closeHandle,
        () => new NativeFunction(base.add(0x1793), 'void', [], 'mscdecl')());
  } else if (operation.startsWith('localUnwind:')) {
    callWithPatchedPointer(rtlUnwindSlot, rtlUnwind,
        () => new NativeFunction(base.add(0x4340), 'void', ['pointer'],
                                 'mscdecl')(
            pointerAt(parseInt(operation.slice(12), 16) >>> 0)));
  } else {
    throw new Error('unknown AutoDLL lock operation: ' + operation);
  }
  return 0xffffffff;
}

try {
  const rows = vectors.map(vector => {
    events = '';
    rtlFields = [0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff];
    initializationPattern = '';
    initializationIndex = 0;
    allocationCursor = 0x300;
    allocationFails = false;
    resolveModuleSucceeds = true;
    resolveProcSucceeds = true;
    initializeSpinResult = 1;
    lastError = Memory.alloc(4);
    lastError.writeU32(0);
    runtimeHandle.writeU32(0xffffffff);
    const buffer = Memory.alloc(0x1000);
    currentBuffer = buffer;
    buffer.writeByteArray(new Uint8Array(0x1000).fill(0x5a));
    heapType.writeU32(0);
    cachedInitializeSpin.writePointer(ptr(0));
    for (let index = 0; index < 36; index += 1) {
      lockTableBase.add(index * 8).writePointer(ptr(0));
      lockTableBase.add(index * 8 + 4).writeU32(0);
    }
    let result = 0xffffffff;
    for (const operation of vector.operations.split(';')) {
      if (operation.length) result = callOperation(operation);
    }
    const row = vector.name + ' returns=' +
        (result === 0xffffffff ? '-' : hex32(result)) + ' events=' + events +
        ' state=' + lockStateText() + ' handle=' +
        hex32(runtimeHandle.readU32()) + ' errno=' +
        hex32(lastError.readU32());
    send({progress: vector.name + ':done'});
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  deleteCriticalSectionSlot.writePointer(originalDeleteCriticalSection);
  enterCriticalSectionSlot.writePointer(originalEnterCriticalSection);
  Interceptor.revert(base.add(0x3d20));
  Interceptor.revert(base.add(0x1a99));
  Interceptor.revert(base.add(0x3e52));
  Interceptor.revert(base.add(0x48b3));
  Interceptor.revert(base.add(0x15b0));
  Interceptor.revert(base.add(0x4382));
  Interceptor.revert(base.add(0x3d10));
}
