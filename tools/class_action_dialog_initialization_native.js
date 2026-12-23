const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let receiver = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex32(value) {
  return u32(value).toString(16).padStart(8, '0');
}

function event(text) {
  events += text + ';';
}

function offset(pointer) {
  return (u32(pointer) - u32(receiver)) >>> 0;
}

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function fnv1aText(text) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < text.length; index += 1) {
    hash = Math.imul((hash ^ (text.charCodeAt(index) & 0xff)) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(
        lookupRva !== 0 ? lookupRva : firstThunkRva);
    const imports = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send:' + hex32(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam));
  return 0x76543210;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');

const setFocus = new NativeCallback(window => {
  event('focus:' + hex32(window));
  return ptr(0);
}, 'pointer', ['pointer'], 'stdcall');

const initializeList = new NativeCallback((target, count, values) => {
  event('assign:' + hex32(offset(target)) + ':' + hex32(count & 0xff));
}, 'void', ['pointer', 'uint', 'pointer'], 'thiscall');

const resetMenu = new NativeCallback(target => {
  event('reset:' + hex32(offset(target)));
}, 'void', ['pointer'], 'thiscall');

const unusedActionRecords = new NativeCallback(() => 0, 'int',
    ['pointer', 'pointer', 'uint', 'pointer', 'int'], 'mscdecl');

const fillSelection = new NativeCallback(
    (target, records, filter, predicate, fillValues) => {
  event('selection:' + hex32(offset(records)) + ':' + hex32(filter) + ':' +
        hex32(predicate) + ':' + hex32(fillValues) + ':' +
        hex32(offset(target)));
  return current.selection_result | 0;
}, 'int', ['pointer', 'pointer', 'uint', 'pointer', 'int'], 'thiscall');

const setCurrent = new NativeCallback((target, value, condition) => {
  event('current:' + hex32(offset(target)) + ':' + hex32(value) + ':' +
        hex32(condition));
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');

const fillClassSelection = new NativeCallback(
    (target, records, filter, predicate) => {
  event('class:' + hex32(offset(records)) + ':' + hex32(filter & 0xff) + ':' +
        hex32(predicate) + ':' + hex32(offset(target)));
  const result = (current.class_base + (filter & 0xff) *
                  current.class_step) >>> 0;
  return result | 0;
}, 'int', ['pointer', 'pointer', 'uint', 'pointer'], 'thiscall');

const fillCommands = new NativeCallback(() => {}, 'void',
    ['pointer', 'pointer', 'pointer'], 'mscdecl');

const layout = new NativeCallback(target => {
  event('layout:' + hex32(offset(target)));
}, 'void', ['pointer'], 'thiscall');

const populateActionRecords = new NativeCallback(() => 0, 'int',
    ['pointer', 'pointer', 'uint', 'pointer', 'int'], 'mscdecl');

keepAlive.push(sendMessage, setFocus, initializeList, resetMenu,
               unusedActionRecords, fillSelection, setCurrent,
               fillClassSelection, fillCommands, layout,
               populateActionRecords);
muteNativeAudioImports();
Interceptor.replace(address(0x463cfb), initializeList);
Interceptor.replace(address(0x4676ef), resetMenu);
Interceptor.replace(address(0x4668e1), fillSelection);
Interceptor.replace(address(0x464d2b), setCurrent);
Interceptor.replace(address(0x466d5d), fillClassSelection);
Interceptor.replace(address(0x4640cd), layout);
address(0x4862f4).writePointer(sendMessage);
Interceptor.flush();

const initialize = new NativeFunction(
    address(0x467f2e), 'void', ['pointer'], 'thiscall');
keepAlive.push(initialize);

function snapshot(vector) {
  current = vector;
  events = '';
  receiver = Memory.alloc(0x1000);
  receiver.writeByteArray(new Array(0x1000).fill(0xa5));
  receiver.add(0x10).writeU32(vector.window);
  receiver.add(0x14).writeU32(vector.high);
  receiver.add(0x14).writeU8(vector.mode & 0xff);
  initialize(receiver);
  return 'name=' + vector.name + ' events=' + hex32(fnv1aText(events)) +
         ' state=' + hex32(fnv1a(receiver, 0x1000));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
