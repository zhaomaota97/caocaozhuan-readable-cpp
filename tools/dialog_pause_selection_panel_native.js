const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function textToken(text) {
  return current.function === 'marker' ? text.readUtf8String() : hex32(text);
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

const retain = new NativeCallback(() => { trace += 'retain;'; },
                                  'void', [], 'mscdecl');
const release = new NativeCallback(() => { trace += 'release;'; },
                                   'void', [], 'mscdecl');
const renderOffset = new NativeCallback(
    (left, top, right, bottom, width, offset, mode, text, flag) => {
  trace += 'offset=' + hex32(left) + ':' + hex32(top) + ':' +
      hex32(right) + ':' + hex32(bottom) + ':' + hex32(width) + ':' +
      hex32(offset) + ':' + hex32(mode) + ':' + textToken(text) + ':' +
      hex32(flag) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint', 'uint',
            'pointer', 'uint'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  trace += 'surface=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const draw = new NativeCallback(
    (rectangle, halfWidth, height, text, center, topLeft, length) => {
  trace += 'draw=' + hex32(rectangle.readS32()) + ':' +
      hex32(rectangle.add(4).readS32()) + ':' +
      hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32()) + ':' + hex32(halfWidth) + ':' +
      hex32(height) + ':' + textToken(text) + ':' + hex32(center) + ':' +
      hex32(topLeft) + ':' + hex32(length) + ';';
}, 'void', ['pointer', 'int', 'int', 'pointer', 'uint', 'uint', 'uint'],
   'mscdecl');
const copyNondigits = new NativeCallback(() => {
  trace += 'copy;';
  return ptr('0x' + ((0x33330000 + current.side * 0x1000) >>> 0)
      .toString(16));
}, 'pointer', ['pointer'], 'mscdecl');
const stringLength = new NativeCallback(text => {
  trace += 'length=' + hex32(text) + ';';
  return current.width;
}, 'uint', ['pointer'], 'mscdecl');
const surfaceState = new NativeCallback((_surface, value) => {
  trace += 'state=' + hex32(value) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const shadow = new NativeCallback((_surface, value) => {
  trace += 'shadow=' + hex32(value) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const color = new NativeCallback((_surface, value) => {
  trace += 'color=' + hex32(value) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const tail = new NativeCallback((_surface, value) => {
  trace += 'tail=' + hex32(value) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const move = new NativeCallback((_surface, x, y) => {
  trace += 'move=' + hex32(x) + ':' + hex32(y) + ';';
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const status = new NativeCallback((record, highlighted) => {
  trace += 'status=' + hex32(record) + ':' + hex32(highlighted) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');

keepAlive.push(retain, release, renderOffset, configure, draw,
               copyNondigits, stringLength, surfaceState, shadow, color,
               tail, move, status);
Interceptor.replace(address(0x41E5DB), makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x41E5F6), makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x41ECF8),
                    makeCdeclCallbackWrapper(renderOffset, 9));
Interceptor.replace(address(0x47D239),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x41E9B4),
                    makeCdeclCallbackWrapper(draw, 7));
Interceptor.replace(address(0x407757),
                    makeThiscallCallbackWrapper(copyNondigits, 0));
Interceptor.replace(address(0x47FC5A),
                    makeCdeclCallbackWrapper(stringLength, 1));
Interceptor.replace(address(0x40ED36),
                    makeThiscallCallbackWrapper(surfaceState, 1));
Interceptor.replace(address(0x40ED0A),
                    makeThiscallCallbackWrapper(shadow, 1));
Interceptor.replace(address(0x40EC84),
                    makeThiscallCallbackWrapper(color, 1));
Interceptor.replace(address(0x40ECBC),
                    makeThiscallCallbackWrapper(tail, 1));
Interceptor.replace(address(0x40EBD7),
                    makeThiscallCallbackWrapper(move, 2));
Interceptor.replace(address(0x4403AA),
                    makeThiscallCallbackWrapper(status, 1));
Interceptor.flush();

const marker = new NativeFunction(address(0x443534), 'void', ['pointer'],
                                  'thiscall');
const selection = new NativeFunction(
    address(0x443773), 'void', ['pointer', 'uint', 'uint'], 'thiscall');
keepAlive.push(marker, selection);

function snapshot(vector) {
  current = vector;
  trace = '';
  const receiver = Memory.alloc(0x88);
  receiver.writeByteArray(new Array(0x88).fill(0xa5));
  receiver.add(0x68).writeU32(vector.field68);
  receiver.add(0x6c).writeU32(vector.field6c);
  receiver.add(0x70).writeU32(vector.field70);
  receiver.add(0x74).writeU32(vector.field74);
  const sideOffset = vector.side !== 0 ? 0x2c : 0;
  const recordOffset = sideOffset + 4;
  receiver.add(recordOffset).writeU32(vector.record0);
  receiver.add(recordOffset + 4).writeU32(vector.record1);
  receiver.add(recordOffset + 0x10).writeU32(vector.record4);
  receiver.add(recordOffset + 0x14).writeU32(vector.record5);
  receiver.add(recordOffset + 0x18).writeU32(vector.record6);
  receiver.add(recordOffset + 0x1c).writeU32(vector.record7);
  if (vector.function === 'marker') marker(receiver);
  else if (vector.function === 'selection') {
    selection(receiver, vector.side, vector.state);
  } else throw new Error('unknown function ' + vector.function);
  return 'case=' + vector.case + ' trace=' + trace +
      ' record0=' + hex32(receiver.add(recordOffset).readU32()) +
      ' record4=' + hex32(receiver.add(recordOffset + 0x10).readU32()) +
      ' record5=' + hex32(receiver.add(recordOffset + 0x14).readU32());
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
