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

let callbackCalls = 0;
let continuationResult = 0;
const callback = new NativeCallback(
    () => { callbackCalls += 1; return 0xdeadbeef; }, 'uint', [],
    'mscdecl');
const continuation = new NativeCallback(
    () => continuationResult, 'uint', [], 'mscdecl');
keepAlive.push(callback, continuation);
muteNativeAudioImports();
Interceptor.replace(address(0x48286e), continuation);
const target = new NativeFunction(address(0x482800), 'uint', [], 'mscdecl');
keepAlive.push(target);

try {
  const rows = vectors.map(vector => {
    address(0x48f344).writePointer(
        vector.callbackPresent ? callback : ptr(0));
    callbackCalls = 0;
    continuationResult = vector.continuationResult >>> 0;
    const result = target() >>> 0;
    return 'name=' + vector.name + ' called=' + (callbackCalls ? 1 : 0) +
        ' result=' + hex32(result);
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
