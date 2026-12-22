const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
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

const lookup = new NativeCallback((container, offset, first, count) => {
  trace += 'lookup=' + hex32(container) + ':' + hex32(offset) + ':' +
      hex32(first) + ':' + hex32(count) + ';';
  const base = va(container) === 0x004AAB80 ? 0x11110000 : 0x22220000;
  return ptr('0x' + ((base + offset) >>> 0).toString(16));
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const magnify = new NativeCallback((pixels, output, width, height) => {
  trace += 'magnify=' + hex32(pixels) + ':' + hex32(output) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const configure = new NativeCallback((surface, color, mode) => {
  trace += 'surface=' + hex32(surface) + ':' + hex32(color) + ':' +
      hex32(mode) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const copy = new NativeCallback((source, destination, bytes) => {
  trace += 'copy=' + hex32(source) + ':' + hex32(destination) + ':' +
      hex32(bytes) + ';';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const tint = new NativeCallback((pixels, width, height, shade) => {
  trace += 'tint=' + hex32(pixels) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(shade) + ';';
}, 'void', ['pointer', 'int', 'int', 'uchar'], 'mscdecl');
const blit = new NativeCallback((receiver, x, y, width, height, pixels,
                                 bitmapHeader) => {
  trace += 'blit=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(pixels) + ':' +
      hex32(bitmapHeader.toUInt32() - receiver.toUInt32()) + ';';
}, 'void',
['pointer', 'int', 'int', 'uint', 'int', 'pointer', 'pointer'], 'mscdecl');
const deadline = new NativeCallback((_object, amount) => {
  trace += 'deadline=' + hex32(amount) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const wait = new NativeCallback(() => { trace += 'wait;'; },
                                'void', [], 'mscdecl');
const dispatch = new NativeCallback((_receiver, side, action) => {
  trace += 'dispatch=' + hex32(side) + ':' + hex32(action & 0xff) + ';';
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const finish = new NativeCallback((_receiver, side, text, first) => {
  trace += 'finish=' + hex32(side) + ':' + hex32(first) + ':' +
      hex32(text.readU16()) + ':' + hex32(text.add(2).readU16()) + ';';
}, 'void', ['pointer', 'uint', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(lookup, magnify, configure, copy, tint, blit, deadline, wait,
               dispatch, finish);
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x430A76),
                    makeCdeclCallbackWrapper(magnify, 4));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x47FCFD), makeCdeclCallbackWrapper(copy, 3));
Interceptor.replace(address(0x4303C0), makeCdeclCallbackWrapper(tint, 4));
Interceptor.replace(address(0x443C1D),
                    makeThiscallCallbackWrapper(blit, 6));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(deadline, 1));
Interceptor.replace(address(0x42C4E0), makeCdeclCallbackWrapper(wait, 0));
Interceptor.replace(address(0x448524),
                    makeThiscallCallbackWrapper(dispatch, 2));
Interceptor.replace(address(0x4431AF),
                    makeThiscallCallbackWrapper(finish, 3));
Interceptor.flush();

const reveal = new NativeFunction(
    address(0x449480), 'void', ['pointer', 'uint', 'pointer', 'uint'],
    'thiscall');
keepAlive.push(reveal);

function snapshot(vector) {
  trace = '';
  const receiver = Memory.alloc(0x90);
  receiver.writeByteArray(new Array(0x90).fill(0xa5));
  receiver.writeU32(vector.active);
  const recordOffset = vector.side !== 0 ? 0x30 : 4;
  const record = receiver.add(recordOffset);
  record.add(0x0d).writeU8(vector.icon_index & 0xff);
  record.add(0x20).writeU32(vector.record_x);
  receiver.add(0x80).writeU32(vector.bitmap_y);
  const text = Memory.alloc(6);
  text.writeU16(0x1234);
  text.add(2).writeU16(0x5678);
  text.add(4).writeU16(0);
  reveal(receiver, vector.side, text, vector.action);

  return 'case=' + vector.name + ' trace=' + trace +
      'active=' + hex32(receiver.readU32()) +
      ' sideflag=' + hex32(record.add(0x0c).readU8()) +
      ' icon=' + hex32(record.add(0x0d).readU8()) +
      ' recordx=' + hex32(record.add(0x20).readU32()) +
      ' bitmapy=' + hex32(receiver.add(0x80).readU32());
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
