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

const actionRecordIsClear = new NativeCallback(action => {
  const value = current.predicate_call++ === 0 ?
      current.first_clear : current.second_clear;
  trace += 'clear=' + hex32(action) + ':' + hex32(value & 0xff) + ';';
  return value & 0xff;
}, 'uint8', ['uint32'], 'mscdecl');
const findUnitIndex = new NativeCallback(actionRecord => {
  trace += 'find=' + hex32(va(actionRecord)) + ':' +
      hex32(current.unit_index & 0xff) + ';';
  return current.unit_index & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const recordIsBelowClassLimit = new NativeCallback(unit => {
  trace += 'unit=' + hex32(va(unit)) + ':' +
      hex32(current.unit_below_limit & 0xff) + ';';
  return current.unit_below_limit & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const initializeLayout = new NativeCallback(receiver => {
  trace += 'init=' + hex32(receiver.add(0x0c).readU32()) + ':' +
      hex32(receiver.add(0x38).readU32()) + ';';
  return current.initialized >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const runTransition = new NativeCallback(() => {
  trace += 'transition;';
}, 'void', ['pointer'], 'mscdecl');
const refreshImage = new NativeCallback((image, state) => {
  trace += 'image=' + hex32(va(image)) + ':' + hex32(state) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');

keepAlive.push(actionRecordIsClear, findUnitIndex,
               recordIsBelowClassLimit, initializeLayout, runTransition,
               refreshImage);
Interceptor.replace(address(0x41A190), actionRecordIsClear);
Interceptor.replace(address(0x477ADC),
                    makeThiscallCallbackWrapper(findUnitIndex, 0));
Interceptor.replace(address(0x406710),
                    makeThiscallCallbackWrapper(recordIsBelowClassLimit, 0));
Interceptor.replace(address(0x4495F8),
                    makeThiscallCallbackWrapper(initializeLayout, 0));
Interceptor.replace(address(0x4486F4),
                    makeThiscallCallbackWrapper(runTransition, 0));
Interceptor.replace(address(0x43FD34),
                    makeThiscallCallbackWrapper(refreshImage, 1));
Interceptor.flush();

const buildPair = new NativeFunction(
    address(0x44999F), 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');
keepAlive.push(buildPair);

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
  current = Object.assign({predicate_call: 0}, vector);
  trace = '';
  const object = Memory.alloc(0x88);
  object.writeByteArray(new Array(0x88).fill(0xa5));
  object.add(0x08).writeU32(0x004B1000);
  object.add(0x34).writeU32(0x004B2000);
  buildPair(object, vector.first_action, vector.second_action);

  const bytes = new Uint8Array(object.readByteArray(0x88));
  writeU32(bytes, 0x08, imageAddress(readU32(bytes, 0x08)));
  writeU32(bytes, 0x34, imageAddress(readU32(bytes, 0x34)));
  return trace + hex32(readU32(bytes, 0x00)) +
      hex32(readU32(bytes, 0x0c)) + hex32(readU32(bytes, 0x38)) +
      hex32(readU32(bytes, 0x08)) + hex32(readU32(bytes, 0x34)) +
      hexBytes(bytes);
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
