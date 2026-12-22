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
  keepAlive.push(stub, callback);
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
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function pointerToken(pointer) {
  return pointer.equals(address(0x492f38)) ? 'fixed' : hex32(pointer);
}
function bytesHex(pointer, size) {
  let output = '';
  for (let index = 0; index < size; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
}

const selectSurface = new NativeCallback(value => {
  trace += 'select=' + hex32(value) + ';';
}, 'void', ['int'], 'mscdecl');
const setSurfaceMode = new NativeCallback(value => {
  trace += 'mode=' + hex32(value) + ';';
}, 'void', ['uint'], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  trace += 'retain;';
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  trace += 'release;';
}, 'void', [], 'mscdecl');
const moveCursor = new NativeCallback((cursor, x, y) => {
  trace += 'move=' + pointerToken(cursor) + ':' + hex32(x) + ':' +
      hex32(y) + ';';
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const setTextColor = new NativeCallback((state, value) => {
  trace += 'color=' + pointerToken(state) + ':' + hex32(value) + ';';
}, 'void', ['pointer', 'uint8'], 'mscdecl');
const setTextTailColor = new NativeCallback((state, value) => {
  trace += 'tail=' + pointerToken(state) + ':' + hex32(value) + ';';
}, 'void', ['pointer', 'uint8'], 'mscdecl');
const drawFormatted = new NativeCallback((cursor, text) => {
  trace += 'text=' + pointerToken(cursor) + ':' +
      bytesHex(text, current.text.length) + ';';
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const fillRectangle = new NativeCallback(
    (x, y, width, height, mode, color) => {
      trace += 'fill=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
          ':' + hex32(height) + ':' + hex32(mode) + ':' + hex32(color) + ';';
    }, 'void', ['int', 'int', 'int', 'int', 'int', 'uint'], 'mscdecl');

Interceptor.replace(address(0x47cae3),
                    makeCdeclCallbackWrapper(selectSurface, 1));
Interceptor.replace(address(0x47d1ca),
                    makeCdeclCallbackWrapper(setSurfaceMode, 1));
Interceptor.replace(address(0x41e5db),
                    makeCdeclCallbackWrapper(retainFrame, 0));
Interceptor.replace(address(0x40ebd7),
                    makeThiscallCallbackWrapper(moveCursor, 2));
Interceptor.replace(address(0x40ec84),
                    makeThiscallCallbackWrapper(setTextColor, 1));
Interceptor.replace(address(0x40ecbc),
                    makeThiscallCallbackWrapper(setTextTailColor, 1));
Interceptor.replace(address(0x40faa0),
                    makeCdeclCallbackWrapper(drawFormatted, 2));
Interceptor.replace(address(0x41e6a3),
                    makeCdeclCallbackWrapper(fillRectangle, 6));
Interceptor.replace(address(0x41e5f6),
                    makeCdeclCallbackWrapper(releaseFrame, 0));

const target = new NativeFunction(
    address(0x460bcb), 'int', ['pointer', 'pointer', 'int'], 'thiscall');
const receiver = Memory.alloc(4);
keepAlive.push(target, receiver);

function snapshot(vector) {
  current = vector;
  trace = '';
  address(0x486870).writeU32(vector.frame_x);
  address(0x486874).writeU32(vector.frame_y);
  address(0x48687c).writeU32(vector.frame_height);
  const text = Memory.alloc(Math.max(1, vector.text.length));
  if (vector.text.length !== 0) text.writeByteArray(vector.text);
  else text.writeU8(0);
  const result = target(receiver, text, vector.text_length | 0);
  return 'name=' + vector.name + ' ret=' + hex32(result) + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
