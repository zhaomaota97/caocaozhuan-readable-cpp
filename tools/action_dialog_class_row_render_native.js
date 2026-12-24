try {
const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
const nameStorage = [];
let current = null;
var events = '';
let object = null;
let row = null;
let selectCalls = 0;
let styleColumn = 0;
let widthColumn = 0;
let columnIndex = 0;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function bytesHex(pointer, limit) {
  let result = '';
  for (let index = 0; index < limit; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function copyOutput(output, text) {
  const target = ptr(output);
  for (let index = 0; index < text.length; index += 1)
    target.add(index).writeU8(text.charCodeAt(index) & 0xff);
  target.add(text.length).writeU8(0);
  return text.length;
}
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1)
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  return hash >>> 0;
}
function fnv1aText(text) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < text.length; index += 1)
    hash = Math.imul((hash ^ (text.charCodeAt(index) & 0xff)) >>> 0,
                     0x01000193) >>> 0;
  return hash >>> 0;
}
for (let index = 0; index < 256; index += 1)
  nameStorage.push(Memory.allocUtf8String(
      'unit-' + index.toString(16).padStart(2, '0')));
const nameTable = address(0x48bdb0);
Memory.protect(nameTable, 256 * 4, 'rw-');
for (let index = 0; index < 256; index += 1)
  nameTable.add(index * 4).writePointer(nameStorage[index]);

const resolveIdentity = new NativeCallback((_object, actionIndex) => {
  event('resolve=' + hex32(actionIndex) + ':' + hex32(current.identity));
  return current.identity >>> 0;
}, 'uint', ['pointer', 'int'], 'thiscall');
const prepareRow = new NativeCallback((_object, relativeRow) => {
  event('prepare=' + hex32(u32(relativeRow) - u32(row)));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x1019) {
    const state = ptr(lparam);
    const oldFirst = state.readU32();
    const oldSecond = styleColumn === 0 ? 0 : state.add(4).readU32();
    const next = (current.style_base +
        Math.imul(styleColumn, current.style_step | 0)) >>> 0;
    styleColumn += 1;
    state.add(4).writeU32(next);
    event('style=' + hex32(styleColumn - 1) + ':' + hex32(oldFirst) + ':' +
          hex32(oldSecond) + ':' + hex32(next));
    return 0;
  }
  if (message === 0x101d) {
    const value = (current.width_base +
        Math.imul(widthColumn, current.width_step | 0)) >>> 0;
    event('width=' + hex32(widthColumn) + ':' + hex32(value));
    widthColumn += 1;
    return value | 0;
  }
  if (message === 0x1002) {
    event('image-list=' + hex32(window) + ':' + hex32(wparam));
    return current.image_list | 0;
  }
  event('send=' + hex32(message) + ':' + hex32(wparam));
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const formatName = new NativeCallback((output, _format, name) => {
  const source = bytesHex(ptr(name), 16);
  const count = copyOutput(output, ptr(name).readUtf8String());
  event('format-name=' + source + ':' + bytesHex(ptr(output), 16));
  return count;
}, 'int', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const firstMarker = new NativeCallback(identity => {
  const result = current.marker_bits & 1;
  event('marker-first=' + hex32(identity & 0xff) + ':' + hex32(result));
  return result >>> 0;
}, 'uint', ['uchar'], 'mscdecl');
const editableMarker = new NativeCallback(identity => {
  const result = (current.marker_bits >>> 1) & 1;
  event('marker-editable=' + hex32(identity & 0xff) + ':' + hex32(result));
  return result >>> 0;
}, 'uint', ['uchar'], 'mscdecl');
const selectionMarker = new NativeCallback(identity => {
  const result = (current.marker_bits >>> 2) & 1;
  event('marker-selection=' + hex32(identity & 0xff) + ':' + hex32(result));
  return result >>> 0;
}, 'uint', ['uchar'], 'mscdecl');
const secondMarker = new NativeCallback(identity => {
  const result = (current.marker_bits >>> 3) & 1;
  event('marker-second=' + hex32(identity & 0xff) + ':' + hex32(result));
  return result >>> 0;
}, 'uint', ['uchar'], 'mscdecl');
const markerIndex = new NativeCallback(record => {
  const recordAddress = u32(record);
  const result = (current.marker_index_base + ((recordAddress >>> 8) & 3)) & 0xff;
  event('marker-index=' + hex32(recordAddress) + ':' + hex32(result));
  return result;
}, 'uchar', ['pointer'], 'thiscall');
const markerImageList = new NativeCallback(holder => {
  event('marker-list=' + hex32(holder) + ':' +
        hex32(current.marker_image_list));
  return ptr(current.marker_image_list >>> 0);
}, 'pointer', ['pointer'], 'thiscall');
const imageListDraw = new NativeCallback((imageList, index, deviceContext,
    x, y, flags) => {
  event('draw=' + hex32(imageList) + ':' + hex32(index) + ':' +
        hex32(deviceContext) + ':' + hex32(x) + ':' + hex32(y) + ':' +
        hex32(flags));
  return 1;
}, 'int', ['pointer', 'int', 'pointer', 'int', 'int', 'uint'], 'stdcall');
const columnText = new NativeCallback((_object, output, tableValue, identity) => {
  columnIndex += 1;
  const text = 'c' + columnIndex + ':' +
      tableValue.toString(16).padStart(2, '0') + ':' +
      identity.toString(16).padStart(2, '0');
  copyOutput(output, text);
  event('column=' + hex32(columnIndex) + ':' + hex32(tableValue) + ':' +
        hex32(identity) + ':' + bytesHex(ptr(output), 16));
  return current.column_color >>> 0;
}, 'uint', ['pointer', 'pointer', 'uchar', 'uchar'], 'thiscall');
const setTextColor = new NativeCallback((deviceContext, color) => {
  event('color=' + hex32(deviceContext) + ':' + hex32(color) + ':' +
        hex32(current.set_color_return));
  return current.set_color_return | 0;
}, 'uint', ['pointer', 'uint'], 'stdcall');
const getDeviceCaps = new NativeCallback((deviceContext, capsIndex) => {
  event('caps=' + hex32(deviceContext) + ':' + hex32(capsIndex));
  return current.dpi | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const mulDiv = new NativeCallback((number, numerator, denominator) => {
  const result = current.font_scale | 0;
  event('muldiv=' + hex32(number) + ':' + hex32(numerator) + ':' +
        hex32(denominator) + ':' + hex32(result));
  return result;
}, 'int', ['int', 'int', 'int'], 'stdcall');
const createFont = new NativeCallback((height, width, escapement,
    orientation, weight, italic, underline, strikeOut, characterSet,
    outputPrecision, clipPrecision, quality, pitchAndFamily, faceName) => {
  event('font=' + [height, width, escapement, orientation, weight, italic,
      underline, strikeOut, characterSet, outputPrecision, clipPrecision,
      quality, pitchAndFamily].map(hex32).join(':') + ':' +
      bytesHex(ptr(faceName), 16));
  return ptr(current.font_handle >>> 0);
}, 'pointer', ['int', 'int', 'int', 'int', 'int', 'uint', 'uint', 'uint',
    'uint', 'uint', 'uint', 'uint', 'uint', 'pointer'], 'stdcall');
const selectObject = new NativeCallback((deviceContext, gdiObject) => {
  const result = selectCalls++ === 0
      ? current.old_font >>> 0
      : (current.selection_base + selectCalls) >>> 0;
  event('select=' + hex32(deviceContext) + ':' + hex32(gdiObject) + ':' +
        hex32(result));
  return ptr(result);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const deleteObject = new NativeCallback(gdiObject => {
  event('delete=' + hex32(gdiObject));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const drawText = new NativeCallback((_object, relativeRow, text, rectangle,
    flags) => {
  const rect = ptr(rectangle);
  event('text=' + hex32(u32(relativeRow) - u32(row)) + ':' +
        bytesHex(ptr(text), 16) + ':' + hex32(rect.readS32()) + ':' +
        hex32(rect.add(4).readS32()) + ':' + hex32(rect.add(8).readS32()) +
        ':' + hex32(rect.add(12).readS32()) + ':' + hex32(flags));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'], 'thiscall');
keepAlive.push(resolveIdentity, prepareRow, sendMessage, formatName, firstMarker,
    editableMarker, selectionMarker, secondMarker, markerIndex,
    markerImageList, imageListDraw, columnText, setTextColor, getDeviceCaps,
    mulDiv, createFont, selectObject, deleteObject, drawText);
for (const [rva, callback] of [
  [0x463f9c, resolveIdentity], [0x420ab6, firstMarker],
  [0x420b17, editableMarker], [0x420b98, selectionMarker],
  [0x420b42, secondMarker], [0x41c330, markerIndex],
  [0x45f670, markerImageList], [0x464d62, drawText],
]) Interceptor.replace(address(rva), callback);
function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
replaceImport('SendMessageA', sendMessage);
replaceImport('ImageList_Draw', imageListDraw);
replaceImport('SetTextColor', setTextColor);
replaceImport('GetDeviceCaps', getDeviceCaps);
replaceImport('MulDiv', mulDiv);
replaceImport('CreateFontA', createFont);
replaceImport('SelectObject', selectObject);
replaceImport('DeleteObject', deleteObject);
replaceImport('wsprintfA', formatName);
const renderRow = new NativeFunction(
    address(0x46c7a0), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(renderRow);
function snapshot(vector) {
  current = vector;
  events = '';
  selectCalls = 0;
  styleColumn = 0;
  widthColumn = 0;
  columnIndex = 0;
  object = Memory.alloc(0x40);
  row = Memory.alloc(0x30);
  const vtable = Memory.alloc(0x60);
  const columnTable = Memory.alloc(0x40);
  for (let index = 0; index < 0x40; index += 1)
    object.add(index).writeU8(0xa5);
  for (let index = 0; index < 0x30; index += 1)
    row.add(index).writeU8(0xa5);
  for (let index = 0; index < 0x60; index += 1)
    vtable.add(index).writeU8(0);
  for (let index = 0; index < 0x40; index += 1)
    columnTable.add(index).writeU8((index * 17 + 3) & 0xff);
  vtable.add(0x18).writePointer(prepareRow);
  vtable.add(0x58).writePointer(columnText);
  object.writePointer(vtable);
  object.add(0x10).writePointer(ptr(vector.window >>> 0));
  object.add(0x14).writeU8(vector.columns & 0xff);
  object.add(0x18).writePointer(columnTable);
  row.add(0x08).writeU32(vector.action_index >>> 0);
  row.add(0x18).writePointer(ptr(vector.device_context >>> 0));
  row.add(0x1c).writeS32(vector.left | 0);
  row.add(0x20).writeS32(vector.top | 0);
  row.add(0x24).writeS32(vector.right | 0);
  row.add(0x28).writeS32(vector.bottom | 0);
  renderRow(object, row);
  return 'name=' + vector.name + ' events=' + hex32(fnv1aText(events)) +
      ' state=' + hex32(fnv1a(row, 0x30));
}
send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: (error.stack || String(error)) + ' events=' +
      (typeof events === 'undefined' ? '<uninitialized>' : events)});
}
