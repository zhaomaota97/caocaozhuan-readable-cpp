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

function makeCallback() {
  const callback = Memory.alloc(16);
  // mov eax, dword ptr [ebp + 4]; ret. Incoming EBP is frame + 0x0C.
  Memory.patchCode(callback, 4, cursor =>
      cursor.writeByteArray([0x8b, 0x45, 0x04, 0xc3]));
  keepAlive.push(callback);
  return callback;
}

const callback = makeCallback();
const target = new NativeFunction(
    address(0x482720), 'uint', ['pointer', 'pointer', 'int'], 'stdcall');
keepAlive.push(target);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const frame = Memory.alloc(0x40);
    frame.add(0x10).writeU32(vector.callbackValue >>> 0);
    const result = target(callback, frame, vector.callType | 0) >>> 0;
    const accumulator = address(0x48f304).readU32() >>> 0;
    const selected = address(0x48f308).readU32() >>> 0;
    const capturedFrame = address(0x48f30c).readPointer();
    const expectedFrame = frame.add(0x0c);
    return 'name=' + vector.name + ' result=' + hex32(result) +
        ' selected=' + hex32(selected) +
        ' frame=' + (capturedFrame.equals(expectedFrame) ? 'MATCH' : 'MISMATCH');
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
