const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

const shutdown = new NativeCallback(() => {
  current.shutdownCount += 1;
}, 'void', [], 'mscdecl');
const reportMessage = new NativeCallback(message => {
  current.message = message >>> 0;
}, 'void', ['uint32'], 'mscdecl');
const exitProcess = new NativeCallback(code => {
  current.exitCode = code >>> 0;
}, 'void', ['uint32'], 'mscdecl');
keepAlive.push(shutdown, reportMessage, exitProcess);
Interceptor.replace(address(0x00483C00), shutdown);
Interceptor.replace(address(0x00483C40), reportMessage);
Interceptor.flush();
address(0x0048F320).writePointer(exitProcess);

const terminateWithRuntimeMessage = new NativeFunction(
    address(0x00481980), 'void', ['uint32'], 'mscdecl');
keepAlive.push(terminateWithRuntimeMessage);

muteNativeAudioImports();

function run(vector) {
  address(0x004BCCA0).writeU32(vector.shutdownMode >>> 0);
  current = {shutdownCount: 0, message: 0, exitCode: 0};
  terminateWithRuntimeMessage(vector.message);
  return vector.name + ' ' + current.shutdownCount + ' ' +
      hex8(current.message) + ' ' + hex8(current.exitCode) + ' ' +
      hex8(address(0x004BCCA0).readU32());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
