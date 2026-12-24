'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
const detourOnexit = __DETOUR_ONEXIT__;
let events = '';
let returns = '';
let allocationIndex = 0;
let currentVector = null;
let currentBuffer = null;
let xcptResult = 0;
let multibyteCodePageResult = 0;
let runtimeModulePresent = 0;
let runtimeProcedurePresent = 0;
let localeResultOffset = 0;
let cinitInitializerResults = [0, 0, 0];
let cinitInitializerPresent = [0, 0, 0];
let cinitFinalizerPresent = [0, 0];
let tlsIndex = 0xffffffff;
let tlsRecordPresent = 0;
let ioBlockPresent = 0;
let ioMarkerPresent = 0;
let heapCreatePresent = 0;
let heapModeResult = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function addEvent(value) {
  events += value + ';';
}

function addReturn(value) {
  if (returns.length) returns += ',';
  returns += value;
}

function addOptionalBufferResult(buffer, result) {
  addReturn(result.isNull() ? 'ffffffff' :
            hex32(result.sub(buffer).toInt32()));
}

function bytesHex(address, length) {
  let result = '';
  for (let offset = 0; offset < length; offset += 1) {
    result += address.add(offset).readU8().toString(16).padStart(2, '0');
  }
  return result;
}

function stateHash(address, length) {
  let hash = 2166136261;
  for (let offset = 0; offset < length; offset += 1) {
    hash = Math.imul(hash ^ address.add(offset).readU8(), 16777619);
  }
  return hex32(hash);
}

const unlock = new NativeCallback(number => {
  addEvent('unlock:' + hex32(number));
}, 'void', ['int'], 'mscdecl');
const lock = new NativeCallback(number => {
  addEvent('lock:' + hex32(number));
}, 'void', ['int'], 'mscdecl');
const onexit = new NativeCallback(() => {
  addEvent('onexit');
  return currentVector.onexitNonnull ? base.add(0x1400) : ptr(0);
}, 'pointer', ['pointer'], 'mscdecl');
const onexitLocked = new NativeCallback(() => {
  addEvent('onexit');
  return currentVector.onexitNonnull ? base.add(0x1400) : ptr(0);
}, 'pointer', ['pointer'], 'mscdecl');
const newHandler = new NativeCallback(size => {
  addEvent('newhandler:' + hex32(size));
  return currentVector.newHandlerResult >>> 0;
}, 'uint32', ['uint32'], 'mscdecl');
const allocation = new NativeCallback(size => {
  addEvent('allocate:' + hex32(size));
  const index = allocationIndex++;
  if (index >= currentVector.allocationResults.length) return ptr(0);
  return ptr(currentVector.allocationResults[index]);
}, 'pointer', ['uint32'], 'mscdecl');
const cookieFailure = new NativeCallback(() => {
  addEvent('cookie-failure');
}, 'void', [], 'mscdecl');
const unwind = new NativeCallback((frame, target, record, value) => {
  addEvent('unwind:' + hex32(frame) + ':' + hex32(target) + ':' +
           hex32(record) + ':' + hex32(value));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
const xcptFilter = new NativeCallback((exceptionCode, exceptionPointers) => {
  addEvent('xcpt:' + hex32(exceptionCode) + ':' +
           hex32(exceptionPointers.sub(currentBuffer).toInt32()));
  return xcptResult;
}, 'int', ['uint32', 'pointer'], 'mscdecl');
const setMultibyteCodePage = new NativeCallback(codePage => {
  addEvent('mbc:' + hex32(codePage));
  return multibyteCodePageResult;
}, 'int', ['int'], 'mscdecl');
const messageWrite = new NativeCallback(message => {
  addEvent('msg:' + hex32(message));
}, 'void', ['uint32'], 'mscdecl');
const bannerCallback = new NativeCallback(() => {
  addEvent('banner-callback');
}, 'void', [], 'mscdecl');
const crtExit = new NativeCallback(code => {
  addEvent('crt-exit:' + hex32(code) + ':00000001:00000000');
}, 'void', ['int'], 'mscdecl');
const loadRuntimeModule = new NativeCallback(() => {
  addEvent('load-runtime');
  return runtimeModulePresent ? ptr(0x12340000) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const resolveRuntimeProcedure = new NativeCallback(() => {
  addEvent('resolve-runtime');
  return runtimeProcedurePresent ? runtimeProcessExit : ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const runtimeProcessExit = new NativeCallback(code => {
  addEvent('runtime-exit:' + hex32(code));
}, 'void', ['int'], 'stdcall');
const processExit = new NativeCallback(code => {
  addEvent('process-exit:' + hex32(code));
}, 'void', ['uint32'], 'stdcall');
const heapAllocate = new NativeCallback((heap, flags, size) => {
  addEvent('heap-alloc:' + hex32(flags) + ':' + hex32(size));
  const index = allocationIndex++;
  if (index >= currentVector.allocationResults.length) return ptr(0);
  return ptr(currentVector.allocationResults[index]);
}, 'pointer', ['pointer', 'uint32', 'uint32'], 'stdcall');
const localeUpdate = new NativeCallback(() => {
  addEvent('locale-update');
  return currentBuffer.add(localeResultOffset);
}, 'pointer', [], 'mscdecl');
const preinitializer = new NativeCallback(mode => {
  addEvent('preinitializer:' + hex32(mode));
}, 'void', ['int'], 'mscdecl');
const initializer0 = new NativeCallback(() => {
  addEvent('initializer:0');
  return cinitInitializerResults[0] | 0;
}, 'int', [], 'mscdecl');
const initializer1 = new NativeCallback(() => {
  addEvent('initializer:1');
  return cinitInitializerResults[1] | 0;
}, 'int', [], 'mscdecl');
const initializer2 = new NativeCallback(() => {
  addEvent('initializer:2');
  return cinitInitializerResults[2] | 0;
}, 'int', [], 'mscdecl');
const finalizer0 = new NativeCallback(() => {
  addEvent('finalizer:0');
}, 'void', [], 'mscdecl');
const finalizer1 = new NativeCallback(() => {
  addEvent('finalizer:1');
}, 'void', [], 'mscdecl');
const tlsFree = new NativeCallback(index => {
  addEvent('tls-free:' + hex32(index));
}, 'void', ['uint32'], 'stdcall');
const deleteThreadLocks = new NativeCallback(() => {
  addEvent('delete-locks');
}, 'void', [], 'mscdecl');
const tlsGet = new NativeCallback(index => {
  addEvent('tls-get:' + hex32(index));
  return tlsRecordPresent ? currentBuffer.add(0x20) : ptr(0);
}, 'pointer', ['uint32'], 'stdcall');
const tlsSet = new NativeCallback((index, value) => {
  addEvent('tls-set:' + hex32(index) + ':' +
           (value.isNull() ? 'null' : hex32(value.sub(currentBuffer).toInt32())));
  return value.isNull() ? 1 : 0;
}, 'int', ['uint32', 'pointer'], 'stdcall');
const freeThreadData = new NativeCallback(pointer => {
  addEvent('free-thread:' +
           (pointer.isNull() ? 'null' :
            hex32(pointer.sub(currentBuffer).toInt32())));
}, 'void', ['pointer'], 'stdcall');
const deleteCriticalSection = new NativeCallback(section => {
  addEvent('delete-section:' +
           hex32(section.sub(currentBuffer).toInt32()));
}, 'void', ['pointer'], 'stdcall');
const freeMemory = new NativeCallback(pointer => {
  addEvent('free-memory:' + hex32(pointer.sub(currentBuffer).toInt32()));
}, 'void', ['pointer'], 'mscdecl');
const createHeap = new NativeCallback((exclusive, reserve, commit) => {
  addEvent('create-heap:' + hex32(exclusive) + ':' + hex32(reserve) + ':' +
           hex32(commit));
  return heapCreatePresent ? ptr(0x12350000) : ptr(0);
}, 'pointer', ['uint32', 'uint32', 'uint32'], 'stdcall');
const destroyHeap = new NativeCallback(heap => {
  addEvent('destroy-heap:' + (heap.isNull() ? 'null' : 'heap'));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const virtualFree = new NativeCallback((address, size, freeType) => {
  addEvent('virtual-free:' + hex32(address.sub(currentBuffer).toInt32()) + ':' +
           hex32(size) + ':' + hex32(freeType));
  return 1;
}, 'int', ['pointer', 'uint32', 'uint32'], 'stdcall');
const freeHeap = new NativeCallback((heap, flags, pointer) => {
  addEvent('free-heap:' + (heap.isNull() ? 'null' : 'heap') + ':' +
           hex32(pointer.sub(currentBuffer).toInt32()));
  return 1;
}, 'int', ['pointer', 'uint32', 'pointer'], 'stdcall');
keepAlive.push(unlock, lock, onexit, onexitLocked, newHandler, allocation,
               cookieFailure, unwind, xcptFilter, setMultibyteCodePage,
               messageWrite, bannerCallback, crtExit, loadRuntimeModule,
               resolveRuntimeProcedure, runtimeProcessExit, processExit,
               heapAllocate, localeUpdate, preinitializer, initializer0,
               initializer1, initializer2, finalizer0, finalizer1, tlsFree,
               deleteThreadLocks, tlsGet, tlsSet, freeThreadData,
               deleteCriticalSection, freeMemory, createHeap, destroyHeap,
               virtualFree, freeHeap);

Interceptor.replace(base.add(0x271f), unlock);
Interceptor.replace(base.add(0x27d4), lock);
Interceptor.replace(base.add(0x24d1), messageWrite);
Interceptor.replace(base.add(0x2805), onexitLocked);
if (detourOnexit) Interceptor.replace(base.add(0x28ad), onexit);
Interceptor.replace(base.add(0x3beb), allocation);
Interceptor.replace(base.add(0x46b4), cookieFailure);
Interceptor.replace(base.add(0x21fd), xcptFilter);
Interceptor.replace(base.add(0x2e37), setMultibyteCodePage);
Interceptor.replace(base.add(0x29c7), localeUpdate);
Interceptor.replace(base.add(0x26ca), deleteThreadLocks);
Interceptor.replace(base.add(0x18d4), freeMemory);
Interceptor.replace(base.add(0x166f), freeThreadData);
Interceptor.attach(base.add(0x20c9), {
  onEnter() {
    if (currentVector && currentVector.operations.includes('heapInit:')) {
      addEvent('select-heap');
    }
  },
  onLeave(retval) {
    if (currentVector && currentVector.operations.includes('heapInit:')) {
      retval.replace(ptr(heapModeResult));
    }
  },
});
Interceptor.attach(base.add(0x28e5), {
  onEnter() {
    if (currentVector && currentVector.operations.includes('invokeCinit:')) {
      addEvent('register-initializer');
    }
  },
});
Interceptor.attach(base.add(0x2648), {
  onLeave() {
    if (currentVector && currentVector.operations.includes('runtimeError:')) {
      addEvent('banner-entry');
    }
  },
});
const unwindSlot = base.add(0x60ac);
Memory.protect(unwindSlot, Process.pointerSize, 'rwx');
unwindSlot.writePointer(unwind);

const initializeRuntimeChecks = new NativeFunction(
    base.add(0x2041), 'void', [], 'mscdecl');
const selectHeapMode = new NativeFunction(
    base.add(0x20c9), 'uint32', [], 'mscdecl');
const resetSbcsState = new NativeFunction(
    base.add(0x2af2), 'void', [], 'mscdecl');
const releaseFileIoLockAlias = new NativeFunction(
    base.add(0x28df), 'void', [], 'mscdecl');
const releaseLock12Alias = new NativeFunction(
    base.add(0x2aba), 'void', [], 'mscdecl');
const releaseLock13Alias = new NativeFunction(
    base.add(0x2f7e), 'void', [], 'mscdecl');
const releaseLock10Alias = new NativeFunction(
    base.add(0x27cb), 'void', [], 'mscdecl');
const registerExitHandler = new NativeFunction(
    base.add(0x28e5), 'int', ['pointer'], 'mscdecl');
const callNewHandler = new NativeFunction(
    base.add(0x3ac8), 'int', ['uint32'], 'mscdecl');
const allocateWithNewHandler = new NativeFunction(
    base.add(0x3c66), 'pointer', ['uint32', 'uint32'], 'mscdecl');
const mallocWithRuntimeNewMode = new NativeFunction(
    base.add(0x3c92), 'pointer', ['uint32'], 'mscdecl');
const verifySecurityCookie = new NativeFunction(
    base.add(0x46e5), 'void', ['uint32'], 'fastcall');
const rtlUnwindThunk = new NativeFunction(
    base.add(0x5ede), 'void',
    ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
const globalUnwind = new NativeFunction(
    base.add(0x4180), 'void', ['pointer'], 'mscdecl');
const displayRuntimeBanner = new NativeFunction(
    base.add(0x2648), 'void', [], 'mscdecl');
const findSmallBlock = new NativeFunction(
    base.add(0x2fed), 'pointer', ['uint32'], 'mscdecl');
const registerOnexit = new NativeFunction(
    base.add(0x28ad), 'pointer', ['pointer'], 'mscdecl');
const fillMemory = new NativeFunction(
    base.add(0x3af0), 'pointer', ['pointer', 'int', 'uint32'], 'mscdecl');
const copyString = new NativeFunction(
    base.add(0x3cb0), 'pointer', ['pointer', 'pointer'], 'mscdecl');
const concatenateString = new NativeFunction(
    base.add(0x3cc0), 'pointer', ['pointer', 'pointer'], 'mscdecl');
const stringLength = new NativeFunction(
    base.add(0x3db0), 'uint32', ['pointer'], 'mscdecl');
const copyStringBounded = new NativeFunction(
    base.add(0x4590), 'pointer',
    ['pointer', 'pointer', 'uint32'], 'mscdecl');
const memoryCopy = new NativeFunction(
    base.add(0x3e40), 'pointer', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const memoryMove = new NativeFunction(
    base.add(0x5390), 'pointer', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const compareStringBounded = new NativeFunction(
    base.add(0x4f50), 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const spanNotInCharacterSet = new NativeFunction(
    base.add(0x4bf0), 'uint32', ['pointer', 'pointer'], 'mscdecl');
const findCharacterInSet = new NativeFunction(
    base.add(0x4f90), 'pointer', ['pointer', 'pointer'], 'mscdecl');
const translateCxxException = new NativeFunction(
    base.add(0x2361), 'int', ['uint32', 'pointer'], 'mscdecl');
const initializeMultibyteTable = new NativeFunction(
    base.add(0x2f87), 'uint32', [], 'mscdecl');
const terminateWithRuntimeError = new NativeFunction(
    base.add(0x13eb), 'void', ['int'], 'mscdecl');
function makeReturningProcessExitStub() {
  const functionCopy = Memory.alloc(0x30);
  Memory.copy(functionCopy, base.add(0x141e), 0x2f);
  Memory.protect(functionCopy, 0x30, 'rwx');
  functionCopy.add(0x2f).writeU8(0xc3);
  keepAlive.push(functionCopy);
  return new NativeFunction(functionCopy, 'void', ['int'], 'mscdecl');
}
const exitProcessThroughRuntime = makeReturningProcessExitStub();
const updateLocaleInformation = new NativeFunction(
    base.add(0x2a88), 'pointer', [], 'mscdecl');
const initializeSmallBlockHeap = new NativeFunction(
    base.add(0x2fa5), 'uint32', ['uint32'], 'mscdecl');
const releaseHeapAlias0 = new NativeFunction(
    base.add(0x1927), 'void', [], 'mscdecl');
const releaseHeapAlias1 = new NativeFunction(
    base.add(0x19ef), 'void', [], 'mscdecl');
const runCInitializers = new NativeFunction(
    base.add(0x1478), 'int', ['int'], 'mscdecl');
const terminateThreadLocalState = new NativeFunction(
    base.add(0x15ce), 'void', [], 'mscdecl');
const releaseThreadData = new NativeFunction(
    base.add(0x17b6), 'void', ['pointer'], 'mscdecl');
const terminateIoStreams = new NativeFunction(
    base.add(0x1bfe), 'void', [], 'mscdecl');
const initializeRuntimeHeap = new NativeFunction(
    base.add(0x20e3), 'int', ['int'], 'mscdecl');
const terminateRuntimeHeap = new NativeFunction(
    base.add(0x2134), 'void', [], 'mscdecl');
keepAlive.push(initializeRuntimeChecks, selectHeapMode, resetSbcsState,
               releaseFileIoLockAlias, releaseLock12Alias,
               releaseLock13Alias, releaseLock10Alias, registerExitHandler,
               callNewHandler,
               allocateWithNewHandler, mallocWithRuntimeNewMode,
               verifySecurityCookie, rtlUnwindThunk, globalUnwind, fillMemory,
               displayRuntimeBanner, findSmallBlock, registerOnexit, copyString,
               concatenateString, stringLength, copyStringBounded, memoryCopy,
               memoryMove, compareStringBounded, spanNotInCharacterSet,
               findCharacterInSet, translateCxxException,
               initializeMultibyteTable, terminateWithRuntimeError,
               exitProcessThroughRuntime, updateLocaleInformation,
               initializeSmallBlockHeap, releaseHeapAlias0, releaseHeapAlias1,
               runCInitializers, terminateThreadLocalState, releaseThreadData,
               terminateIoStreams, initializeRuntimeHeap,
               terminateRuntimeHeap);

try {
  const heap = base.add(0x8920);
  const sbcs = base.add(0x8dcc);
  const newHandlerSlot = base.add(0x8be8);
  const newHandlerMode = base.add(0x8bec);
  const expectedCookie = base.add(0x8550);
  const multibyteInitialized = base.add(0x912c);
  const bannerMode = base.add(0x8914);
  const bannerSecondaryMode = base.add(0x8918);
  const bannerCallbackSlot = base.add(0x8a84);
  const smallBlockCount = base.add(0x8db4);
  const smallBlockBase = base.add(0x8db8);
  const exceptionContextEax = base.add(0x8544);
  const exceptionContextArgument = base.add(0x8548);
  const exceptionContextFrame = base.add(0x854c);
  const nativeHeapHandle = base.add(0x9000);
  const nativeHeapMode = base.add(0x9004);
  const ioBlockSlots = [];
  for (let offset = 0; offset < 0x100; offset += 4) {
    ioBlockSlots.push(base.add(0x9020 + offset));
  }
  const smallHeapFirst = base.add(0x8db0);
  const smallHeapRegionCount = base.add(0x8db4);
  const smallHeapAllocation = base.add(0x8db8);
  const smallHeapRegionSize = base.add(0x8dbc);
  const smallHeapCurrent = base.add(0x8dc0);
  const smallHeapCapacity = base.add(0x8dc4);
  const exitSlot = base.add(0x8034);
  const getModuleHandleSlot = base.add(0x6024);
  const getProcAddressSlot = base.add(0x6020);
  const processExitSlot = base.add(0x601c);
  const heapAllocSlot = base.add(0x604c);
  const heapFreeSlot = base.add(0x6048);
  const heapDestroySlot = base.add(0x6078);
  const heapCreateSlot = base.add(0x607c);
  const virtualFreeSlot = base.add(0x6080);
  const deleteSectionSlot = base.add(0x605c);
  const tlsGetSlot = base.add(0x8968);
  const tlsSetSlot = base.add(0x896c);
  tlsGetSlot.writePointer(tlsGet);
  tlsSetSlot.writePointer(tlsSet);
  const cinitPreinitializerSlot = base.add(0x9130);
  const cinitEntries = [base.add(0x800c), base.add(0x8010),
                        base.add(0x8014)];
  const cinitFinalizers = [base.add(0x8000), base.add(0x8004)];
  const tlsIndexSlot = base.add(0x8038);
  const tlsFreeSlot = base.add(0x8970);
  tlsFreeSlot.writePointer(tlsFree);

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

  function addSmallHeapState() {
    const allocation = smallHeapAllocation.readPointer();
    addEvent('sbh:allocation=' + (allocation.isNull() ? '0' : '1') +
             ':first=' + (smallHeapFirst.readPointer().isNull() ? '0' : '1') +
             ':second=' + hex32(smallHeapRegionCount.readU32()) +
             ':current=' + (smallHeapCurrent.readPointer().isNull() ? '0' : '1') +
             ':size=' + hex32(smallHeapRegionSize.readU32()) +
             ':capacity=' + hex32(smallHeapCapacity.readU32()));
  }

  function makeCaptureContextStub(eaxValue, frame) {
    const functionCopy = Memory.alloc(24);
    Memory.copy(functionCopy, base.add(0x4256), 24);
    Memory.protect(functionCopy, 24, 'rwx');
    functionCopy.add(0x15).writeU8(0xc3);
    functionCopy.add(0x16).writeU8(0x90);
    functionCopy.add(0x17).writeU8(0x90);

    const stub = Memory.alloc(24);
    Memory.protect(stub, 24, 'rwx');
    let offset = 0;
    stub.add(offset).writeU8(0x55);
    offset += 1;
    stub.add(offset).writeU8(0xbd);
    stub.add(offset + 1).writeU32(frame.toInt32());
    offset += 5;
    stub.add(offset).writeU8(0xb8);
    stub.add(offset + 1).writeU32(eaxValue >>> 0);
    offset += 5;
    stub.add(offset).writeU8(0xe8);
    const relative = functionCopy.toInt32() - stub.add(offset + 5).toInt32();
    stub.add(offset + 1).writeS32(relative);
    offset += 5;
    stub.add(offset).writeU8(0x5d);
    stub.add(offset + 1).writeU8(0xc3);
    keepAlive.push(stub, functionCopy);
    return stub;
  }

  const rows = vectors.map(vector => {
    currentVector = vector;
    send({progress: vector.name});
    events = '';
    returns = '';
    allocationIndex = 0;
    xcptResult = 0;
    multibyteCodePageResult = 0;
    runtimeModulePresent = 0;
    runtimeProcedurePresent = 0;
    localeResultOffset = 0;
    cinitInitializerResults = [0, 0, 0];
    cinitInitializerPresent = [0, 0, 0];
    cinitFinalizerPresent = [0, 0];
    tlsIndex = 0xffffffff;
    tlsRecordPresent = 0;
    ioBlockPresent = 0;
    ioMarkerPresent = 0;
    heapCreatePresent = 0;
    heapModeResult = 0;

    const buffer = Memory.alloc(0x480);
    currentBuffer = buffer;
    for (let offset = 0; offset < 0x480; offset += 1) {
      buffer.add(offset).writeU8((offset * 0x25 + 0x11) & 0xff);
    }

    heap.writeU32(vector.heapType >>> 0);
    heap.add(0xc).writeU32(vector.heapVersion >>> 0);
    for (let offset = 0; offset < 0x130; offset += 1) {
      sbcs.add(offset).writeU8(0xa5);
    }
    newHandlerSlot.writePointer(
        vector.newHandlerPresent ? newHandler : ptr(0));
    newHandlerMode.writeU32(vector.newHandlerMode >>> 0);
    expectedCookie.writeU32(vector.expectedCookie >>> 0);
    bannerMode.writeU32(0);
    bannerSecondaryMode.writeU32(0);
    bannerCallbackSlot.writePointer(ptr(0));
    smallBlockCount.writeU32(0);
    smallBlockBase.writePointer(ptr(0));
    exceptionContextEax.writeU32(0);
    exceptionContextArgument.writeU32(0);
    exceptionContextFrame.writePointer(ptr(0));
    nativeHeapHandle.writePointer(ptr(0x12345000));
    smallHeapFirst.writePointer(ptr(0));
    smallHeapRegionCount.writeU32(0);
    smallHeapAllocation.writePointer(ptr(0));
    smallHeapRegionSize.writeU32(0);
    smallHeapCurrent.writePointer(ptr(0));
    smallHeapCapacity.writeU32(0);
    cinitPreinitializerSlot.writePointer(ptr(0));
    for (const entry of cinitEntries) entry.writePointer(ptr(0));
    for (const entry of cinitFinalizers) entry.writePointer(ptr(0));
    tlsIndexSlot.writeU32(tlsIndex);
    nativeHeapMode.writeU32(0);
    for (const slot of ioBlockSlots) slot.writePointer(ptr(0));

    for (const operation of vector.operations.split(';')) {
      if (!operation.length) continue;
      if (operation === 'releaseFileAlias') {
        releaseFileIoLockAlias();
      } else if (operation === 'releaseLock12Alias') {
        releaseLock12Alias();
      } else if (operation === 'releaseLock13Alias') {
        releaseLock13Alias();
      } else if (operation === 'releaseLock10Alias') {
        releaseLock10Alias();
      } else if (operation === 'registerExit') {
        addReturn(hex32(registerExitHandler(base.add(0x1400))));
      } else if (operation === 'onexitActual') {
        addReturn(registerOnexit(base.add(0x1400)).isNull() ?
                  'ffffffff' : '00000001');
      } else if (operation.startsWith('setBanner:')) {
        const fields = operation.slice(10).split(':').map(
            value => parseInt(value, 16));
        bannerMode.writeU32(fields[0] >>> 0);
        bannerSecondaryMode.writeU32(fields[1] >>> 0);
        bannerCallbackSlot.writePointer(fields[2] ? bannerCallback : ptr(0));
      } else if (operation === 'banner') {
        displayRuntimeBanner();
      } else if (operation.startsWith('runtimeError:')) {
        callWithPatchedPointer(exitSlot, crtExit, () => {
          terminateWithRuntimeError(parseInt(operation.slice(13), 16) | 0);
        });
      } else if (operation.startsWith('setProcessBranch:')) {
        const fields = operation.slice(17).split(':').map(
            value => parseInt(value, 16));
        runtimeModulePresent = fields[0];
        runtimeProcedurePresent = fields[1];
      } else if (operation.startsWith('processExit:')) {
        callWithPatchedPointer(getModuleHandleSlot, loadRuntimeModule, () => {
          callWithPatchedPointer(getProcAddressSlot,
              resolveRuntimeProcedure, () => {
                callWithPatchedPointer(processExitSlot, processExit, () => {
                  exitProcessThroughRuntime(
                      parseInt(operation.slice(12), 16) | 0);
                });
              });
        });
      } else if (operation.startsWith('setLocaleResult:')) {
        localeResultOffset = parseInt(operation.slice(16), 16) >>> 0;
      } else if (operation === 'updateLocale') {
        addOptionalBufferResult(buffer, updateLocaleInformation());
      } else if (operation.startsWith('sbhInit:')) {
        callWithPatchedPointer(heapAllocSlot, heapAllocate, () => {
          addReturn(hex32(initializeSmallBlockHeap(
              parseInt(operation.slice(8), 16) >>> 0)));
        });
      } else if (operation === 'smallHeapState') {
        addSmallHeapState();
      } else if (operation.startsWith('smallBlocks:')) {
        smallBlockCount.writeU32(parseInt(operation.slice(12), 16) >>> 0);
        smallBlockBase.writePointer(buffer);
      } else if (operation.startsWith('findBlock:')) {
        addOptionalBufferResult(buffer, findSmallBlock(
            parseInt(operation.slice(10), 16) >>> 0));
      } else if (operation.startsWith('captureContext:')) {
        const fields = operation.slice(15).split(':').map(
            value => parseInt(value, 16));
        const frame = buffer.add(fields[2]);
        frame.add(8).writeU32(fields[1] >>> 0);
        const stub = makeCaptureContextStub(fields[0], frame);
        new NativeFunction(stub, 'void', ['uint32'], 'mscdecl')(0);
        addEvent('context:' + hex32(exceptionContextEax.readU32()) + ':' +
                 hex32(exceptionContextArgument.readU32()) + ':' +
                 hex32(exceptionContextFrame.readPointer().sub(buffer)
                           .toInt32()));
      } else if (operation.startsWith('callNewHandler:')) {
        addReturn(hex32(callNewHandler(parseInt(operation.slice(15), 16))));
      } else if (operation.startsWith('allocate:')) {
        const fields = operation.slice(9).split(':');
        addReturn(hex32(allocateWithNewHandler(
            parseInt(fields[0], 16), parseInt(fields[1], 16))));
      } else if (operation.startsWith('malloc:')) {
        addReturn(hex32(mallocWithRuntimeNewMode(
            parseInt(operation.slice(7), 16))));
      } else if (operation.startsWith('cookie:')) {
        verifySecurityCookie(parseInt(operation.slice(7), 16));
      } else if (operation.startsWith('unwind:')) {
        const values = operation.slice(7).split(':').map(
            value => parseInt(value, 16));
        rtlUnwindThunk(ptr(0x11111111), ptr(values[0]), ptr(values[1]),
                       ptr(values[2]));
      } else if (operation === 'globalUnwind') {
        globalUnwind(ptr(0x22222222));
      } else if (operation.startsWith('setXcptResult:')) {
        xcptResult = parseInt(operation.slice(15), 16) | 0;
      } else if (operation.startsWith('setMbcResult:')) {
        multibyteCodePageResult = parseInt(operation.slice(14), 16) | 0;
      } else if (operation.startsWith('setMbcState:')) {
        multibyteInitialized.writeU32(
            parseInt(operation.slice(12), 16) >>> 0);
      } else if (operation.startsWith('exception:')) {
        const fields = operation.slice(10).split(':').map(
            value => parseInt(value, 16));
        addReturn(hex32(translateCxxException(
            fields[0] >>> 0, buffer.add(fields[1]))));
      } else if (operation === 'initMbc') {
        addReturn(hex32(initializeMultibyteTable()));
      } else if (operation === 'mbcState') {
        addEvent('mbc-state:' + hex32(multibyteInitialized.readU32()));
      } else if (operation === 'heap') {
        addReturn(hex32(selectHeapMode()));
      } else if (operation === 'sbcs') {
        resetSbcsState();
      } else if (operation === 'rtc') {
        initializeRuntimeChecks();
      } else if (operation.startsWith('bytes:')) {
        const fields = operation.slice(6).split(':');
        const offset = parseInt(fields[0], 16);
        const bytes = fields[1];
        for (let index = 0; index < bytes.length; index += 2) {
          buffer.add(offset + index / 2).writeU8(
              parseInt(bytes.slice(index, index + 2), 16));
        }
      } else if (operation === 'snapshot') {
        addEvent('buffer:' + bytesHex(buffer, 64));
      } else if (operation.startsWith('memset:')) {
        const fields = operation.slice(7).split(':');
        const result = fillMemory(
            buffer.add(parseInt(fields[0], 16)),
            parseInt(fields[1], 16), parseInt(fields[2], 16));
        addReturn(hex32(result.sub(buffer).toInt32()));
      } else if (operation.startsWith('strcpy:')) {
        const fields = operation.slice(7).split(':');
        const result = copyString(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)));
        addReturn(hex32(result.sub(buffer).toInt32()));
      } else if (operation.startsWith('strcat:')) {
        const fields = operation.slice(7).split(':');
        const result = concatenateString(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)));
        addReturn(hex32(result.sub(buffer).toInt32()));
      } else if (operation.startsWith('strlen:')) {
        addReturn(hex32(stringLength(
            buffer.add(parseInt(operation.slice(7), 16)))));
      } else if (operation.startsWith('strncmp:')) {
        const fields = operation.slice(8).split(':');
        addReturn(hex32(compareStringBounded(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)),
            parseInt(fields[2], 16))));
      } else if (operation.startsWith('strcspn:')) {
        const fields = operation.slice(8).split(':');
        addReturn(hex32(spanNotInCharacterSet(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)))));
      } else if (operation.startsWith('strpbrk:')) {
        const fields = operation.slice(8).split(':');
        addOptionalBufferResult(buffer, findCharacterInSet(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16))));
      } else if (operation.startsWith('strncpy:')) {
        const fields = operation.slice(8).split(':');
        const result = copyStringBounded(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)),
            parseInt(fields[2], 16));
        addReturn(hex32(result.sub(buffer).toInt32()));
      } else if (operation.startsWith('memcopy:')) {
        const fields = operation.slice(8).split(':');
        const result = memoryCopy(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)),
            parseInt(fields[2], 16));
        addReturn(hex32(result.sub(buffer).toInt32()));
      } else if (operation.startsWith('memmove:')) {
        const fields = operation.slice(8).split(':');
        const result = memoryMove(
            buffer.add(parseInt(fields[0], 16)),
            buffer.add(parseInt(fields[1], 16)),
            parseInt(fields[2], 16));
        addReturn(hex32(result.sub(buffer).toInt32()));
      } else if (operation.startsWith("setCinit:")) {
        const fields = operation.slice(9).split(":").map(
            value => parseInt(value, 16) >>> 0);
        cinitInitializerPresent = [fields[1] !== 0xffffffff ? 1 : 0,
                                   fields[2] !== 0xffffffff ? 1 : 0,
                                   fields[3] !== 0xffffffff ? 1 : 0];
        cinitInitializerResults = [fields[1] | 0, fields[2] | 0,
                                   fields[3] | 0];
        cinitFinalizerPresent = [fields[4], fields[5]];
        cinitPreinitializerSlot.writePointer(
            fields[0] ? preinitializer : ptr(0));
        const initializers = [initializer0, initializer1, initializer2];
        for (let index = 0; index < 3; index += 1) {
          cinitEntries[index].writePointer(
              cinitInitializerPresent[index] ? initializers[index] : ptr(0));
        }
        const finalizers = [finalizer0, finalizer1];
        for (let index = 0; index < 2; index += 1) {
          cinitFinalizers[index].writePointer(
              cinitFinalizerPresent[index] ? finalizers[index] : ptr(0));
        }
      } else if (operation.startsWith("invokeCinit:")) {
        addReturn(hex32(runCInitializers(
            parseInt(operation.slice(12), 16) | 0)));
      } else if (operation.startsWith("setTlsIndex:")) {
        tlsIndex = parseInt(operation.slice(12), 16) >>> 0;
        tlsIndexSlot.writeU32(tlsIndex);
      } else if (operation === "terminateTls") {
        terminateThreadLocalState();
        addEvent("tls-index:" + hex32(tlsIndexSlot.readU32()));
      } else if (operation.startsWith("setTlsRecord:")) {
        tlsRecordPresent = parseInt(operation.slice(13), 16) >>> 0;
      } else if (operation.startsWith("releaseThread:")) {
        const present = parseInt(operation.slice(14), 16) >>> 0;
        releaseThreadData(present ? buffer.add(0x20) : ptr(0));
        addEvent("tls-index:" + hex32(tlsIndexSlot.readU32()));
      } else if (operation.startsWith("setIoBlock:")) {
        const fields = operation.slice(11).split(':').map(
            value => parseInt(value, 16));
        ioBlockPresent = fields[0] >>> 0;
        ioMarkerPresent = fields[1] >>> 0;
        for (const slot of ioBlockSlots) slot.writePointer(ptr(0));
        if (ioBlockPresent) ioBlockSlots[0].writePointer(buffer);
        buffer.add(8).writeU32(ioMarkerPresent);
      } else if (operation === "terminateIo") {
        callWithPatchedPointer(deleteSectionSlot, deleteCriticalSection, () => {
          terminateIoStreams();
        });
      } else if (operation.startsWith("setHeapInit:")) {
        const fields = operation.slice(12).split(':').map(
            value => parseInt(value, 16));
        heapCreatePresent = fields[0] >>> 0;
        heapModeResult = fields[1] >>> 0;
      } else if (operation.startsWith("heapInit:")) {
        callWithPatchedPointer(heapCreateSlot, createHeap, () => {
          callWithPatchedPointer(heapAllocSlot, heapAllocate, () => {
            callWithPatchedPointer(heapDestroySlot, destroyHeap, () => {
              addReturn(hex32(initializeRuntimeHeap(
                  parseInt(operation.slice(9), 16) | 0)));
            });
          });
        });
      } else if (operation.startsWith("setHeapState:")) {
        const fields = operation.slice(13).split(':').map(
            value => parseInt(value, 16));
        nativeHeapMode.writeU32(fields[0] >>> 0);
        nativeHeapHandle.writePointer(fields[1] ? ptr(0x12350000) : ptr(0));
        smallHeapRegionCount.writeU32(fields[2] >>> 0);
        smallHeapAllocation.writePointer(buffer.add(0x28));
        if (fields[2] !== 0) {
          buffer.add(0x34).writePointer(buffer.add(0x30));
          buffer.add(0x38).writePointer(buffer.add(0x34));
        }
      } else if (operation === "heapTerm") {
        callWithPatchedPointer(heapFreeSlot, freeHeap, () => {
          callWithPatchedPointer(heapDestroySlot, destroyHeap, () => {
            callWithPatchedPointer(virtualFreeSlot, virtualFree, () => {
              terminateRuntimeHeap();
            });
          });
        });
      } else if (operation === "releaseHeapAlias0") {
        releaseHeapAlias0();
      } else if (operation === "releaseHeapAlias1") {
        releaseHeapAlias1();
      } else {
        throw new Error('unknown operation: ' + operation);
      }
    }

    const row = vector.name + ' returns=' +
        (returns.length ? returns : '-') + ' events=' + events +
        ' state=heap:' + hex32(heap.readU32()) + ':' +
        hex32(heap.add(0xc).readU32()) + ',sbcs:' +
        stateHash(sbcs, 0x130) +
        ':';
    send({progress: vector.name + ':done'});
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
