const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
const portrait = Memory.alloc(0x40);
const bitmap = Memory.alloc(0x40);
const copyText = Memory.alloc(0x40);
const classText = Memory.alloc(0x40);
const unavailableText = Memory.alloc(0x40);
const object = Memory.alloc(0x208);
const records = Memory.alloc(0x100 * 4);
const units = Memory.alloc(0x100 * 0x40);
let current = null;
let events = '';
let score500Calls = 0;
let score250Calls = 0;
let levelCalls = 0;
let statCalls = [0, 0, 0, 0, 0];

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
function writeBytes(pointer, bytes) {
  const pageSize = 0x1000;
  const page = pointer.and(ptr(pageSize - 1).not());
  Memory.protect(page, pageSize, 'rw-');
  pointer.writeByteArray(bytes);
}
function writeText(pointer, value) {
  const bytes = [];
  for (let index = 0; index < value.length && index < 0x3f; index += 1) {
    bytes.push(value.charCodeAt(index));
  }
  bytes.push(0);
  writeBytes(pointer, bytes);
}
function replace(va, callback) {
  Interceptor.replace(address(va), callback);
}
function replaceImport(rva, replacement) {
  moduleBase.add(rva).writePointer(replacement);
}

function containerExtent(_holder, offset, first, count) {
  event('C' + hex8(offset) + ',' + hex8(first) + ',' + hex8(count));
  return pointer32(portrait);
}
function recordIndex(record) {
  const offset = (u32(record) - u32(units)) >>> 0;
  return offset < 0x100 * 0x40 && (offset & 0x3f) === 0
      ? offset >>> 6 : 0xffffffff;
}
function recordWidth(record) {
  const value = (0x10 + current.seed) >>> 0;
  event('W' + hex8(recordIndex(record)) + ':' + hex8(value));
  return value | 0;
}
function decompress(_resource, index, output) {
  event('D' + hex8(index) + ':' +
        (u32(output) === pointer32(portrait) ? 'portrait' : 'other'));
  return (0x20 + current.seed) >>> 0;
}
function selectSurface(surface) { event('S' + hex8(surface)); }
function setMode(mode) { event('M' + hex8(mode)); }
function configureSurface(state, color, tailColor) {
  event('P' + hex8(state) + ',' + hex8(color) + ',' + hex8(tailColor));
}
function containerProbe(_holder) {
  event('B');
  return pointer32(bitmap);
}
function drawBitmap(x, y, width, height, source) {
  event('R' + (x | 0) + ',' + (y | 0) + ',' + hex8(width) + ',' +
        (height | 0) + ',' +
        (u32(source) === pointer32(bitmap) ? 'bitmap' : 'other'));
}
function copyNondigits(_record) {
  event('N' + copyText.readUtf8String());
  return copyText;
}
function setText(window, control, text) {
  event('T' + hex8(window) + ',' + hex8(control) + ',' + text.readUtf8String());
  return 1;
}
function setInteger(window, control, value, signedValue) {
  event('I' + hex8(window) + ',' + hex8(control) + ',' + hex8(value) +
        ',' + (signedValue | 0));
  return 1;
}
function recordByte2b(_record) {
  const value = current.class_index & 0xff;
  event('A' + hex8(value));
  return value;
}
function recordByte2c(_record) {
  const value = (current.seed + 0x0f) & 0xff;
  event('E' + hex8(value));
  return value;
}
function recordByte2d(_record) {
  const index = levelCalls++ & 0xff;
  const value = index === 0 ? current.level_0 :
      (index === 1 ? current.level_1 : current.level_2);
  event('L' + hex8(index) + ',' + hex8(value));
  return value & 0xff;
}
function selector(index, _record, doubled) {
  const value = (current.seed + index * 0x11) & 0xff;
  event('Q' + hex8(index) + ',' + hex8(doubled) + ',' + hex8(value));
  return value;
}
function selector0(record, doubled) { return selector(0, record, doubled); }
function selector1(record, doubled) { return selector(1, record, doubled); }
function selector2(record, doubled) { return selector(2, record, doubled); }
function selector3(record, doubled) { return selector(3, record, doubled); }
function selector4(record, doubled) { return selector(4, record, doubled); }
function score500(_record) {
  const call = score500Calls++;
  const value = (0x1000 + current.seed * 0x10 + call) >>> 0;
  event('H' + hex8(call) + ',' + hex8(value));
  return value;
}
function score250(_record) {
  const call = score250Calls++;
  const value = (0x2000 + current.seed * 0x10 + call) >>> 0;
  event('J' + hex8(call) + ',' + hex8(value));
  return value;
}
function initializeBlock(target, first, second, third) {
  event('K' + hex8(u32(target) - u32(object)) + ',' + hex8(first) + ',' +
        hex8(second) + ',' + hex8(third));
  return first;
}
function unitStat(index) {
  const call = statCalls[index]++;
  const value = (0x3000 + index * 0x100 + current.seed * 0x10 + call) >>> 0;
  event('U' + hex8(index) + ',' + hex8(call) + ',' + hex8(value));
  return value;
}
function unitStat1(_record) { return unitStat(0); }
function unitStat2(_record) { return unitStat(1); }
function unitStat3(_record) { return unitStat(2); }
function unitStat4(_record) { return unitStat(3); }
function unitStat5(_record) { return unitStat(4); }
function finalScore(_record) {
  const value = (current.seed + 0x60) & 0xff;
  event('F' + hex8(value));
  return value;
}
function invalidate(_object) { event('V'); }
function pointer32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

const callbacks = [
  new NativeCallback(containerExtent, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall'),
  new NativeCallback(recordWidth, 'int', ['pointer'], 'thiscall'),
  new NativeCallback(decompress, 'uint', ['pointer', 'int', 'pointer'], 'thiscall'),
  new NativeCallback(selectSurface, 'void', ['uint'], 'mscdecl'),
  new NativeCallback(setMode, 'void', ['uint'], 'mscdecl'),
  new NativeCallback(configureSurface, 'void', ['uint', 'uint', 'uint'], 'mscdecl'),
  new NativeCallback(containerProbe, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(drawBitmap, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl'),
  new NativeCallback(copyNondigits, 'pointer', ['pointer'], 'thiscall'),
  new NativeCallback(setText, 'int', ['pointer', 'int', 'pointer'], 'stdcall'),
  new NativeCallback(setInteger, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall'),
  new NativeCallback(recordByte2b, 'uchar', ['pointer'], 'thiscall'),
  new NativeCallback(recordByte2c, 'uchar', ['pointer'], 'thiscall'),
  new NativeCallback(recordByte2d, 'uchar', ['pointer'], 'thiscall'),
  new NativeCallback(selector0, 'uchar', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(selector1, 'uchar', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(selector2, 'uchar', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(selector3, 'uchar', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(selector4, 'uchar', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(score500, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(score250, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(initializeBlock, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall'),
  new NativeCallback(unitStat1, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(unitStat2, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(unitStat3, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(unitStat4, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(unitStat5, 'uint', ['pointer'], 'thiscall'),
  new NativeCallback(finalScore, 'uchar', ['pointer'], 'thiscall'),
  new NativeCallback(invalidate, 'void', ['pointer'], 'thiscall')
];
keepAlive.push(...callbacks);
replaceImport(__SET_TEXT_IAT__, callbacks[9]);
replaceImport(__SET_INT_IAT__, callbacks[10]);
replace(0x47fa40, callbacks[0]);
replace(0x4075a7, callbacks[1]);
replace(0x41fc89, callbacks[2]);
replace(0x47cae3, callbacks[3]);
replace(0x47d1ca, callbacks[4]);
replace(0x47d1f1, callbacks[5]);
replace(0x40e090, callbacks[6]);
replace(0x47e09b, callbacks[7]);
replace(0x407757, callbacks[8]);
replace(0x406610, callbacks[11]);
replace(0x4065d0, callbacks[12]);
replace(0x406650, callbacks[13]);
replace(0x41de30, callbacks[14]);
replace(0x41deb0, callbacks[15]);
replace(0x41de70, callbacks[16]);
replace(0x41df30, callbacks[17]);
replace(0x41def0, callbacks[18]);
replace(0x40721b, callbacks[19]);
replace(0x40724a, callbacks[20]);
replace(0x461448, callbacks[21]);
replace(0x407126, callbacks[22]);
replace(0x407188, callbacks[23]);
replace(0x407157, callbacks[24]);
replace(0x4071b9, callbacks[25]);
replace(0x4071ea, callbacks[26]);
replace(0x40727b, callbacks[27]);
replace(0x45d5a2, callbacks[28]);
Interceptor.flush();

const refresh = new NativeFunction(
    address(0x45c697), 'void', ['pointer'], 'thiscall');
keepAlive.push(refresh);

function pointerAt(table, index) {
  return table.add(index * 4);
}

function snapshot(vector) {
  current = vector;
  events = '';
  score500Calls = 0;
  score250Calls = 0;
  levelCalls = 0;
  statCalls = [0, 0, 0, 0, 0];

  writeText(copyText, 'name-' + hex8(vector.seed).slice(4));
  writeText(classText, 'class-' + vector.class_index);
  writeText(unavailableText, 'unavailable');
  pointerAt(moduleBase.add(0x8bea8), vector.class_index & 0xf)
      .writePointer(classText);
  address(0x4868e8).writeU32((0x40 + vector.seed) >>> 0);
  address(0x4868ec).writeU32((0x30 + vector.seed) >>> 0);

  object.writeByteArray(Array(0x208).fill(0x5a));
  units.writeByteArray(Array(0x100 * 0x40).fill(vector.seed & 0xff));
  for (let index = 0; index < 0x100; index += 1) {
    pointerAt(records, index).writePointer(units.add(index * 0x40));
  }
  object.writePointer(records);
  object.add(8).writeU8(vector.selection & 0xff);
  object.add(0x88).writeU32(vector.window >>> 0);
  refresh(object);
  return current.name + '|' + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + events});
}
