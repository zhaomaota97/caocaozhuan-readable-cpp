'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const defaultLocaleSlot = base.add(0x830c);
const originalDefaultLocale = defaultLocaleSlot.readPointer();
let localeStaticBackup = null;
const lockTableBase = base.add(0x8190);
const lockStorageBase = base.add(0x8a88);
const keepAlive = [];
const detourOnexit = __DETOUR_ONEXIT__;
let events = '';
let returns = '';
let allocationIndex = 0;
let currentVector = null;
let currentBuffer = null;
let currentBufferSize = 0;
let xcptResult = 0;
let multibyteCodePageResult = 0;
let multibyteCodePageRequest = 0;
let oemCodePageResult = 0;
let ansiCodePageResult = 0;
let runtimeModulePresent = 0;
let runtimeProcedurePresent = 0;
let localeResultOffset = 0;
let heapSizeResult = 0;
let localeInfoResult = 0;
let localeInfoText = '';
let stringTypeResult = 0;
let stringTypeOutput = 0;
let sbcsUpLowMode = 0;
let onexitMemorySize = 0;
let smallGroupResult = 0;
let smallGroupCandidate = 0;
let smallResizeResult = 0;
let smallResizeRequestedSize = 0;
let smallAllocResult = 0xffffffff;
let smallAllocRequestedSize = 0;
let smallAllocScenario = '';
let reallocationIndex = 0;
let cinitInitializerResults = [0, 0, 0];
let cinitInitializerPresent = [0, 0, 0];
let cinitFinalizerPresent = [0, 0];
let tlsIndex = 0xffffffff;
let tlsRecordPresent = 0;
let ioBlockPresent = 0;
let ioMarkerPresent = 0;
let heapCreatePresent = 0;
let heapModeResult = 0;
let ptdLastError = 0;
let ptdThreadId = 0;
let ptdCallocPresent = 0;
let ptdTlsSetSuccess = 0;
let threadRecordOffset = 0x100;
let tlsRecordOffset = 0x20;
let lockInitFailureIndex = 0xffffffff;
let tlsAllocResult = 0xffffffff;
let criticalProcedurePresent = 1;
let smallBlockAllocResult = 0xffffffff;
let heapReallocResult = 0;
let virtualAllocResult = 0;
let lockEntryStubInstalled = false;
let unlockEntryStubInstalled = false;
let lockAllocationMode = false;
let runtimeAllocationMapMode = false;
let koeicdaLocalUnwindCurrent = null;
let validationThreadRegistration = -1;
let validationThreadStackBase = -1;
let validationThreadStackLimit = -1;
let validationQueryResult = 0;
let validationMemoryType = 0;
let validationMemoryProtect = 0;
let validationAllocationBase = 0xffffffff;
let validationLockResult = 0;

const koeicdaLocalUnwindCleanups = [];
const exceptionListThunk = Memory.alloc(6);
Memory.patchCode(exceptionListThunk, 6, cursor => {
  cursor.writeByteArray([0x64, 0xa1, 0, 0, 0, 0, 0xc3]);
});
const getExceptionList = new NativeFunction(
    exceptionListThunk, 'pointer', [], 'mscdecl');

const validationThreadRecord = Memory.alloc(0x100);

function koeicdaLocalUnwindCheckRegistration() {
  const node = getExceptionList();
  if (node.isNull()) {
    koeicdaLocalUnwindCurrent.bad |= 4;
    return;
  }
  if (node.add(4).readU32() !== 0x100041a0) {
    koeicdaLocalUnwindCurrent.bad |= 8;
  }
  const pending = koeicdaLocalUnwindCurrent.pendingCleanupId;
  const expectedScope = pending === 5 ? 0xffffffff :
      pending >= 0 ? (pending + 1) >>> 0 : 0xfffffffe;
  if (node.add(8).readU32() !== expectedScope) {
    koeicdaLocalUnwindCurrent.bad |= 16;
  }
  if (!node.add(12).readPointer().equals(
          koeicdaLocalUnwindCurrent.registration)) {
    koeicdaLocalUnwindCurrent.bad |= 32;
  }
}

function koeicdaLocalUnwindCleanupId(cleanupEntry) {
  for (let id = 0; id < koeicdaLocalUnwindCleanups.length; id += 1) {
    if (koeicdaLocalUnwindCleanups[id].equals(cleanupEntry)) return id;
  }
  return -1;
}

for (let id = 0; id < 6; id += 1) {
  koeicdaLocalUnwindCleanups.push(new NativeCallback(() => {
    koeicdaLocalUnwindCurrent.cleanupCount += 1;
    koeicdaLocalUnwindCurrent.cleanupMask =
        (koeicdaLocalUnwindCurrent.cleanupMask | (1 << id)) >>> 0;
    if (koeicdaLocalUnwindCurrent.pendingCleanupId !== id) {
      koeicdaLocalUnwindCurrent.bad |= 2;
    }
    koeicdaLocalUnwindCheckRegistration();
    koeicdaLocalUnwindCurrent.pendingCleanupId = -1;
  }, 'void', [], 'mscdecl'));
}
keepAlive.push(getExceptionList, ...koeicdaLocalUnwindCleanups);

const captureExceptionContextCode =
    new Uint8Array(base.add(0x4256).readByteArray(24));
Interceptor.attach(base.add(0x4256), {
  onEnter(args) {
    if (!currentVector ||
        !currentVector.operations.includes('koeicdaLocalUnwind:')) {
      return;
    }
    const cleanupEntry = this.context.eax;
    const cleanupId = koeicdaLocalUnwindCleanupId(cleanupEntry);
    koeicdaLocalUnwindCurrent.captureCount += 1;
    koeicdaLocalUnwindCurrent.pendingCleanupId = cleanupId;
    if (cleanupId < 0 || args[0].toUInt32() !== 0x101) {
      koeicdaLocalUnwindCurrent.bad |= 1;
    }
    koeicdaLocalUnwindCheckRegistration();
  },
});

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

function usesMultibyteInstall(vector) {
  return vector !== null &&
      (vector.operations === 'setMbcp' ||
       vector.operations.includes(';setMbcp;'));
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

function stateHash(address, length, maskCachePointer = false) {
  let hash = 2166136261;
  for (let offset = 0; offset < length; offset += 1) {
    if (maskCachePointer && offset >= 4 && offset < 8) continue;
    hash = Math.imul(hash ^ address.add(offset).readU8(), 16777619);
  }
  return hex32(hash);
}

function canonicalModuleAddress(address) {
  const offset = address.sub(base).toInt32();
  return offset >= 0 && offset < module.size
      ? hex32(0x10000000 + offset) : null;
}

function bufferOffset(value) {
  return value === 0xffffffff ? 0xffffffff :
      hex32(value > currentBufferSize ? 0xffffffff : value);
}

function pointerBufferOffset(value) {
  if (value.isNull()) return 0xffffffff;
  const offset = value.sub(currentBuffer).toInt32();
  return offset >= 0 && offset < currentBufferSize ? offset : 0xffffffff;
}

function bufferPointer(offset) {
  return offset === 0xffffffff ? ptr(0) : currentBuffer.add(offset);
}

function lockSectionOffset(section) {
  if (section.compare(lockStorageBase) >= 0 &&
      section.compare(lockStorageBase.add(36 * 0x18)) < 0) {
    return section.sub(lockStorageBase).toInt32();
  }
  return section.sub(currentBuffer).toInt32();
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
  addEvent((lockAllocationMode ? 'malloc-lock:' : 'allocate:') +
           hex32(size));
  const index = allocationIndex++;
  if (index >= currentVector.allocationResults.length) return ptr(0);
  const result = currentVector.allocationResults[index] >>> 0;
  return (lockAllocationMode || runtimeAllocationMapMode) &&
             result < currentBufferSize
      ? currentBuffer.add(result) : ptr(result);
}, 'pointer', ['uint32'], 'mscdecl');
const cookieFailure = new NativeCallback(() => {
  addEvent('cookie-failure');
}, 'void', [], 'mscdecl');
const unwind = new NativeCallback((frame, target, record, value) => {
  addEvent('unwind:' + hex32(frame) + ':' +
           (canonicalModuleAddress(target) || hex32(target)) + ':' +
           hex32(record) + ':' + hex32(value));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
const localUnwind = new NativeCallback((target, value) => {
  const targetText = canonicalModuleAddress(target) ||
      (target.compare(ptr(0x10000000)) < 0 ? 'stack' : hex32(target));
  addEvent('local-unwind:' + targetText + ':' + hex32(value));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const xcptFilter = new NativeCallback((exceptionCode, exceptionPointers) => {
  addEvent('xcpt:' + hex32(exceptionCode) + ':' +
           hex32(exceptionPointers.sub(currentBuffer).toInt32()));
  return xcptResult;
}, 'int', ['uint32', 'pointer'], 'mscdecl');
const validationVirtualQuery = new NativeCallback((address, information, size) => {
  const addressOffset = pointerBufferOffset(address);
  addEvent('eh3-query:' + hex32(addressOffset) + ':' +
           hex32(validationQueryResult) + ':' +
           hex32(validationMemoryType) + ':' +
           hex32(validationMemoryProtect) + ':' +
           hex32(validationAllocationBase));
  if (validationQueryResult === 0 || information.isNull() || size < 0x1c) {
    return validationQueryResult >>> 0;
  }
  information.writeByteArray(new Uint8Array(0x1c));
  information.writePointer(currentBuffer.add(0x1100));
  information.add(4).writePointer(validationAllocationBase === 0xffffffff
      ? ptr(0) : currentBuffer.add(validationAllocationBase));
  information.add(0xc).writeU32(0x1000);
  information.add(0x10).writeU32(0x1000);
  information.add(0x14).writeU32(validationMemoryProtect >>> 0);
  information.add(0x18).writeU32(validationMemoryType >>> 0);
  return 0x1c;
}, 'size_t', ['pointer', 'pointer', 'size_t'], 'stdcall');
const validationInterlockedExchange = new NativeCallback((target, value) => {
  addEvent('eh3-lock:' + hex32(validationLockResult) + ':' +
           hex32(value));
  return validationLockResult | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const setMultibyteCodePage = new NativeCallback(codePage => {
  addEvent('mbc:' + hex32(codePage));
  return multibyteCodePageResult;
}, 'int', ['int'], 'mscdecl');
const getOemCodePage = new NativeCallback(() => {
  addEvent('oem-code-page');
  return oemCodePageResult >>> 0;
}, 'uint32', [], 'stdcall');
const getAnsiCodePage = new NativeCallback(() => {
  addEvent('ansi-code-page');
  return ansiCodePageResult >>> 0;
}, 'uint32', [], 'stdcall');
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
  const result = currentVector.allocationResults[index] >>> 0;
  return result !== 0 && result < currentBufferSize
      ? currentBuffer.add(result) : ptr(result);
}, 'pointer', ['pointer', 'uint32', 'uint32'], 'stdcall');
const heapReallocate = new NativeCallback((heap, flags, memory, size) => {
  addEvent('heap-realloc:' + hex32(flags) + ':' +
           hex32(memory.sub(currentBuffer).toInt32()) + ':' + hex32(size));
  return heapReallocResult !== 0 && heapReallocResult < currentBufferSize
      ? currentBuffer.add(heapReallocResult) : ptr(heapReallocResult);
}, 'pointer', ['pointer', 'uint32', 'pointer', 'uint32'], 'stdcall');
const virtualAllocate = new NativeCallback(
    (address, size, allocationType, protection) => {
  addEvent('virtual-alloc:' + hex32(size) + ':' +
           hex32(allocationType) + ':' + hex32(protection));
  return virtualAllocResult !== 0 && virtualAllocResult < currentBufferSize
      ? currentBuffer.add(virtualAllocResult) : ptr(virtualAllocResult);
}, 'pointer', ['pointer', 'uint32', 'uint32', 'uint32'], 'stdcall');
const processEnvironmentAllocate = new NativeCallback(size => {
  addEvent('allocate:' + hex32(size));
  const index = allocationIndex++;
  if (index >= currentVector.allocationResults.length) return ptr(0);
  const result = currentVector.allocationResults[index] >>> 0;
  return result !== 0 && result < currentBufferSize
      ? currentBuffer.add(result) : ptr(result);
}, 'pointer', ['uint32'], 'mscdecl');
const localeUpdate = new NativeCallback(() => {
  addEvent('locale-update');
  return currentBuffer.add(localeResultOffset);
}, 'pointer', [], 'mscdecl');
const getLocaleInfo = new NativeCallback((locale, type, destination, size) => {
  addEvent('locale-info:' + hex32(locale) + ':' + hex32(type) + ':' +
           hex32(size));
  if (!destination.isNull() && size > 0) {
    const bytes = [];
    for (let index = 0; index < Math.min(size, localeInfoText.length);
         index += 1) {
      bytes.push(localeInfoText.charCodeAt(index));
    }
    while (bytes.length < size) bytes.push(0);
    destination.writeByteArray(bytes);
  }
  return localeInfoResult | 0;
}, 'int', ['uint32', 'uint32', 'pointer', 'int'], 'stdcall');
const parseLong = new NativeCallback(text => {
  let offset = 0;
  const recordStart = 0;
  while (offset < 6 && text.add(offset).readU8() !== 0 &&
         text.add(offset).readU8() <= 0x20) {
    offset += 1;
  }
  let negative = false;
  if (offset < 6 && (text.add(offset).readU8() === 0x2d ||
                     text.add(offset).readU8() === 0x2b)) {
    negative = text.add(offset).readU8() === 0x2d;
    offset += 1;
  }
  let value = 0;
  while (offset < 6) {
    const character = text.add(offset).readU8();
    if (character < 0x30 || character > 0x39) break;
    value = (Math.imul(value, 10) + character - 0x30) | 0;
    offset += 1;
  }
  let display = '';
  for (let index = recordStart; index < offset; index += 1) {
    display += String.fromCharCode(text.add(index).readU8());
  }
  addEvent('parse-long:' + display);
  return negative ? (-value) | 0 : value;
}, 'int', ['pointer'], 'mscdecl');
const getStringType = new NativeCallback(
    (infoType, source, sourceLength, characterTypes, argument18,
     argument1C, reportErrors) => {
  let bytes = '';
  for (let index = 0; index < sourceLength; index += 1) {
    bytes += hex32(source.add(index).readU8()).slice(6);
  }
  addEvent('string-type:' + hex32(infoType) + ':' + bytes + ':' +
           hex32(sourceLength) + ':' + hex32(argument18) + ':' +
           hex32(argument1C) + ':' + hex32(reportErrors));
  if (!characterTypes.isNull()) characterTypes.writeU16(stringTypeOutput);
  return stringTypeResult | 0;
}, 'int',
   ['uint32', 'pointer', 'int', 'pointer', 'uint32', 'uint32', 'int'],
   'mscdecl');
const getCodePageInfo = new NativeCallback((codePage, info) => {
  addEvent('code-page-info:' + hex32(codePage) + ':' +
           hex32(sbcsUpLowMode));
  if (sbcsUpLowMode === 0) return 0;
  for (let offset = 0; offset < 0x14; offset += 1) {
    info.add(offset).writeU8(0);
  }
  if (sbcsUpLowMode === 1) {
    info.writeU32(2);
    info.add(6).writeByteArray(
        [0x81, 0x84, 0x90, 0x90, 0, 0, 0, 0, 0, 0, 0, 0]);
  } else {
    info.writeU32(1);
  }
  return 1;
}, 'int', ['uint32', 'pointer'], 'stdcall');
const getSbcsStringType = new NativeCallback(
    (infoType, source, sourceLength, characterTypes, codePage, locale,
     reportErrors) => {
  addEvent('sbcs-string-type:' + hex32(infoType) + ':' +
           hex32(sourceLength) + ':' + hex32(codePage) + ':' +
           hex32(locale) + ':' + hex32(reportErrors));
  if (!characterTypes.isNull()) {
    for (let index = 0; index < sourceLength; index += 1) {
      const character = source.add(index).readU8();
      characterTypes.add(index * 2).writeU16(
          character === 0x41 ? 1 : character === 0x61 ? 2 : 0);
    }
  }
  return 1;
}, 'int',
   ['uint32', 'pointer', 'int', 'pointer', 'uint32', 'uint32', 'int'],
   'mscdecl');
const mapSbcsString = new NativeCallback(
    (locale, flags, source, sourceLength, destination, destinationLength,
     codePage, reserved) => {
  addEvent('sbcs-map:' + hex32(locale) + ':' + hex32(flags) + ':' +
           hex32(sourceLength) + ':' + hex32(destinationLength) + ':' +
           hex32(codePage) + ':' + hex32(reserved));
  if (!destination.isNull()) {
    for (let index = 0; index < destinationLength; index += 1) {
      destination.add(index).writeU8(
          (index + (flags === 0x100 ? 1 : 2)) & 0xff);
    }
  }
  return destinationLength | 0;
}, 'int',
   ['uint32', 'uint32', 'pointer', 'int', 'pointer', 'int', 'uint32',
    'uint32'], 'mscdecl');
const getThreadDataForAtol = new NativeCallback(() => {
  addEvent('tls-get:' + hex32(tlsIndex));
  return currentBuffer.add(0x300);
}, 'pointer', [], 'mscdecl');
const getThreadDataForLocaleUpdate = new NativeCallback(() => {
  addEvent('tls-get:' + hex32(tlsIndex));
  return currentBuffer.add(0x280);
}, 'pointer', [], 'mscdecl');
const updateLocaleForAtol = new NativeCallback(() => {
  addEvent('lock:' + hex32(12));
  addEvent('locale-update');
  addEvent('unlock:' + hex32(12));
  return currentBuffer.add(0x3a0);
}, 'pointer', [], 'mscdecl');
const memorySize = new NativeCallback(pointer => {
  addEvent('memory-size:' +
           hex32(pointer.sub(currentBuffer).toInt32()));
  return onexitMemorySize >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const reallocate = new NativeCallback((pointer, size) => {
  addEvent('realloc:' + hex32(pointer.sub(currentBuffer).toInt32()) + ':' +
           hex32(size));
  const index = reallocationIndex++;
  if (index >= currentVector.allocationResults.length) return ptr(0);
  const result = currentVector.allocationResults[index] >>> 0;
  return result !== 0 && result < currentBufferSize
      ? currentBuffer.add(result) : ptr(result);
}, 'pointer', ['pointer', 'uint32'], 'mscdecl');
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
  return tlsRecordPresent ? currentBuffer.add(tlsRecordOffset) : ptr(0);
}, 'pointer', ['uint32'], 'stdcall');
const tlsSet = new NativeCallback((index, value) => {
  addEvent('tls-set:' + hex32(index) + ':' +
           (value.isNull() ? 'null' : hex32(value.sub(currentBuffer).toInt32())));
  return value.isNull() ? 1 : ptdTlsSetSuccess;
}, 'int', ['uint32', 'pointer'], 'stdcall');
const freeThreadData = new NativeCallback(pointer => {
  addEvent('free-thread:' +
           (pointer.isNull() ? 'null' :
            hex32(pointer.sub(currentBuffer).toInt32())));
}, 'void', ['pointer'], 'stdcall');
const deleteCriticalSection = new NativeCallback(section => {
  addEvent('delete-section:' + hex32(lockSectionOffset(section)));
}, 'void', ['pointer'], 'stdcall');
const freeMemory = new NativeCallback(pointer => {
  if (usesMultibyteInstall(currentVector)) {
    addEvent('free-heap:heap:' + hex32(
        pointer.sub(currentBuffer).toInt32()));
  } else {
    addEvent('free-memory:' + hex32(lockSectionOffset(pointer)));
  }
}, 'void', ['pointer'], 'mscdecl');
const heapSize = new NativeCallback((heap, flags, pointer) => {
  addEvent('heap-size:' + (heap.isNull() ? 'null' : 'heap') + ':' +
           hex32(flags) + ':' +
           hex32(pointer.sub(currentBuffer).toInt32()));
  return heapSizeResult >>> 0;
}, 'uint32', ['pointer', 'uint32', 'pointer'], 'stdcall');
const freeLockMemory = new NativeCallback((heap, flags, pointer) => {
  addEvent('free-memory:' + hex32(pointer.sub(currentBuffer).toInt32()));
  return 1;
}, 'int', ['pointer', 'uint32', 'pointer'], 'stdcall');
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
const freeSmallBlock = new NativeCallback((block, pointer) => {
  addEvent('sbh-free:' + hex32(block.sub(currentBuffer).toInt32()) + ':' +
           hex32(pointer.sub(currentBuffer).toInt32()));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const allocateSmallBlock = new NativeCallback(size => {
  addEvent('sbh-alloc:' + hex32(size));
  return smallBlockAllocResult === 0xffffffff
      ? ptr(0) : currentBuffer.add(smallBlockAllocResult);
}, 'pointer', ['uint32'], 'mscdecl');
const getLastError = new NativeCallback(() => {
  addEvent('get-last-error');
  return ptdLastError >>> 0;
}, 'uint32', [], 'stdcall');
const setLastError = new NativeCallback(error => {
  addEvent('set-last-error:' + hex32(error));
}, 'void', ['uint32'], 'stdcall');
const callocHeapAllocate = new NativeCallback((heap, flags, size) => {
  return ptdCallocPresent ? currentBuffer.add(0x280) : ptr(0);
}, 'pointer', ['pointer', 'uint32', 'uint32'], 'stdcall');
const allocateLockMemory = new NativeCallback(size => {
  addEvent('malloc-lock:' + hex32(size));
  const index = allocationIndex++;
  if (index >= currentVector.allocationResults.length) return ptr(0);
  const result = currentVector.allocationResults[index] >>> 0;
  return result < 0x480 ? currentBuffer.add(result) : ptr(result);
}, 'pointer', ['uint32'], 'mscdecl');
const initializeCriticalSection = new NativeCallback((section, spinCount) => {
  const offset = lockSectionOffset(section);
  addEvent('init-section:' + hex32(offset) + ':' + hex32(spinCount));
  return ((offset / 0x18) >>> 0) === lockInitFailureIndex ? 0 : 1;
}, 'int', ['pointer', 'uint32'], 'stdcall');
const initializeCriticalSectionNoSpin = new NativeCallback(section => {
  addEvent('init-section-nospin:' +
           hex32(lockSectionOffset(section)));
}, 'void', ['pointer'], 'stdcall');
const resolveCriticalSection = new NativeCallback(() => {
  addEvent('resolve-critical');
  return criticalProcedurePresent ? initializeCriticalSection : ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const tlsAlloc = new NativeCallback(() => {
  addEvent('tls-alloc');
  return tlsAllocResult >>> 0;
}, 'uint32', [], 'stdcall');
const enterCriticalSection = new NativeCallback(section => {
  addEvent('enter-section:' + hex32(lockSectionOffset(section)));
}, 'void', ['pointer'], 'stdcall');
keepAlive.push(unlock, lock, onexit, onexitLocked, newHandler, allocation,
                cookieFailure, unwind, localUnwind, xcptFilter,
                validationVirtualQuery, validationInterlockedExchange,
                setMultibyteCodePage, getOemCodePage, getAnsiCodePage,
               messageWrite, bannerCallback, crtExit, loadRuntimeModule,
               resolveRuntimeProcedure, runtimeProcessExit, processExit,
               heapAllocate, localeUpdate, preinitializer, initializer0,
               initializer1, initializer2, finalizer0, finalizer1, tlsFree,
               deleteThreadLocks, tlsGet, tlsSet, freeThreadData,
                deleteCriticalSection, freeMemory, freeLockMemory,
                freeSmallBlock, allocateSmallBlock,
                createHeap, destroyHeap,
               virtualFree, freeHeap, getLastError, setLastError,
                callocHeapAllocate,
               allocateLockMemory,
                initializeCriticalSection, initializeCriticalSectionNoSpin,
                resolveCriticalSection, tlsAlloc, enterCriticalSection);

Interceptor.replace(base.add(0x271f), unlock);
Interceptor.replace(base.add(0x27d4), lock);
unlockEntryStubInstalled = true;
lockEntryStubInstalled = true;
Interceptor.replace(base.add(0x24d1), messageWrite);
Interceptor.replace(base.add(0x2805), onexitLocked);
if (detourOnexit) Interceptor.replace(base.add(0x28ad), onexit);
Interceptor.replace(base.add(0x3beb), allocation);
Interceptor.replace(base.add(0x46b4), cookieFailure);
Interceptor.replace(base.add(0x41c2), localUnwind);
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
const getThreadDataRecord = new NativeFunction(
    base.add(0x15fe), 'pointer', [], 'mscdecl');
const initializeLockTable = new NativeFunction(
    base.add(0x2681), 'int', [], 'mscdecl');
const initializeLockSlot = new NativeFunction(
    base.add(0x2734), 'int', ['int'], 'mscdecl');
const acquireCrtLock = new NativeFunction(
    base.add(0x27d4), 'void', ['int'], 'mscdecl');
const deleteCrtLocks = new NativeFunction(
    base.add(0x26ca), 'void', [], 'mscdecl');
const initializeCriticalSectionNoSpinNative = new NativeFunction(
    base.add(0x3b50), 'int', ['pointer', 'uint32'], 'stdcall');
const initializeCriticalSectionAndSpinCount = new NativeFunction(
    base.add(0x3b60), 'int', ['pointer', 'uint32'], 'mscdecl');
const allocateTlsIndex = new NativeFunction(
    base.add(0x15c5), 'uint32', [], 'mscdecl');
const localUnwindFromFrame = new NativeFunction(
    base.add(0x24b6), 'void', ['pointer'], 'stdcall');
const asciiStricmp = new NativeFunction(
    base.add(0x5880), 'int', ['pointer', 'pointer'], 'mscdecl');
const asciiStrnicmp = new NativeFunction(
    base.add(0x5d00), 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const koeicdaFree = new NativeFunction(
    base.add(0x18d4), 'void', ['pointer'], 'mscdecl');
const koeicdaCalloc = new NativeFunction(
    base.add(0x1945), 'pointer', ['uint32', 'uint32'], 'mscdecl');
const koeicdaHeapAlloc = new NativeFunction(
    base.add(0x3beb), 'pointer', ['uint32'], 'mscdecl');
const koeicdaMemorySize = new NativeFunction(
    base.add(0x48a9), 'uint32', ['pointer'], 'mscdecl');
const releaseLocaleNumeric = new NativeFunction(
    base.add(0x4aaf), 'void', ['pointer'], 'mscdecl');
const koeicdaAnsiCodePage = new NativeFunction(
    base.add(0x5a39), 'int', ['uint32'], 'mscdecl');
const releaseLocaleMonetary = new NativeFunction(
    base.add(0x4b0e), 'void', ['pointer'], 'mscdecl');
const appendOnexitThunk = Memory.alloc(16);
appendOnexitThunk.writeByteArray([
  0x57,                   // push edi
  0x8b, 0x7c, 0x24, 0x08, // mov edi, [esp + 8]
  0xb8, 0, 0, 0, 0,       // mov eax, 0x10002805
  0xff, 0xd0,             // call eax
  0x5f,                   // pop edi
  0xc3,                   // ret
]);
appendOnexitThunk.add(6).writeU32(base.add(0x2805).toUInt32());
const appendOnexit = new NativeFunction(
    appendOnexitThunk, 'uint32', ['uint32'], 'mscdecl');
const initializeProcessEnvironment = new NativeFunction(
    base.add(0x1c4a), 'int', [], 'mscdecl');
const allocateSmallBlockRegion = new NativeFunction(
    base.add(0x3330), 'pointer', [], 'mscdecl');
const allocateSmallBlockGroup = new NativeFunction(
    base.add(0x33e7), 'int', ['pointer'], 'mscdecl');
let allocateSmallBlockNative = null;
const resizeSmallBlock = new NativeFunction(
    base.add(0x34ed), 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const releaseSmallBlock = new NativeFunction(
    base.add(0x3018), 'void', ['pointer', 'pointer'], 'mscdecl');
const releaseLocaleTime = new NativeFunction(
    base.add(0x491f), 'void', ['pointer'], 'mscdecl');
const releaseLocaleInformation = new NativeFunction(
    base.add(0x28f7), 'void', ['pointer'], 'mscdecl');
const updateLocaleLockedNative = new NativeFunction(
    base.add(0x29c7), 'pointer', [], 'mscdecl');
const classifyCharacter = new NativeFunction(
    base.add(0x5c45), 'uint32', ['pointer', 'uint32', 'uint32'], 'mscdecl');
const setSbcsUpLow = new NativeFunction(
    base.add(0x2b1b), 'void', [], 'mscdecl');
const setMultibyteCodePageLocked = new NativeFunction(
    base.add(0x2ca7), 'int', ['uint32'], 'mscdecl');
const setMultibyteCodePageNative = new NativeFunction(
    base.add(0x2e37), 'int', ['int'], 'mscdecl');
const atolNative = new NativeFunction(
    base.add(0x59b1), 'int', ['pointer'], 'mscdecl');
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
               terminateRuntimeHeap, getThreadDataRecord,
                initializeLockTable, initializeLockSlot, acquireCrtLock,
                deleteCrtLocks, initializeCriticalSectionNoSpinNative,
                initializeCriticalSectionAndSpinCount, allocateTlsIndex,
                localUnwindFromFrame, asciiStricmp, asciiStrnicmp,
                koeicdaFree, koeicdaCalloc, koeicdaHeapAlloc,
                koeicdaMemorySize, releaseLocaleNumeric,
                koeicdaAnsiCodePage, releaseLocaleMonetary,
                appendOnexitThunk, appendOnexit,
                initializeProcessEnvironment, processEnvironmentAllocate,
                allocateSmallBlockRegion, allocateSmallBlockGroup,
                resizeSmallBlock, releaseSmallBlock, heapReallocate,
                virtualAllocate,
                releaseLocaleTime, releaseLocaleInformation,
                updateLocaleLockedNative, classifyCharacter,
                getCodePageInfo, getSbcsStringType, mapSbcsString,
                setSbcsUpLow, setMultibyteCodePageLocked,
                setMultibyteCodePageNative,
                atolNative, getStringType, getThreadDataForAtol,
                getThreadDataForLocaleUpdate,
                updateLocaleForAtol);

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
  const onexitAllocation = base.add(0x9128);
  const onexitCursor = base.add(0x9124);
  const environmentStrings = base.add(0x890c);
  const environmentEntries = base.add(0x8940);
  const environmentInitialized = base.add(0x9120);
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
  const smallHeapCurrentIndex = base.add(0x8dc8);
  const exitSlot = base.add(0x8034);
  const getModuleHandleSlot = base.add(0x6024);
  const getProcAddressSlot = base.add(0x6020);
  const initializeCriticalSectionNoSpinSlot = base.add(0x60a8);
  const initializeCriticalSectionCache = base.add(0x8bf0);
  const exceptionValidationCount = base.add(0x8bf8);
  const exceptionValidationPages = base.add(0x8c00);
  const exceptionValidationLock = base.add(0x8c40);
  const virtualQuerySlot = base.add(0x60b4);
  const interlockedExchangeSlot = base.add(0x60b0);
  const processExitSlot = base.add(0x601c);
  const heapAllocSlot = base.add(0x604c);
  const heapFreeSlot = base.add(0x6048);
  const heapReallocSlot = base.add(0x60a4);
  const virtualAllocSlot = base.add(0x60a0);
  const heapSizeSlot = base.add(0x60bc);
  const getLocaleInfoSlot = base.add(0x60c0);
  const getCodePageInfoSlot = base.add(0x609c);
  const getOemCodePageSlot = base.add(0x6098);
  const getAnsiCodePageSlot = base.add(0x6094);
  const automaticCodePage = base.add(0x8be4);
  const processCodePage = base.add(0x8ca0);
  const multibyteCache = base.add(0x8dd0);
  const heapDestroySlot = base.add(0x6078);
  const heapCreateSlot = base.add(0x607c);
  const virtualFreeSlot = base.add(0x6080);
  const deleteSectionSlot = base.add(0x605c);
  const tlsGetSlot = base.add(0x8968);
  const tlsSetSlot = base.add(0x896c);
  const getLastErrorSlot = base.add(0x6038);
  const setLastErrorSlot = base.add(0x6034);
  const currentThreadIdSlot = base.add(0x6010);
  const tlsAllocSlot = base.add(0x6030);
  const enterCriticalSectionSlot = base.add(0x6090);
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

  function callWithReplacedCode(address, replacement, operation) {
    Interceptor.replace(address, replacement);
    try {
      return operation();
    } finally {
      Interceptor.revert(address);
    }
  }

  function installLockDependencyHooks() {
    if (!lockEntryStubInstalled) {
      Interceptor.replace(base.add(0x27d4), lock);
      lockEntryStubInstalled = true;
    }
    if (!unlockEntryStubInstalled) {
      Interceptor.replace(base.add(0x271f), unlock);
      unlockEntryStubInstalled = true;
    }
  }

  function removeLockDependencyHooks() {
    if (lockEntryStubInstalled) {
      Interceptor.revert(base.add(0x27d4));
      lockEntryStubInstalled = false;
    }
    if (unlockEntryStubInstalled) {
      Interceptor.revert(base.add(0x271f));
      unlockEntryStubInstalled = false;
    }
  }

  function callWithLockDependencyStubs(operation) {
    installLockDependencyHooks();
    try {
      return operation();
    } finally {
      installLockDependencyHooks();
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

  function addSmallRegionState() {
    const count = smallHeapRegionCount.readU32();
    const table = smallHeapAllocation.readPointer();
    const index = count === 0 ? 0 : count - 1;
    const entry = table.add(index * 0x14);
    const offset = pointer => pointer.isNull() ? 'null' :
        hex32(pointer.sub(currentBuffer).toInt32());
    const fieldOffset = value => value === 0 ? 'null' :
        hex32((value - currentBuffer.toInt32()) >>> 0);
    addEvent('region-state:count=' + hex32(count) +
             ':capacity=' + hex32(smallHeapCapacity.readU32()) +
             ':table=' + offset(table) + ':entry=' + offset(entry) +
             ':first=' + hex32(entry.readU32()) +
             ':second=' + hex32(entry.add(4).readU32()) +
             ':free=' + hex32(entry.add(8).readU32()) +
             ':region=' + fieldOffset(entry.add(12).readU32()) +
             ':descriptor=' + fieldOffset(entry.add(16).readU32()));
  }

  const smallBlockTableOffset = 0x20;
  const smallBlockDescriptorOffset = 0x80;
  const smallBlockRegionOffset = 0x600;
  const smallBlockFirstOffset = 0x700;
  const smallGroupTableOffset = 0x20;
  const smallGroupDescriptorOffset = 0x80;
  const smallGroupRegionOffset = 0x5000;

  function releasePointerText(pointer) {
    return pointer.isNull() ? 'null' : hex32(pointer.sub(currentBuffer)
        .toInt32());
  }

  function writeReleaseWord(offset, value) {
    currentBuffer.add(offset).writeU32(value >>> 0);
  }

  function writeReleasePointer(offset, pointer) {
    currentBuffer.add(offset).writePointer(pointer);
  }

  function linkReleaseFreeBlock(head, block) {
    const blockOffset = block.sub(currentBuffer).toInt32();
    const headOffset = head.sub(currentBuffer).toInt32();
    writeReleasePointer(blockOffset + 4, head);
    writeReleasePointer(blockOffset + 8, head);
    writeReleasePointer(headOffset + 4, block);
    writeReleasePointer(headOffset + 8, block);
  }

  function configureSmallBlockRelease(scenario) {
    currentBuffer.writeByteArray(new Uint8Array(currentBufferSize));
    const table = currentBuffer.add(smallBlockTableOffset);
    const entry = table;
    const descriptor = currentBuffer.add(smallBlockDescriptorOffset);
    const region = currentBuffer.add(smallBlockRegionOffset);
    const group = descriptor.add(0x144);
    writeReleaseWord(smallBlockTableOffset + 0x14, 0x11111111);
    writeReleaseWord(smallBlockTableOffset + 0x18, 0x22222222);
    writeReleaseWord(smallBlockTableOffset + 0x1c, 0x33333333);
    writeReleasePointer(smallBlockTableOffset + 0x20, currentBuffer.add(0x900));
    writeReleasePointer(smallBlockTableOffset + 0x24, currentBuffer.add(0xc00));
    writeReleasePointer(smallBlockTableOffset + 0x0c, region);
    writeReleasePointer(smallBlockTableOffset + 0x10, descriptor);

    for (let blockClass = 0; blockClass < 64; blockClass += 1) {
      const head = group.add(blockClass * 8);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 4, head);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 8, head);
    }

    const releaseRegion = scenario === 'release';
    const decommitGroup = scenario === 'decommit' || releaseRegion;
    const mergeNext = scenario === 'next' || scenario === 'both';
    const mergePrevious = scenario === 'previous' || scenario === 'both';
    writeReleaseWord(smallBlockTableOffset + 8,
                     releaseRegion ? 0x7fffffff : 0);
    writeReleaseWord(smallBlockTableOffset + 4, decommitGroup ? 1 : 0);
    writeReleaseWord(smallBlockDescriptorOffset + 0x43, 1);
    writeReleaseWord(group.sub(currentBuffer).toInt32(),
                     decommitGroup ? 1 : 2);

    const current = currentBuffer.add(smallBlockFirstOffset);
    const previous = current.sub(0x40);
    const next = current.add(0x40);
    const classThreeHead = group.add(3 * 8);
    if (mergePrevious || mergeNext) {
      const classMask = 0x80000000 >>> 3;
      writeReleaseWord(smallBlockTableOffset, classMask);
      writeReleaseWord(smallBlockDescriptorOffset + 0x44, classMask);
      writeReleaseWord(smallBlockDescriptorOffset + 7, 1);
    }

    if (mergePrevious && mergeNext) {
      const head = classThreeHead;
      writeReleaseWord(previous.sub(currentBuffer).toInt32(), 0x40);
      writeReleaseWord(previous.sub(currentBuffer).toInt32() + 0x3c, 0x40);
      writeReleaseWord(next.sub(currentBuffer).toInt32(), 0x40);
      writeReleaseWord(next.sub(currentBuffer).toInt32() + 0x3c, 0x40);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 4, previous);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 8, next);
      writeReleasePointer(previous.sub(currentBuffer).toInt32() + 4, head);
      writeReleasePointer(previous.sub(currentBuffer).toInt32() + 8, next);
      writeReleasePointer(next.sub(currentBuffer).toInt32() + 4, previous);
      writeReleasePointer(next.sub(currentBuffer).toInt32() + 8, head);
      writeReleaseWord(smallBlockDescriptorOffset + 7, 2);
    } else if (mergePrevious) {
      writeReleaseWord(previous.sub(currentBuffer).toInt32(), 0x40);
      writeReleaseWord(previous.sub(currentBuffer).toInt32() + 0x3c, 0x40);
      linkReleaseFreeBlock(classThreeHead, previous);
    } else if (mergeNext) {
      writeReleaseWord(next.sub(currentBuffer).toInt32(), 0x40);
      writeReleaseWord(next.sub(currentBuffer).toInt32() + 0x3c, 0x40);
      linkReleaseFreeBlock(classThreeHead, next);
    }

    writeReleaseWord(current.sub(currentBuffer).toInt32() - 4,
                     mergePrevious ? 0x40 : 1);
    writeReleaseWord(current.sub(currentBuffer).toInt32(), 0x41);
    writeReleaseWord(current.sub(currentBuffer).toInt32() + 0x3c, 0x41);
    const after = mergeNext ? next.add(0x40) : next;
    writeReleaseWord(after.sub(currentBuffer).toInt32(), 1);

    smallHeapFirst.writePointer(entry);
    smallHeapRegionCount.writeU32(2);
    smallHeapAllocation.writePointer(table);
    smallHeapRegionSize.writeU32(0x3f8);
    smallHeapCurrent.writePointer(table);
    smallHeapCapacity.writeU32(0x10);
    smallHeapCurrentIndex.writeU32(0);
  }

  function addSmallBlockReleaseState() {
    const table = smallHeapAllocation.readPointer();
    const entry = smallHeapFirst.readPointer();
    const descriptor = entry.isNull() ? ptr(0) : entry.add(0x10).readPointer();
    const group = descriptor.isNull() ? ptr(0) : descriptor.add(0x144);
    const word = address => address.readU32() >>> 0;
    const pointer = address => releasePointerText(address.readPointer());
    let entryFields = 'null';
    if (!entry.isNull()) {
      entryFields = hex32(word(entry)) + ':' + hex32(word(entry.add(4))) +
          ':' + hex32(word(entry.add(8))) + ':' +
          pointer(entry.add(0x0c)) + ':' + pointer(entry.add(0x10));
    }
    let descriptorFields = 'null';
    let groupFields = 'null';
    let blocks = 'null';
    if (!descriptor.isNull()) {
      descriptorFields = hex32(descriptor.add(0x43).readU8()) + ':' +
          hex32(word(descriptor.add(7))) + ':' +
          hex32(word(descriptor.add(0x44))) + ':' +
          hex32(word(descriptor.add(0xc4)));
      groupFields = hex32(word(group)) + ':' +
          pointer(group.add(3 * 8 + 4)) + ':' +
          pointer(group.add(3 * 8 + 8)) + ':' +
          pointer(group.add(7 * 8 + 4)) + ':' +
          pointer(group.add(7 * 8 + 8));
      const current = currentBuffer.add(smallBlockRegionOffset + 0x100);
      blocks = hex32(word(current.sub(0x44))) + ':' +
          hex32(word(current.sub(0x40))) + ':' +
          hex32(word(current.sub(4))) + ':' + hex32(word(current)) + ':' +
          hex32(word(current.add(0x3c))) + ':' +
          hex32(word(current.add(0x40))) + ':' +
          hex32(word(current.add(0x7c))) + ':' +
          hex32(word(current.add(0x80))) + ':' +
          hex32(word(current.add(0xfc)));
    }
    addEvent('release-state:region=' + releasePointerText(entry) +
             ':table=' + releasePointerText(table) + ':count=' +
             hex32(smallHeapRegionCount.readU32()) + ':index=' +
             hex32(smallHeapCurrentIndex.readU32()) + ':entry=' + entryFields +
             ':descriptor=' + descriptorFields + ':group=' + groupFields +
             ':blocks=' + blocks);
  }

  function configureSmallBlockGroup(scenario) {
    currentBuffer.writeByteArray(new Uint8Array(currentBufferSize));
    const descriptor = currentBuffer.add(smallGroupDescriptorOffset);
    const region = currentBuffer.add(smallGroupRegionOffset);
    writeReleasePointer(smallGroupTableOffset + 0x0c, region);
    writeReleasePointer(smallGroupTableOffset + 0x10, descriptor);
    smallGroupCandidate = 0;
    writeReleaseWord(smallGroupTableOffset + 8, 0xffffffff);
    writeReleaseWord(smallGroupDescriptorOffset + 0x43,
                     scenario === 'committed' ? 2 : 0);
    virtualAllocResult = scenario === 'failure' ? 0 : 1;
    smallHeapFirst.writePointer(currentBuffer.add(smallGroupTableOffset));
    smallHeapRegionCount.writeU32(1);
    smallHeapAllocation.writePointer(currentBuffer.add(smallGroupTableOffset));
    smallHeapRegionSize.writeU32(0x3f8);
    smallHeapCurrent.writePointer(currentBuffer.add(smallGroupTableOffset));
    smallHeapCapacity.writeU32(0x10);
    smallHeapCurrentIndex.writeU32(0);
  }

  function addSmallBlockGroupState() {
    const entry = currentBuffer.add(smallGroupTableOffset);
    const descriptor = currentBuffer.add(smallGroupDescriptorOffset);
    const region = currentBuffer.add(smallGroupRegionOffset);
    const group = descriptor.add(0x144 + smallGroupCandidate * 0x204);
    const word = address => address.readU32() >>> 0;
    const pointer = address => releasePointerText(address.readPointer());
    const group0 = region;
    const group1 = region.add(0x8000);
    addEvent('small-group-state:result=' + hex32(smallGroupResult) +
             ':candidate=' + hex32(smallGroupCandidate) +
             ':entry=' + hex32(word(entry.add(4))) + ':' +
             hex32(word(entry.add(8))) + ':descriptor=' +
             hex32(descriptor.add(0x43).readU8()) + ':' +
             hex32(word(descriptor.add(0x44))) + ':' +
             hex32(word(descriptor.add(0xc4))) + ':' +
             hex32(word(descriptor.add(0x44 + smallGroupCandidate * 4))) +
             ':' + hex32(word(descriptor.add(
                 0xc4 + smallGroupCandidate * 4))) + ':lists=' +
             pointer(group.add(4)) + ':' + pointer(group.add(8)) + ':' +
             pointer(group.add(0x1f0 + 4)) + ':' +
             pointer(group.add(0x1f0 + 8)) + ':' +
             pointer(group.add(0x1fc)) + ':' + pointer(group.add(0x200)) +
             ':pages=' + hex32(word(group0.add(8))) + ':' +
             hex32(word(group0.add(0x0c))) + ':' +
             pointer(group0.add(0x10)) + ':' + pointer(group0.add(0x14)) +
             ':' + hex32(word(group0.add(0xff8))) + ':' +
             hex32(word(group0.add(0xffc))) + ':' + hex32(word(group1.add(8))) +
             ':' + hex32(word(group1.add(0x0c))) + ':' +
             pointer(group1.add(0x10)) + ':' + pointer(group1.add(0x14)) +
             ':' + hex32(word(group1.add(0xff8))) + ':' +
             hex32(word(group1.add(0xffc))));
  }

  const smallAllocDescriptor0Offset = 0x80;
  const smallAllocDescriptor1Offset = 0x9000;
  const smallAllocRegion0Offset = 0x4500;
  const smallAllocRegion1Offset = 0xa000;
  const smallAllocBlock0Offset = 0x4700;
  const smallAllocBlock1Offset = 0xa500;

  function smallAllocClass(size) {
    return Math.min(0x3f, (size >>> 4) - 1);
  }

  function initializeSmallAllocGroup(descriptor, groupIndex) {
    descriptor.writeU32(groupIndex >>> 0);
    descriptor.add(0x43).writeU8(1);
    const group = descriptor.add(0x144 + groupIndex * 0x204);
    for (let blockClass = 0; blockClass < 0x3f; blockClass += 1) {
      const head = group.add(blockClass * 8);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 4, head);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 8, head);
    }
  }

  function addSmallAllocFreeBlock(entry, descriptor, groupIndex, block, size) {
    const blockClass = smallAllocClass(size);
    const classMask = (0x80000000 >>> blockClass) >>> 0;
    const group = descriptor.add(0x144 + groupIndex * 0x204);
    const head = group.add(blockClass * 8);
    writeReleaseWord(block.sub(currentBuffer).toInt32(), size);
    writeReleaseWord(block.sub(currentBuffer).toInt32() + size - 4, size);
    linkReleaseFreeBlock(head, block);
    descriptor.add(4 + blockClass).writeU8(1);
    writeReleaseWord(descriptor.sub(currentBuffer).toInt32() +
                     (blockClass < 0x20 ? 0x44 : 0xc4) + groupIndex * 4,
                     classMask);
    writeReleaseWord(entry.sub(currentBuffer).toInt32() +
                     (blockClass < 0x20 ? 0 : 4), classMask);
  }

  function configureSmallBlockAlloc(scenario) {
    smallAllocScenario = scenario;
    currentBuffer.writeByteArray(new Uint8Array(currentBufferSize));
    const table = currentBuffer.add(smallBlockTableOffset);
    const entry0 = table;
    const entry1 = table.add(0x14);
    const descriptor0 = currentBuffer.add(smallAllocDescriptor0Offset);
    const descriptor1 = currentBuffer.add(smallAllocDescriptor1Offset);
    const region0 = currentBuffer.add(smallAllocRegion0Offset);
    const region1 = currentBuffer.add(smallAllocRegion1Offset);
    const block0 = currentBuffer.add(smallAllocBlock0Offset);
    const block1 = currentBuffer.add(smallAllocBlock1Offset);
    smallHeapAllocation.writePointer(table);
    smallHeapRegionSize.writeU32(0x3f8);
    smallHeapCapacity.writeU32(0x10);
    smallHeapFirst.writePointer(ptr(0));
    smallHeapCurrentIndex.writeU32(0);

    const initializeRegion = (entry, descriptor, region) => {
      writeReleasePointer(entry.sub(currentBuffer).toInt32() + 0x0c, region);
      writeReleasePointer(entry.sub(currentBuffer).toInt32() + 0x10, descriptor);
      writeReleaseWord(entry.sub(currentBuffer).toInt32() + 8, 0xffffffff);
      writeReleaseWord(descriptor.sub(currentBuffer).toInt32(), 0);
    };

    if (scenario === 'split' || scenario === 'exact' ||
        scenario === 'clear_cache' || scenario === 'boundary') {
      initializeRegion(entry0, descriptor0, region0);
      initializeSmallAllocGroup(descriptor0, 0);
      addSmallAllocFreeBlock(entry0, descriptor0, 0, block0,
                             scenario === 'exact' ? 0x40 :
                             scenario === 'boundary' ? 0x300 : 0x80);
      smallHeapRegionCount.writeU32(1);
      smallHeapFirst.writePointer(scenario === 'clear_cache' ? entry0 : ptr(0));
      smallHeapCurrent.writePointer(entry0);
    } else if (scenario === 'forward' || scenario === 'backward') {
      initializeRegion(entry0, descriptor0, region0);
      initializeRegion(entry1, descriptor1, region1);
      initializeSmallAllocGroup(descriptor0, 0);
      initializeSmallAllocGroup(descriptor1, 0);
      if (scenario === 'forward') {
        addSmallAllocFreeBlock(entry1, descriptor1, 0, block1, 0x80);
      } else {
        addSmallAllocFreeBlock(entry0, descriptor0, 0, block0, 0x80);
      }
      smallHeapRegionCount.writeU32(2);
      smallHeapCurrent.writePointer(
          scenario === 'forward' ? entry0 : entry1);
    } else if (scenario === 'new_group' || scenario === 'group_failure') {
      initializeRegion(entry0, descriptor0, region0);
      descriptor0.writeU32(0xffffffff);
      smallHeapRegionCount.writeU32(1);
      smallHeapFirst.writePointer(entry0);
      smallHeapCurrent.writePointer(entry0);
      virtualAllocResult = scenario === 'group_failure' ? 0 : 0x5000;
    } else if (scenario === 'new_region' || scenario === 'region_failure') {
      smallHeapRegionCount.writeU32(0);
      smallHeapCurrent.writePointer(table);
      virtualAllocResult = 0x5000;
    }
  }

  function addSmallBlockAllocState() {
    const heap = {
      first: smallHeapFirst.readPointer(),
      current: smallHeapCurrent.readPointer(),
      count: smallHeapRegionCount.readU32(),
    };
    const word = address => address.readU32() >>> 0;
    const pointer = address => releasePointerText(address.readPointer());
    const pointerOffset = value => value.isNull() ? 'null' :
        hex32(value.sub(currentBuffer).toInt32());
    const current = heap.current;
    const descriptor = current.isNull() ? ptr(0) :
        current.add(0x10).readPointer();
    const groupIndex = descriptor.isNull() ? 0xffffffff :
        word(descriptor);
    const group = descriptor.isNull() || groupIndex === 0xffffffff ? ptr(0) :
        descriptor.add(0x144 + groupIndex * 0x204);
    const countClasses = [0, 1, 2, 3, 4, 7, 32, 63];
    const listClasses = [0, 1, 2, 3, 4, 7, 32, 63];
    const counts = countClasses.map(blockClass =>
        hex32(descriptor.isNull() ? 0 : descriptor.add(4 + blockClass).readU8()))
        .join(':');
    const lists = listClasses.map(blockClass => {
      if (group.isNull()) return 'null:null';
      const head = group.add(blockClass * 8);
      return pointer(head.add(4)) + ':' + pointer(head.add(8));
    }).join(':');
    const blockWords = block => {
      const offsets = [0, 4, 8, 0x3c, 0x40, 0x4c, 0x50, 0x7c];
      return offsets.map(offset => offset === 4 || offset === 8 ?
          pointer(block.add(offset)) : hex32(word(block.add(offset)))).join(':');
    };
    const aligned = (smallAllocRequestedSize + 0x17) & 0xfffffff0;
    let header = 'null';
    if (smallAllocResult !== 0xffffffff) {
      const allocation = currentBuffer.add(smallAllocResult);
      header = hex32(word(allocation.sub(4))) + ':' +
          hex32(word(allocation.add(aligned - 8)));
    }
    addEvent('small-alloc-state:result=' +
             (smallAllocResult === 0xffffffff ? 'null' :
              hex32(smallAllocResult)) +
             ':requested=' + hex32(smallAllocRequestedSize) +
             ':aligned=' + hex32(aligned) +
             ':first=' + pointerOffset(heap.first) +
             ':current=' + pointerOffset(current) +
             ':region-count=' + hex32(heap.count) +
             ':entry-bits=' + (current.isNull() ? 'null' :
                 hex32(word(current)) + ':' + hex32(word(current.add(4))) +
                 ':' + hex32(word(current.add(8)))) +
             ':descriptor=' + pointerOffset(descriptor) +
             ':group-index=' + hex32(groupIndex) + ':counts=' + counts +
             ':group-bits=' + (descriptor.isNull() ||
                 groupIndex === 0xffffffff ? 'null' :
                 hex32(word(descriptor.add(0x44 + groupIndex * 4))) + ':' +
                 hex32(word(descriptor.add(0xc4 + groupIndex * 4)))) +
             ':group-count=' + (group.isNull() ? 'null' :
                 hex32(word(group))) +
             ':lists=' + lists + ':block=' + blockWords(currentBuffer.add(
                 smallAllocScenario === 'forward' ? smallAllocBlock1Offset :
                                                    smallAllocBlock0Offset)) +
             ':header=' + header);
  }

  function configureSmallBlockResize(scenario) {
    currentBuffer.writeByteArray(new Uint8Array(currentBufferSize));
    const table = currentBuffer.add(smallBlockTableOffset);
    const entry = table;
    const descriptor = currentBuffer.add(smallBlockDescriptorOffset);
    const region = currentBuffer.add(smallBlockRegionOffset);
    const header = currentBuffer.add(smallBlockFirstOffset);
    const group = descriptor.add(0x144);
    writeReleasePointer(smallBlockTableOffset + 0x0c, region);
    writeReleasePointer(smallBlockTableOffset + 0x10, descriptor);
    for (let blockClass = 0; blockClass < 64; blockClass += 1) {
      const head = group.add(blockClass * 8);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 4, head);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 8, head);
    }

    function linkFree(block, size) {
      const blockClass = size / 16 - 1;
      const head = group.add(blockClass * 8);
      writeReleaseWord(block.sub(currentBuffer).toInt32(), size);
      writeReleaseWord(block.sub(currentBuffer).toInt32() + size - 4, size);
      writeReleasePointer(block.sub(currentBuffer).toInt32() + 4, head);
      writeReleasePointer(block.sub(currentBuffer).toInt32() + 8, head);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 4, block);
      writeReleasePointer(head.sub(currentBuffer).toInt32() + 8, block);
      descriptor.add(4 + blockClass).writeU8(1);
      const mask = 0x80000000 >>> blockClass;
      writeReleaseWord(smallBlockDescriptorOffset + 0x44, mask);
      writeReleaseWord(smallBlockTableOffset, mask);
    }

    let currentSize = 0x40;
    let followingSize = 1;
    smallResizeRequestedSize = 0x50;
    if (scenario === 'grow_merge') {
      followingSize = 0x40;
    } else if (scenario === 'grow_exact') {
      followingSize = 0x20;
      smallResizeRequestedSize = 0x49;
    } else if (scenario === 'grow_fail') {
      smallResizeRequestedSize = 0x60;
    } else if (scenario === 'shrink_plain') {
      currentSize = 0x80;
      smallResizeRequestedSize = 0x40;
    } else if (scenario === 'shrink_merge') {
      currentSize = 0x80;
      followingSize = 0x40;
      smallResizeRequestedSize = 0x40;
    }
    writeReleaseWord(smallBlockFirstOffset, currentSize + 1);
    writeReleaseWord(smallBlockFirstOffset + currentSize - 4, currentSize + 1);
    const following = header.add(currentSize);
    if ((followingSize & 1) !== 0) {
      writeReleaseWord(following.sub(currentBuffer).toInt32(), 1);
    } else {
      linkFree(following, followingSize);
      writeReleaseWord(following.sub(currentBuffer).toInt32() +
                       followingSize, 1);
    }

    smallHeapFirst.writePointer(entry);
    smallHeapRegionCount.writeU32(1);
    smallHeapAllocation.writePointer(entry);
    smallHeapRegionSize.writeU32(0x3f8);
    smallHeapCurrent.writePointer(entry);
    smallHeapCapacity.writeU32(0x10);
    smallHeapCurrentIndex.writeU32(0);
  }

  function addSmallBlockResizeState() {
    const entry = currentBuffer.add(smallBlockTableOffset);
    const descriptor = currentBuffer.add(smallBlockDescriptorOffset);
    const group = descriptor.add(0x144);
    const header = currentBuffer.add(smallBlockFirstOffset);
    const word = address => address.readU32() >>> 0;
    const pointer = address => releasePointerText(address.readPointer());
    const list = blockClass => {
      const head = group.add(blockClass * 8);
      return pointer(head.add(4)) + ':' + pointer(head.add(8));
    };
    addEvent('small-resize-state:result=' + hex32(smallResizeResult) +
             ':requested=' + hex32(smallResizeRequestedSize) + ':entry=' +
             hex32(word(entry)) + ':' + hex32(word(entry.add(4))) + ':' +
             hex32(word(entry.add(8))) + ':counts=' +
             hex32(descriptor.add(4).readU8()) + ':' +
             hex32(descriptor.add(5).readU8()) + ':' +
             hex32(descriptor.add(6).readU8()) + ':' +
             hex32(descriptor.add(7).readU8()) + ':bitmaps=' +
             hex32(word(descriptor.add(0x44))) + ':' + hex32(word(entry)) +
             ':lists=' + list(0) + ':' + list(1) + ':' + list(2) + ':' +
             list(3) + ':' + list(6) + ':' + list(7) + ':words=' +
             hex32(word(header)) + ':' + hex32(word(header.add(0x3c))) + ':' +
             hex32(word(header.add(0x40))) + ':' +
             hex32(word(header.add(0x4c))) + ':' +
             hex32(word(header.add(0x50))) + ':' +
             hex32(word(header.add(0x5c))) + ':' +
             hex32(word(header.add(0x60))) + ':' +
             hex32(word(header.add(0x6c))) + ':' +
             hex32(word(header.add(0x70))) + ':' +
             hex32(word(header.add(0x7c))) + ':' +
             hex32(word(header.add(0x80))));
  }

  function runKoeicdaLocalUnwind(currentIndex, stopIndex) {
    currentBuffer.writeByteArray(new Uint8Array(currentBufferSize));
    const tableOffset = 0x1000;
    const registrationOffset = 0x1100;
    const table = currentBuffer.add(tableOffset);
    for (let index = 0; index < 6; index += 1) {
      const entry = table.add(index * 0x0c);
      entry.add(0).writeS32(index === 5 ? -1 : index + 1);
      entry.add(4).writeU32(index === 1 ? 1 : 0);
      entry.add(8).writePointer(koeicdaLocalUnwindCleanups[index]);
    }
    const registration = currentBuffer.add(registrationOffset);
    registration.add(0).writeU32(0);
    registration.add(4).writeU32(1);
    registration.add(8).writePointer(table);
    registration.add(12).writeS32(currentIndex | 0);
    const previous = getExceptionList();
    koeicdaLocalUnwindCurrent = {
      registration,
      cleanupMask: 0,
      captureCount: 0,
      cleanupCount: 0,
      pendingCleanupId: -1,
      bad: false,
    };
    Interceptor.revert(base.add(0x41c2));
    try {
      const original = new NativeFunction(
          base.add(0x41c2), 'void', ['pointer', 'int32'], 'mscdecl');
      original(registration, stopIndex | 0);
    } finally {
      Interceptor.replace(base.add(0x41c2), localUnwind);
    }
    const state = koeicdaLocalUnwindCurrent;
    if (state.pendingCleanupId !== -1) state.bad |= 8;
    const restored = getExceptionList().equals(previous);
    addEvent('koeicda-local-unwind:' + hex32(state.cleanupMask) + ':' +
             hex32(state.captureCount) + ':' + hex32(state.cleanupCount) +
             ':' + hex32(registration.add(12).readU32()) + ':' +
             (restored ? '1' : '0') + ':' + hex32(state.bad));
  }

  function environmentPointerText(pointer) {
    return pointer.isNull() ? 'null' :
        hex32(pointer.sub(currentBuffer).toInt32());
  }

  function addEnvironmentState() {
    const entries = environmentEntries.readPointer();
    let strings = '';
    for (let index = 0; index < 64 && !entries.isNull(); index += 1) {
      const entry = entries.add(index * 4).readPointer();
      if (entry.isNull()) break;
      if (strings.length) strings += ',';
      const offset = entry.sub(currentBuffer).toInt32();
      for (let byte = 0; byte < 0x100 && offset + byte < currentBufferSize;
           byte += 1) {
        const value = currentBuffer.add(offset + byte).readU8();
        if (value === 0) break;
        strings += hex32(value).slice(6);
      }
    }
    addEvent('environment:block=' +
             environmentPointerText(environmentStrings.readPointer()) +
             ':entries=' + environmentPointerText(entries) +
             ':initialized=' + hex32(environmentInitialized.readU32()) +
             ':strings=' + (strings.length ? strings : '-'));
  }

  function makeCaptureContextStub(eaxValue, frame) {
    const functionCopy = Memory.alloc(24);
    functionCopy.writeByteArray(captureExceptionContextCode);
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

  function configureLocaleInformation(mode) {
    const info = currentBuffer.add(0x20);
    for (let offset = 0; offset < 0x54; offset += 4) {
      info.add(offset).writeU32(0);
    }

    const marker = currentBuffer.add(0x180);
    const numeric = currentBuffer.add(0x190);
    const monetary = currentBuffer.add(0x1a0);
    const shared = currentBuffer.add(0x200);
    const category = currentBuffer.add(0x240);
    const categoryTail = currentBuffer.add(0x250);
    const time = currentBuffer.add(0x280);
    const defaultShared = base.add(0x8c60).readPointer();
    const defaultNumeric = base.add(0x8dac).readPointer();
    const defaultMonetary = base.add(0x8da8).readPointer();
    const defaultCategory = base.add(0x8da4).readPointer();
    const defaultTime = base.add(0x8c5c).readPointer();

    marker.writeU32(0);
    for (let offset = 0; offset < 0x20; offset += 4) {
      numeric.add(offset).writeU32(0);
      monetary.add(offset).writeU32(0);
    }
    for (let index = 0; index < 3; index += 1) {
      shared.add(index * 4).writePointer(currentBuffer.add(0x480 + index * 4));
    }
    for (let index = 0; index < 7; index += 1) {
      shared.add(0xc + index * 4).writePointer(
          currentBuffer.add(0x4a0 + index * 4));
    }
    category.writeU32(0);
    for (let index = 0; index < 43; index += 1) {
      time.add(index * 4).writePointer(currentBuffer.add(0x380 + index * 4));
    }
    time.add(0xb4).writeU32(0);

    info.add(0x2c).writePointer(marker);
    info.add(0x30).writePointer(numeric);
    info.add(0x34).writePointer(monetary);
    info.add(0x3c).writePointer(shared);
    info.add(0x40).writePointer(category);
    info.add(0x44).writeU32(categoryTail.toUInt32() + 0xfe);
    info.add(0x50).writePointer(time);

    if (mode === 2 || mode === 10) info.add(0x3c).writePointer(defaultShared);
    if (mode === 3) marker.writeU32(1);
    if (mode === 4 || mode === 10) info.add(0x34).writePointer(defaultMonetary);
    if (mode === 5 || mode === 10) info.add(0x30).writePointer(defaultNumeric);
    if (mode === 6 || mode === 10) info.add(0x40).writePointer(defaultCategory);
    if (mode === 7) info.add(0x40).writePointer(ptr(0));
    if (mode === 8 || mode === 10) info.add(0x50).writePointer(defaultTime);
    if (mode === 9) time.add(0xb4).writeU32(1);
    if (mode === 11) numeric.writeU32(1);
    if (mode === 12) category.writeU32(1);
  }

  function configureCharacterLocale() {
    const thread = currentBuffer.add(0x300);
    const locale = currentBuffer.add(0x3a0);
    const table = currentBuffer.add(0x100);
    for (let offset = 0; offset < 0x8c; offset += 1) {
      thread.add(offset).writeU8(0);
    }
    for (let offset = 0; offset < 0x50; offset += 1) {
      locale.add(offset).writeU8(0);
    }
    for (let offset = 0; offset < 0x200; offset += 1) {
      table.add(offset).writeU8(0);
    }
    table.add(0x20 * 2).writeU16(0x0008);
    table.add(0x09 * 2).writeU16(0x0008);
    table.add(0x41 * 2).writeU16(0x0102);
    table.add(0xff * 2).writeU16(0x1234);
    table.add(0x12 * 2).writeU16(0x8000);
    locale.add(0x04).writeU32(0x00120004);
    locale.add(0x14).writeU32(0x00000409);
    locale.add(0x28).writeU32(1);
    locale.add(0x48).writePointer(table);
    thread.add(0x64).writePointer(locale);
  }

  function configureSbcsUpLow(mode) {
    for (let offset = 0; offset < 0x130; offset += 1) {
      sbcs.add(offset).writeU8(0);
    }
    const upperLowerMap = sbcs.add(0x134);
    for (let offset = 0; offset < 0x100; offset += 1) {
      upperLowerMap.add(offset).writeU8(0);
    }
    sbcs.writeU32(0x00000411);
    sbcs.add(0x118).writeU32(0x000003a4);
    sbcs.add(0x15 + 0x42).writeU8(0x80);
    automaticCodePage.writeU32(0);
    sbcsUpLowMode = mode >>> 0;
  }

  function addSbcsUpLowState() {
    const upperLowerMap = sbcs.add(0x134);
    addEvent('sbcs-up-low-state:' + stateHash(sbcs, 0x130) + ':' +
             stateHash(upperLowerMap, 0x100) + ':' +
             hex32(sbcs.add(0x15 + 0x41).readU8()) + ':' +
             hex32(sbcs.add(0x15 + 0x61).readU8()) + ':' +
             hex32(upperLowerMap.add(0x41).readU8()) + ':' +
             hex32(upperLowerMap.add(0x61).readU8()));
  }

  function runWithSbcsCallbacks(operation) {
    Interceptor.replace(base.add(0x4d88), getSbcsStringType);
    Interceptor.replace(base.add(0x4fd0), mapSbcsString);
    try {
      callWithPatchedPointer(getCodePageInfoSlot, getCodePageInfo, () => {
        operation();
      });
    } finally {
      Interceptor.revert(base.add(0x4fd0));
      Interceptor.revert(base.add(0x4d88));
    }
  }

  function runSbcsUpLow() {
    runWithSbcsCallbacks(() => setSbcsUpLow());
  }

  function configureMultibyteLocked(automatic, mode) {
    for (let offset = 0; offset < 0x130; offset += 1) {
      sbcs.add(offset).writeU8(0);
    }
    for (let offset = 0; offset < 0x100; offset += 1) {
      sbcs.add(0x134 + offset).writeU8(0);
    }
    automaticCodePage.writeU32(automatic >>> 0);
    sbcsUpLowMode = mode >>> 0;
  }

  function configureMultibyteInstall(fields) {
    for (let offset = 0; offset < 0x130; offset += 1) {
      sbcs.add(offset).writeU8(0);
    }
    for (let offset = 0; offset < 0x100; offset += 1) {
      sbcs.add(0x134 + offset).writeU8(0);
    }
    multibyteCodePageRequest = fields[0] | 0;
    sbcsUpLowMode = fields[1] >>> 0;
    sbcs.add(0x118).writeU32(fields[2] >>> 0);
    processCodePage.writeU32(fields[3] >>> 0);
    oemCodePageResult = fields[4] >>> 0;
    ansiCodePageResult = fields[5] >>> 0;
    multibyteCache.writePointer(
        fields[6] === 0 ? ptr(0) : currentBuffer.add(fields[6]));
    if (fields[6] !== 0) currentBuffer.add(fields[6]).writeU32(fields[7]);
    automaticCodePage.writeU32(fields[8]);
  }

  function addMultibyteLockedState() {
    addEvent('mbc-locked-state:' + stateHash(sbcs, 0x130) + ':' +
             stateHash(sbcs.add(0x134), 0x100) + ':' +
             hex32(automaticCodePage.readU32()) + ':' +
             hex32(sbcs.readU32()) + ':' + hex32(sbcs.add(8).readU32()) +
             ':' + hex32(sbcs.add(0x118).readU32()) + ':' +
             hex32(sbcs.add(0x124).readU32()) + ':' +
             hex32(sbcs.add(0x128).readU32()) + ':' +
             hex32(sbcs.add(0x12c).readU32()) + ':' +
             hex32(sbcs.add(0x15 + 0x40).readU8()) + ':' +
             hex32(sbcs.add(0x15 + 0x81).readU8()) + ':' +
             hex32(sbcs.add(0x15 + 0x41).readU8()) + ':' +
             hex32(sbcs.add(0x134 + 0x41).readU8()));
  }

  function addMultibyteInstallState() {
    const cache = multibyteCache.readPointer();
    const cacheOffset = cache.isNull() ? 0xffffffff :
        (cache.sub(currentBuffer).toInt32() >>> 0);
    const cacheHash = cache.isNull() ? '00000000' : stateHash(cache, 0x220);
    const cache00 = cache.isNull() ? 0 : cache.readU32();
    const cache04 = cache.isNull() ? 0 : cache.add(4).readU32();
    const cache08 = cache.isNull() ? 0 : cache.add(8).readU32();
    const cache0c = cache.isNull() ? 0 : cache.add(0xc).readU32();
    addEvent('mbc-install-state:' + stateHash(sbcs, 0x130, true) + ':' +
             stateHash(sbcs.add(0x134), 0x100) + ':' +
             hex32(automaticCodePage.readU32()) + ':' +
             hex32(cacheOffset) + ':' + cacheHash + ':' +
             hex32(cache00) + ':' + hex32(cache04) + ':' +
             hex32(cache08) + ':' + hex32(cache0c) + ':' +
             hex32(processCodePage.readU32()));
  }

  function configureLocaleUpdate(mode) {
    const thread = currentBuffer.add(0x280);
    const oldInfo = currentBuffer.add(0x100);
    const defaultInfo = currentBuffer.add(0x160);
    const staticInfo = currentBuffer.add(0x1c0);
    for (let offset = 0; offset < 0x8c; offset += 1) {
      thread.add(offset).writeU8(0);
    }
    for (const info of [oldInfo, defaultInfo, staticInfo]) {
      for (let offset = 0; offset < 0x54; offset += 1) {
        info.add(offset).writeU8(0);
      }
    }

    const oldMarker = currentBuffer.add(0x220);
    const oldMonetary = currentBuffer.add(0x224);
    const oldNumeric = currentBuffer.add(0x228);
    const oldCategory = currentBuffer.add(0x22c);
    const oldTimeReference = currentBuffer.add(0x340);
    const defaultMarker = currentBuffer.add(0x230);
    const defaultMonetary = currentBuffer.add(0x234);
    const defaultNumeric = currentBuffer.add(0x238);
    const defaultCategory = currentBuffer.add(0x23c);
    const defaultTimeReference = currentBuffer.add(0x3a0);

    oldMarker.writeU32(5);
    oldMonetary.writeU32(6);
    oldNumeric.writeU32(7);
    oldCategory.writeU32(8);
    oldTimeReference.add(0xb4).writeU32(9);
    oldInfo.writeU32(2);
    oldInfo.add(0x2c).writePointer(oldMarker);
    oldInfo.add(0x30).writePointer(oldNumeric);
    oldInfo.add(0x34).writePointer(oldMonetary);
    oldInfo.add(0x40).writePointer(oldCategory);
    oldInfo.add(0x4c).writePointer(oldTimeReference);

    defaultMarker.writeU32(10);
    defaultMonetary.writeU32(11);
    defaultNumeric.writeU32(12);
    defaultCategory.writeU32(13);
    defaultTimeReference.add(0xb4).writeU32(14);
    defaultInfo.writeU32(3);
    defaultInfo.add(0x2c).writePointer(defaultMarker);
    defaultInfo.add(0x30).writePointer(defaultNumeric);
    defaultInfo.add(0x34).writePointer(defaultMonetary);
    defaultInfo.add(0x40).writePointer(defaultCategory);
    defaultInfo.add(0x4c).writePointer(defaultTimeReference);

    staticInfo.writeU32(4);
    staticInfo.add(0x2c).writePointer(defaultMarker);
    staticInfo.add(0x30).writePointer(defaultNumeric);
    staticInfo.add(0x34).writePointer(defaultMonetary);
    staticInfo.add(0x40).writePointer(defaultCategory);
    staticInfo.add(0x4c).writePointer(defaultTimeReference);
    thread.add(0x64).writePointer(oldInfo);
    if (mode === 0) thread.add(0x64).writePointer(defaultInfo);
    if (mode === 1) thread.add(0x64).writePointer(ptr(0));
    if (mode === 3 || mode === 5) oldInfo.writeU32(1);
    if (mode === 4) {
      const nativeStaticInfo = base.add(0x82b8);
      if (localeStaticBackup === null) {
        localeStaticBackup = Memory.alloc(0x54);
        localeStaticBackup.writeByteArray(
            nativeStaticInfo.readByteArray(0x54));
      }
      for (let offset = 0; offset < 0x54; offset += 1) {
        nativeStaticInfo.add(offset).writeU8(0);
      }
      nativeStaticInfo.writeU32(1);
      nativeStaticInfo.add(0x2c).writePointer(defaultMarker);
      nativeStaticInfo.add(0x30).writePointer(defaultNumeric);
      nativeStaticInfo.add(0x34).writePointer(defaultMonetary);
      nativeStaticInfo.add(0x40).writePointer(defaultCategory);
      nativeStaticInfo.add(0x4c).writePointer(defaultTimeReference);
      thread.add(0x64).writePointer(nativeStaticInfo);
    }
    base.add(0x830c).writePointer(defaultInfo);
  }

  function addLocaleUpdateState() {
    const thread = currentBuffer.add(0x280);
    const oldInfo = currentBuffer.add(0x100);
    const defaultInfo = currentBuffer.add(0x160);
    const localeOffset = thread.add(0x64).readPointer().sub(currentBuffer).toInt32();
    addEvent('locale-update-state:' + hex32(localeOffset) + ':' +
             hex32(oldInfo.readU32()) + ':' +
             hex32(defaultInfo.readU32()) + ':' +
             hex32(defaultInfo.add(0x2c).readPointer().readU32()) + ':' +
             hex32(defaultInfo.add(0x34).readPointer().readU32()) + ':' +
             hex32(defaultInfo.add(0x30).readPointer().readU32()) + ':' +
             hex32(defaultInfo.add(0x40).readPointer().readU32()) + ':' +
             hex32(defaultInfo.add(0x4c).readPointer().add(0xb4).readU32()));
  }

  function resetExceptionValidation() {
    exceptionValidationCount.writeU32(0);
    exceptionValidationPages.writeByteArray(new Uint8Array(16 * 4));
    exceptionValidationLock.writeU32(0);
  }

  function addExceptionValidationState() {
    const count = exceptionValidationCount.readU32();
    const pageOrigin = currentBuffer.and(ptr(0xfffff000));
    let text = 'eh3-state:' + hex32(count);
    for (let index = 0; index < count; index += 1) {
      const page = ptr(exceptionValidationPages.add(index * 4).readU32());
      text += ':' + hex32(page.sub(pageOrigin).toInt32());
    }
    addEvent(text);
  }

  function callExceptionValidation(offset) {
    const registration = currentBuffer.add(offset);
    const functionTable = registration.add(8).readPointer();
    if ((functionTable.toUInt32() & 3) === 0) {
      addEvent('eh3-thread:' + hex32(validationThreadRegistration) + ':' +
               hex32(validationThreadStackLimit) + ':' +
               hex32(validationThreadStackBase));
    }
    validationThreadRecord.add(4).writePointer(
        bufferPointer(validationThreadStackBase));
    validationThreadRecord.add(8).writePointer(
        bufferPointer(validationThreadStackLimit));
    const threadLoad = base.add(0x4281);
    const originalInstructions = threadLoad.readByteArray(6);
    const replacementInstructions = new Uint8Array(6);
    replacementInstructions[0] = 0xb8;
    new DataView(replacementInstructions.buffer).setUint32(
        1, validationThreadRecord.toUInt32(), true);
    replacementInstructions[5] = 0x90;
    Memory.protect(threadLoad, 6, 'rwx');
    threadLoad.writeByteArray(replacementInstructions);
    try {
      const validate = new NativeFunction(
          base.add(0x426e), 'uint32', ['pointer'], 'mscdecl');
      return callWithPatchedPointer(virtualQuerySlot,
          validationVirtualQuery, () => callWithPatchedPointer(
              interlockedExchangeSlot, validationInterlockedExchange, () =>
                validate(currentBuffer.add(offset))));
    } finally {
      threadLoad.writeByteArray(originalInstructions);
      Memory.protect(threadLoad, 6, 'r-x');
    }
  }

  function runExtendedOperation(operation) {
    if (operation === 'deleteLocks') {
      Interceptor.revert(base.add(0x26ca));
      try {
        callWithPatchedPointer(deleteSectionSlot, deleteCriticalSection, () => {
          deleteCrtLocks();
        });
      } finally {
        Interceptor.replace(base.add(0x26ca), deleteThreadLocks);
      }
    } else if (operation.startsWith('localUnwind:')) {
      localUnwindFromFrame(currentBuffer.add(
          parseInt(operation.slice(12), 16) >>> 0));
    } else if (operation.startsWith('koeicdaLocalUnwind:')) {
      const fields = operation.slice(19).split(':').map(
          value => parseInt(value, 16) | 0);
      if (fields.length !== 2) {
        throw new Error('invalid Koeicda local-unwind vector');
      }
      runKoeicdaLocalUnwind(fields[0], fields[1]);
    } else if (operation.startsWith('setTlsAlloc:')) {
      tlsAllocResult = parseInt(operation.slice(12), 16) >>> 0;
    } else if (operation === 'tlsAlloc') {
      callWithPatchedPointer(tlsAllocSlot, tlsAlloc, () => {
        addReturn(hex32(allocateTlsIndex()));
      });
    } else if (operation.startsWith('asciiStricmp:')) {
      const fields = operation.slice(13).split(':').map(
          value => parseInt(value, 16));
      addReturn(hex32(asciiStricmp(currentBuffer.add(fields[0]),
                                  currentBuffer.add(fields[1]))));
    } else if (operation.startsWith('asciiStrnicmp:')) {
      const fields = operation.slice(14).split(':').map(
          value => parseInt(value, 16));
      addReturn(hex32(asciiStrnicmp(currentBuffer.add(fields[0]),
                                   currentBuffer.add(fields[1]), fields[2])));
    } else if (operation.startsWith('initCriticalNoSpin:')) {
      const fields = operation.slice(19).split(':').map(
          value => parseInt(value, 16));
      callWithPatchedPointer(initializeCriticalSectionNoSpinSlot,
          initializeCriticalSectionNoSpin, () => {
            addReturn(hex32(initializeCriticalSectionNoSpinNative(
                currentBuffer.add(fields[0]), fields[1])));
          });
    } else if (operation.startsWith('initCriticalCached:')) {
      const fields = operation.slice(19).split(':').map(
          value => parseInt(value, 16));
      initializeCriticalSectionCache.writePointer(initializeCriticalSection);
      addReturn(hex32(initializeCriticalSectionAndSpinCount(
          currentBuffer.add(fields[0]), fields[1])));
    } else if (operation.startsWith('initCriticalFallback:')) {
      const fields = operation.slice(21).split(':').map(
          value => parseInt(value, 16));
      initializeCriticalSectionCache.writePointer(ptr(0));
      runtimeModulePresent = 0;
      runtimeProcedurePresent = 0;
      callWithPatchedPointer(initializeCriticalSectionNoSpinSlot,
          initializeCriticalSectionNoSpin, () => {
            addReturn(hex32(initializeCriticalSectionAndSpinCount(
                currentBuffer.add(fields[0]), fields[1])));
          });
    } else if (operation.startsWith('initCriticalModule:')) {
      const fields = operation.slice(19).split(':').map(
          value => parseInt(value, 16));
      initializeCriticalSectionCache.writePointer(ptr(0));
      runtimeModulePresent = 1;
      callWithPatchedPointer(getModuleHandleSlot, loadRuntimeModule, () => {
        callWithPatchedPointer(getProcAddressSlot, resolveCriticalSection,
            () => {
              addReturn(hex32(initializeCriticalSectionAndSpinCount(
                  currentBuffer.add(fields[0]), fields[1])));
              addReturn(hex32(initializeCriticalSectionAndSpinCount(
                  currentBuffer.add(fields[0]), fields[1])));
            });
      });
    } else if (operation.startsWith('setHeapMode:')) {
      nativeHeapMode.writeU32(parseInt(operation.slice(12), 16) >>> 0);
    } else if (operation.startsWith('setSmallRegion:')) {
      smallHeapRegionSize.writeU32(parseInt(operation.slice(15), 16) >>> 0);
    } else if (operation.startsWith('setSbhAlloc:')) {
      smallBlockAllocResult = parseInt(operation.slice(12), 16) >>> 0;
    } else if (operation.startsWith('setRegionState:')) {
      const fields = operation.slice(15).split(':').map(
          value => parseInt(value, 16) >>> 0);
      smallHeapRegionCount.writeU32(fields[0]);
      smallHeapCapacity.writeU32(fields[1]);
      smallHeapAllocation.writePointer(currentBuffer.add(fields[2]));
    } else if (operation.startsWith('setHeapReallocResult:')) {
      heapReallocResult = parseInt(operation.slice(21), 16) >>> 0;
    } else if (operation.startsWith('setVirtualAllocResult:')) {
      virtualAllocResult = parseInt(operation.slice(22), 16) >>> 0;
    } else if (operation === 'newSmallRegion') {
      callWithPatchedPointer(heapReallocSlot, heapReallocate, () => {
        callWithPatchedPointer(heapAllocSlot, heapAllocate, () => {
          callWithPatchedPointer(heapFreeSlot, freeHeap, () => {
            callWithPatchedPointer(virtualAllocSlot, virtualAllocate, () => {
              addOptionalBufferResult(currentBuffer,
                                      allocateSmallBlockRegion());
            });
          });
        });
      });
    } else if (operation === 'regionState') {
      addSmallRegionState();
    } else if (operation.startsWith('releaseSmallBlock:')) {
      configureSmallBlockRelease(operation.slice(18));
      callWithPatchedPointer(virtualFreeSlot, virtualFree, () => {
        callWithPatchedPointer(heapFreeSlot, freeHeap, () => {
          releaseSmallBlock(
              smallHeapFirst.readPointer(),
              currentBuffer.add(smallBlockFirstOffset + 4));
        });
      });
    } else if (operation === 'releaseState') {
      addSmallBlockReleaseState();
    } else if (operation.startsWith('newSmallGroup:')) {
      configureSmallBlockGroup(operation.slice(14));
      callWithPatchedPointer(virtualAllocSlot, virtualAllocate, () => {
        smallGroupResult = allocateSmallBlockGroup(
            currentBuffer.add(smallGroupTableOffset));
      });
      addReturn(hex32(smallGroupResult >>> 0));
    } else if (operation === 'smallGroupState') {
      addSmallBlockGroupState();
    } else if (operation.startsWith('resizeSmallBlock:')) {
      configureSmallBlockResize(operation.slice(17));
      smallResizeResult = resizeSmallBlock(
          currentBuffer.add(smallBlockTableOffset),
          currentBuffer.add(smallBlockFirstOffset + 4),
          smallResizeRequestedSize);
      addReturn(hex32(smallResizeResult >>> 0));
    } else if (operation === 'smallResizeState') {
      addSmallBlockResizeState();
    } else if (operation.startsWith('setMsizeMode:')) {
      nativeHeapMode.writeU32(parseInt(operation.slice(13), 16) >>> 0);
    } else if (operation.startsWith('setMsizeResult:')) {
      heapSizeResult = parseInt(operation.slice(15), 16) >>> 0;
    } else if (operation.startsWith('smallAllocationSize:')) {
      const fields = operation.slice(20).split(':').map(
          value => parseInt(value, 16));
      currentBuffer.add(fields[0] - 4).writeU32(fields[1] >>> 0);
    } else if (operation.startsWith('msizeActual:')) {
      const offset = parseInt(operation.slice(12), 16) >>> 0;
      callWithPatchedPointer(heapSizeSlot, heapSize, () => {
        addReturn(hex32(koeicdaMemorySize(currentBuffer.add(offset))));
      });
    } else if (operation.startsWith('localeInfo:')) {
      const payload = operation.slice(11);
      const separator = payload.indexOf(':');
      localeInfoResult = parseInt(payload.slice(0, separator), 16) | 0;
      localeInfoText = payload.slice(separator + 1);
    } else if (operation.startsWith('ansiCp:')) {
      Interceptor.replace(base.add(0x59b1), parseLong);
      try {
        callWithPatchedPointer(getLocaleInfoSlot, getLocaleInfo, () => {
          addReturn(hex32(koeicdaAnsiCodePage(
              parseInt(operation.slice(7), 16) >>> 0)));
        });
      } finally {
        Interceptor.revert(base.add(0x59b1));
      }
    } else if (operation.startsWith('localeNumeric:')) {
      const mode = parseInt(operation.slice(14), 16);
      const data = currentBuffer.add(0x120);
      if (mode !== 0) {
        const group = base.add(0x87bc).readPointer();
        const defaults = [
          group.readPointer(),
          group.add(4).readPointer(),
          group.add(8).readPointer(),
        ];
        const statics = [
          base.add(0x878c).readPointer(),
          base.add(0x8790).readPointer(),
          base.add(0x8794).readPointer(),
        ];
        for (let index = 0; index < 3; index += 1) {
          const regular = currentBuffer.add(0x100 + index * 4);
          const useStatic = mode === 3 || (mode === 4 && index === 1) ||
                            (mode === 5 && index === 2);
          const useDefault = mode === 2 || (mode === 4 && index === 0) ||
                             (mode === 5 && index === 1);
          data.add(index * 4).writePointer(
              useDefault ? defaults[index] : useStatic ? statics[index]
                                                       : regular);
        }
      }
      releaseLocaleNumeric(mode === 0 ? ptr(0) : data);
    } else if (operation.startsWith('localeMonetary:')) {
      const mode = parseInt(operation.slice(15), 16);
      const data = currentBuffer.add(0x160);
      if (mode !== 0) {
        const group = base.add(0x87bc).readPointer();
        for (let index = 0; index < 7; index += 1) {
          const regular = currentBuffer.add(0x140 + index * 4);
          const useStatic = mode === 3 || (mode === 4 && index % 2 !== 0);
          const useDefault = mode === 2 || (mode === 4 && index % 2 === 0);
          data.add(0xc + index * 4).writePointer(
              useDefault ? group.add(0xc + index * 4).readPointer()
                         : useStatic
                               ? base.add(0x8798 + index * 4).readPointer()
                               : regular);
        }
      }
      releaseLocaleMonetary(mode === 0 ? ptr(0) : data);
    } else if (operation.startsWith('setOnexitState:')) {
      const fields = operation.slice(15).split(':').map(
          value => parseInt(value, 16));
      onexitAllocation.writePointer(currentBuffer.add(fields[0]));
      onexitCursor.writePointer(currentBuffer.add(fields[1]));
    } else if (operation.startsWith('setMemorySize:')) {
      onexitMemorySize = parseInt(operation.slice(14), 16) >>> 0;
    } else if (operation.startsWith('appendOnexit:')) {
      Interceptor.replace(base.add(0x48a9), memorySize);
      Interceptor.replace(base.add(0x46fc), reallocate);
      Interceptor.revert(base.add(0x2805));
      try {
        addReturn(hex32(appendOnexit(
            parseInt(operation.slice(13), 16) >>> 0)));
      } finally {
        Interceptor.revert(base.add(0x46fc));
        Interceptor.revert(base.add(0x48a9));
        Interceptor.replace(base.add(0x2805), onexitLocked);
      }
    } else if (operation === 'onexitState') {
      const allocation = onexitAllocation.readPointer();
      const cursor = onexitCursor.readPointer();
      let last = 0;
      if (!cursor.isNull() && cursor.compare(allocation) > 0) {
        last = cursor.sub(4).readU32();
      }
      addEvent('onexit-state:' +
               hex32(allocation.sub(currentBuffer).toInt32()) + ':' +
               hex32(cursor.sub(currentBuffer).toInt32()) + ':' +
               hex32(last));
    } else if (operation.startsWith('setEnvironment:')) {
      const offset = parseInt(operation.slice(15), 16) >>> 0;
      environmentStrings.writePointer(
          offset === 0 ? ptr(0) : currentBuffer.add(offset));
    } else if (operation === 'environmentp') {
      Interceptor.replace(base.add(0x3c92), processEnvironmentAllocate);
      try {
        addReturn(hex32(initializeProcessEnvironment()));
      } finally {
        Interceptor.revert(base.add(0x3c92));
      }
    } else if (operation === 'environmentState') {
      addEnvironmentState();
    } else if (operation === 'setLocaleTimeTable') {
      for (let index = 0; index < 43; index += 1) {
        currentBuffer.add(0x100 + index * 4).writePointer(
            currentBuffer.add(0x200 + index * 4));
      }
    } else if (operation === 'releaseLocaleTime') {
      releaseLocaleTime(currentBuffer.add(0x100));
    } else if (operation === 'releaseLocaleTimeNull') {
      releaseLocaleTime(ptr(0));
    } else if (operation.startsWith('setLocaleInfo:')) {
      configureLocaleInformation(parseInt(operation.slice(14), 16) >>> 0);
    } else if (operation === 'releaseLocaleInfo') {
      releaseLocaleInformation(currentBuffer.add(0x20));
    } else if (operation.startsWith('setLocaleUpdate:')) {
      configureLocaleUpdate(parseInt(operation.slice(16), 16) >>> 0);
    } else if (operation === 'updateLocaleLocked') {
      Interceptor.revert(base.add(0x29c7));
      try {
        Interceptor.revert(base.add(0x15fe));
      } catch (_) {
      }
      Interceptor.replace(base.add(0x15fe), getThreadDataForLocaleUpdate);
      try {
        addOptionalBufferResult(currentBuffer, updateLocaleLockedNative());
      } finally {
        Interceptor.revert(base.add(0x15fe));
        Interceptor.replace(base.add(0x29c7), localeUpdate);
        defaultLocaleSlot.writePointer(originalDefaultLocale);
        if (localeStaticBackup !== null) {
          base.add(0x82b8).writeByteArray(
              localeStaticBackup.readByteArray(0x54));
        }
      }
    } else if (operation === 'localeUpdateState') {
      addLocaleUpdateState();
    } else if (operation.startsWith('setCharacterLocale:')) {
      configureCharacterLocale();
    } else if (operation.startsWith('stringTypeResult:')) {
      const fields = operation.slice(17).split(':').map(
          value => parseInt(value, 16) >>> 0);
      stringTypeResult = fields[0] | 0;
      stringTypeOutput = fields[1] & 0xffff;
    } else if (operation.startsWith('setSbcsUpLow:')) {
      configureSbcsUpLow(parseInt(operation.slice(13), 16) >>> 0);
    } else if (operation === 'setSbcsUpLow') {
      runSbcsUpLow();
    } else if (operation === 'sbcsUpLowState') {
      addSbcsUpLowState();
    } else if (operation.startsWith('setMbcpLocked:')) {
      const fields = operation.slice(14).split(':').map(
          value => parseInt(value, 16) >>> 0);
      configureMultibyteLocked(fields[0], fields[1]);
      currentVector.lockedCodePage = fields[2];
    } else if (operation === 'setMbcpLocked') {
      runWithSbcsCallbacks(() => {
        addReturn(hex32(setMultibyteCodePageLocked(
            currentVector.lockedCodePage || 0)));
      });
    } else if (operation === 'mbcLockedState') {
      addMultibyteLockedState();
    } else if (operation.startsWith('setMbcp:')) {
      const fields = operation.slice(8).split(':').map(
          value => parseInt(value, 16) >>> 0);
      configureMultibyteInstall(fields);
    } else if (operation === 'setMbcp') {
      Interceptor.revert(base.add(0x2e37));
      runtimeAllocationMapMode = true;
      try {
        runWithSbcsCallbacks(() => {
          callWithPatchedPointer(getOemCodePageSlot, getOemCodePage, () => {
            callWithPatchedPointer(getAnsiCodePageSlot, getAnsiCodePage, () => {
              addReturn(hex32(setMultibyteCodePageNative(
                  multibyteCodePageRequest | 0)));
            });
          });
        });
      } finally {
        runtimeAllocationMapMode = false;
        Interceptor.replace(base.add(0x2e37), setMultibyteCodePage);
      }
    } else if (operation === 'mbcInstallState') {
      addMultibyteInstallState();
    } else if (operation.startsWith('classify:')) {
      const fields = operation.slice(9).split(':').map(
          value => parseInt(value, 16) >>> 0);
      Interceptor.replace(base.add(0x4d88), getStringType);
      try {
        addReturn(hex32(classifyCharacter(currentBuffer.add(0x3a0),
                                          fields[0], fields[1])));
      } finally {
        Interceptor.revert(base.add(0x4d88));
      }
    } else if (operation.startsWith('atol:')) {
      const offset = parseInt(operation.slice(5), 16) >>> 0;
      Interceptor.replace(base.add(0x15fe), getThreadDataForAtol);
      Interceptor.replace(base.add(0x2a88), updateLocaleForAtol);
      try {
        addReturn(hex32(atolNative(currentBuffer.add(offset))));
      } finally {
        Interceptor.revert(base.add(0x2a88));
        Interceptor.revert(base.add(0x15fe));
      }
    } else if (operation.startsWith('freeActual:')) {
      const offset = parseInt(operation.slice(11), 16) >>> 0;
      Interceptor.revert(base.add(0x18d4));
      try {
        callWithReplacedCode(base.add(0x3018), freeSmallBlock, () => {
          callWithPatchedPointer(heapFreeSlot, freeHeap, () => {
            koeicdaFree(offset === 0 ? ptr(0) : currentBuffer.add(offset));
          });
        });
      } finally {
        Interceptor.replace(base.add(0x18d4), freeMemory);
      }
    } else if (operation.startsWith('callocActual:')) {
      const fields = operation.slice(13).split(':').map(
          value => parseInt(value, 16));
      callWithReplacedCode(base.add(0x37cc), allocateSmallBlock, () => {
        callWithPatchedPointer(heapAllocSlot, heapAllocate, () => {
          addOptionalBufferResult(currentBuffer,
                                  koeicdaCalloc(fields[0], fields[1]));
        });
      });
    } else if (operation.startsWith('heapAllocActual:')) {
      Interceptor.revert(base.add(0x3beb));
      try {
        callWithReplacedCode(base.add(0x37cc), allocateSmallBlock, () => {
          callWithPatchedPointer(heapAllocSlot, heapAllocate, () => {
            addOptionalBufferResult(currentBuffer, koeicdaHeapAlloc(
                parseInt(operation.slice(16), 16) >>> 0));
          });
        });
      } finally {
        Interceptor.replace(base.add(0x3beb), allocation);
      }
    } else {
      return false;
    }
    return true;
  }

  const rows = vectors.map(vector => {
    currentVector = vector;
    send({progress: vector.name});
    events = '';
    returns = '';
    allocationIndex = 0;
    xcptResult = 0;
    multibyteCodePageResult = 0;
    multibyteCodePageRequest = 0;
    oemCodePageResult = 0;
    ansiCodePageResult = 0;
    runtimeModulePresent = 0;
    runtimeProcedurePresent = 0;
    tlsAllocResult = 0xffffffff;
    criticalProcedurePresent = 1;
    smallBlockAllocResult = 0xffffffff;
    localeResultOffset = 0;
    heapSizeResult = 0;
    localeInfoResult = 0;
    localeInfoText = '';
    stringTypeResult = 0;
    stringTypeOutput = 0;
    sbcsUpLowMode = 0;
    automaticCodePage.writeU32(0);
    processCodePage.writeU32(0);
    multibyteCache.writePointer(ptr(0));
    onexitMemorySize = 0;
    reallocationIndex = 0;
    cinitInitializerResults = [0, 0, 0];
    cinitInitializerPresent = [0, 0, 0];
    cinitFinalizerPresent = [0, 0];
    tlsIndex = 0xffffffff;
    tlsRecordPresent = 0;
    ioBlockPresent = 0;
    ioMarkerPresent = 0;
    heapCreatePresent = 0;
    heapModeResult = 0;
    ptdLastError = 0;
    ptdThreadId = 0;
    ptdCallocPresent = 0;
    ptdTlsSetSuccess = 0;
    threadRecordOffset = 0x100;
    tlsRecordOffset = 0x20;
    lockInitFailureIndex = 0xffffffff;
    validationThreadRegistration = 0xffffffff;
    validationThreadStackBase = 0xffffffff;
    validationThreadStackLimit = 0xffffffff;
    validationQueryResult = 0;
    validationMemoryType = 0;
    validationMemoryProtect = 0;
    validationAllocationBase = 0xffffffff;
    validationLockResult = 0;

    const buffer = Memory.alloc(0x16000);
    currentBuffer = buffer;
    currentBufferSize = 0x16000;
    lockAllocationMode = false;
    runtimeAllocationMapMode = false;
    for (let offset = 0; offset < 0x480; offset += 1) {
      buffer.add(offset).writeU8((offset * 0x25 + 0x11) & 0xff);
    }
    for (let offset = 0; offset < 33 * 0x18; offset += 1) {
      lockStorageBase.add(offset).writeU8(0);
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
    resetExceptionValidation();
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
    smallHeapCurrentIndex.writeU32(0);
    heapReallocResult = 0;
    virtualAllocResult = 0;
    cinitPreinitializerSlot.writePointer(ptr(0));
    for (const entry of cinitEntries) entry.writePointer(ptr(0));
    for (const entry of cinitFinalizers) entry.writePointer(ptr(0));
    tlsIndexSlot.writeU32(tlsIndex);
    nativeHeapMode.writeU32(0);
    onexitAllocation.writePointer(ptr(0));
    onexitCursor.writePointer(ptr(0));
    environmentStrings.writePointer(ptr(0));
    environmentEntries.writePointer(ptr(0));
    environmentInitialized.writeU32(0);
    initializeCriticalSectionCache.writePointer(ptr(0));
    for (const slot of ioBlockSlots) slot.writePointer(ptr(0));
    for (let index = 0; index < 36; index += 1) {
      lockTableBase.add(index * 8).writePointer(ptr(0));
      lockTableBase.add(index * 8 + 4).writeU32(0);
    }
    for (const operation of vector.operations.split(';')) {
      if (!operation.length) continue;
      if (runExtendedOperation(operation)) continue;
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
      } else if (operation.startsWith('smallAllocate:')) {
        const fields = operation.slice(14).split(':');
        configureSmallBlockAlloc(fields[0]);
        smallAllocRequestedSize = parseInt(fields[1], 16) >>> 0;
        if (allocateSmallBlockNative === null) {
          allocateSmallBlockNative = new NativeFunction(
              base.add(0x37cc), 'pointer', ['uint32'], 'mscdecl');
          keepAlive.push(allocateSmallBlockNative);
        }
        const result = callWithPatchedPointer(heapFreeSlot, freeHeap, () => {
          return callWithPatchedPointer(virtualAllocSlot, virtualAllocate, () => {
            return callWithPatchedPointer(heapReallocSlot, heapReallocate, () => {
              return callWithPatchedPointer(heapAllocSlot, heapAllocate, () => {
                return allocateSmallBlockNative(smallAllocRequestedSize);
              });
            });
          });
        });
        smallAllocResult = result.isNull() ? 0xffffffff :
            result.sub(currentBuffer).toInt32();
        addOptionalBufferResult(currentBuffer, result);
      } else if (operation === 'smallAllocState') {
        addSmallBlockAllocState();
      } else if (operation === 'smallHeapState') {
        addSmallHeapState();
      } else if (operation.startsWith('smallBlocks:')) {
        smallBlockCount.writeU32(parseInt(operation.slice(12), 16) >>> 0);
        smallBlockBase.writePointer(buffer);
      } else if (operation.startsWith('coverSmallBlock:')) {
        const index = parseInt(operation.slice(16), 16) >>> 0;
        buffer.add(index * 0x14 + 0x0c).writePointer(buffer);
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
      } else if (operation.startsWith("setPtd:")) {
        const fields = operation.slice(7).split(':').map(
            value => parseInt(value, 16) >>> 0);
        ptdLastError = fields[0];
        ptdThreadId = fields[1];
        ptdCallocPresent = fields[2];
        ptdTlsSetSuccess = fields[3];
      } else if (operation === "getPtd") {
        const currentThreadIdStub = Memory.alloc(6);
        currentThreadIdStub.writeU8(0xb8);
        currentThreadIdStub.add(1).writeU32(ptdThreadId >>> 0);
        currentThreadIdStub.add(5).writeU8(0xc3);
        Memory.protect(currentThreadIdStub, 6, 'rwx');
        keepAlive.push(currentThreadIdStub);
        const callocListener = Interceptor.attach(base.add(0x1945), {
          onEnter(args) {
            addEvent('calloc:' + hex32(args[0].toInt32()) + ':' +
                     hex32(args[1].toInt32()));
          },
        });
        try {
          callWithPatchedPointer(getLastErrorSlot, getLastError, () => {
            callWithPatchedPointer(setLastErrorSlot, setLastError, () => {
              callWithPatchedPointer(currentThreadIdSlot,
                  currentThreadIdStub, () => {
                callWithPatchedPointer(heapAllocSlot, callocHeapAllocate, () => {
                  addOptionalBufferResult(buffer, getThreadDataRecord());
                });
              });
            });
          });
        } finally {
          callocListener.detach();
        }
      } else if (operation === "ptdState") {
        const record = buffer.add(0x280);
        const freeInitializer = record.add(0x54).readU32();
        addEvent('ptd-state:' + hex32(record.readU32()) + ':' +
                 hex32(record.add(4).readU32()) + ':' +
                 hex32(record.add(0x14).readU32()) + ':' +
                 (canonicalModuleAddress(ptr(freeInitializer)) ||
                  hex32(freeInitializer)));
      } else if (operation.startsWith("setThreadRecord:")) {
        threadRecordOffset = parseInt(operation.slice(16), 16) >>> 0;
        tlsRecordOffset = threadRecordOffset;
        tlsRecordPresent = 1;
      } else if (operation === "threadError") {
        addEvent('thread-error:' + hex32(
            buffer.add(threadRecordOffset + 8).readU32()));
      } else if (operation.startsWith("setLockFlag:")) {
        const fields = operation.slice(12).split(':').map(
            value => parseInt(value, 16) >>> 0);
        lockTableBase.add(fields[0] * 8 + 4).writeU32(fields[1]);
      } else if (operation.startsWith("setLockPointer:")) {
        const fields = operation.slice(15).split(':').map(
            value => parseInt(value, 16) >>> 0);
        lockTableBase.add(fields[0] * 8).writePointer(
            fields[1] ? lockStorageBase.add(fields[0] * 0x18) : ptr(0));
      } else if (operation.startsWith("setLockInitFailure:")) {
        lockInitFailureIndex = parseInt(operation.slice(19), 16) >>> 0;
      } else if (operation === "initLocks") {
        addReturn(hex32(callWithPatchedPointer(base.add(0x8bf0),
            initializeCriticalSection, () => initializeLockTable())));
      } else if (operation.startsWith("initLock:")) {
        const index = parseInt(operation.slice(9), 16) | 0;
        lockAllocationMode = true;
        try {
          addReturn(hex32(callWithLockDependencyStubs(() =>
            callWithPatchedPointer(heapAllocSlot, allocateLockMemory, () =>
              callWithPatchedPointer(heapFreeSlot, freeLockMemory, () =>
                callWithPatchedPointer(base.add(0x8bf0),
                    initializeCriticalSection, () =>
                      initializeLockSlot(index)))))));
        } finally {
          lockAllocationMode = false;
        }
      } else if (operation.startsWith("acquireLock:")) {
        const index = parseInt(operation.slice(12), 16) | 0;
        removeLockDependencyHooks();
        try {
          callWithPatchedPointer(enterCriticalSectionSlot,
              enterCriticalSection, () => {
                acquireCrtLock(index);
              });
        } finally {
          installLockDependencyHooks();
        }
      } else if (operation.startsWith("lockState:")) {
        const index = parseInt(operation.slice(10), 16) >>> 0;
        const slot = lockTableBase.add(index * 8);
        const section = slot.readPointer();
        addEvent('lock-state:' + hex32(index) + ':' +
                 hex32(slot.add(4).readU32()) + ':' +
                 (section.isNull() ? '00000000' :
                  hex32(lockSectionOffset(section))));
      } else if (operation.startsWith("eh3Context:")) {
        const fields = operation.slice(11).split(':').map(
            value => parseInt(value, 16) >>> 0);
        if (fields.length !== 3) {
          throw new Error('invalid EH3 context vector');
        }
        validationThreadStackLimit = fields[0];
        validationThreadStackBase = fields[1];
        validationThreadRegistration = fields[2];
      } else if (operation.startsWith("eh3Setup:")) {
        const fields = operation.slice(9).split(':').map(
            value => parseInt(value, 16) >>> 0);
        if (fields.length !== 8) {
          throw new Error('invalid EH3 registration vector');
        }
        const registration = currentBuffer.add(fields[0]);
        const table = fields[1] === 0xffffffff
            ? ptr(0) : currentBuffer.add(fields[1]);
        registration.add(8).writePointer(table);
        registration.add(0xc).writeU32(fields[2]);
        registration.sub(8).writePointer(bufferPointer(fields[7]));
        if (!table.isNull()) {
          table.writeU32(fields[3]);
          table.add(4).writeU32(fields[4]);
          table.add(0xc).writeU32(fields[5]);
          table.add(0x10).writeU32(fields[6]);
        }
      } else if (operation.startsWith("eh3Memory:")) {
        const fields = operation.slice(10).split(':').map(
            value => parseInt(value, 16) >>> 0);
        if (fields.length !== 4) {
          throw new Error('invalid EH3 memory vector');
        }
        validationQueryResult = fields[0];
        validationMemoryType = fields[1];
        validationMemoryProtect = fields[2];
        validationAllocationBase = fields[3];
      } else if (operation.startsWith("eh3RegState:")) {
        const offset = parseInt(operation.slice(13), 16) >>> 0;
        const registration = currentBuffer.add(offset);
        const table = registration.add(8).readPointer();
        let text = 'eh3-reg:' + hex32(pointerBufferOffset(table)) + ':' +
            hex32(registration.add(0xc).readU32()) + ':' +
            hex32(pointerBufferOffset(registration.sub(8).readPointer()));
        if (!table.isNull()) {
          text += ':' + hex32(table.readU32()) + ':' +
              hex32(table.add(4).readU32()) + ':' +
              hex32(table.add(0xc).readU32()) + ':' +
              hex32(table.add(0x10).readU32());
        }
        addEvent(text);
      } else if (operation.startsWith("eh3Lock:")) {
        validationLockResult = parseInt(operation.slice(8), 16) >>> 0;
      } else if (operation.startsWith("eh3Image:")) {
        const fields = operation.slice(9).split(':').map(
            value => parseInt(value, 16) >>> 0);
        if (fields.length !== 3) {
          throw new Error('invalid EH3 image vector');
        }
        const image = currentBuffer.add(fields[0]);
        image.writeByteArray(new Uint8Array(0x1000));
        image.writeU16(fields[2] !== 0 ? 0x5a4d : 0);
        image.add(0x3c).writeU32(0x40);
        const pe = image.add(0x40);
        pe.writeU32(0x4550);
        pe.add(6).writeU16(1);
        pe.add(0x14).writeU16(0xe0);
        pe.add(0x18).writeU16(0x10b);
        const section = image.add(0x138);
        section.add(8).writeU32(0x1000);
        section.add(0xc).writeU32((fields[1] - fields[0]) >>> 0);
        section.add(0x27).writeU8(0x80);
      } else if (operation.startsWith("callEh3:")) {
        const offset = parseInt(operation.slice(8), 16) >>> 0;
        addReturn(hex32(callExceptionValidation(offset)));
      } else if (operation === "eh3State") {
        addExceptionValidationState();
      } else if (operation === "sehBytes") {
        addEvent('seh-bytes:' + bytesHex(base.add(0x237c), 59) + ':' +
                 bytesHex(base.add(0x23b7), 17));
      } else if (operation === "releaseHeapAlias0") {
        releaseHeapAlias0();
      } else if (operation === "releaseHeapAlias1") {
        releaseHeapAlias1();
      } else {
        throw new Error('unknown operation: ' + operation);
      }
    }

    const masksCachePointer = usesMultibyteInstall(vector);
    const row = vector.name + ' returns=' +
        (returns.length ? returns : '-') + ' events=' + events +
        ' state=heap:' + hex32(heap.readU32()) + ':' +
        hex32(heap.add(0xc).readU32()) + ',sbcs:' +
        stateHash(sbcs, 0x130, masksCachePointer) +
        ':';
    send({progress: vector.name + ':done'});
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
