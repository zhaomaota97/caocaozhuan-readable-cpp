const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let pairWord = 0;

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hex16(value) {
  return (value & 0xffff).toString(16).padStart(4, '0');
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

const resolveRecord = new NativeCallback(index => {
  const pointer = 0x00200000 + ((index & 0xffff) << 6);
  event('resolve=' + hex32(index) + ':' + hex32(pointer));
  return ptr(pointer);
}, 'pointer', ['uint'], 'mscdecl');

const querySceneStatus = new NativeCallback(() => {
  event('query=' + hex32(current.query_result));
  return current.query_result >>> 0;
}, 'uint', [], 'mscdecl');

const updateResourceSelection = new NativeCallback(() => {
  event('resource=' + hex32(current.resource_result));
  return current.resource_result >>> 0;
}, 'uint', [], 'mscdecl');

const updateMenuState = new NativeCallback(() => {
  event('menu');
}, 'void', [], 'mscdecl');

const resolveSelectedRecord = new NativeCallback(() => {
  event('selected=00300000');
  return ptr(0x00300000);
}, 'pointer', [], 'mscdecl');

const classifyPair = new NativeCallback((first, second) => {
  const firstAddress = first.toInt32() >>> 0;
  const secondAddress = second.toInt32() >>> 0;
  event('pair=' + hex32(firstAddress) + ':' + hex32(secondAddress) + ':' +
        hex16(current.pair_result));
  return current.pair_result & 0xffff;
}, 'uint16', ['pointer', 'pointer'], 'mscdecl');

const readPairWord = new NativeCallback(object => {
  event('read2e=' + hex32(object.toInt32() >>> 0) + ':' +
        hex16(current.saved_pair_word));
  return current.saved_pair_word & 0xffff;
}, 'uint16', ['pointer'], 'thiscall');

const storePairWord = new NativeCallback((object, value) => {
  pairWord = value & 0xffff;
  event('store2e=' + hex32(object.toInt32() >>> 0) + ':' + hex16(pairWord));
}, 'void', ['pointer', 'uint'], 'thiscall');

const renderMapFrame = new NativeCallback(() => {
  event('render');
}, 'void', [], 'mscdecl');

const readStatusWord = new NativeCallback(object => {
  event('read3a=' + hex32(object.toInt32() >>> 0) + ':' +
        hex16(current.status_word));
  return current.status_word & 0xffff;
}, 'uint16', ['pointer'], 'thiscall');

const maskStatusWord = new NativeCallback(value => {
  const result = value & 0x0fff;
  event('mask=' + hex16(value) + ':' + hex16(result));
  return result;
}, 'uint16', ['uint'], 'mscdecl');

const hideMainWindow = new NativeCallback(object => {
  event('hide=' + hex32(object.toInt32() >>> 0));
}, 'void', ['pointer'], 'thiscall');

const dispatchTransition = new NativeCallback((mode, value) => {
  event('transition=' + hex16(mode) + ':' + hex16(value));
  return 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');

keepAlive.push(resolveRecord, querySceneStatus, updateResourceSelection,
               updateMenuState, resolveSelectedRecord, classifyPair,
               readPairWord, storePairWord, renderMapFrame, readStatusWord,
               maskStatusWord, hideMainWindow, dispatchTransition);
muteAudio();
Interceptor.replace(address(0x426aa8), resolveRecord);
Interceptor.replace(address(0x42c88d), querySceneStatus);
Interceptor.replace(address(0x429b81), updateResourceSelection);
Interceptor.replace(address(0x426ba3), updateMenuState);
Interceptor.replace(address(0x426abd), resolveSelectedRecord);
Interceptor.replace(address(0x429af7), classifyPair);
Interceptor.replace(address(0x42af70), readPairWord);
Interceptor.replace(address(0x42af50), storePairWord);
Interceptor.replace(address(0x4281b3), renderMapFrame);
Interceptor.replace(address(0x42ac90), readStatusWord);
Interceptor.replace(address(0x4268bc), maskStatusWord);
Interceptor.replace(address(0x460b9e), hideMainWindow);
Interceptor.replace(address(0x429733), dispatchTransition);

const refreshSelection = new NativeFunction(
    address(0x4299bd), 'void', [], 'mscdecl');
keepAlive.push(refreshSelection);

function snapshot(vector) {
  current = vector;
  pairWord = vector.saved_pair_word;
  trace = '';
  address(0x4af4bc).writeU32(vector.scene_status >>> 0);
  address(0x4abf98).writeU32(vector.previous_scene_status >>> 0);
  address(0x49cee0).writeU16(vector.trigger & 0xffff);
  address(0x498078).writeU16(vector.selected_index & 0xffff);
  address(0x49cee4).writeU16(vector.selected_record & 0xffff);
  refreshSelection();
  return vector.name + '|' + trace + 'state=' +
      hex32(address(0x4af4bc).readU32()) + ':' +
      hex32(address(0x4abf98).readU32()) + ':' +
      hex16(address(0x49cee0).readU16()) + ':' +
      hex16(address(0x498078).readU16()) + ':' +
      hex16(address(0x49cee4).readU16()) + ':' + hex16(pairWord) + ';';
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + trace});
}
