const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let renderCall = 0;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function imageAddress(raw) {
  return ((raw >>> 0) - moduleBase.toUInt32() + 0x400000) >>> 0;
}
function va(pointer) { return imageAddress(pointer.toUInt32()); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}
function makeStdcallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9);
  if (argumentCount === 0) code.push(0xC3);
  else code.push(0xC2, argumentCount * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const lookup = new NativeCallback((container, offset, first, count) => {
  trace += 'lookup=' + hex32(container) + ':' + hex32(offset) + ':' +
      hex32(first) + ':' + hex32(count) + ';';
  const base = va(container) === 0x004AAB68 ? 0x11110000 : 0x22220000;
  return ptr('0x' + ((base + offset) >>> 0).toString(16));
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'draw=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(bitmap) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const configure = new NativeCallback((surface, color, tail) => {
  trace += 'surface=' + hex32(surface) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const retain = new NativeCallback(() => { trace += 'retain;'; },
                                  'void', [], 'mscdecl');
const release = new NativeCallback(() => { trace += 'release;'; },
                                   'void', [], 'mscdecl');
const rectangle = new NativeCallback((x1, y1, x2, y2, mode) => {
  trace += 'rect=' + hex32(x1) + ':' + hex32(y1) + ':' + hex32(x2) + ':' +
      hex32(y2) + ':' + hex32(mode) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int'], 'mscdecl');
const message = new NativeCallback((_window, _message, _wparam, _lparam) => {
  trace += 'message;';
  return 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const textState = new NativeCallback((_state, value) => {
  trace += 'text-state=' + hex32(value) + ';';
}, 'void', ['pointer', 'uchar'], 'mscdecl');
const textColor = new NativeCallback((_state, value) => {
  trace += 'text-color=' + hex32(value) + ';';
}, 'void', ['pointer', 'uchar'], 'mscdecl');
const render = new NativeCallback((x, y, text, interactive) => {
  const word = text.readU8() | (text.add(1).readU8() << 8);
  trace += 'render=' + hex32(x) + ':' + hex32(y) + ':' + hex32(word) + ':' +
      hex32(interactive) + ';';
  const index = Math.min(renderCall, current.consumed.length - 1);
  ++renderCall;
  return current.consumed[index];
}, 'int', ['uint', 'int', 'pointer', 'int'], 'mscdecl');
const cursor = new NativeCallback(() => { trace += 'cursor;'; },
                                  'void', ['pointer'], 'mscdecl');
const delay = new NativeCallback(amount => {
  trace += 'delay=' + hex32(amount) + ';';
}, 'void', ['int'], 'mscdecl');
const actionMode = new NativeCallback(() => {
  trace += 'mode=' + hex32(current.action_mode) + ';';
  return current.action_mode & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');

keepAlive.push(lookup, draw, configure, retain, release, rectangle, message,
               textState, textColor, render, cursor, delay, actionMode);
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x47E09B),
                    makeCdeclCallbackWrapper(draw, 5));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x41E5DB), makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x41E5F6), makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x47DBC3),
                    makeCdeclCallbackWrapper(rectangle, 5));
Interceptor.replace(
                    Process.getModuleByName('user32.dll')
                        .getExportByName('SendMessageA'),
                    makeStdcallCallbackWrapper(message, 4));
Interceptor.replace(address(0x40ED36),
                    makeThiscallCallbackWrapper(textState, 1));
Interceptor.replace(address(0x40EC84),
                    makeThiscallCallbackWrapper(textColor, 1));
Interceptor.replace(address(0x42C8B0),
                    makeCdeclCallbackWrapper(render, 4));
Interceptor.replace(address(0x426066),
                    makeThiscallCallbackWrapper(cursor, 0));
Interceptor.replace(address(0x42C646), makeCdeclCallbackWrapper(delay, 1));
Interceptor.replace(address(0x41C330),
                    makeThiscallCallbackWrapper(actionMode, 0));
Interceptor.flush();

const panel = new NativeFunction(
    address(0x4431AF), 'void', ['pointer', 'uint', 'pointer', 'uint'],
    'thiscall');
keepAlive.push(panel);

function snapshot(vector) {
  current = vector;
  renderCall = 0;
  trace = '';
  const receiver = Memory.alloc(0x88);
  receiver.writeByteArray(new Array(0x88).fill(0xa5));
  const sideOffset = vector.side !== 0 ? 0x2c : 0;
  const base = 0x10100000 + vector.side * 0x2000;
  const header = 0x20200000 + vector.side * 0x2000;
  receiver.add(sideOffset + 0x1c).writeU32(base);
  receiver.add(sideOffset + 0x20).writeU32(header);
  receiver.add(0x68).writeU32(0x120);
  receiver.add(0x70).writeU32(0x40);
  let bytes = Int8Array.from(vector.text);
  if (bytes.length < 2) {
    const padded = new Int8Array(2);
    padded.set(bytes);
    bytes = padded;
  }
  const text = Memory.alloc(bytes.length);
  text.writeByteArray(Array.from(bytes));
  panel(receiver, vector.side, text, vector.use_action_mode);
  return 'case=' + vector.name + ' trace=' + trace +
      ' side=' + hex32(vector.side) +
      ' base=' + hex32(receiver.add(sideOffset + 0x1c).readU32()) +
      ' header=' + hex32(receiver.add(sideOffset + 0x20).readU32()) +
      ' first=' + hex32(text.readU8()) +
      ' renders=' + hex32(renderCall);
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
