const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function va(pointer) {
  return pointer.sub(moduleBase).add(0x400000).toUInt32();
}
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

const configure = new NativeCallback((surface, color, tail) => {
  trace += 'configure=' + hex32(surface) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const retain = new NativeCallback(() => { trace += 'retain;'; },
                                  'void', [], 'mscdecl');
const release = new NativeCallback(() => { trace += 'release;'; },
                                   'void', [], 'mscdecl');
const recordWidth = new NativeCallback(() => {
  trace += 'width=' + hex32(current.active_extent) + ';';
  return current.active_extent;
}, 'int', ['pointer'], 'mscdecl');
const cachedImage = new NativeCallback((x, y, width) => {
  trace += 'cached=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ';';
}, 'void', ['int', 'int', 'uint'], 'mscdecl');
const lookup = new NativeCallback((container, offset, first, count) => {
  const tag = va(container) === 0x004AAB68 ? 'pause' : 'image';
  trace += 'lookup=' + tag + ':' + hex32(offset) + ':' + hex32(first) + ':' +
      hex32(count) + ';';
  return ptr('0x' + ((0x70000000 + offset) >>> 0).toString(16));
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const capture = new NativeCallback((x, y, width, height, pixels) => {
  trace += 'capture=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(pixels) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const grayscale = new NativeCallback((pixels, width, height) => {
  trace += 'gray=' + hex32(pixels) + ':' + hex32(width) + ':' +
      hex32(height) + ';';
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, pixels) => {
  trace += 'draw=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(pixels) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const copyBytes = new NativeCallback((source, destination, bytes) => {
  trace += 'copy=' + hex32(source) + ':' + hex32(destination) + ':' +
      hex32(bytes) + ';';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const setDeadline = new NativeCallback((_object, amount) => {
  trace += 'deadline=' + hex32(amount) + ';';
}, 'void', ['uint', 'pointer'], 'mscdecl');
const wait = new NativeCallback(() => { trace += 'wait;'; },
                                'void', [], 'mscdecl');
const stateIsZero = new NativeCallback(() => {
  trace += 'state=' + hex32(current.state_zero) + ';';
  return current.state_zero;
}, 'int', ['pointer'], 'mscdecl');
const compactValue = new NativeCallback(() => {
  const value = current.compact_call++ === 0 ?
      current.back_compact : current.front_compact;
  trace += 'compact=' + hex32(value) + ';';
  return value & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const paletteWord = new NativeCallback(() => {
  trace += 'palette=' + hex32(current.palette_word) + ';';
  return current.palette_word & 0xffff;
}, 'uint16', ['pointer'], 'mscdecl');
const subtract = new NativeCallback((first, second) => {
  const value = first > second ? (first - second) >>> 0 : 0;
  trace += 'subtract=' + hex32(first) + ':' + hex32(second) + '=' +
      hex32(value) + ';';
  return value;
}, 'uint', ['uint', 'uint'], 'mscdecl');

keepAlive.push(configure, retain, release, recordWidth, cachedImage, lookup,
               capture, grayscale, drawBitmap, copyBytes, setDeadline, wait,
               stateIsZero, compactValue, paletteWord, subtract);
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x41E5DB), makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x41E5F6), makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x4075A7),
                    makeThiscallCallbackWrapper(recordWidth, 0));
Interceptor.replace(address(0x41E8E1),
                    makeCdeclCallbackWrapper(cachedImage, 3));
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x47E251),
                    makeCdeclCallbackWrapper(capture, 5));
Interceptor.replace(address(0x43087A),
                    makeCdeclCallbackWrapper(grayscale, 3));
Interceptor.replace(address(0x47E09B),
                    makeCdeclCallbackWrapper(drawBitmap, 5));
Interceptor.replace(address(0x47FCFD),
                    makeCdeclCallbackWrapper(copyBytes, 3));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));
Interceptor.replace(address(0x42C4E0), makeCdeclCallbackWrapper(wait, 0));
Interceptor.replace(address(0x43FF54),
                    makeThiscallCallbackWrapper(stateIsZero, 0));
Interceptor.replace(address(0x4065D0),
                    makeThiscallCallbackWrapper(compactValue, 0));
Interceptor.replace(address(0x406630),
                    makeThiscallCallbackWrapper(paletteWord, 0));
Interceptor.replace(address(0x47FA9E),
                    makeCdeclCallbackWrapper(subtract, 2));
Interceptor.flush();

const drawRecord = new NativeFunction(
    address(0x443A0D), 'void', ['pointer', 'int', 'int'], 'thiscall');
const drawTransition = new NativeFunction(
    address(0x4490DA), 'void', ['pointer', 'int'], 'thiscall');
keepAlive.push(drawRecord, drawTransition);

function prepareObject(vector) {
  const object = Memory.alloc(0x88);
  object.writeByteArray(new Array(0x88).fill(0xA5));
  const frontTag = Memory.alloc(4);
  const backTag = Memory.alloc(4);
  frontTag.writeU32(0x11111110);
  backTag.writeU32(0x22222220);
  const prepareRecord = (offset, tag, x, y, extent) => {
    object.add(offset).writePointer(tag);
    object.add(offset + 8).writeU32(0);
    object.add(offset + 0x10).writeU32(x);
    object.add(offset + 0x14).writeU32(y);
    object.add(offset + 0x20).writeU32(x);
    object.add(offset + 0x24).writeU32(extent);
  };
  prepareRecord(4, frontTag, vector.front_x, vector.front_y,
                vector.front_extent);
  prepareRecord(0x30, backTag, vector.back_x, vector.back_y,
                vector.back_extent);
  object.add(0x68).writeU32(vector.pause_x);
  object.add(0x70).writeU32(vector.pause_y);
  object.add(0x78).writeU32(vector.min_x);
  object.add(0x7c).writeU32(vector.max_x);
  object.add(0x80).writeU32(vector.receiver_y);
  object.add(0x84).writeU32(0xA5A5A5A5);
  object.add(0x0c).writeU32(vector.front_word);
  object.add(0x34).writePointer(backTag);
  if (vector.front_requested !== 0) {
    object.add(0x34).writePointer(backTag);
  }
  return {object, frontTag, backTag};
}

function directSnapshot(vector) {
  current = Object.assign({compact_call: 0}, vector);
  trace = '';
  const {object} = prepareObject(vector);
  current.active_extent = vector.direct_side === 0 ?
      vector.front_extent : vector.back_extent;
  drawRecord(object, vector.direct_side, vector.direct_shade);
  return 'direct:' + vector.name + ' trace=' + trace +
      ' width=' + hex32(object.add(0x84).readU32());
}

function transitionSnapshot(vector) {
  current = Object.assign({compact_call: 0}, vector);
  trace = '';
  const {object} = prepareObject(vector);
  current.active_extent = vector.front_requested !== 0 ?
      vector.front_extent : vector.back_extent;
  drawTransition(object, vector.front_requested);
  return 'transition:' + vector.name + ' trace=' + trace +
      ' width=' + hex32(object.add(0x84).readU32());
}

try {
  const rows = [];
  for (const vector of vectors) {
    rows.push(directSnapshot(vector));
    rows.push(transitionSnapshot(vector));
  }
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
