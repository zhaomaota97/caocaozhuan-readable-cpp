const vectors = __VECTORS__;
const sendIat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }
function hexText(text) {
  return Array.from(new Uint8Array(text.readByteArray(
      text.readUtf8String().length))).map(value =>
      value.toString(16).padStart(2, '0')).join('');
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const prepare = new NativeCallback((_object, _row) => {
  event('prepare:row=77000000');
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  const index = wparam >>> 0;
  if (message >>> 0 === 0x1019) {
    const status = ptr(lparam);
    status.add(4).writeS32(current.statuses[index] | 0);
    event('status:window=' + hex32(window) + ':index=' + hex32(index) +
          '');
    return 0;
  }
  const width = current.widths[index] | 0;
  event('width:window=' + hex32(window) + ':index=' + hex32(index) +
        ':value=' + hex32(width));
  return width;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');

const draw = new NativeCallback((_object, _row, text, rect, flags) => {
  const left = rect.readS32();
  const top = rect.add(4).readS32();
  const right = rect.add(8).readS32();
  const bottom = rect.add(12).readS32();
  event('draw:row=77000000:text=' + hexText(text) + ':flags=' +
        hex32(flags) + ':rect=' + hex32(left) + ',' + hex32(top) + ',' +
        hex32(right) + ',' + hex32(bottom));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(prepare, sendMessage, draw);
const sendSlot = moduleBase.add(sendIat.SendMessageA);
Memory.protect(sendSlot, Process.pointerSize, 'rw-');
sendSlot.writePointer(sendMessage);
Interceptor.replace(address(0x464d62),
                    makeThiscallCallbackWrapper(draw, 4, 4));
Interceptor.flush();

const renderGrid = new NativeFunction(
    address(0x41aa4d), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(renderGrid);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x200);
  object.writeByteArray(new Array(0x200).fill(0));
  const row = Memory.alloc(0x40);
  row.writeByteArray(new Array(0x40).fill(0));
  const vtable = Memory.alloc(0x20);
  vtable.writeByteArray(new Array(0x20).fill(0));
  vtable.add(0x18).writePointer(
      makeThiscallCallbackWrapper(prepare, 1, 1));
  object.writePointer(vtable);
  object.add(0x10).writePointer(ptr(0x55000000));
  object.add(0x14).writeU8(vector.count & 0xff);
  const kinds = Memory.alloc(16 * 4);
  kinds.writeByteArray(new Array(16 * 4).fill(0));
  for (let index = 0; index < vector.kinds.length; index += 1)
    kinds.add(index * 4).writeS32(vector.kinds[index] | 0);
  object.add(0x18).writePointer(kinds);
  object.add(0x50 + (vector.row_index | 0) * 4).writeS32(vector.level | 0);
  const textOffset = 0x78 + (vector.row_index | 0) * 0x32;
  if (vector.text.length !== 0)
    object.add(textOffset).writeUtf8String(vector.text);
  row.add(0x08).writeS32(vector.row_index | 0);
  row.add(0x1c).writeS32(vector.left | 0);
  row.add(0x20).writeS32(vector.top | 0);
  row.add(0x24).writeS32(vector.right | 0);
  row.add(0x28).writeS32(vector.bottom | 0);
  renderGrid(object, row);
  keepAlive.push(object, row, vtable, kinds);
  return events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
