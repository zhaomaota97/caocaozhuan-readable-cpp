const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function parseHex(text) {
  const result = [];
  for (let index = 0; index < text.length; index += 2) {
    result.push(parseInt(text.substring(index, index + 2), 16));
  }
  return result;
}

let trace = '';
let currentVector = null;
let allocationCalls = 0;
let reservedBlob = null;

const getStartupInformation = new NativeCallback(information => {
  for (let index = 0; index < 0x44; index += 1) {
    information.add(index).writeU8(0);
  }
  information.add(0).writeU32(0x44);
  if (currentVector.reservedPresent) {
    const reservedLength = 4 + currentVector.flags.length +
        currentVector.handles.length * 4;
    information.add(0x32).writeU16(reservedLength);
    information.add(0x34).writePointer(reservedBlob);
  }
  trace += 'startup;';
}, 'void', ['pointer'], 'stdcall');
const getFileType = new NativeCallback(handle => {
  const value = handle >>> 0;
  trace += 'type:' + value + ';';
  const inherited = currentVector.handles.indexOf(value);
  if (inherited !== -1) return 1;
  const standard = currentVector.stdHandles.indexOf(value);
  return standard === -1 ? 0 : currentVector.stdTypes[standard];
}, 'uint', ['uint'], 'stdcall');
const getStandardHandle = new NativeCallback(selector => {
  const value = selector >>> 0;
  trace += 'std:' + value + ';';
  if (value === 0xfffffff6) return currentVector.stdHandles[0] >>> 0;
  if (value === 0xfffffff5) return currentVector.stdHandles[1] >>> 0;
  return currentVector.stdHandles[2] >>> 0;
}, 'uint', ['uint'], 'stdcall');
const setHandleCount = new NativeCallback(count => {
  trace += 'set-count:' + (count >>> 0) + ';';
  return 0;
}, 'int', ['uint'], 'stdcall');
const allocate = new NativeCallback(size => {
  allocationCalls += 1;
  trace += 'alloc:' + (size >>> 0) + ';';
  if (currentVector.allocationFailureAfter !== 0 &&
      allocationCalls >= currentVector.allocationFailureAfter) {
    return ptr(0);
  }
  const block = Memory.alloc(Math.max(size >>> 0, 1));
  keepAlive.push(block);
  return block;
}, 'pointer', ['uint'], 'mscdecl');
keepAlive.push(getStartupInformation, getFileType, getStandardHandle,
               setHandleCount, allocate);

address(0x4861a8).writePointer(getStartupInformation);
address(0x486154).writePointer(getFileType);
address(0x486158).writePointer(getStandardHandle);
address(0x48615c).writePointer(setHandleCount);
Interceptor.replace(address(0x482890), allocate);
const initializeIoHandles = new NativeFunction(
    address(0x4839c0), 'void', [], 'mscdecl');
keepAlive.push(initializeIoHandles);
const capacitySlot = address(0x4bd880);
const chunksArray = address(0x4bd780);

function formatHandle(value, flags, mode) {
  return value.toString(16).padStart(8, '0') + ':' +
      flags.toString(16).padStart(2, '0') + ':' +
      mode.toString(16).padStart(2, '0');
}

try {
  const rows = vectors.map(vector => {
    currentVector = vector;
    allocationCalls = 0;
    trace = '';
    reservedBlob = null;
    if (vector.reservedPresent) {
      reservedBlob = Memory.alloc(4 + vector.flags.length +
                                  vector.handles.length * 4);
      reservedBlob.writeU32(vector.reservedCount >>> 0);
      if (vector.flags.length !== 0) {
        reservedBlob.add(4).writeByteArray(vector.flags);
      }
      for (let index = 0; index < vector.handles.length; index += 1) {
        reservedBlob.add(4 + vector.reservedCount + index * 4)
            .writeU32(vector.handles[index] >>> 0);
      }
      keepAlive.push(reservedBlob);
    }
    capacitySlot.writeU32(0);
    initializeIoHandles();

    const capacity = capacitySlot.readU32();
    const entries = [];
    for (let index = 0; index < capacity; index += 1) {
      const chunk = chunksArray.add(Math.floor(index / 32) * 4)
          .readPointer();
      const entry = chunk.add((index % 32) * 8);
      entries.push(formatHandle(entry.readU32(), entry.add(4).readU8(),
                                entry.add(5).readU8()));
    }
    return 'name=' + vector.name + ' trace=' + trace + ' capacity=' +
        capacity + ' entries=' + entries.join(',');
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
