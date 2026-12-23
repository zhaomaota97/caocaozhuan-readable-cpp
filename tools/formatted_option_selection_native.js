const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let object = null;
let events = '';
let pendingStore = null;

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
    if (moduleBase.add(nameRva).readUtf8String().toLowerCase() !==
        dllName.toLowerCase()) continue;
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

function bytesFromHex(value) {
  const bytes = [];
  for (let index = 0; index < value.length; index += 2)
    bytes.push(parseInt(value.substr(index, 2), 16));
  return bytes;
}

function hexFromCString(value) {
  let result = '';
  for (let index = 0; index < 1022; index += 1) {
    const byte = value.add(index).readU8();
    if (byte === 0) break;
    result += byte.toString(16).padStart(2, '0');
  }
  return result;
}

const selectValue = new NativeCallback((receiver, selector) => {
  event('select:' + hex32(selector));
  if ((selector >>> 0) === 5) return current.name_result | 0;
  if ((selector >>> 0) === 2) return current.relation_result | 0;
  return 0x7fffffff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const copyText = new NativeCallback((receiver, output, source) => {
  const sameContext = receiver.equals(address(0x492f90));
  const sameSource = source.equals(ptr(current.name_result));
  event('copy:' + (sameContext ? 'fixed-context' : 'other') + ':' +
        (sameSource ? 'name-pointer' : 'other'));
  const bytes = bytesFromHex(current.text);
  output.writeByteArray(bytes.length ? bytes : [0xcc]);
  output.add(bytes.length).writeU8(0);
  return output;
}, 'pointer', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const configurationIsThree = new NativeCallback(() => {
  event('configuration:' + hex32(current.config_is_three));
  return current.config_is_three | 0;
}, 'uint', [], 'mscdecl');
const isWindowVisible = new NativeCallback(window => {
  event('visibility');
  return current.visible | 0;
}, 'int', ['pointer'], 'stdcall');
const togglePopup = new NativeCallback(() => event('toggle'), 'void', [],
                                       'mscdecl');
const setActiveWindow = new NativeCallback(window => {
  event('active:application-window');
  return ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('show:popup-window:' + hex32(command));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const queryAction = new NativeCallback((text, relationWord) => {
  event('query:relation:' + hex32(relationWord) + ':text:' +
        hexFromCString(text));
  return current.query_result | 0;
}, 'uint', ['pointer', 'int'], 'mscdecl');
const storeSelection = new NativeCallback((receiver, value) => {
  event('store:' + (receiver.equals(object) ? 'same' : 'other') + ':' +
        hex32(value));
  pendingStore = value >>> 0;
}, 'void', ['pointer', 'uint'], 'mscdecl');

keepAlive.push(selectValue, copyText, configurationIsThree,
               isWindowVisible, togglePopup, setActiveWindow, showWindow,
               queryAction, storeSelection);
muteAudio();
replaceImport('user32.dll', 'IsWindowVisible', isWindowVisible);
replaceImport('user32.dll', 'SetActiveWindow', setActiveWindow);
replaceImport('user32.dll', 'ShowWindow', showWindow);
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x4179a5),
                    makeThiscallWrapper(copyText, 2, 2));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(configurationIsThree, 0));
Interceptor.replace(address(0x449d96),
                    makeCdeclWrapper(togglePopup, 0));
Interceptor.replace(address(0x42de12),
                    makeCdeclWrapper(queryAction, 2));
Interceptor.replace(address(0x4184eb),
                    makeThiscallWrapper(storeSelection, 1, 1));
Interceptor.flush();

const choose = new NativeFunction(
    address(0x411db9), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(choose);

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function eventsHash() {
  let hash = 0x811c9dc5;
  for (let index = 0; index < events.length; index += 1) {
    hash ^= events.charCodeAt(index) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function snapshot(vector) {
  current = vector;
  events = '';
  pendingStore = null;
  object = Memory.alloc(0x2040);
  object.writeByteArray(new Array(0x2040).fill(vector.object_seed & 0xff));
  const result = choose(object);
  if (pendingStore !== null) object.add(0x2038).writeU32(pendingStore);
  traces.push(events);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(eventsHash()) +
      ' state=' + hex32(fnv1a(object, 0x2040));
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error)});
}
