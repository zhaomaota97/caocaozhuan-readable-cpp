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

const reportNotice = new NativeCallback(notice => {
  if (current.noticeCount < current.notices.length) {
    current.notices[current.noticeCount] = notice >>> 0;
  }
  current.noticeCount += 1;
}, 'void', ['uint32'], 'mscdecl');
const callback = new NativeCallback(() => {
  current.callbackCount += 1;
}, 'void', [], 'mscdecl');
keepAlive.push(reportNotice, callback);
Interceptor.replace(address(0x00483C40), reportNotice);
Interceptor.flush();

const publishRuntimeExitNotices = new NativeFunction(
    address(0x00483C00), 'void', [], 'mscdecl');
keepAlive.push(publishRuntimeExitNotices);

muteNativeAudioImports();

function run(vector) {
  address(0x004BCCA0).writeU32(vector.exitMode >>> 0);
  address(0x0048F324).writeU32(vector.diagnosticMode >>> 0);
  address(0x004BD008).writePointer(vector.callback ? callback : ptr(0));
  current = {noticeCount: 0, notices: [0, 0], callbackCount: 0};
  publishRuntimeExitNotices();
  return vector.name + ' ' +
      hex8(address(0x004BCCA0).readU32()) + ' ' +
      hex8(address(0x0048F324).readU32()) + ' ' +
      current.noticeCount + ' ' + hex8(current.notices[0]) + ' ' +
      hex8(current.notices[1]) + ' ' + current.callbackCount + ' ' +
      (vector.callback ? '1' : '0');
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
