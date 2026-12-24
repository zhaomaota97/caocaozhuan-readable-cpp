try {
const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';
let object = null;
let row = null;
let identityRecord = null;
let styleColumn = 0;
const identityStorage = Memory.alloc(4);
identityRecord = identityStorage;
const classRecordBase = 0x004a1140;
const classRecordStride = 0x19;
const globalRecordAddress = 0x004b0770;
const categoryTableAddress = 0x0048bc20;
const stateTableAddress = 0x0048bc50;
const actionNameStorage = Memory.alloc(64);
keepAlive.push(actionNameStorage);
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
function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function install(va, callback, argumentCount) {
  Interceptor.replace(address(va),
      makeThiscallCallbackWrapper(callback, argumentCount));
}
function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
const categoryStorage = [];
const stateStorage = [];
for (let index = 0; index < 256; index += 1) {
  categoryStorage.push(Memory.allocUtf8String(
      'category-' + (index >>> 0).toString(16).padStart(8, '0')));
  stateStorage.push(Memory.allocUtf8String(
      'state-' + (index >>> 0).toString(16).padStart(8, '0')));
}
keepAlive.push(...categoryStorage, ...stateStorage);
Memory.protect(address(categoryTableAddress), 12 * 4, 'rw-');
Memory.protect(address(stateTableAddress), 256 * 4, 'rw-');
for (let index = 0; index < 12; index += 1) {
  address(categoryTableAddress).add(index * 4).writePointer(
      categoryStorage[index]);
}
for (let index = 0; index < 256; index += 1) {
  address(stateTableAddress).add(index * 4).writePointer(stateStorage[index]);
}
Memory.protect(address(classRecordBase), 256 * classRecordStride, 'rw-');

const resolveRecord = new NativeCallback((_object, actionIndex) => {
  event('resolve=' + hex32(actionIndex));
  return identityRecord;
}, 'pointer', ['pointer', 'int'], 'mscdecl');
const prepareRow = new NativeCallback((_object, relativeRow) => {
  event('prepare=' + hex32(u32(relativeRow) - u32(row)));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const actionKind = new NativeCallback((_object, actionIndex) => {
  event('action-kind=' + hex32(actionIndex) + ':' +
        hex32(current.action_kind));
  return current.action_kind >>> 0;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x102c) {
    event('selection=' + hex32(wparam));
    return current.selected ? 2 : 1;
  }
  if (message === 0x1019) {
    const state = ptr(lparam);
    const oldFirst = state.readU32();
    const oldSecond = styleColumn === 0 ? 0 : state.add(4).readU32();
    const next = (current.style_base +
        Math.imul(Number(wparam), current.style_step | 0)) >>> 0;
    event('style=' + hex32(wparam) + ':' + hex32(oldFirst) + ':' +
          hex32(oldSecond) + ':' + hex32(next));
    state.add(4).writeU32(next);
    styleColumn += 1;
    return 0;
  }
  if (message === 0x101d) {
    const value = (current.width_base +
        Math.imul(Number(wparam), current.width_step | 0)) | 0;
    event('width=' + hex32(wparam) + ':' + hex32(value));
    return value;
  }
  if (message === 0x1002) {
    event('image-list=' + hex32(wparam));
    return current.image_list | 0;
  }
  event('message=' + hex32(message) + ':' + hex32(wparam));
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const effect = new NativeCallback((output, identity, state) => {
  const text = 'effect-' + hex32(identity) + '-' + hex32(state & 0xff);
  copyOutput(output, text);
  event('effect-format=' + bytesHex(ptr(output), 32));
}, 'void', ['pointer', 'int', 'uchar'], 'mscdecl');
const binding = new NativeCallback((_global, identity) => {
  event('binding=' + hex32(identity & 0xff) + ':' +
        hex32(current.binding));
  return current.binding & 0xff;
}, 'uchar', ['pointer', 'uint'], 'mscdecl');
const matching = new NativeCallback((_global, identity) => {
  event('matching=' + hex32(identity & 0xff) + ':' +
        hex32(current.matching));
  return current.matching & 0xff;
}, 'uchar', ['pointer', 'uint'], 'mscdecl');
const countActions = new NativeCallback(identity => {
  event('count-actions=' + hex32(identity) + ':' +
        hex32(current.action_count));
  return current.action_count & 0xff;
}, 'uchar', ['uint'], 'mscdecl');
const actionName = new NativeCallback(_record => {
  actionNameStorage.writeUtf8String(
      'action-' + (current.dword8 >>> 0).toString(16).padStart(8, '0'));
  event('action-name=' + hex32(current.dword8));
  return actionNameStorage;
}, 'pointer', ['pointer'], 'mscdecl');
const imageListDraw = new NativeCallback((_imageList, index, _dc,
    x, y, flags) => {
  event('image=' + hex32(index) + ':' + hex32(x) + ':' + hex32(y) + ':' +
        hex32(flags));
  return 1;
}, 'int', ['pointer', 'int', 'pointer', 'int', 'int', 'uint'], 'stdcall');
const setTextColor = new NativeCallback((_deviceContext, color) => {
  event('color=' + hex32(color));
  return current.set_color_return | 0;
}, 'uint', ['pointer', 'uint'], 'stdcall');
const drawText = new NativeCallback((_object, relativeRow, text, rectangle,
    flags) => {
  const rect = ptr(rectangle);
  event('draw=' + hex32(u32(relativeRow) - u32(row)) + ':' +
        bytesHex(ptr(text), 32) + ':' + hex32(rect.readS32()) + ':' +
        hex32(rect.add(4).readS32()) + ':' + hex32(rect.add(8).readS32()) +
        ':' + hex32(rect.add(12).readS32()) + ':' + hex32(flags));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'], 'mscdecl');

install(0x463f9c, resolveRecord, 1);
install(0x40db3e, binding, 1);
install(0x40d73b, matching, 1);
install(0x407757, actionName, 0);
install(0x464d62, drawText, 4);
Interceptor.replace(address(0x4620ff), effect);
Interceptor.replace(address(0x467676), countActions);
replaceImport('SendMessageA', sendMessage);
replaceImport('ImageList_Draw', imageListDraw);
replaceImport('SetTextColor', setTextColor);
Interceptor.flush();
keepAlive.push(resolveRecord, prepareRow, actionKind, sendMessage, effect,
    binding, matching, countActions, actionName, imageListDraw, setTextColor,
    drawText);
const renderRow = new NativeFunction(
    address(0x46776a), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(renderRow);
function snapshot(vector) {
  current = vector;
  events = '';
  styleColumn = 0;
  identityRecord.writeU8(vector.identity & 0xff);
  const record = address(classRecordBase).add(
      (vector.identity & 0xff) * classRecordStride);
  record.writeByteArray(new Array(classRecordStride).fill(0xa5));
  record.writeUtf8String('class-' +
      (vector.identity & 0xff).toString(16).padStart(8, '0'));
  record.add(2).writeU8(vector.class2 & 0xff);
  record.add(3).writeU8(vector.class3 & 0xff);
  record.add(0x11).writeU8(vector.state & 0xff);
  record.add(0x12).writeU8(vector.cost & 0xff);
  record.add(0x13).writeU8(vector.icon & 0xff);
  record.add(4).writeU32(vector.dword4 >>> 0);
  record.add(8).writeU32(vector.dword8 >>> 0);
  address(globalRecordAddress).add(0x0c).writeU32(
      vector.global_available >>> 0);

  object = Memory.alloc(0x180);
  row = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x180).fill(0xa5));
  row.writeByteArray(new Array(0x40).fill(0xa5));
  identityRecord = row.add(0x2c);
  identityRecord.writeU8(vector.identity & 0xff);
  identityRecord.add(2).writeU8(vector.class2 & 0xff);
  identityRecord.add(3).writeU8(vector.class3 & 0xff);
  identityRecord.add(4).writeU32(vector.dword4 >>> 0);
  identityRecord.add(8).writeU32(vector.dword8 >>> 0);
  const vtable = Memory.alloc(0x80);
  vtable.writeByteArray(new Array(0x80).fill(0));
  vtable.add(0x18).writePointer(prepareRow);
  vtable.add(0x20).writePointer(actionKind);
  object.writePointer(vtable);
  object.add(0x10).writePointer(ptr(0x12345678));
  object.add(0x14).writeU8(vector.columns.length & 0xff);
  const columns = Memory.alloc(Math.max(4, vector.columns.length * 4));
  for (let index = 0; index < vector.columns.length; index += 1)
    columns.add(index * 4).writeU32(vector.columns[index] >>> 0);
  object.add(0x18).writePointer(columns);
  row.add(0x08).writeU32(vector.action_index >>> 0);
  row.add(0x18).writePointer(ptr(0x22222222));
  row.add(0x1c).writeS32(vector.left | 0);
  row.add(0x20).writeS32(vector.top | 0);
  row.add(0x24).writeS32(vector.right | 0);
  row.add(0x28).writeS32(vector.bottom | 0);
  renderRow(object, row);
  return 'name=' + vector.name + ' events=' + hex32(fnv1aText(events)) +
      ' state=' + hex32(fnv1a(row, 0x40));
}
send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: (error.stack || String(error)) + ' events=' +
      (typeof events === 'undefined' ? '<uninitialized>' : events)});
}
