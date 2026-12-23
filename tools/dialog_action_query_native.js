const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let cursorCalls = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  if (value instanceof NativePointer) return value.toUInt32();
  return value >>> 0;
}
function hex32(value) { return (u32(value) >>> 0).toString(16).padStart(8, '0'); }
function log(name, values) {
  trace += name;
  if (values && values.length) trace += '=';
  for (let index = 0; index < (values || []).length; index += 1) {
    if (index !== 0) trace += ':';
    trace += hex32(values[index]);
  }
  trace += ';';
}
function callback(replacement) { keepAlive.push(replacement); return replacement; }
function replace(va, replacement) {
  Interceptor.replace(address(va), callback(replacement));
}
function fakeBuffer(offset) {
  return ptr((0x10000000 + u32(offset)) >>> 0);
}

const mapWidth = new NativeCallback(_self => {
  log('mw', [u32(_self)]);
  return current.map_width;
}, 'uint', ['pointer'], 'thiscall');
const mapHeight = new NativeCallback(_self => {
  log('mh', [u32(_self)]);
  return current.map_height;
}, 'uint', ['pointer'], 'thiscall');
const drain = new NativeCallback(() => log('drain'), 'void', [], 'mscdecl');
const textState = new NativeCallback((_self, value) => {
  log('state', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const textTail = new NativeCallback((_self, value) => {
  log('tail', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const retain = new NativeCallback(() => log('retain'), 'void', [], 'mscdecl');
const windowDraw = new NativeCallback(
    (_self, x, y, width, height, style) => {
      log('window', [u32(_self), x, y, width, height, style]);
    }, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const release = new NativeCallback(() => log('release'), 'void', [], 'mscdecl');
const surface = new NativeCallback((state, color, tail) => {
  log('surface', [state, color, tail]);
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const container = new NativeCallback((_self, offset, first, count) => {
  log('container', [u32(_self), offset, first, count]);
  return fakeBuffer(offset);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const recordWidth = new NativeCallback(_record => {
  log('record', [u32(_record)]);
  return current.record_width;
}, 'int', ['pointer'], 'thiscall');
const decode = new NativeCallback((_self, index, output) => {
  log('decode', [u32(_self), index, u32(output)]);
  return 1;
}, 'uint', ['pointer', 'int', 'pointer'], 'thiscall');
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  log('capture', [x, y, width, height, u32(bitmap)]);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const blend = new NativeCallback(
    (width, height, source, mask, output, frame, mode, palette, paletteMode) => {
      log('blend', [width, height, u32(source), u32(mask), u32(output), frame,
                    mode, u32(palette), paletteMode]);
    }, 'void',
    ['int', 'int', 'pointer', 'pointer', 'pointer', 'uchar', 'int', 'pointer',
     'uchar'], 'mscdecl');
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  log('draw', [x, y, width, height, u32(bitmap)]);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const fill = new NativeCallback((x, y, width, height, mode, color) => {
  log('fill', [x, y, width, height, mode, color]);
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint'], 'mscdecl');
const textColor = new NativeCallback((_self, value) => {
  log('color', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const renderText = new NativeCallback((x, y, text, interactive) => {
  log('text', [x, y, text.readU8(), interactive]);
  return current.advance;
}, 'int', ['uint', 'int', 'pointer', 'int'], 'mscdecl');
const clear = new NativeCallback((memory, value, count) => {
  log('clear', [value, count]);
  return memory;
}, 'pointer', ['pointer', 'int', 'uint'], 'mscdecl');
const sendMessage = new NativeCallback((_window, message, _wparam, _lparam) => {
  log('send');
  return 0;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const showCursor = new NativeCallback(_self => {
  log('cursor', [u32(_self)]);
}, 'void', ['pointer'], 'thiscall');
const pump = new NativeCallback(() => log('pump'), 'void', [], 'mscdecl');
const cursorX = new NativeCallback(_self => {
  const center = current.map_width >>> 1;
  const column = signedDiv8((center - 0xd8 + 0x70) | 0);
  const panel = (column << 3) | 0;
  const value = cursorCalls === 0 ? (panel - 1) >>> 0 : (panel + 5) >>> 0;
  log('x', [u32(_self), value]);
  return value;
}, 'uint', ['pointer'], 'thiscall');
const cursorY = new NativeCallback(_self => {
  const windowY = ((current.map_height >>> 1) - 0x30) >>> 0;
  const rowY = (windowY + 0x1e + current.select_row * 0x14 - 1) >>> 0;
  const value = cursorCalls === 0 ? 0x11111111 : (rowY + 3) >>> 0;
  log('y', [u32(_self), value]);
  if (cursorCalls < 2) cursorCalls += 1;
  return value;
}, 'uint', ['pointer'], 'thiscall');
const interaction = new NativeCallback(() => {
  log('interaction');
  return current.interaction;
}, 'uint', [], 'mscdecl');
const transform = new NativeCallback((bytes, width, rows, mode) => {
  log('transform', [u32(bytes), width, rows, mode]);
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const deadline = new NativeCallback((_self, amount) => {
  log('deadline', [amount]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const wait = new NativeCallback(() => log('wait'), 'void', [], 'mscdecl');
const topLayer = new NativeCallback(_self => {
  log('top', [u32(_self)]);
  return current.top_layer;
}, 'uint', ['pointer'], 'thiscall');

function signedDiv8(value) {
  if (value >= 0) return value >> 3;
  return -(((-value) >>> 0) >>> 3);
}

replace(0x455e6b, mapHeight);
replace(0x455e44, mapWidth);
replace(0x42c557, drain);
replace(0x40ed36, textState);
replace(0x40ecbc, textTail);
replace(0x41e5db, retain);
replace(0x4735bb, windowDraw);
replace(0x41e5f6, release);
replace(0x47d1f1, surface);
replace(0x47fa40, container);
replace(0x4075a7, recordWidth);
replace(0x41fc89, decode);
replace(0x47e251, capture);
replace(0x42fd5a, blend);
replace(0x47e09b, draw);
replace(0x41e6a3, fill);
replace(0x40ec84, textColor);
replace(0x42c8b0, renderText);
replace(0x480b30, clear);
replace(0x426066, showCursor);
replace(0x47eac4, pump);
replace(0x425c26, cursorX);
replace(0x425c37, cursorY);
replace(0x42c56b, interaction);
replace(0x42e42b, transform);
replace(0x403340, deadline);
replace(0x42c4e0, wait);
replace(0x473623, topLayer);
Interceptor.replace(address(0x4862f4).readPointer(), callback(sendMessage));
Interceptor.flush();

const query = new NativeFunction(
    address(0x42de12), 'uint', ['pointer', 'int'], 'mscdecl');
keepAlive.push(query);

function snapshot(vector) {
  current = vector;
  trace = '';
  cursorCalls = 0;
  const byteCount = vector.row_count * vector.advance + 1;
  const text = Memory.alloc(byteCount);
  for (let row = 0; row < vector.row_count; ++row) {
    for (let column = 0; column < vector.advance; ++column) {
      text.add(row * vector.advance + column).writeU8(0x41 + row);
    }
  }
  text.add(byteCount - 1).writeU8(0);
  const result = query(text, vector.action_index | 0);
  return 'case=' + vector.name + ' trace=' + trace +
      ' result=' + hex32(result);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name)});
}
