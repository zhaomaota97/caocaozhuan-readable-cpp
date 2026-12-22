const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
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

const refreshImage = new NativeCallback((record, state) => {
  trace += 'image=' + hex32(va(record)) + ':' + hex32(state) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const cursorHold = new NativeCallback(iterations => {
  trace += 'cursor=' + hex32(iterations) + ';';
}, 'void', ['uint32'], 'mscdecl');
const refreshMap = new NativeCallback(record => {
  trace += 'map=' + hex32(va(record)) + ';';
}, 'void', ['pointer'], 'mscdecl');
const forwardAudio = new NativeCallback((record, track) => {
  trace += 'audio=' + hex32(va(record)) + ':' + hex32(track) + ';';
  return 0;
}, 'uint32', ['pointer', 'uint32'], 'mscdecl');
const recordState = new NativeCallback(record => {
  trace += 'state=' + hex32(va(record)) + ':' +
      hex32(current.record_state) + ';';
  return current.record_state >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const drawUnitCard = new NativeCallback(
    (unit, mode, attack, movement, secondary, first, second, delayed) => {
      trace += 'card=' + hex32(unit & 0xff) + ':' + hex32(mode & 0xff) + ':' +
          hex32(attack) + ':' + hex32(movement) + ':' +
          hex32(secondary) + ':' + hex32(first) + ':' +
          hex32(second) + ':' + hex32(delayed) + ';';
    }, 'void',
    ['uint32', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
     'uint32', 'uint32'], 'mscdecl');
const recordByte = new NativeCallback(record => {
  trace += 'byte=' + hex32(va(record)) + ':' +
      hex32(current.record_byte & 0xff) + ';';
  return current.record_byte & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const setActionDigit = new NativeCallback((record, value, refresh) => {
  trace += 'digit=' + hex32(va(record)) + ':' + hex32(value) + ':' +
      hex32(refresh) + ';';
}, 'void', ['pointer', 'uint32', 'uint32'], 'mscdecl');

keepAlive.push(refreshImage, cursorHold, refreshMap, forwardAudio,
               recordState, drawUnitCard, recordByte, setActionDigit);
Interceptor.replace(address(0x43FD34),
                    makeThiscallCallbackWrapper(refreshImage, 1));
Interceptor.replace(address(0x42C646), cursorHold);
Interceptor.replace(address(0x453B13),
                    makeThiscallCallbackWrapper(refreshMap, 0));
Interceptor.replace(address(0x4745FE),
                    makeThiscallCallbackWrapper(forwardAudio, 1));
Interceptor.replace(address(0x43FF54),
                    makeThiscallCallbackWrapper(recordState, 0));
Interceptor.replace(address(0x450984), drawUnitCard);
Interceptor.replace(address(0x406650),
                    makeThiscallCallbackWrapper(recordByte, 0));
Interceptor.replace(address(0x408950),
                    makeThiscallCallbackWrapper(setActionDigit, 2));
Interceptor.flush();

const finalize = new NativeFunction(
    address(0x4498E0), 'void', ['pointer'], 'thiscall');
keepAlive.push(finalize);

function writeU32(buffer, offset, value) {
  buffer[offset] = value & 0xff;
  buffer[offset + 1] = (value >>> 8) & 0xff;
  buffer[offset + 2] = (value >>> 16) & 0xff;
  buffer[offset + 3] = (value >>> 24) & 0xff;
}
function readU32(buffer, offset) {
  return (buffer[offset] | (buffer[offset + 1] << 8) |
      (buffer[offset + 2] << 16) | (buffer[offset + 3] << 24)) >>> 0;
}
function hexBytes(bytes) {
  return Array.from(bytes, value => value.toString(16).padStart(2, '0'))
      .join('');
}
function snapshot(vector) {
  current = vector;
  trace = '';
  const object = Memory.alloc(0x88);
  object.writeByteArray(new Array(0x88).fill(0xa5));
  object.add(0x00).writeU32(0xdeadbeef);
  object.add(0x08).writeU32(vector.first_image);
  object.add(0x2c).writeU32(vector.first_state);
  object.add(0x30).writeU32(vector.second_action);
  object.add(0x34).writeU32(vector.second_image);
  object.add(0x58).writeU32(vector.second_state);
  object.add(0x64).writeU8(vector.track);
  object.add(0x11).writeU8(vector.first_unit);
  object.add(0x3d).writeU8(vector.second_unit);
  object.add(0x84).writeU32(vector.secondary_delta);
  finalize(object);

  const bytes = new Uint8Array(object.readByteArray(0x88));
  writeU32(bytes, 0x08, imageAddress(readU32(bytes, 0x08)));
  writeU32(bytes, 0x30, imageAddress(readU32(bytes, 0x30)));
  writeU32(bytes, 0x34, imageAddress(readU32(bytes, 0x34)));
  return trace + hex32(readU32(bytes, 0x00)) +
      hex32(readU32(bytes, 0x08)) + hex32(readU32(bytes, 0x30)) +
      hex32(readU32(bytes, 0x34)) + hexBytes(bytes);
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
