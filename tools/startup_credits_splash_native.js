const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function textHex(pointer) {
  if (pointer.isNull()) return 'null';
  let result = '';
  for (let index = 0; index < 128; index++) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function event(text) { trace += text + ';'; }
function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--)
    code.push(0xFF, 0x75, 0x08 + index * 4);
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xFF, 0x75, 0x08 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9,
            0xC2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const retain = new NativeCallback(() => event('retain'), 'void', [], 'mscdecl');
const release = new NativeCallback(() => event('release'), 'void', [], 'mscdecl');
const restore = new NativeCallback(() => event('restore'), 'void', [], 'mscdecl');
const wait = new NativeCallback(() => event('wait'), 'void', [], 'mscdecl');
const container = new NativeCallback((object, offset, first, count) => {
  event('container=' + hex32(object) + ':' + hex32(offset) + ':' +
        hex32(first) + ':' + hex32(count));
  return ptr('0x71000000');
}, 'pointer', ['pointer', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event('bitmap=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(bitmap));
}, 'void', ['int32', 'int32', 'uint32', 'int32', 'pointer'], 'mscdecl');
const offsetText = new NativeCallback(
    (left, top, right, bottom, width, offset, mode, text, flag) => {
  event('offset=' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) + ':' +
        hex32(bottom) + ':' + hex32(width) + ':' + hex32(offset) + ':' +
        hex32(mode) + ':' + textHex(text) + ':' + hex32(flag));
}, 'void',
   ['int32', 'int32', 'int32', 'int32', 'int32', 'uint32', 'uint32',
    'pointer', 'uint32'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  event('configure=' + hex32(state) + ':' + hex32(color) + ':' + hex32(tail));
}, 'void', ['uint32', 'uint32', 'uint32'], 'mscdecl');
const drawText = new NativeCallback(
    (rectangle, halfWidth, height, text, center, topLeft, length) => {
  event('draw=' + hex32(rectangle.readS32()) + ':' +
        hex32(rectangle.add(4).readS32()) + ':' +
        hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + hex32(halfWidth) + ':' +
        hex32(height) + ':' + textHex(text) + ':' + hex32(center) + ':' +
        hex32(topLeft) + ':' + hex32(length));
}, 'void',
   ['pointer', 'int32', 'int32', 'pointer', 'uint32', 'uint32', 'uint32'],
   'mscdecl');
const setDeadline = new NativeCallback((object, amount) => {
  event('deadline=' + hex32(amount));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
keepAlive.push(retain, release, restore, wait, container, drawBitmap, offsetText,
               configure, drawText, setDeadline);

Interceptor.replace(address(0x41E5DB), makeCdeclWrapper(retain, 0));
Interceptor.replace(address(0x47FA40), makeThiscallWrapper(container, 3));
Interceptor.replace(address(0x47E09B), makeCdeclWrapper(drawBitmap, 5));
Interceptor.replace(address(0x41ECF8), makeCdeclWrapper(offsetText, 9));
Interceptor.replace(address(0x47D239), makeCdeclWrapper(configure, 3));
Interceptor.replace(address(0x41E9B4), makeCdeclWrapper(drawText, 7));
Interceptor.replace(address(0x41E5F6), makeCdeclWrapper(release, 0));
Interceptor.replace(address(0x41E405), makeCdeclWrapper(restore, 0));
Interceptor.replace(address(0x403340), makeThiscallWrapper(setDeadline, 1));
Interceptor.replace(address(0x42C4E0), makeCdeclWrapper(wait, 0));
Interceptor.flush();

const renderTitle = new NativeFunction(address(0x432385), 'void', [], 'mscdecl');
const renderCredits = new NativeFunction(address(0x432546), 'void', [], 'mscdecl');
keepAlive.push(renderTitle, renderCredits);

try {
  trace = '';
  renderTitle();
  const title = trace;
  trace = '';
  renderCredits();
  send({title, credits: trace, done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
