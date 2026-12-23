const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';
let resource = null;
let container = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) >>> 0).toString(16).padStart(8, '0');
}
function event(value) {
  if (events.length !== 0) events += '|';
  events += value;
}
function replace(va, callback) {
  Interceptor.replace(address(va), callback);
}
function replaceImport(rva, replacement) {
  moduleBase.add(rva).writePointer(replacement);
}
function bufferOffset(value) {
  const base = value.equals(container) ? u32(container) :
      value.equals(resource) ? u32(resource) : u32(value);
  return hex8(u32(value) - base);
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
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith('mci') ? noMci :
          (importedName.includes('sound') ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const showWindow = new NativeCallback((window, command) => {
  event('H' + hex8(window) + ',' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const getClientRect = new NativeCallback((window, rectangle) => {
  const handle = u32(window);
  let left = 0;
  let top = 0;
  let right = 0;
  let bottom = 0;
  if (handle === 0x4000056c) {
    top = current.list_top;
    right = current.list_right;
    bottom = current.list_bottom;
  } else if (handle === 0x40000441) {
    top = 1;
    right = current.secondary_width;
    bottom = current.secondary_height;
  } else if (handle === current.window) {
    right = 800;
    bottom = current.dialog_bottom;
  } else {
    throw new Error('unexpected GetClientRect window ' + hex8(window));
  }
  rectangle.writeS32(left);
  rectangle.add(4).writeS32(top);
  rectangle.add(8).writeS32(right);
  rectangle.add(12).writeS32(bottom);
  event('R' + hex8(window) + ',' + left + ',' + top + ',' + right + ',' + bottom);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getDialogItem = new NativeCallback((dialog, control) => {
  const result = ptr((0x40000000 + (control | 0)) >>> 0);
  event('D' + hex8(dialog) + ',' + hex8(control) + ',' + hex8(result));
  return result;
}, 'pointer', ['pointer', 'int'], 'stdcall');

const moveWindow = new NativeCallback((window, x, y, width, height, repaint) => {
  event('M' + hex8(window) + ',' + (x | 0) + ',' + (y | 0) + ',' +
        (width | 0) + ',' + (height | 0) + ',' + (repaint | 0));
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');

const setParent = new NativeCallback((child, parent) => {
  event('T' + hex8(child) + ',' + hex8(parent));
  const childValue = u32(child);
  if (childValue === current.first) {
    return current.first_parent_ok ? ptr(0x1234) : ptr(0);
  }
  if (childValue === current.second) {
    return current.second_parent_ok ? ptr(0x1234) : ptr(0);
  }
  return ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const messageBox = new NativeCallback((window, text, caption, type) => {
  event('B' + hex8(window) + ',' + hex8(text) + ',' + hex8(caption) + ',' +
        hex8(type));
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');

const setWindowPosition = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  event('W' + hex8(window) + ',' + hex8(insertAfter) + ',' + (x | 0) + ',' +
        (y | 0) + ',' + (width | 0) + ',' + (height | 0) + ',' + hex8(flags));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');

const getParentRectangle = new NativeCallback((window, rectangle) => {
  const control = u32(window) & 0xffff;
  let left;
  let top;
  let right;
  let bottom;
  if (control === 0x43f) {
    left = current.primary_left;
    top = current.primary_top;
    right = current.primary_right;
    bottom = current.primary_bottom;
  } else if (control === 0x434) {
    left = current.third_left;
    top = current.third_top;
    right = current.third_right;
    bottom = current.third_bottom;
  } else {
    throw new Error('unexpected parent rectangle window ' + hex8(window));
  }
  rectangle.writeS32(left);
  rectangle.add(4).writeS32(top);
  rectangle.add(8).writeS32(right);
  rectangle.add(12).writeS32(bottom);
  event('P' + hex8(window) + ',' + left + ',' + top + ',' + right + ',' + bottom);
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const selectSurface = new NativeCallback(surface => {
  event('S' + (surface | 0));
}, 'void', ['int'], 'mscdecl');

const setSurfaceMode = new NativeCallback(mode => {
  event('O' + hex8(mode));
}, 'void', ['uint'], 'mscdecl');

const configureSurface = new NativeCallback((state, color, tailColor) => {
  event('C' + hex8(state) + ',' + hex8(color) + ',' + hex8(tailColor));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');

const initializeResource = new NativeCallback(() => {
  resource.writeU32(0);
  event('I' + bufferOffset(resource));
  return resource;
}, 'pointer', [], 'mscdecl');

const openResource = new NativeCallback(path => {
  event('Q' + bufferOffset(resource) + ',U_SELECT.E5');
  return current.open_ok ? 1 : 0;
}, 'int', ['pointer'], 'mscdecl');

const getContainerExtent = new NativeCallback((offset, first, count) => {
  event('E00000000,' + hex8(offset) + ',' + hex8(first) + ',' +
        hex8(count));
  return u32(container) + u32(offset);
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');

const decodeResource = new NativeCallback((index, output) => {
  event('X' + bufferOffset(resource) + ',' + (index | 0) + ',' +
        hex8(u32(output) - u32(container)));
  return 0x100;
}, 'uint', ['int', 'pointer'], 'mscdecl');

const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event('G' + (x | 0) + ',' + (y | 0) + ',' + (width | 0) + ',' +
        (height | 0) + ',' + hex8(u32(bitmap) - u32(container)));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');

const closeResource = new NativeCallback(() => {
  event('K' + bufferOffset(resource));
  return 1;
}, 'uint', [], 'mscdecl');

const releaseResource = new NativeCallback(() => {
  event('Z' + bufferOffset(resource));
  return 1;
}, 'uint', [], 'mscdecl');

keepAlive.push(showWindow, getClientRect, getDialogItem, moveWindow, setParent,
               messageBox, setWindowPosition, getParentRectangle, selectSurface,
               setSurfaceMode, configureSurface, initializeResource,
               openResource, getContainerExtent, decodeResource, drawBitmap,
               closeResource, releaseResource);

replaceImport(iat.ShowWindow, showWindow);
replaceImport(iat.GetClientRect, getClientRect);
replaceImport(iat.GetDlgItem, getDialogItem);
replaceImport(iat.MoveWindow, moveWindow);
replaceImport(iat.SetParent, setParent);
replaceImport(iat.MessageBoxA, messageBox);
replaceImport(iat.SetWindowPos, setWindowPosition);
replace(0x461b6a, getParentRectangle);
replace(0x47cae3, selectSurface);
replace(0x47d1ca, setSurfaceMode);
replace(0x47d1f1, configureSurface);
replace(0x4032b0, initializeResource);
replace(0x41fb35, openResource);
replace(0x47fa40, getContainerExtent);
replace(0x41fc89, decodeResource);
replace(0x47e09b, drawBitmap);
replace(0x4192c5, closeResource);
replace(0x4032d0, releaseResource);
Interceptor.flush();

function writeGlobalU32(va, value) {
  const target = address(va);
  Memory.protect(target.and(ptr(0xfff).not()), 0x1000, 'rw-');
  target.writeU32(value >>> 0);
}

const initialize = new NativeFunction(
    address(0x45ea9f), 'void', ['pointer'], 'mscdecl');
keepAlive.push(initialize);

function run(vector) {
  current = vector;
  events = '';
  resource = Memory.alloc(0x104);
  container = Memory.alloc(0xc0000);
  const session = Memory.alloc(0x120);
  session.writeU32(vector.item_count);
  session.add(0x10c).writeU32(vector.item_count);
  session.add(0x110).writeU32(vector.selected_count);

  address(0x4b5fe8).writePointer(ptr(vector.first));
  address(0x4b5fec).writePointer(ptr(vector.second));
  address(0x4b600c).writePointer(ptr(vector.third));
  writeGlobalU32(0x486858, vector.primary_width);
  writeGlobalU32(0x48685c, vector.primary_height);
  writeGlobalU32(0x486868, vector.secondary_width);
  writeGlobalU32(0x48686c, vector.secondary_height);
  writeGlobalU32(0x4868e8, vector.third_width);
  writeGlobalU32(0x4868ec, vector.third_height);
  address(0x4b5e84).writePointer(session);

  initialize(ptr(vector.window));
  return vector.name + '|' + events + '|V' + hex8(resource.readU32());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
