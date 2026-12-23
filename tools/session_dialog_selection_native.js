const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let object = null;
let record = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function receiver(pointer) {
  if (pointer.equals(object)) return 'dialog';
  if (pointer.equals(record)) return 'record';
  return 'other';
}

function muteAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteAudioImports();

const text = Memory.allocUtf8String('AB');
const control = ptr(0x55555555);
const dialogWindow = ptr(0x33333333);
const gridWindow = ptr(0x44444444);
const textRenderer = ptr(0x11111111);
const soundReceiver = ptr(0x22222222);

const renderItem = new NativeCallback((dialog, index) => {
  event('render:' + receiver(dialog) + ':' + hex32(index));
}, 'void', ['pointer', 'uint'], 'thiscall');
const refreshDetails = new NativeCallback(dialog => {
  event('refresh:' + receiver(dialog));
}, 'void', ['pointer'], 'thiscall');
const drawableColumn = new NativeCallback((dialog, index) => {
  event('column:' + receiver(dialog) + ':' + hex32(index));
  return current.drawable_column;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const drawableRow = new NativeCallback((dialog, index) => {
  event('row:' + receiver(dialog) + ':' + hex32(index));
  return current.drawable_row;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const recordText = new NativeCallback(value => {
  event('text:' + receiver(value));
  return text;
}, 'pointer', ['pointer'], 'fastcall');
const stringLength = new NativeCallback(value => {
  event('length:' + value.readUtf8String());
  return current.string_length;
}, 'int', ['pointer'], 'mscdecl');
const selectSurface = new NativeCallback(surface => {
  event('surface:' + hex32(surface));
}, 'void', ['uint'], 'mscdecl');
const textValue = new NativeCallback((renderer, value) => {
  event('text-config:' + receiver(renderer) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'thiscall');
const moveText = new NativeCallback((renderer, x, y) => {
  event('move:' + receiver(renderer) + ':' + hex32(x) + ':' + hex32(y));
}, 'void', ['pointer', 'int', 'int'], 'thiscall');
const drawText = new NativeCallback(() => {
  event('draw:other:AB');
}, 'void', [], 'mscdecl');
const readIndexed = new NativeCallback((dialog, index) => {
  event('read-indexed:' + receiver(dialog) + ':' + hex32(index));
  return current.indexed_value;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const writeIndexed = new NativeCallback((dialog, index, value) => {
  event('write-indexed:' + receiver(dialog) + ':' + hex32(index) + ':' +
        hex32(value));
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const findIndexed = new NativeCallback((dialog, value) => {
  event('find:' + receiver(dialog) + ':' + hex32(value));
  return current.find_index & 0xff;
}, 'uchar', ['pointer', 'uint'], 'thiscall');
const subtract = new NativeCallback((first, second) => {
  event('subtract:' + hex32(first) + ':' + hex32(second));
  return second < first ? (first - second) >>> 0 : 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const playSound = new NativeCallback((receiverValue, sound, reset) => {
  event('sound:' + receiver(receiverValue) + ':' + hex32(sound) + ':' +
        hex32(reset));
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const drawUnit = new NativeCallback((dialog, index) => {
  event('draw-unit:' + receiver(dialog) + ':' + hex32(index));
}, 'void', ['pointer', 'uint'], 'thiscall');
const drawOverlay = new NativeCallback((dialog, index) => {
  event('draw-overlay:' + receiver(dialog) + ':' + hex32(index));
}, 'void', ['pointer', 'uint'], 'thiscall');
const updateStatus = new NativeCallback(dialog => {
  event('status:' + receiver(dialog));
}, 'void', ['pointer'], 'thiscall');
const canGrow = new NativeCallback(dialog => {
  event('can-grow:' + receiver(dialog));
  return current.can_grow;
}, 'uint', ['pointer'], 'thiscall');
const hitTest = new NativeCallback((dialog, x, y) => {
  event('hit:' + receiver(dialog) + ':' + hex32(x) + ':' + hex32(y));
  return current.hit_result & 0xff;
}, 'uchar', ['pointer', 'uint', 'uint'], 'thiscall');
const gridHitTest = new NativeCallback((dialog, x, y) => {
  event('grid-hit:' + receiver(dialog) + ':' + hex32(x) + ':' + hex32(y));
  return current.grid_hit_result & 0xff;
}, 'uchar', ['pointer', 'uint', 'uint'], 'thiscall');
const applyCallback = new NativeCallback((dialog, selection) => {
  event('apply:' + receiver(dialog) + ':' + hex32(selection));
}, 'void', ['pointer', 'uint'], 'thiscall');

keepAlive.push(renderItem, refreshDetails, drawableColumn, drawableRow,
               recordText, stringLength, selectSurface, textValue, moveText,
               drawText, readIndexed, writeIndexed, findIndexed, subtract,
               playSound, drawUnit, drawOverlay, updateStatus, canGrow,
               hitTest, gridHitTest, applyCallback);

for (const [rva, callback] of [
  [0x45ce6d, renderItem], [0x45c697, refreshDetails],
  [0x45d3a2, drawableColumn], [0x45d3cc, drawableRow],
  [0x407757, recordText], [0x47fc5a, stringLength],
  [0x47cae3, selectSurface], [0x40ed36, textValue],
  [0x40ed0a, textValue], [0x40ec84, textValue],
  [0x40ecf4, textValue], [0x40ecbc, textValue],
  [0x40ebd7, moveText], [0x40faa0, drawText],
  [0x45f7f0, readIndexed], [0x45f810, writeIndexed],
  [0x45d305, findIndexed], [0x47fa9e, subtract],
  [0x47467a, playSound], [0x45cca0, drawUnit],
  [0x45cd34, drawOverlay], [0x45daa5, updateStatus],
  [0x45c0ee, canGrow], [0x45c614, hitTest],
  [0x45c57a, gridHitTest],
]) {
  Interceptor.replace(address(rva), callback);
}

const getCursorPosition = new NativeCallback(point => {
  event('cursor');
  point.writeS32(current.cursor_x);
  point.add(4).writeS32(current.cursor_y);
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getWindowRectangle = new NativeCallback((window, rectangle) => {
  event('rect:' + receiver(window));
  rectangle.writeS32(current.rectangle_left);
  rectangle.add(4).writeS32(current.rectangle_top);
  rectangle.add(8).writeS32(current.rectangle_right);
  rectangle.add(12).writeS32(current.rectangle_bottom);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const screenToClient = new NativeCallback((window, point) => {
  event('screen-to-client:' + receiver(window) + ':' +
        hex32(point.readS32()) + ':' + hex32(point.add(4).readS32()));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getDialogItem = new NativeCallback((window, item) => {
  event('item:' + receiver(window) + ':' + hex32(item));
  return control;
}, 'pointer', ['pointer', 'int'], 'stdcall');
const enableWindow = new NativeCallback((window, enabled) => {
  event('enable:' + receiver(window) + ':' + hex32(enabled));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

keepAlive.push(getCursorPosition, getWindowRectangle, screenToClient,
               getDialogItem, enableWindow);
for (const [rva, callback] of [
  [0x486268, getCursorPosition], [0x486398, getWindowRectangle],
  [0x486264, screenToClient], [0x4862dc, getDialogItem],
  [0x4862e8, enableWindow],
]) {
  address(rva).writePointer(callback);
}

Interceptor.flush();

const applySelection = new NativeFunction(
    address(0x45cae9), 'void', ['pointer', 'uint'], 'thiscall');
const toggleSelection = new NativeFunction(
    address(0x45d85d), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(applySelection, toggleSelection);

function makeState(vector) {
  current = vector;
  events = '';
  object = Memory.alloc(0x300);
  record = Memory.alloc(0x40);
  const table = Memory.alloc(256 * 4);
  object.writeByteArray(new Array(0x300).fill(u32(vector.object_seed) & 0xff));
  record.writeByteArray(
      new Array(0x40).fill((u32(vector.object_seed) ^ 0x5a) & 0xff));
  for (let index = 0; index < 256; index += 1)
    table.add(index * 4).writePointer(record);
  object.writePointer(table);
  object.add(0x08).writeU32(u32(vector.prior_selection) & 0xff);
  object.add(0x108).writeU32(vector.selected_count);
  object.add(0x10c).writeU32(vector.maximum_count);
  object.add(0x110).writeU32(vector.item_limit);
  object.add(0x88).writePointer(dialogWindow);
  for (let index = 0; index < 16; index += 1)
    object.add(0x28 + index).writeU8(
        (u32(vector.array_seed) + index) & 0xff);
}

function snapshot(vector) {
  makeState(vector);
  if (vector.function === 'apply')
    applySelection(object, u32(vector.selection));
  else
    toggleSelection(object, u32(vector.selection));
  const items = Array.from(
      new Uint8Array(object.add(0x28).readByteArray(16)),
      byte => byte.toString(16).padStart(2, '0')).join('');
  return 'name=' + vector.name + ' function=' + vector.function +
      ' selection=' + hex32(object.add(0x08).readU32()) +
      ' count=' + hex32(object.add(0x108).readU32()) +
      ' items=' + items + ' events=' + events;
}

try {
  const rows = {};
  for (const vector of vectors.filter(value => value.function === 'apply'))
    rows[vector.name] = snapshot(vector);
  Interceptor.replace(address(0x45cae9), applyCallback);
  Interceptor.flush();
  for (const vector of vectors.filter(value => value.function === 'toggle'))
    rows[vector.name] = snapshot(vector);
  send({done: true, rows: vectors.map(vector => rows[vector.name])});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
