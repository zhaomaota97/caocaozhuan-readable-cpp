const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

const loadLibrary = new NativeCallback(path => {
  event('load=' + path.readUtf8String());
  return current.library_present ? ptr(0x70000000) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');

const getProcAddress = new NativeCallback((_module, name) => {
  const procedure = name.readUtf8String();
  event('proc=' + procedure);
  if (procedure === 'MessageBoxA') {
    return current.message_present ? ptr(messageBox) : ptr(0);
  }
  if (procedure === 'GetActiveWindow') {
    return current.active_present ? ptr(getActiveWindow) : ptr(0);
  }
  return current.popup_present ? ptr(getLastActivePopup) : ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const getActiveWindow = new NativeCallback(() => {
  event('active');
  return ptr(current.active_result >>> 0);
}, 'pointer', [], 'stdcall');

const getLastActivePopup = new NativeCallback(activeWindow => {
  event('popup=' + hex32(activeWindow.toInt32() >>> 0));
  return ptr(current.popup_result >>> 0);
}, 'pointer', ['pointer'], 'stdcall');

const messageBox = new NativeCallback((owner, text, caption, type) => {
  const result = current.message_result >>> 0;
  event('box=' + hex32(owner.toInt32() >>> 0) + ':' +
        hex32(text.toInt32() >>> 0) + ':' +
        hex32(caption.toInt32() >>> 0) + ':' +
        hex32(type) + ':' + hex32(result));
  return result | 0;
}, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');

keepAlive.push(loadLibrary, getProcAddress, getActiveWindow,
               getLastActivePopup, messageBox);
muteAudio();
address(0x486124).writePointer(loadLibrary);
address(0x4861FC).writePointer(getProcAddress);
Interceptor.flush();

const showOwnerMessageBox = new NativeFunction(
    address(0x484AD0), 'int', ['pointer', 'pointer', 'uint'], 'mscdecl');
keepAlive.push(showOwnerMessageBox);

function run(vector) {
  current = vector;
  trace = '';
  if (vector.preload) {
    address(0x4BD024).writePointer(messageBox);
    address(0x4BD028).writePointer(getActiveWindow);
    address(0x4BD02C).writePointer(getLastActivePopup);
  } else {
    address(0x4BD024).writePointer(ptr(0));
    address(0x4BD028).writePointer(ptr(0));
    address(0x4BD02C).writePointer(ptr(0));
  }
  const text = ptr(vector.text >>> 0);
  const caption = ptr(vector.caption >>> 0);
  const first = showOwnerMessageBox(text, caption, vector.type >>> 0);
  const second = showOwnerMessageBox(text, caption, vector.type >>> 0);
  return vector.name + '|' + trace + 'results=' +
      hex32(first >>> 0) + ':' + hex32(second >>> 0) + ';';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
