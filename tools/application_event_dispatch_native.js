const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let object = null;
const traces = [];

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanupWords === 0) code.push(0xc3);
  else code.push(0xc2, cleanupWords * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function replaceImport(dllName, importedName, replacement) {
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      if (moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String() ===
          importedName) {
        iat.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
  throw new Error('import not found: ' + dllName + '!' + importedName);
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

function sameObject(label, value) {
  event(label + ':' + (value.equals(object) ? 'same' : 'other'));
}

const save = new NativeCallback(() => event('save'), 'void', [],
                                'mscdecl');
const finish = new NativeCallback(() => event('finish'), 'void', [],
                                  'mscdecl');
const close = new NativeCallback(
    (window, message, wparam, lparam) => {
      const sameWindow = window.equals(address(0x4b6a68).readPointer());
      event('close:' + (sameWindow ? 'app-window' : 'other') + ':' +
            hex32(message));
      return 1;
    }, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const action = new NativeCallback((instance, window) => {
  const sameInstance = instance.equals(address(0x4b6a60).readPointer());
  event('action:' + (sameInstance ? 'app-instance' : 'other') + ':' +
        hex32(window));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const status = new NativeCallback(() => event('status'), 'void', [],
                                  'mscdecl');
const settings = new NativeCallback(() => event('settings'), 'void', [],
                                    'mscdecl');
const popup = new NativeCallback(() => event('popup'), 'void', [],
                                 'mscdecl');
const refresh = new NativeCallback(() => event('refresh'), 'void', [],
                                   'mscdecl');
const modeSeven = new NativeCallback(() => event('mode7'), 'void', [],
                                     'mscdecl');
const configuration = new NativeCallback((instance, window) => {
  const sameInstance = instance.equals(address(0x4b6a60).readPointer());
  event('configuration:' + (sameInstance ? 'app-instance' : 'other') +
        ':' + hex32(window));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const smallInitialize = new NativeCallback(receiver => {
  object = receiver;
  event('small-initialize');
}, 'void', ['pointer'], 'mscdecl');
const smallOpen = new NativeCallback((receiver, resource, window) => {
  sameObject('small-open', receiver);
  event('resource:' + hex32(resource) + ':window:' + hex32(window));
}, 'void', ['pointer', 'uint', 'pointer'], 'mscdecl');
const textInitialize = new NativeCallback(receiver => {
  object = receiver;
  event('text-initialize');
}, 'void', ['pointer'], 'mscdecl');
const textOpen = new NativeCallback(receiver => {
  sameObject('text-open', receiver);
}, 'void', ['pointer'], 'mscdecl');
const textDestroy = new NativeCallback(receiver => {
  sameObject('text-destroy', receiver);
}, 'void', ['pointer'], 'mscdecl');
const nestedInitialize = new NativeCallback(receiver => {
  object = receiver;
  event('nested-initialize');
}, 'void', ['pointer'], 'mscdecl');
const nestedOpen = new NativeCallback(receiver => {
  sameObject('nested-open', receiver);
}, 'void', ['pointer'], 'mscdecl');
const nestedDestroy = new NativeCallback(receiver => {
  sameObject('nested-destroy', receiver);
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(save, finish, close, action, status, settings, popup,
               refresh, modeSeven, configuration, smallInitialize,
               smallOpen, textInitialize, textOpen, textDestroy,
               nestedInitialize, nestedOpen, nestedDestroy);

muteAudio();
replaceImport('user32.dll', 'PostMessageA', close);
Interceptor.replace(address(0x41a466), makeCdeclWrapper(save, 0));
Interceptor.replace(address(0x41a3f9), makeCdeclWrapper(finish, 0));
Interceptor.replace(address(0x47af8a), makeCdeclWrapper(action, 2));
Interceptor.replace(address(0x449cec), makeCdeclWrapper(status, 0));
Interceptor.replace(address(0x41bf43), makeCdeclWrapper(settings, 0));
Interceptor.replace(address(0x449d96), makeCdeclWrapper(popup, 0));
Interceptor.replace(address(0x449cae), makeCdeclWrapper(refresh, 0));
Interceptor.replace(address(0x449cd2), makeCdeclWrapper(modeSeven, 0));
Interceptor.replace(address(0x46838c), makeCdeclWrapper(configuration, 2));
Interceptor.replace(address(0x40e3a0),
                    makeThiscallWrapper(smallInitialize, 0, 0));
Interceptor.replace(address(0x46d098), makeThiscallWrapper(smallOpen, 2, 2));
Interceptor.replace(address(0x475620),
                    makeThiscallWrapper(textInitialize, 0, 0));
Interceptor.replace(address(0x46ee76), makeThiscallWrapper(textOpen, 0, 0));
Interceptor.replace(address(0x4756a0),
                    makeThiscallWrapper(textDestroy, 0, 0));
Interceptor.replace(address(0x475700),
                    makeThiscallWrapper(nestedInitialize, 0, 0));
Interceptor.replace(address(0x471080),
                    makeThiscallWrapper(nestedOpen, 0, 0));
Interceptor.replace(address(0x475730),
                    makeThiscallWrapper(nestedDestroy, 0, 0));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x474c59), 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
keepAlive.push(dispatch);

function snapshot(vector) {
  current = vector;
  events = '';
  object = ptr(0);
  const result = dispatch(ptr(vector.window), vector.unused, vector.message);
  let hash = 0x811c9dc5;
  for (let index = 0; index < events.length; index += 1) {
    hash ^= events.charCodeAt(index) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  traces.push(events);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(hash);
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error)});
}
