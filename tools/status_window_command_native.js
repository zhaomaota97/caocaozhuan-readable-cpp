const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  const number = typeof value === 'number' ? value : value.toUInt32();
  return (number >>> 0).toString(16).padStart(8, '0');
}
function hexByte(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function pointerValue(pointer) {
  return parseInt(pointer.toString(), 16) >>> 0;
}
function event(text) {
  if (trace.length !== 0) trace += '/';
  trace += text;
}

function replaceImport(dllName, importedName, replacement) {
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const moduleNameRva = descriptor.add(12).readU32();
    if (moduleNameRva === 0) break;
    const moduleName = moduleBase.add(moduleNameRva).readUtf8String()
        .toLowerCase();
    if (moduleName !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) === 0) continue;
      const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
      if (name === importedName) {
        target.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  replaceImport('winmm.dll', 'mciSendCommandA', noMci);
  replaceImport('winmm.dll', 'mciSendStringA', noMci);
  replaceImport('winmm.dll', 'sndPlaySoundA', noSound);
  replaceImport('koeicda.dll', 'PlaySound', noAudio);
}

function textBytes(text) {
  const bytes = [];
  for (let index = 0; index < 96; index += 1) {
    const value = text.add(index).readU8();
    if (value === 0) break;
    bytes.push(hexByte(value));
  }
  return bytes.join('');
}

function seedState(vector) {
  const receiver = address(0x496f38);
  Memory.protect(receiver, 0x30, 'rw-');
  const state = [];
  for (let index = 0; index < 0x30; index += 1)
    state.push((index * 37 + 0x5a) & 0xff);
  receiver.writeByteArray(state);
  receiver.add(0x10).writeU8(vector.status_byte & 0xff);
  receiver.add(0x14).writeU32(vector.warehouse >>> 0);
  receiver.add(0x18).writeU32(vector.buy >>> 0);
  receiver.add(0x1c).writeU32(vector.sell >>> 0);

  address(0x4ae4c0).writeU32(0xdeadbeef);
  address(0x4b7508).writePointer(ptr(vector.secondary >>> 0));
  const stateObject = address(0x4b0770);
  Memory.protect(stateObject, 0x30, 'rw-');
  stateObject.writeU32(0);
  stateObject.add(7).writeU8(((vector.selector & 0xff) * 2) & 0xff);

  const record = address(0x4aeb68).add((vector.selector & 0xff) * 0x28);
  Memory.protect(record, 0x28, 'rw-');
  record.writeByteArray(new Array(0x28).fill(0xcc));
  record.writeU32(vector.field_zero >>> 0);
  record.add(4).writeU32(vector.field_four >>> 0);
}

muteNativeAudioImports();

const selectedActive = new NativeCallback(() => {
  event('active:' + hex32(current.selected_active));
  return current.selected_active >>> 0;
}, 'uint', [], 'mscdecl');
const enableMenu = new NativeCallback(value => {
  event('menu:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  event('release');
}, 'void', [], 'mscdecl');

const originalSetLow = new NativeFunction(
    address(0x41a0c0), 'void', ['pointer'], 'thiscall');
const setLow = new NativeCallback(status => {
  event('setbits:' + hexByte(status.add(0x10).readU8()));
  originalSetLow(status);
}, 'void', ['pointer'], 'thiscall');

const originalSelector = new NativeFunction(
    address(0x40d28f), 'uint', ['pointer'], 'thiscall');
const selector = new NativeCallback(object => {
  const value = originalSelector(object);
  event('selector:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'thiscall');

const originalFieldZero = new NativeFunction(
    address(0x45f670), 'uint', ['pointer'], 'thiscall');
const fieldZero = new NativeCallback(record => {
  const value = originalFieldZero(record);
  event('field-zero:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'thiscall');

const originalFieldFour = new NativeFunction(
    address(0x41a170), 'uint', ['pointer'], 'thiscall');
const fieldFour = new NativeCallback(record => {
  const value = originalFieldFour(record);
  event('field-four:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'thiscall');

const identityText = Memory.allocUtf8String('ITEM');
const resolveIdentity = new NativeCallback(value => {
  event('identity:' + hex32(value));
  return identityText;
}, 'pointer', ['uint'], 'mscdecl');
const displayDialog = new NativeCallback((text, action, flags) => {
  event('dialog:' + textBytes(text) + ':' + hex32(action) + ':' +
        hex32(flags));
  return 0;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
const runSell = new NativeCallback(mode => {
  event('sell:' + hex32(mode));
}, 'void', ['uint'], 'mscdecl');
const runBuy = new NativeCallback(mode => {
  event('buy:' + hex32(mode));
}, 'void', ['uint'], 'mscdecl');
const runWarehouse = new NativeCallback(() => {
  event('warehouse');
}, 'void', [], 'mscdecl');
const collectCandidates = new NativeCallback(() => {
  event('candidates');
  return current.candidate >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const showWindow = new NativeCallback((window, command) => {
  event('show:' + hex32(pointerValue(window)) + ':' + hex32(command));
  return 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const setDialogWord = new NativeCallback(word => {
  event('word:' + hex32(word));
  return 0;
}, 'uint', ['uint'], 'mscdecl');
const discardWord = new NativeCallback(() => {
  event('discard:' + hex32(current.dialog_word));
  return current.dialog_word & 0xffff;
}, 'uint', [], 'mscdecl');

for (const [rva, callback] of [
  [0x426af3, selectedActive], [0x4759bc, enableMenu],
  [0x41e5f6, releaseFrame], [0x41a0c0, setLow],
  [0x40d28f, selector], [0x45f670, fieldZero],
  [0x41a170, fieldFour], [0x406760, resolveIdentity],
  [0x42d5f1, displayDialog], [0x461d18, runSell],
  [0x461cb0, runWarehouse], [0x41856a, collectCandidates],
  [0x42c858, setDialogWord], [0x42c88d, discardWord],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}
keepAlive.push(originalSetLow, originalSelector, originalFieldZero,
               originalFieldFour, identityText, showWindow);
replaceImport('user32.dll', 'ShowWindow', showWindow);
const showWindowSlot = address(0x4862e0);
Memory.protect(showWindowSlot, Process.pointerSize, 'rw-');
showWindowSlot.writePointer(showWindow);

const drawContent = new NativeFunction(
    address(0x41973c), 'void', ['uint', 'pointer', 'uint'], 'mscdecl');
keepAlive.push(drawContent);

function snapshot(vector) {
  current = vector;
  trace = '';
  seedState(vector);
  drawContent(vector.slot >>> 0, ptr(vector.bitmap >>> 0), vector.command >>> 0);
  const receiver = address(0x496f38);
  let state = '';
  for (let index = 0; index < 0x30; index += 1)
    state += hexByte(receiver.add(index).readU8());
  return 'case=' + vector.name + ' state=' + state + ' trace=' + trace +
      ' main=' + hex32(address(0x4ae4c0).readU32());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
