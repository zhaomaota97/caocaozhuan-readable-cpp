const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function bytesHex(pointer) {
  if (pointer.isNull()) return 'null';
  let result = '';
  for (let index = 0; index < 64; index++) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function textHex(pointer) {
  return pointer.sub(moduleBase).add(0x400000).toUInt32() === 0x0048E0F4 ?
      'fixed=0048e0f4' : bytesHex(pointer);
}
function pointerFromCode(value) {
  return ptr('0x' + (value >>> 0).toString(16));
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
function makeFastcallThree(rva) {
  const code = [0x55, 0x89, 0xE5,
                0xFF, 0x75, 0x14,
                0xFF, 0x75, 0x10,
                0xFF, 0x75, 0x0C,
                0x8B, 0x4D, 0x08,
                0xE8, 0, 0, 0, 0,
                0x5D, 0xC3];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(16).writeS32(target.sub(trampoline.add(20)).toInt32());
  keepAlive.push(trampoline);
  return new NativeFunction(trampoline, 'void',
                            ['pointer', 'pointer', 'uint32', 'pointer']);
}

const constructResource = new NativeCallback(object => {
  object.writeU32(0);
  trace += 'construct;';
  return object;
}, 'pointer', ['pointer'], 'mscdecl');
const destroyResource = new NativeCallback(object => {
  trace += 'destroy=' + hex32(object.readU32()) + ';';
  return 1;
}, 'int', ['pointer'], 'mscdecl');
const refreshMap = new NativeCallback(() => {
  trace += 'refresh;';
}, 'void', ['pointer'], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  trace += 'retain;';
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  trace += 'release;';
}, 'void', [], 'mscdecl');
const offsetText = new NativeCallback(
    (left, top, right, bottom, width, offset, mode, text, flag) => {
  trace += 'offset=' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
      ':' + hex32(bottom) + ':' + hex32(width) + ':' + hex32(offset) + ':' +
      hex32(mode) + ':' + textHex(text) + ':' + hex32(flag) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint', 'uint', 'pointer',
            'uint'], 'mscdecl');
const configureSecondary = new NativeCallback((state, color, tail) => {
  trace += 'secondary=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawText = new NativeCallback(
    (rectangle, halfWidth, height, text, center, topLeft, length) => {
  trace += 'title=' + hex32(rectangle.readS32()) + ':' +
      hex32(rectangle.add(4).readS32()) + ':' +
      hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32()) + ':' + hex32(halfWidth) + ':' +
      hex32(height) + ':' + textHex(text) + ':' + hex32(center) + ':' +
      hex32(topLeft) + ':' + hex32(length) + ';';
}, 'void', ['pointer', 'int', 'int', 'pointer', 'uint', 'uint', 'uint'],
   'mscdecl');
const setDeadline = new NativeCallback((object, amount) => {
  trace += 'deadline=' + hex32(amount) + ';';
}, 'void', ['uint', 'pointer'], 'mscdecl');
const waitDeadline = new NativeCallback(() => {
  trace += 'wait;';
}, 'void', [], 'mscdecl');
const lookupContainer = new NativeCallback((object, offset, first, count) => {
  trace += 'lookup=' + hex32(object) + ':' + hex32(offset) + ':' +
      hex32(first) + ':' + hex32(count) + ';';
  return pointerFromCode(0x70000000 + (offset & 0xFFFF));
}, 'pointer', ['uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'bitmap=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(bitmap) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const configurePrimary = new NativeCallback((state, color, tail) => {
  trace += 'primary=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawLine = new NativeCallback((x1, y1, x2, y2, pattern) => {
  trace += 'line=' + hex32(x1) + ':' + hex32(y1) + ':' + hex32(x2) + ':' +
      hex32(y2) + ':' + hex32(pattern) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'uint'], 'mscdecl');
const openResource = new NativeCallback((object, path) => {
  trace += 'open=' + bytesHex(path) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const decodeResource = new NativeCallback((object, slot, output) => {
  trace += 'decode=' + hex32(slot) + ':' + hex32(output) + ';';
  return 0x20;
}, 'uint', ['int', 'pointer', 'pointer'], 'mscdecl');
const closeResource = new NativeCallback(object => {
  trace += 'close;';
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const maskedBitmap = new NativeCallback((x, y, width, height, bitmap, state) => {
  trace += 'masked=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(bitmap) + ':' + hex32(state) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer', 'uint'], 'mscdecl');
const textSetter = new NativeCallback((object, value) => {
  trace += 'text=' + hex32(value) + ';';
}, 'void', ['uint', 'pointer'], 'mscdecl');
const moveText = new NativeCallback((object, x, y) => {
  trace += 'move=' + hex32(x) + ':' + hex32(y) + ';';
}, 'void', ['uint', 'uint', 'pointer'], 'mscdecl');
const pointerSelf = new NativeCallback(object => {
  trace += 'record=' + hex32(object.sub(address(0x4A1140))) + ';';
  return object;
}, 'pointer', ['pointer'], 'mscdecl');
const formattedText = new NativeCallback((cursor, format) => {
  trace += 'formatted=' + hex32(format.sub(address(0x4A1140))) + ';';
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const delay = new NativeCallback(amount => {
  trace += 'delay=' + hex32(amount) + ';';
}, 'void', ['int'], 'mscdecl');
const setClip = new NativeCallback((left, top, right, bottom) => {
  trace += 'clip=' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
      ':' + hex32(bottom) + ';';
}, 'void', ['int', 'int', 'int', 'int'], 'mscdecl');
keepAlive.push(constructResource, destroyResource, refreshMap, retainFrame,
               releaseFrame, offsetText, configureSecondary, drawText,
               setDeadline, waitDeadline, lookupContainer, drawBitmap,
               configurePrimary, drawLine, openResource, decodeResource,
               closeResource, maskedBitmap, textSetter, moveText, pointerSelf,
               formattedText, delay, setClip);

Interceptor.replace(address(0x4032B0),
                    makeThiscallCallbackWrapper(constructResource, 0));
Interceptor.replace(address(0x4032D0),
                    makeThiscallCallbackWrapper(destroyResource, 0));
Interceptor.replace(address(0x453B13),
                    makeThiscallCallbackWrapper(refreshMap, 0));
Interceptor.replace(address(0x41E5DB),
                    makeCdeclCallbackWrapper(retainFrame, 0));
Interceptor.replace(address(0x41ECF8),
                    makeCdeclCallbackWrapper(offsetText, 9));
Interceptor.replace(address(0x47D239),
                    makeCdeclCallbackWrapper(configureSecondary, 3));
Interceptor.replace(address(0x41E9B4),
                    makeCdeclCallbackWrapper(drawText, 7));
Interceptor.replace(address(0x41E5F6),
                    makeCdeclCallbackWrapper(releaseFrame, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));
Interceptor.replace(address(0x42C4E0),
                    makeCdeclCallbackWrapper(waitDeadline, 0));
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(lookupContainer, 3));
Interceptor.replace(address(0x47E09B),
                    makeCdeclCallbackWrapper(drawBitmap, 5));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configurePrimary, 3));
Interceptor.replace(address(0x47D4BE),
                    makeCdeclCallbackWrapper(drawLine, 5));
Interceptor.replace(address(0x47D281),
                    makeCdeclCallbackWrapper(setClip, 4));
Interceptor.replace(address(0x41FB35),
                    makeThiscallCallbackWrapper(openResource, 1));
Interceptor.replace(address(0x41FC89),
                    makeThiscallCallbackWrapper(decodeResource, 2));
Interceptor.replace(address(0x4192C5),
                    makeThiscallCallbackWrapper(closeResource, 0));
const maskedAddress = address(0x451913);
Interceptor.replace(maskedAddress,
                    makeCdeclCallbackWrapper(maskedBitmap, 6));
for (const rva of [0x40ED36, 0x40ED0A, 0x40EC84, 0x40ECBC]) {
  Interceptor.replace(address(rva),
                      makeThiscallCallbackWrapper(textSetter, 1));
}
Interceptor.replace(address(0x40EBD7),
                    makeThiscallCallbackWrapper(moveText, 2));
Interceptor.replace(address(0x45F710),
                    makeThiscallCallbackWrapper(pointerSelf, 0));
Interceptor.replace(address(0x40FAA0),
                    makeCdeclCallbackWrapper(formattedText, 2));
Interceptor.replace(address(0x42C646),
                    makeCdeclCallbackWrapper(delay, 1));
const clientSlot = moduleBase.add(iat.GetClientRect);

const overlay = makeFastcallThree(0x44B046);
const drawFocus = new NativeFunction(
    address(0x443653), 'void', ['pointer'], 'thiscall');
const restore = new NativeFunction(
    address(0x448FF5), 'void', ['pointer'], 'thiscall');
keepAlive.push(drawFocus, restore);
const camera = address(0x4B4250);

function prepareCamera(vector) {
  camera.writeByteArray(new Uint8Array(0x1B90));
  camera.writeU32(vector.camera_mode >>> 0);
  camera.add(0x14).writeU32(vector.camera_width >>> 0);
  camera.add(0x18).writeU32(vector.camera_height >>> 0);
}

function overlaySnapshot(vector) {
  current = vector;
  trace = '';
  prepareCamera(vector);
  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.left);
  rectangle.add(4).writeS32(vector.top);
  rectangle.add(8).writeS32(vector.right);
  rectangle.add(12).writeS32(vector.bottom);
  const slots = Memory.alloc(3);
  slots.writeByteArray(vector.slots);
  overlay(ptr(0), rectangle, vector.width >>> 0, slots);
  return 'name=' + vector.name + ' trace=' + trace +
      ' rect=' + hex32(rectangle.readS32()) + ':' +
      hex32(rectangle.add(4).readS32()) + ':' +
      hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32());
}

function preparePauseObject(vector) {
  const object = Memory.alloc(0x84);
  object.writeByteArray(new Array(0x84).fill(0xA5));
  object.add(0x68).writeU32(vector.left >>> 0);
  object.add(0x6C).writeU32(vector.right >>> 0);
  object.add(0x70).writeU32(vector.top >>> 0);
  object.add(0x74).writeU32(vector.bottom >>> 0);
  return object;
}

try {
  const overlayRows = vectors.map(overlaySnapshot);
  Interceptor.revert(maskedAddress);
  const drawOffsetBitmap = new NativeFunction(
      maskedAddress, 'void',
      ['int', 'int', 'uint', 'int', 'pointer', 'uint'], 'mscdecl');
  const offsetRows = vectors.map(vector => {
    current = vector;
    trace = '';
    prepareCamera(vector);
    drawOffsetBitmap(vector.icon_x, vector.icon_y, vector.icon_width >>> 0,
                     vector.icon_height, ptr('0x71000000'),
                     vector.icon_state >>> 0);
    return 'offset:' + vector.name + ' trace=' + trace;
  });
  const focusRows = vectors.map(vector => {
    current = vector;
    trace = '';
    const object = preparePauseObject(vector);
    drawFocus(object);
    return 'focus:' + vector.name + ' trace=' + trace;
  });
  const restoreRows = vectors.map(vector => {
    current = vector;
    trace = '';
    const object = preparePauseObject(vector);
    restore(object);
    return 'restore:' + vector.name + ' trace=' + trace;
  });
  const rows = [];
  for (let index = 0; index < vectors.length; index++) {
    rows.push(overlayRows[index]);
    rows.push(offsetRows[index]);
    rows.push(focusRows[index]);
    rows.push(restoreRows[index]);
  }
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
