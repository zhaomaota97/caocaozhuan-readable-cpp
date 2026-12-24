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

function makeProbe(savedEbp) {
  const capture = Memory.alloc(16);
  const current = Memory.alloc(8);
  const registrationStorage = Memory.alloc(32);
  const registration = registrationStorage.add(4);
  const miniStack = Memory.alloc(16);
  const targetStub = Memory.alloc(32);
  const targetCode = [
    0xa3, 0, 0, 0, 0,
    0x89, 0x1d, 0, 0, 0, 0,
    0x89, 0x2d, 0, 0, 0, 0,
    0x64, 0xa1, 0, 0, 0, 0,
    0xa3, 0, 0, 0, 0,
    0x89, 0xf4, 0x5d, 0x5b, 0x5e, 0xc3,
  ];
  Memory.patchCode(targetStub, targetCode.length,
      cursor => cursor.writeByteArray(targetCode));
  targetStub.add(1).writePointer(capture);
  targetStub.add(7).writePointer(capture.add(4));
  targetStub.add(13).writePointer(capture.add(8));
  targetStub.add(24).writePointer(capture.add(12));

  const bridge = Memory.alloc(96);
  const bridgeCode = [
    0x56,
    0x53,
    0x55,
    0x89, 0xe6,
    0x64, 0xa1, 0, 0, 0, 0,
    0xa3, 0, 0, 0, 0,
    0xb8, 0, 0, 0, 0,
    0x64, 0xa3, 0, 0, 0, 0,
    0xc7, 0x05, 0, 0, 0, 0, 0, 0, 0, 0,
    0xc7, 0x05, 0, 0, 0, 0, 0, 0, 0, 0,
    0xc7, 0x05, 0, 0, 0, 0, 0, 0, 0, 0,
    0x68, 0, 0, 0, 0,
    0x68, 0, 0, 0, 0,
    0xe8, 0, 0, 0, 0,
    0x89, 0xf4,
    0x5d,
    0x5b,
    0x5e,
    0xc3,
  ];
  Memory.patchCode(bridge, bridgeCode.length,
      cursor => cursor.writeByteArray(bridgeCode));
  current.writeU32(0);
  bridge.add(12).writePointer(current);
  bridge.add(17).writePointer(current);
  bridge.add(29).writePointer(registration.sub(4));
  bridge.add(33).writePointer(miniStack);
  bridge.add(39).writePointer(registration.add(12));
  bridge.add(43).writeU32(savedEbp >>> 0);
  bridge.add(49).writePointer(miniStack);
  bridge.add(53).writePointer(bridge.add(72));
  bridge.add(58).writePointer(registration);
  bridge.add(63).writePointer(targetStub);
  const callReturn = bridge.add(72);
  bridge.add(68).writeS32(address(0x480b90).sub(callReturn).toInt32());
  keepAlive.push(capture, current, registrationStorage, miniStack,
                 targetStub, bridge);
  const invoke = new NativeFunction(bridge, 'void', [], 'stdcall');
  keepAlive.push(invoke);
  invoke();
  const fs = capture.add(12).readU32();
  const previousFs = current.readU32();
  return {
    name: vectors.currentName,
    targetHit: capture.readU32() === targetStub.toUInt32(),
    registrationHit: capture.add(4).readU32() === registration.toUInt32(),
    ebpOffset: (capture.add(8).readU32() - registration.toUInt32()) >>> 0,
    fsRestored: fs === previousFs,
  };
}

muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    vectors.currentName = vector.name;
    const result = makeProbe(vector.savedEbp >>> 0);
    return 'name=' + result.name +
        ' target-hit=' + (result.targetHit ? 1 : 0) +
        ' registration-hit=' + (result.registrationHit ? 1 : 0) +
        ' ebp-offset=' + hex32(result.ebpOffset) +
        ' fs-restored=' + (result.fsRestored ? 1 : 0);
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
