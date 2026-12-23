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

const queryMode = new NativeCallback(() => current.queried, 'uint32', [],
                                     'mscdecl');
const prepareScene = new NativeCallback(() => {
  current.prepareCount += 1;
}, 'void', [], 'mscdecl');
const updateScene = new NativeCallback(() => {
  current.updateCount += 1;
  return current.updated;
}, 'uint32', [], 'mscdecl');
const showWindow = new NativeCallback((window, command) => {
  current.showCount += 1;
  current.window = window >>> 0;
  current.command = command;
  return current.showResult;
}, 'uint32', ['pointer', 'int32'], 'stdcall');
keepAlive.push(queryMode, prepareScene, updateScene, showWindow);
Interceptor.replace(address(0x0040B913), queryMode);
Interceptor.replace(address(0x00429FF6), prepareScene);
Interceptor.replace(address(0x00429908), updateScene);
Interceptor.flush();
address(0x004862E0).writePointer(showWindow);

const dispatchSceneState = new NativeFunction(
    address(0x004298B6), 'uint32', [], 'mscdecl');
keepAlive.push(dispatchSceneState);

muteNativeAudioImports();

function run(vector) {
  address(0x004ABF9C).writeU32(vector.flags >>> 0);
  address(0x004B7508).writeU32(0x12345678);
  current = {
    queried: vector.queried >>> 0,
    updated: vector.updated >>> 0,
    showResult: vector.showResult >>> 0,
    prepareCount: 0,
    updateCount: 0,
    showCount: 0,
    window: 0,
    command: 0,
  };
  const result = dispatchSceneState();
  return vector.name + ' ' + hex8(result) + ' ' +
      current.prepareCount + ' ' + current.updateCount + ' ' +
      current.showCount + ' ' +
      hex8(current.window) + ' ' + hex8(current.command);
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
