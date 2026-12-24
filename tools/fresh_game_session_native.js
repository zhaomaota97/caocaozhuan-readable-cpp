const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const unitBase = 0x004b2c50;
const unitStride = 0x24;
let current = null;
let events = '';
let soundReceiverCalls = 0;
let stateBuffer = null;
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

const clearAction = new NativeCallback((record) => {
  record.writeU32(0);
  event('clear-action');
}, 'void', ['pointer'], 'mscdecl');
const toggleStatus = new NativeCallback(value => {
  event('status:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const updateCursor = new NativeCallback(value => {
  event('cursor:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const initializeSound = new NativeCallback(() => {
  event('sound-init');
}, 'void', ['pointer'], 'mscdecl');
const setSoundMode = new NativeCallback((_object, value) => {
  event('sound-prepare');
  event('sound-mode:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const isWindowVisible = new NativeCallback(window => {
  event('visible:' + hex32(window));
  return current.visible >>> 0;
}, 'uint', ['pointer'], 'stdcall');
const hideSessionWindow = new NativeCallback(() => {
  event('hide-window');
}, 'void', ['pointer'], 'mscdecl');
const closeDialog = new NativeCallback(() => {
  event('close-dialog');
}, 'void', [], 'mscdecl');
const setStatusMode = new NativeCallback((_object, value) => {
  event('status-mode:' + hex32(value & 0xff));
  event('notice');
  event('battle-flag:' + hex32(0));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const clearBattleFlag = new NativeCallback(value => {
  event('battle-flag:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const readSceneByte = new NativeCallback(() => {
  event('scene-byte');
  return current.scene_byte & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
const refreshSurface = new NativeCallback(() => {
  event('global-limits');
  event('refresh-surface');
}, 'void', [], 'mscdecl');
const loadPalette = new NativeCallback((resource, restart) => {
  event('palette:' + hex32(current.state_mode & 0xff) + ':' +
        hex32(restart & 0xff));
}, 'void', ['uint', 'uint'], 'mscdecl');
const drawMenuBar = new NativeCallback((left, top, right, bottom, style,
                                        variant, resource, text, flag) => {
  event('menu:' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
        ':' + hex32(bottom) + ':' + hex32(style) + ':' + hex32(variant) +
        ':' + hex32(resource) + ':' + objectId(ptr(text)) + ':' +
        hex32(flag));
}, 'void', ['int', 'int', 'int', 'int', 'int', 'int', 'int',
            'pointer', 'int'], 'mscdecl');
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
        hex32(rect.add(4).readU32()) + ':' +
        hex32(rect.add(8).readU32()) + ':' +
        hex32(rect.add(12).readU32()) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + objectId(ptr(text)) + ':' + hex32(first) +
        ':' + hex32(second) + ':' + hex32(third));
}, 'void', ['pointer', 'uint', 'uint', 'pointer', 'int', 'int', 'int'],
   'mscdecl');
const restorePalette = new NativeCallback(() => {
  event('restore-palette');
}, 'void', [], 'mscdecl');
const setSessionMode = new NativeCallback((object, _value) => {
  event('session-mode:' + hex32(stateBuffer.readU8()));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const setGlobalLimits = new NativeCallback(() => {
  event('global-limits');
}, 'void', [], 'mscdecl');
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
  event('bitmap:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
        ':' + hex32(height));
}, 'void', ['uint', 'uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const getClientRect = new NativeCallback((_window, rectangle) => {
  writeRect(ptr(rectangle));
  event('client-rect');
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const initializeHexMap = new NativeCallback(() => {
  event('hex-map');
}, 'void', ['pointer'], 'mscdecl');
const resetAction = new NativeCallback(() => {
  event('reset-action');
}, 'void', ['pointer'], 'mscdecl');
const fillBytes = new NativeCallback((_data, size, value) => {
  event('fill:' + hex32(size) + ':' + hex32(value));
}, 'void', ['pointer', 'uint', 'uchar'], 'mscdecl');
const initializeUnit = new NativeCallback((record, index) => {
  event('init-unit:' + hex32(recordIndex(record)) + ':' +
        hex32(index & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitMapThread = new NativeCallback(() => {
  event('wait-map-thread');
}, 'void', ['pointer'], 'mscdecl');
const setDeadline = new NativeCallback((_object, value) => {
  event('deadline:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitTiming = new NativeCallback(() => {
  event('wait-timing');
}, 'void', [], 'mscdecl');
const fadePalette = new NativeCallback(() => {
  event('fade-palette');
}, 'void', [], 'mscdecl');
const initializeCamera = new NativeCallback((_object, left, top, right,
                                               bottom) => {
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
}, 'void', [], 'mscdecl');
const writeMapFlags = new NativeCallback(value => {
  event('map-flags:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  event('map-flags:' + hex32(0));
  event('retain-frame');
}, 'void', [], 'mscdecl');
const enableGameMenu = new NativeCallback(value => {
  event('menu-enable:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const buildUnits = new NativeCallback(() => {
  event('build-units');
}, 'void', ['pointer'], 'mscdecl');
const clearUnitMask = new NativeCallback((record, mask) => {
  event('clear-unit:' + hex32(recordIndex(record)) + ':' + hex32(mask));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const clearConfigurationMask = new NativeCallback((record, mask) => {
  event('clear-config:' + hex32(recordIndex(record)) + ':' + hex32(mask));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const readConfiguration = new NativeCallback(record => {
  const index = recordIndex(record);
  event('config:' + hex32(index));
  return index < (current.configured_count >>> 0) ? 1 : 0;
}, 'uchar', ['pointer'], 'mscdecl');
const readCondition = new NativeCallback(record => {
  const index = recordIndex(record);
  event('condition:' + hex32(index));
  return index < (current.zero_condition_count >>> 0) ? 0 : 1;
}, 'uchar', ['pointer'], 'mscdecl');
const storeCondition = new NativeCallback((record, value) => {
  event('store-condition:' + hex32(recordIndex(record)) + ':' +
        hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const prepareMovementImage = new NativeCallback(record => {
  event('prepare-image:' + hex32(recordIndex(record)));
}, 'void', ['pointer'], 'mscdecl');
const selectName = new NativeCallback((_state, output, selector) => {
  ptr(output).writeU16(current.selected_name & 0xffff);
  event('select-name:' + hex32(selector));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const setOrigin = new NativeCallback((_map, x, y) => {
  event('origin:' + hex32(x & 0xff) + ':' + hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const copyMapWords = new NativeCallback(() => {
  event('copy-map');
}, 'void', ['pointer'], 'mscdecl');
const refreshMap = new NativeCallback(() => {
  event('refresh-map');
}, 'void', ['pointer'], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  event('release-frame');
  event('sound-close');
}, 'void', [], 'mscdecl');
const closeSound = new NativeCallback(() => {
  event('sound-close');
}, 'void', ['pointer'], 'mscdecl');
const updateWindow = new NativeCallback(window => {
  event('update-window:' + hex32(window));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const drainRenderer = new NativeCallback(() => {
  event('drain');
}, 'void', [], 'mscdecl');
const readMapLeft = new NativeCallback(() => {
  event('map-left');
  return current.map_left >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const storeMapLeft = new NativeCallback((_object, value) => {
  event('store-left:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const readMapTop = new NativeCallback(() => {
  event('map-top');
  return current.map_top >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const storeMapTop = new NativeCallback((_object, value) => {
  event('store-top:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const destroyAction = new NativeCallback(() => {
  event('destroy-action');
}, 'void', ['pointer'], 'mscdecl');

for (const [va, callback, stackCount] of [
  [0x004032b0, clearAction, 0],
  [0x00474619, initializeSound, 0],
  [0x004746ca, setSoundMode, 1],
  [0x00460b9e, hideSessionWindow, 0],
  [0x0042c410, setStatusMode, 1],
  [0x0044f900, readSceneByte, 0],
  [0x0041fb35, openLogo, 1],
  [0x0047fa40, resourceData, 3],
  [0x0041fc89, decodeLogo, 2],
  [0x004192c5, closeLogo, 0],
  [0x0040ed36, setTextState, 1],
  [0x0040ec84, setTextColor, 1],
  [0x0044c2e3, setSessionMode, 1],
  [0x0044c188, initializeHexMap, 0],
  [0x00455fdf, resetAction, 0],
  [0x00442613, initializeUnit, 1],
  [0x0044c36b, waitMapThread, 0],
  [0x00403340, setDeadline, 1],
  [0x00451ab5, initializeCamera, 4],
  [0x0042a910, readStatusWord, 0],
  [0x0044cc85, buildUnits, 0],
  [0x00406690, clearUnitMask, 1],
  [0x00418da0, clearConfigurationMask, 1],
  [0x00418c90, readConfiguration, 0],
  [0x0043fc1a, readCondition, 0],
  [0x00442669, storeCondition, 1],
  [0x0043fe2c, prepareMovementImage, 0],
  [0x0044c38b, selectName, 2],
  [0x0045503f, setOrigin, 2],
  [0x00455719, copyMapWords, 0],
  [0x00453b13, refreshMap, 0],
  [0x00455e44, readMapLeft, 0],
  [0x00455ea3, storeMapLeft, 1],
  [0x00455e6b, readMapTop, 0],
  [0x00455eca, storeMapTop, 1],
  [0x004032d0, destroyAction, 0],
]) installThis(va, callback, stackCount);


for (const [va, callback] of [
  [0x00449de6, toggleStatus],
  [0x0042b81b, updateCursor],
  [0x00479bd9, closeDialog],
  [0x0047d340, refreshSurface],
  [0x0041e050, loadPalette],
  [0x0047e09b, drawBitmap],
  [0x0041ecf8, drawMenuBar],
  [0x0041e9b4, drawSplash],
  [0x0041e405, restorePalette],
  [0x0047fd13, fillBytes],
  [0x0042c4e0, waitTiming],
  [0x0041e5c2, fadePalette],
  [0x0047bb9f, restoreWindow],
  [0x0047bc6b, maximizeWindow],
  [0x0041e5db, retainFrame],
  [0x004759bc, enableGameMenu],
  [0x0041e5f6, releaseFrame],
  [0x0042c557, drainRenderer],
]) Interceptor.replace(address(va), callback);
replaceImport('IsWindowVisible', isWindowVisible);
replaceImport('GetClientRect', getClientRect);
replaceImport('UpdateWindow', updateWindow);

function initializeSession(state) {
  const code = Memory.alloc(13, 'rwx');
  const functionValue = address(0x0044d427).toUInt32();
  const stateValue = state.toUInt32();
  const instructions = [0xb9,
    stateValue & 0xff, (stateValue >>> 8) & 0xff,
    (stateValue >>> 16) & 0xff, (stateValue >>> 24) & 0xff,
    0xb8,
    functionValue & 0xff, (functionValue >>> 8) & 0xff,
    (functionValue >>> 16) & 0xff, (functionValue >>> 24) & 0xff,
    0xff, 0xd0, 0xc3];
  Memory.patchCode(code, 13, cursor => {
    cursor.writeByteArray(instructions);
  });
  const invoke = new NativeFunction(code, 'void', [], 'mscdecl');
  invoke();
}
Memory.patchCode(address(0x00474652), 1,
                 cursor => cursor.writeU8(0xc3));
Memory.patchCode(address(0x00449e52), 1,
                 cursor => cursor.writeU8(0xc3));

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
  soundReceiverCalls = 0;
  const state = Memory.alloc(0x600);
  stateBuffer = state;
  stateGuard.writePointer(state);
  state.writeByteArray(new Array(0x600).fill(0xa5));
  state.writeU8(vector.state_mode & 0xff);
  state.add(1).writeU8(vector.state_flag & 0xff);
  state.add(8).writeU32(vector.state_dword >>> 0);
  state.add(0x4fc).writeU32(vector.state_fc >>> 0);
  state.add(0x500).writeU32(vector.state_500 >>> 0);
  state.add(0x51c).writeU32(vector.state_51c >>> 0);
  address(0x00496e21).writeU8(vector.preset11 & 0xff);
  address(0x00496e22).writeU8(vector.preset4 & 0xff);
  address(0x004b5ff0).writePointer(ptr(vector.session_window >>> 0));
  address(0x004b6a68).writePointer(ptr(vector.game_window >>> 0));
  try {
    initializeSession(state);
  } catch (error) {
    send({trace: 'failure-events:' + vector.name + '=' + events});
    throw error;
  }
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
