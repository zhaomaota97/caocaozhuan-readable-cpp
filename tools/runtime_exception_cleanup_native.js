const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

let callCount = 0;
let calledBase = 0;
let calledStride = 0;
let calledCountValue = 0;
let calledDestroy = 0;
const cleanup = new NativeCallback(
    (base, stride, count, destroy) => {
      callCount += 1;
      calledBase = base.toUInt32();
      calledStride = stride >>> 0;
      calledCountValue = count >>> 0;
      calledDestroy = destroy.toUInt32();
    }, 'void', ['pointer', 'uint', 'int', 'pointer'], 'stdcall');
keepAlive.push(cleanup);

function makeBridge(functionAddress, frame, esi, ebx, edi) {
  const bridge = Memory.alloc(64);
  const code = [
    0x56,
    0x53,
    0x57,
    0x55,
    0xbd, 0, 0, 0, 0,
    0xbe, 0, 0, 0, 0,
    0xbb, 0, 0, 0, 0,
    0xbf, 0, 0, 0, 0,
    0xe8, 0, 0, 0, 0,
    0x5d,
    0x5f,
    0x5b,
    0x5e,
    0xc3,
  ];
  Memory.patchCode(bridge, code.length, cursor => cursor.writeByteArray(code));
  bridge.add(5).writePointer(frame);
  bridge.add(10).writeU32(esi >>> 0);
  bridge.add(15).writeU32(ebx >>> 0);
  bridge.add(20).writeU32(edi >>> 0);
  const callReturn = bridge.add(29);
  bridge.add(25).writeS32(
      address(functionAddress).sub(callReturn).toInt32());
  keepAlive.push(bridge);
  return new NativeFunction(bridge, 'void', [], 'stdcall');
}

muteNativeAudioImports();
Interceptor.replace(address(0x481590), cleanup);

try {
  const rows = vectors.map(vector => {
    const frameStorage = Memory.alloc(96);
    const frame = frameStorage.add(40);
    frame.writeU32(0);
    frame.add(4).writeU32(0);
    frame.add(8).writeU32(vector.base >>> 0);
    frame.add(12).writeU32(vector.stride >>> 0);
    frame.add(16).writeU32(vector.count >>> 0);
    frame.add(20).writeU32(vector.destroy >>> 0);
    frame.add(24).writeU32(vector.destroy >>> 0);
    frame.sub(0x20).writeU32(vector.guard >>> 0);
    frame.sub(0x1c).writeU32(vector.guard >>> 0);
    callCount = 0;
    calledBase = 0;
    calledStride = 0;
    calledCountValue = 0;
    calledDestroy = 0;
    const bridge = vector.function === 0x004814B8
        ? makeBridge(vector.function, frame, vector.count, vector.stride,
                     vector.base)
        : makeBridge(vector.function, frame, vector.base, 0, vector.stride);
    keepAlive.push(frameStorage, bridge);
    bridge();
    return 'name=' + vector.name + ' called=' + (callCount ? 1 : 0) +
        ' base=' + hex32(calledBase) +
        ' stride=' + hex32(calledStride) +
        ' count=' + hex32(calledCountValue) +
        ' destroy=' + hex32(calledDestroy);
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
