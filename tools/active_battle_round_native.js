const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let remainingActive = 0;
let occupantCalls = 0;
let cursorReads = 0;
let coordinates = null;
let currentState = null;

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

function makeThiscallEntry(target, argumentCount) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d,
                0xc2, argumentCount * 4, 0];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(7).writePointer(target);
  keepAlive.push(stub);
  return stub;
}

function preferredVa(pointer) {
  return ((pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0);
}

function recordIndex(pointer) {
  const va = preferredVa(pointer);
  const base = 0x4b2c50;
  const stride = 0x24;
  if (va < base || va >= base + 0x73 * stride ||
      (va - base) % stride !== 0) return 0xff;
  return ((va - base) / stride) >>> 0;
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
  for (let descriptor = moduleBase.add(importRva);;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0;; index += 1) {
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

const initializeName = new NativeCallback(
    () => { event('init'); }, 'void', ['pointer'], 'mscdecl');
const pumpWindowMessage = new NativeCallback(
    () => { event('pump'); }, 'void', [], 'mscdecl');
const refreshCursorFields = new NativeCallback(
    () => { event('cursor-refresh'); }, 'void', ['pointer'], 'mscdecl');
const updateMapInteraction = new NativeCallback(
    () => { event('interaction'); return current.interaction; },
    'uint', ['pointer'], 'mscdecl');
const waitTimingReady = new NativeCallback(
    () => { event('wait'); return current.wait_ready & 0xff; },
    'uchar', [], 'mscdecl');
const startTimingDelay = new NativeCallback(value => {
  event('delay:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const advanceRecordState = new NativeCallback(
    () => { event('advance-record'); }, 'void', ['pointer'], 'mscdecl');
const refreshMapRegion = new NativeCallback(
    () => { event('refresh-region'); }, 'void', ['pointer'], 'mscdecl');
const updateMapCursorPosition = new NativeCallback(() => {
  event('read-cursor');
  return coordinates;
}, 'pointer', ['pointer'], 'mscdecl');
const readMapRefreshFlag = new NativeCallback(
    () => { event('map-refresh'); return current.map_refresh; },
    'uint', ['pointer'], 'mscdecl');
const refreshMapState = new NativeCallback(
    () => { event('refresh-state'); }, 'void', ['pointer'], 'mscdecl');
const readConfiguration = new NativeCallback(record => {
  const index = recordIndex(record);
  event('config:' + hex32(index));
  return index < remainingActive ? 2 : 0;
}, 'uchar', ['pointer'], 'mscdecl');
const readObjectByte = new NativeCallback(object => {
  if (preferredVa(object) === 0x4b3d08) {
    send({trace: 'map-ui:' + hex32(current.map_ui_byte)});
    event('map-ui');
    return current.map_ui_byte & 0xff;
  }
  return ptr(object).add(1).readU8();
}, 'uchar', ['pointer'], 'mscdecl');
const readActionGate = new NativeCallback(() => {
  return current.action_gate & 0xff;
}, 'uchar', [], 'mscdecl');
const readGameWindow = new NativeCallback(() => {
  return current.game_window;
}, 'uint', [], 'mscdecl');
const resetUnitAction = new NativeCallback(record => {
  event('reset:' + hex32(recordIndex(record)));
}, 'void', ['pointer'], 'mscdecl');
const readRecordIdentity = new NativeCallback(record => {
  const index = recordIndex(record);
  event('identity:' + hex32(index));
  return (0x10000000 + index) >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const selectConfiguredUnitName = new NativeCallback((_state, name, mode) => {
  const output = ptr(name);
  send({trace: 'select-name-ptr:' + hex32(preferredVa(output))});
  output.writeU8(current.cursor_x & 0xff);
  output.add(1).writeU8(current.cursor_y & 0xff);
  event('select-name:' + hex32(mode));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const setMapOrigin = new NativeCallback((_map, x, y) => {
  send({trace: 'origin-args:' + hex32(x) + ':' + hex32(y)});
  event('origin:' + hex32(x & 0xff) + ':' + hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const enableGameMenu = new NativeCallback(value => {
  event('menu:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const updateGameWindowCursor = new NativeCallback(value => {
  event('window-cursor:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const selectActionIdentity = new NativeCallback((_object, identity) => {
  event('select-action:' + hex32(identity));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const stageUnitAction = new NativeCallback((_object, identity) => {
  event('stage-unit:' + hex32(identity));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const selectUnitActionSlot = new NativeCallback((_object, unit) => {
  event('unit-slot:' + hex32(unit));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const readCursorInteraction = new NativeCallback(() => {
  send({trace: 'cursor-start:' + cursorReads});
  event('cursor-code');
  cursorReads += 1;
  if (current.interrupt_after !== 0 && cursorReads >= current.interrupt_after)
    currentState.add(1).writeU8(5);
  return current.cursor_code;
}, 'uint', [], 'mscdecl');
const toggleStatusUi = new NativeCallback(enabled => {
  event('status:' + hex32(enabled));
}, 'void', ['uint'], 'mscdecl');
const playDirectSound = new NativeCallback((_object, sound, restart) => {
  event('sound:' + hex32(sound) + ':' + hex32(restart));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const executeSelectedUnitAction = new NativeCallback(record => {
  event('execute:' + hex32(recordIndex(record)));
  if (current.consume_active !== 0) remainingActive = 0;
  return current.execute_result;
}, 'uint', ['pointer'], 'mscdecl');
const setActiveWindow = new NativeCallback(window => {
  event('active:' + hex32(window));
}, 'void', ['uint'], 'stdcall');
const renderMapUnitHover = new NativeCallback((_map, pointer, flag) => {
  const value = ptr(pointer);
  event('hover:' + hex32(value.readU8()) + ':' +
        hex32(value.add(1).readU8()) + ':' + hex32(flag));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const rotateAvailableUnitSelection = new NativeCallback(() => {
  event('rotate');
  return current.rotate_result;
}, 'uint', [], 'mscdecl');
const writeObjectByte = new NativeCallback((object, value) => {
  send({trace: 'write-object:' + hex32(value) + ':' +
        hex32(preferredVa(ptr(object)))});
  ptr(object).add(1).writeU8(value & 0xff);
  event('write-object:' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const prepareMapOriginMotion = new NativeCallback(
    () => { event('prepare-origin'); }, 'void', ['pointer'], 'mscdecl');
const showRoundAction = new NativeCallback((mode, text) => {
  send({trace: 'dialog:' + hex32(mode) + ':' + hex32(preferredVa(ptr(text)))});
  event('dialog:' + hex32(mode) + ':' + hex32(preferredVa(ptr(text))));
  return current.show_result;
}, 'uint', ['uint', 'pointer'], 'mscdecl');
const cleanupInactiveUnits = new NativeCallback(
    () => { event('cleanup'); }, 'void', [], 'mscdecl');
const pollFixedScene = new NativeCallback(
    () => { event('poll-scene'); }, 'void', ['pointer'], 'mscdecl');
const maskedUnitBits = new NativeCallback((_record, mask) => {
  event('mask:' + hex32(mask));
  return 0;
}, 'int', ['pointer', 'uint'], 'mscdecl');
const recordByte1eHasMask = new NativeCallback((record, mask) => {
  event('record-mask1e:' + hex32(recordIndex(record)) + ':' + hex32(mask));
  return 0;
}, 'int', ['pointer', 'uint'], 'mscdecl');
const readUnitStatus = new NativeCallback(record => {
  const index = recordIndex(record);
  event('status-unit:' + hex32(index));
  return index < remainingActive ? 7 : 0;
}, 'uchar', ['pointer'], 'mscdecl');
const autoSave = new NativeCallback(() => {
  event('auto-save');
}, 'void', [], 'mscdecl');
const isWindowVisible = new NativeCallback(window => {
  event('visible:' + hex32(window));
  return current.window_visible;
}, 'uint', ['uint'], 'stdcall');
const getActiveWindow = new NativeCallback(() => {
  event('active-window');
  return current.active_window;
}, 'uint', [], 'stdcall');
const sendWindowMessage = new NativeCallback((window, message, first, second) => {
  event('message:' + hex32(window) + ':' + hex32(message) + ':' +
        hex32(first) + ':' + hex32(second));
  return 1;
}, 'uint', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
const readOccupiedUnit = new NativeCallback(pointer => {
  const value = ptr(pointer);
  send({trace: 'occupant-start:' + occupantCalls});
  event('tile:' + hex32(value.readU8()) + ':' +
        hex32(value.add(1).readU8()));
  const call = occupantCalls++;
  return call === 0 ? current.first_occupant & 0xff
                    : current.second_occupant & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');

keepAlive.push(initializeName, pumpWindowMessage, refreshCursorFields,
    updateMapInteraction, waitTimingReady, startTimingDelay,
    advanceRecordState, refreshMapRegion, updateMapCursorPosition,
    readMapRefreshFlag, refreshMapState, readConfiguration, readObjectByte,
    readActionGate, readGameWindow, resetUnitAction, readRecordIdentity,
    selectConfiguredUnitName, setMapOrigin, enableGameMenu,
    updateGameWindowCursor, selectActionIdentity, stageUnitAction,
    selectUnitActionSlot, readCursorInteraction, toggleStatusUi, playDirectSound,
    executeSelectedUnitAction, setActiveWindow, renderMapUnitHover,
    rotateAvailableUnitSelection, writeObjectByte, prepareMapOriginMotion,
    showRoundAction, cleanupInactiveUnits, pollFixedScene, maskedUnitBits,
    recordByte1eHasMask, readUnitStatus, autoSave, isWindowVisible,
    getActiveWindow, sendWindowMessage, readOccupiedUnit);

const thiscallReplacements = [
  [0x45f710, makeThiscallWrapper(initializeName, 0, 0)],
  [0x453ea8, makeThiscallWrapper(refreshCursorFields, 0, 0)],
  [0x454709, makeThiscallWrapper(updateMapInteraction, 0, 0)],
  [0x406730, makeThiscallWrapper(advanceRecordState, 0, 0)],
  [0x453b13, makeThiscallWrapper(refreshMapRegion, 0, 0)],
  [0x454003, makeThiscallWrapper(updateMapCursorPosition, 0, 0)],
  [0x453e97, makeThiscallWrapper(readMapRefreshFlag, 0, 0)],
  [0x453e32, makeThiscallWrapper(refreshMapState, 0, 0)],
  [0x418c90, makeThiscallWrapper(readConfiguration, 0, 0)],
  [0x44f9a0, makeThiscallWrapper(readObjectByte, 0, 0)],
  [0x44049e, makeThiscallWrapper(resetUnitAction, 0, 0)],
  [0x45f670, makeThiscallWrapper(readRecordIdentity, 0, 0)],
  [0x44c38b, makeThiscallWrapper(selectConfiguredUnitName, 2, 2)],
  [0x45503f, makeThiscallWrapper(setMapOrigin, 2, 2)],
  [0x479795, makeThiscallWrapper(selectActionIdentity, 1, 0)],
  [0x45f650, makeThiscallWrapper(stageUnitAction, 1, 1)],
  [0x45b5fe, makeThiscallWrapper(selectUnitActionSlot, 1, 1)],
  [0x47467a, makeThiscallWrapper(playDirectSound, 2, 2)],
  [0x43dde3, makeThiscallWrapper(executeSelectedUnitAction, 0, 0)],
  [0x45576d, makeThiscallWrapper(renderMapUnitHover, 2, 2)],
  [0x40be20, makeThiscallWrapper(writeObjectByte, 1, 1)],
  [0x45461c, makeThiscallWrapper(prepareMapOriginMotion, 0, 0)],
  [0x44c601, makeThiscallWrapper(pollFixedScene, 0, 0)],
  [0x425af0, makeThiscallWrapper(maskedUnitBits, 1, 1)],
  [0x4066e0, makeThiscallWrapper(recordByte1eHasMask, 1, 1)],
  [0x425ad0, makeThiscallWrapper(readUnitStatus, 0, 0)],
];
for (const [rva, replacement] of thiscallReplacements)
  Interceptor.replace(address(rva), replacement);

const cdeclReplacements = [
  [0x47eac4, makeCdeclWrapper(pumpWindowMessage, 0)],
  [0x42f7f0, makeCdeclWrapper(waitTimingReady, 0)],
  [0x42c4cb, makeCdeclWrapper(startTimingDelay, 1)],
  [0x435884, makeCdeclWrapper(readOccupiedUnit, 1)],
  [0x4759bc, makeCdeclWrapper(enableGameMenu, 1)],
  [0x42b81b, makeCdeclWrapper(updateGameWindowCursor, 1)],
  [0x42c56b, makeCdeclWrapper(readCursorInteraction, 0)],
  [0x449de6, makeCdeclWrapper(toggleStatusUi, 1)],
  [0x44e706, makeCdeclWrapper(rotateAvailableUnitSelection, 0)],
  [0x42f699, makeCdeclWrapper(showRoundAction, 2)],
  [0x44cc03, makeCdeclWrapper(cleanupInactiveUnits, 0)],
];
for (const [rva, replacement] of cdeclReplacements)
  Interceptor.replace(address(rva), replacement);

function replaceImport(rva, callback) {
  const slot = moduleBase.add(rva - 0x400000);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
replaceImport(0x4862c8, isWindowVisible);
replaceImport(0x486260, getActiveWindow);
replaceImport(0x4862cc, setActiveWindow);
replaceImport(0x4862f4, sendWindowMessage);

const autoSaveStubCode = [
  0x74, 0x0c,
  0x60,
  0xb8, 0, 0, 0, 0,
  0xff, 0xd0,
  0x61,
  0xc9,
  0xc3,
  0x90, 0x90,
  0xb8, 0, 0, 0, 0,
  0xff, 0xe0,
];
const autoSaveStub = Memory.alloc(autoSaveStubCode.length);
Memory.patchCode(autoSaveStub, autoSaveStubCode.length, cursor => {
  cursor.writeByteArray(autoSaveStubCode);
});
autoSaveStub.add(4).writePointer(autoSave);
autoSaveStub.add(16).writePointer(address(0x44e1d3));
keepAlive.push(autoSaveStub);
const autoSaveSlot = moduleBase.add(0x4cd014 - 0x400000);
Memory.protect(autoSaveSlot, Process.pointerSize, 'rw-');
autoSaveSlot.writePointer(autoSaveStub);

muteAudio();
Interceptor.flush();

const executeRoundStub = makeThiscallEntry(address(0x44e0d9), 1);
const executeRound = new NativeFunction(
    executeRoundStub, 'void', ['pointer'], 'stdcall');
keepAlive.push(executeRound);

function fnv1aBytes(bytes) {
  let hash = 0x811c9dc5;
  for (const byte of bytes) {
    hash ^= byte;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function snapshot(vector) {
  current = vector;
  events = '';
  remainingActive = u32(vector.active_count);
  occupantCalls = 0;
  cursorReads = 0;
  coordinates = Memory.alloc(2);
  coordinates.writeByteArray([vector.cursor_x & 0xff, vector.cursor_y & 0xff]);
  const state = Memory.alloc(0x524);
  state.writeByteArray(new Uint8Array(0x524).fill(0xa5));
  state.add(1).writeU8(vector.state_flag & 0xff);
  state.add(5).writeU8(vector.state_byte5 & 0xff);
  state.add(0x500).writeU32(u32(vector.state_word));
  moduleBase.add(0x4b4234 - 0x400000).writeU8(vector.action_gate & 0xff);
  moduleBase.add(0x4b7508 - 0x400000).writeU32(u32(vector.game_window));
  moduleBase.add(0x4b6a68 - 0x400000).writeU32(u32(vector.game_window));
  currentState = state;
  executeRound(state);
  const eventBytes = Array.from({length: events.length},
                                (_, index) => events.charCodeAt(index));
  return 'name=' + vector.name + ' events=' + hex32(fnv1aBytes(eventBytes)) +
      ' state=' + hex32(fnv1aBytes(new Uint8Array(
          state.readByteArray(0x524))));
}

setTimeout(() => {
  try {
    const rows = [];
    for (const vector of vectors) {
      send({progress: vector.name});
      rows.push(snapshot(vector));
      send({trace: 'case-events:' + vector.name + '=' + events});
    }
    send({done: true, rows});
  } catch (error) {
    send({error: (error.stack || String(error)) + ' events=' + events});
  }
}, 0);
