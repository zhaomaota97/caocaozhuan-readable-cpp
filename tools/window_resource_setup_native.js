const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text; }
function pointerValue(value) { return ptr(u32(value)); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const classAddresses = [
  0x0045FBBE, 0x0045FC27, 0x0045FC90, 0x0045FD04, 0x0045FD6D,
  0x0045FDD6, 0x0045FE3F, 0x0045FF11, 0x0045FF71, 0x0045FFD1,
  0x0046003A, 0x004600A3, 0x00460103, 0x00460163, 0x0045FEA8,
  0x004601C3, 0x0046022C,
];

for (let index = 0; index < classAddresses.length; ++index) {
  const replacement = new NativeCallback(instance => {
    const result = index === current.register_failure ? 0 : 1;
    event('register-class:index=' + hex32(index) + ':instance=' +
          hex32(instance) + ':result=' + hex32(result) + ';');
    return result;
  }, 'uint', ['pointer'], 'mscdecl');
  keepAlive.push(replacement);
  Interceptor.replace(address(classAddresses[index]), replacement);
}

const clientToScreen = new NativeCallback((window, point) => {
  const inputX = point.readS32();
  const inputY = point.add(4).readS32();
  const outputX = (inputX + (current.offset_x | 0)) >>> 0;
  const outputY = (inputY + (current.offset_y | 0)) >>> 0;
  point.writeS32(outputX | 0);
  point.add(4).writeS32(outputY | 0);
  event('client-to-screen:window=' + hex32(window) + ':input-x=' +
        hex32(inputX) + ':input-y=' + hex32(inputY) + ':result=' +
        hex32(current.client_result) + ':output-x=' + hex32(outputX) +
        ':output-y=' + hex32(outputY) + ';');
  return current.client_result | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const createWindow = new NativeCallback(
    (extendedStyle, className, windowName, style, x, y, width, height,
     parent, menu, instance, parameter) => {
  const index = current.window_index;
  const result = index === current.window_failure ? 0 :
      (current.window_handle_base + index * 4) >>> 0;
  let name = 'null';
  if (!windowName.isNull()) {
    const bytes = new Uint8Array(windowName.readByteArray(10));
    name = Array.from(bytes, value => value.toString(16).padStart(2, '0'))
        .join('');
  }
  event('create-window:index=' + hex32(index) + ':exstyle=' +
        hex32(extendedStyle) + ':class=' + className.readCString() +
        ':name=' + name + ':style=' + hex32(style) + ':x=' + hex32(x) +
        ':y=' + hex32(y) + ':width=' + hex32(width) + ':height=' +
        hex32(height) + ':parent=' + hex32(parent) + ':menu=' +
        hex32(menu) + ':instance=' + hex32(instance) + ':parameter=' +
        hex32(parameter) + ':result=' + hex32(result) + ';');
  current.window_index += 1;
  return pointerValue(result);
}, 'pointer', ['uint', 'pointer', 'pointer', 'uint', 'int', 'int', 'int',
    'int', 'pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');

const registerSurface = new NativeCallback((window, width, height, flags) => {
  event('register-surface:window=' + hex32(window) + ':width=' +
        hex32(width) + ':height=' + hex32(height) + ':flags=' +
        hex32(flags) + ';');
  return 0;
}, 'uint', ['pointer', 'int', 'int', 'uint'], 'mscdecl');

const selectSurface = new NativeCallback(index => {
  event('select-surface:index=' + hex32(index) + ';');
}, 'void', ['int'], 'mscdecl');

keepAlive.push(clientToScreen, createWindow, registerSurface, selectSurface);

for (const [name, replacement] of Object.entries({
  CreateWindowExA: createWindow,
  ClientToScreen: clientToScreen,
})) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

Interceptor.replace(address(0x0047CA88), registerSurface);
Interceptor.replace(address(0x0047CAE3), selectSurface);

const initializeWindowResources = new NativeFunction(
    address(0x0045F8CE), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(initializeWindowResources);

const globalMainWindow = address(0x004B6A68);
const globalMaximumWidth = address(0x0048E858);
const globalMaximumHeight = address(0x0048E85C);
const globalWindows = address(0x004B5FD0);
const rows = [];

for (const vector of vectors) {
  current = vector;
  current.window_index = 0;
  events = '';
  globalMainWindow.writePointer(pointerValue(vector.main_window));
  globalMaximumWidth.writeU32(vector.maximum_width >>> 0);
  globalMaximumHeight.writeU32(vector.maximum_height >>> 0);
  for (let index = 0; index < 21; ++index) {
    globalWindows.add(index * 4).writePointer(ptr(0));
  }
  const result = initializeWindowResources(pointerValue(vector.instance));
  const windows = [];
  for (let index = 0; index < 21; ++index) {
    windows.push(hex32(globalWindows.add(index * 4).readPointer()));
  }
  rows.push('name=' + vector.name + ' ret=' + hex32(result) +
      ' instance=' + hex32(vector.instance) + ' main=' +
      hex32(vector.main_window) + ' maximum=' +
      hex32(vector.maximum_width) + ',' + hex32(vector.maximum_height) +
      ' windows=' + windows.join(',') + ' events=' + events);
}

send({done: true, rows: rows});
