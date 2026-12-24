const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const unitBase = 0x004b2c50;
const unitStride = 0x24;
let current = null;
let events = '';
let stateBuffer = null;
let prepareCalls = 0;
let mapMarkerEmitted = false;
const stateGuard = Memory.alloc(Process.pointerSize);

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }
function preferredVa(pointer) {
  return (pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0;
}
function objectId(pointer) { return hex32(preferredVa(pointer)); }
function recordIndex(pointer) {
  const va = preferredVa(pointer);
  if (va < unitBase || va >= unitBase + 0x73 * unitStride ||
      (va - unitBase) % unitStride !== 0) return 0xff;
  return (va - unitBase) / unitStride;
}
function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
function writeRect(rectangle) {
  rectangle.writeS32(current.rect_left | 0);
  rectangle.add(4).writeS32(current.rect_top | 0);
  rectangle.add(8).writeS32(current.rect_right | 0);
  rectangle.add(12).writeS32(current.rect_bottom | 0);
}
function makeThiscallWrapper(callback, stackCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4,
            0x50,
            0x8b, 0x45, 0x00, 0xba, 0, 0, 0, 0, 0x8b, 0x0a,
            0x89, 0x88, 0xd0, 0xfe, 0xff, 0xff,
            0x58,
            0xc9, 0xc2,
            stackCount * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  const prefixLength = 3 + stackCount * 3;
  stub.add(prefixLength + 2).writePointer(callback);
  stub.add(prefixLength + 16).writePointer(stateGuard);
  return stub;
}
function installThis(va, callback, stackCount) {
  Interceptor.replace(address(va),
                      makeThiscallWrapper(callback, stackCount));
}

const clearAction = new NativeCallback(() => {
  event('clear-action');
}, 'void', ['pointer'], 'mscdecl');
const toggleStatus = new NativeCallback(value => {
  event('status:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const updateCursor = new NativeCallback(value => {
  event('cursor:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const initializeSound = new NativeCallback(object => {
  event('sound-init:' + objectId(object));
}, 'void', ['pointer'], 'mscdecl');
const prepareSound = new NativeCallback(object => {
  event(prepareCalls++ === 0 ? 'sound-prepare' : 'sound-close');
  event('sound-object:' + objectId(object));
}, 'void', ['pointer'], 'mscdecl');
const setSoundMode = new NativeCallback((object, value) => {
  event('sound-mode:' + objectId(object) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const closeDialog = new NativeCallback(() => {
  event('close-dialog');
}, 'void', [], 'mscdecl');
const setNotice = new NativeCallback(() => {
  event('notice');
  event('battle-flag:' + hex32(0));
  event('battle-marker');
}, 'void', ['pointer'], 'mscdecl');
const clearBattleFlag = new NativeCallback(value => {
  event('battle-flag:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const clearBattleMarker = new NativeCallback(() => {
  event('battle-marker');
}, 'void', [], 'mscdecl');
const refreshSurface = new NativeCallback(() => {
  event('refresh-surface');
}, 'void', [], 'mscdecl');
const loadPalette = new NativeCallback((resource, restart) => {
  event('palette:' + hex32(resource) + ':' + hex32(restart));
}, 'void', ['uint', 'uint'], 'mscdecl');
const drawMenu = new NativeCallback((left, top, right, bottom, style,
                                      variant, resource, text, flag) => {
  event('menu:' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
        ':' + hex32(bottom) + ':' + hex32(style) + ':' + hex32(variant) +
        ':' + hex32(resource) + ':' + objectId(ptr(text)) + ':' +
        hex32(flag));
}, 'void', ['int', 'int', 'int', 'int', 'int', 'int', 'int', 'pointer',
            'int'], 'mscdecl');
const setTextState = new NativeCallback((_object, value) => {
  event('text-state:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const setTextColor = new NativeCallback((_object, value) => {
  event('text-color:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const drawSplash = new NativeCallback((rectangle, width, height, text,
                                        first, second, third) => {
  const rect = ptr(rectangle);
  event('splash:' + hex32(rect.readU32()) + ':' +
        hex32(rect.add(4).readU32()) + ':' + hex32(rect.add(8).readU32()) +
        ':' + hex32(rect.add(12).readU32()) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + objectId(ptr(text)) + ':' + hex32(first) +
        ':' + hex32(second) + ':' + hex32(third));
}, 'void', ['pointer', 'uint', 'uint', 'pointer', 'int', 'int', 'int'],
   'mscdecl');
const restorePalette = new NativeCallback(() => {
  event('restore-palette');
}, 'void', [], 'mscdecl');
const setSessionMode = new NativeCallback((_state, value) => {
  event('session-mode:' + hex32(stateBuffer.readU8()));
  address(0x0048baec).writeU32(stateBuffer.readU8());
}, 'void', ['pointer', 'uint'], 'mscdecl');
const scratch = Memory.alloc(0xc80);
const resourceData = new NativeCallback((object, size, first, second) => {
  event('resource:' + objectId(object) + ':' + hex32(size) + ':' +
        hex32(first) + ':' + hex32(second));
  return scratch;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const openLogo = new NativeCallback((_object, text) => {
  event('open-logo:' + ptr(text).readUtf8String());
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const decodeLogo = new NativeCallback((_object, size, _data) => {
  event('decode:' + hex32(size));
  return size >>> 0;
}, 'uint', ['pointer', 'uint', 'pointer'], 'mscdecl');
const closeLogo = new NativeCallback(() => {
  event('close-logo');
}, 'void', ['pointer'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, _data) => {
  event('bitmap:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height));
}, 'void', ['uint', 'uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const getClientRect = new NativeCallback((_window, rectangle) => {
  writeRect(ptr(rectangle));
  event('client-rect');
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const waitMapThread = new NativeCallback(() => {
  event('wait-map-thread');
}, 'void', ['pointer'], 'mscdecl');
const initializeHexMap = new NativeCallback(() => {
  event('hex-map');
}, 'void', ['pointer'], 'mscdecl');
const fadePalette = new NativeCallback(() => {
  event('fade-palette');
}, 'void', [], 'mscdecl');
const initializeCamera = new NativeCallback((_map, left, top, right, bottom) => {
  event('camera:' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
        ':' + hex32(bottom));
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const restoreWindow = new NativeCallback(() => {
  event('restore-window');
}, 'void', [], 'mscdecl');
const readStatusWord = new NativeCallback(() => {
  event('status-word');
  return current.status_word & 0xffff;
}, 'uint', ['pointer'], 'mscdecl');
const maximizeWindow = new NativeCallback(() => {
  event('maximize');
  event('map-marker');
  mapMarkerEmitted = true;
}, 'void', [], 'mscdecl');
const readConfiguration = new NativeCallback(record => {
  if (!mapMarkerEmitted) {
    event('map-marker');
    mapMarkerEmitted = true;
  }
  const index = recordIndex(record);
  event('config:' + hex32(index));
  return index < current.configured_count ? 1 : 0;
}, 'uchar', ['pointer'], 'mscdecl');
const prepareMovementImage = new NativeCallback(record => {
  event('prepare-image:' + hex32(recordIndex(record)));
}, 'void', ['pointer'], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  event('retain-frame');
}, 'void', [], 'mscdecl');
const enableMenu = new NativeCallback(value => {
  event('menu-enable:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const selectName = new NativeCallback((_state, output, selector) => {
  ptr(output).writeU16(current.selected_name & 0xffff);
  event('select-name:' + hex32(selector));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const setOrigin = new NativeCallback((_map, x, y) => {
  event('origin:' + hex32(x & 0xff) + ':' + hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const copyMap = new NativeCallback(() => {
  event('copy-map');
}, 'void', ['pointer'], 'mscdecl');
const refreshMap = new NativeCallback(() => {
  event('refresh-map');
}, 'void', ['pointer'], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  event('release-frame');
}, 'void', [], 'mscdecl');
const drainMessages = new NativeCallback(() => {
  event('drain');
}, 'void', [], 'mscdecl');
const readSoundState = new NativeCallback(() => {
  event('read-sound-state');
  return current.sound_state & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
const setSoundState = new NativeCallback((_object, value) => {
  event('set-sound-state:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const setDeadline = new NativeCallback((object, value) => {
  event('deadline:' + objectId(object) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitTiming = new NativeCallback(() => {
  event('wait-timing');
}, 'void', [], 'mscdecl');
const activateWindow = new NativeCallback(window => {
  event('activate-window:' + hex32(window));
  return window;
}, 'pointer', ['pointer'], 'stdcall');
const updateWindow = new NativeCallback(window => {
  event('update-window:' + hex32(window));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const destroyAction = new NativeCallback(() => {
  event('destroy-action');
  return current.destroy_result >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

for (const [va, callback, stackCount] of [
  [0x004032b0, clearAction, 0],
  [0x00474619, initializeSound, 0],
  [0x00474652, prepareSound, 0],
  [0x004746ca, setSoundMode, 1],
  [0x00449e52, setNotice, 0],
  [0x0041fb35, openLogo, 1],
  [0x0047fa40, resourceData, 3],
  [0x0041fc89, decodeLogo, 2],
  [0x004192c5, closeLogo, 0],
  [0x0040ed36, setTextState, 1],
  [0x0040ec84, setTextColor, 1],
  [0x0044c2e3, setSessionMode, 1],
  [0x0044c36b, waitMapThread, 0],
  [0x0044c188, initializeHexMap, 0],
  [0x00451ab5, initializeCamera, 4],
  [0x0042a910, readStatusWord, 0],
  [0x00418c90, readConfiguration, 0],
  [0x0043fe2c, prepareMovementImage, 0],
  [0x0044c38b, selectName, 2],
  [0x0045503f, setOrigin, 2],
  [0x00455719, copyMap, 0],
  [0x00453b13, refreshMap, 0],
  [0x0041c2b0, readSoundState, 0],
  [0x004745fe, setSoundState, 1],
  [0x00403340, setDeadline, 1],
  [0x004032d0, destroyAction, 0],
]) installThis(va, callback, stackCount);

for (const [va, callback] of [
  [0x00449de6, toggleStatus],
  [0x0042b81b, updateCursor],
  [0x00479bd9, closeDialog],
  [0x0047d340, refreshSurface],
  [0x0041e050, loadPalette],
  [0x0047e09b, drawBitmap],
  [0x0041ecf8, drawMenu],
  [0x0041e9b4, drawSplash],
  [0x0041e405, restorePalette],
  [0x0041e5c2, fadePalette],
  [0x0047bb9f, restoreWindow],
  [0x0047bc6b, maximizeWindow],
  [0x0041e5db, retainFrame],
  [0x004759bc, enableMenu],
  [0x0041e5f6, releaseFrame],
  [0x0042c557, drainMessages],
  [0x0042c4e0, waitTiming],
]) Interceptor.replace(address(va), callback);

replaceImport('GetClientRect', getClientRect);
replaceImport('SetActiveWindow', activateWindow);
replaceImport('UpdateWindow', updateWindow);

function initializeSession(state) {
  const code = Memory.alloc(13, 'rwx');
  const functionValue = address(0x0044d092).toUInt32();
  const stateValue = state.toUInt32();
  const instructions = [0xb9,
    stateValue & 0xff, (stateValue >>> 8) & 0xff,
    (stateValue >>> 16) & 0xff, (stateValue >>> 24) & 0xff,
    0xb8,
    functionValue & 0xff, (functionValue >>> 8) & 0xff,
    (functionValue >>> 16) & 0xff, (functionValue >>> 24) & 0xff,
    0xff, 0xd0, 0xc3];
  Memory.patchCode(code, 13, cursor => cursor.writeByteArray(instructions));
  return new NativeFunction(code, 'uint', [], 'mscdecl')();
}

function fnvBytes(buffer) {
  const bytes = new Uint8Array(buffer);
  let hash = 0x811c9dc5;
  for (const byte of bytes) {
    hash ^= byte;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}
function fnvText(text) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < text.length; index += 1) {
    hash ^= text.charCodeAt(index);
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function snapshot(vector) {
  current = vector;
  events = '';
  prepareCalls = 0;
  mapMarkerEmitted = false;
  const state = Memory.alloc(0x600);
  stateBuffer = state;
  stateGuard.writePointer(state);
  state.writeByteArray(new Array(0x600).fill(0xa5));
  state.writeU8(vector.state_mode & 0xff);
  state.add(1).writeU8(0x7e);
  state.add(0x10).writeU8(0x6d);
  state.add(0x500).writeU32(0x5a5a5a5a);
  address(0x0048baec).writeU32(current.session_mode_marker >>> 0);
  address(0x004b6a68).writePointer(ptr(current.game_window >>> 0));
  const result = initializeSession(state);
  event('return:' + hex32(result));
  send({trace: 'case-events:' + vector.name + '=' + events});
  const stateBytes = new Uint8Array(state.readByteArray(0x600));
  return {
    row: 'events=' + hex32(fnvText(events)) + ' state=' +
        hex32(fnvBytes(state.readByteArray(0x600))),
    state: Array.from(stateBytes, byte => byte.toString(16).padStart(2, '0')).join('')
  };
}

const snapshots = vectors.map(snapshot);
send({done: true, rows: snapshots.map(value => value.row),
      states: snapshots.map(value => value.state)});
