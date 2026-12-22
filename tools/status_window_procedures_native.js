const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let getItemCount = 0;
const handles = [0, 0, 0, 0];
const handleAddresses = [0x96f30, 0x96f58, 0x96f5c, 0x96f34];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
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

muteNativeAudioImports();

const getItem = new NativeCallback((_window, identifier) => {
  const value = 0x5001 + (getItemCount++ & 1);
  event('get:' + hex32(identifier) + ':' + hex32(value));
  return ptr(value);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const deleteObject = new NativeCallback(object => {
  event('delete:' + hex32(pointerValue(object)) + ':00000001');
  return 1;
}, 'int', ['pointer'], 'stdcall');
const setClassLong = new NativeCallback((window, index, value) => {
  event('class:' + hex32(pointerValue(window)) + ':' + hex32(index) + ':' +
        hex32(value) + ':00000001');
  return 1;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send:' + hex32(pointerValue(window)) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(pointerValue(lparam)) + ':00000077');
  return 0x77;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');

for (const [rva, callback] of [
  [0x4862dc, getItem], [0x4862b8, setClassLong],
  [0x486048, deleteObject], [0x4862f4, sendMessage],
]) {
  keepAlive.push(callback);
  const slot = address(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

const loadBitmap = new NativeCallback(resource => {
  event('bitmap:' + hex32(resource) + ':' + hex32(current.bitmap));
  return current.bitmap;
}, 'uint', ['uint'], 'mscdecl');
const drawContent = new NativeCallback((content, slot, bitmap, command) => {
  event('content:' + hex32(pointerValue(content)) + ':' + hex32(slot) + ':' +
        hex32(pointerValue(bitmap)) + ':' + hex32(command));
}, 'void', ['pointer', 'uint', 'pointer', 'pointer'], 'thiscall');
const flagIsClear = new NativeCallback((status, slot) => {
  event('flag:' + hex32(pointerValue(status)) + ':' + hex32(slot) + ':' +
        hex32(current.flag_clear));
  return current.flag_clear;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const drawOwner = new NativeCallback(
    (deviceContext, window, mode, parameters, rectangle) => {
  event('owner:' + hex32(pointerValue(deviceContext)) + ':' +
        hex32(pointerValue(window)) + ':' + hex32(mode) + ':' +
        hex32(pointerValue(parameters)) + ':' +
        hex32(pointerValue(rectangle)));
}, 'void', ['pointer', 'pointer', 'int', 'pointer', 'pointer'], 'mscdecl');

for (const [rva, callback] of [
  [0x4196cc, loadBitmap], [0x41973c, drawContent],
  [0x41a028, flagIsClear], [0x471981, drawOwner],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}

const procedures = {
  '004195AF': new NativeFunction(
      address(0x4195af), 'uint',
      ['pointer', 'uint', 'uint', 'pointer'], 'stdcall'),
  '004199CB': new NativeFunction(
      address(0x4199cb), 'uint',
      ['pointer', 'uint', 'uint', 'pointer'], 'stdcall'),
  '00419AE8': new NativeFunction(
      address(0x419ae8), 'uint',
      ['pointer', 'uint', 'uint', 'pointer'], 'stdcall'),
  '00419C05': new NativeFunction(
      address(0x419c05), 'uint',
      ['pointer', 'uint', 'uint', 'pointer'], 'stdcall'),
};
keepAlive.push(...Object.values(procedures));

function handlesText() {
  return handles.map(value => hex32(value)).join(',');
}

function snapshot(vector) {
  current = vector;
  trace = '';
  getItemCount = 0;
  for (let index = 0; index < 4; index += 1) {
    handles[index] = vector.handles[index];
    moduleBase.add(handleAddresses[index]).writeU32(handles[index]);
  }
  moduleBase.add(0x97ff0).writeU32(vector.class_style);
  const procedure = procedures[vector.procedure];
  if (procedure === undefined) throw new Error('unknown procedure');
  const result = procedure(
      ptr(0x40000000), vector.message, vector.wparam, ptr(vector.lparam));
  for (let index = 0; index < 4; index += 1) {
    handles[index] = moduleBase.add(handleAddresses[index]).readU32();
  }
  return 'case=' + vector.name + ' handles=' + handlesText() +
      ' trace=' + trace + ' result=' + hex32(result);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
