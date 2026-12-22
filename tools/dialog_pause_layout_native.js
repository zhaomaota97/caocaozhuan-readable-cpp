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

const findUnit = new NativeCallback((actionRecord) => {
  const requested = current.find_call++ === 0 ?
      current.first_unit_index : current.second_unit_index;
  trace += 'find=' + hex32(va(actionRecord)) + ':' +
      hex32(requested & 0xff) + ';';
  return requested & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
const unitMask = new NativeCallback((unitRecord, mask) => {
  const requested = current.mask_call++ === 0 ?
      current.first_mask : current.second_mask;
  trace += 'mask=' + hex32(va(unitRecord)) + ':' + hex32(mask) + ':' +
      hex32(requested) + ';';
  return requested >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(findUnit, unitMask);
Interceptor.replace(address(0x477ADC),
                    makeThiscallCallbackWrapper(findUnit, 0));
Interceptor.replace(address(0x425AF0),
                    makeThiscallCallbackWrapper(unitMask, 1));
Interceptor.flush();

const initializeLayout = new NativeFunction(
    address(0x4495F8), 'uint', ['pointer'], 'thiscall');
keepAlive.push(initializeLayout);
const layout = address(0x4B4250);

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
  current = Object.assign({find_call: 0, mask_call: 0}, vector);
  trace = '';
  layout.add(0x14).writeU32(vector.width);
  layout.add(0x18).writeU32(vector.height);

  const object = Memory.alloc(0x88);
  object.writeByteArray(new Array(0x88).fill(0xa5));
  object.add(0x0c).writeU32(vector.first_action_index);
  object.add(0x38).writeU32(vector.second_action_index);
  const result = initializeLayout(object);

  const bytes = new Uint8Array(object.readByteArray(0x88));
  writeU32(bytes, 0x04, imageAddress(readU32(bytes, 0x04)));
  writeU32(bytes, 0x30, imageAddress(readU32(bytes, 0x30)));
  if ((vector.first_unit_index & 0xff) !== 0xff &&
      (vector.second_unit_index & 0xff) !== 0xff) {
    writeU32(bytes, 0x08, imageAddress(readU32(bytes, 0x08)));
    writeU32(bytes, 0x34, imageAddress(readU32(bytes, 0x34)));
  }
  return 'case=' + vector.name + ' ret=' + hex32(result) +
      ' trace=' + trace +
      ' field04=' + hex32(readU32(bytes, 0x04)) +
      ' field08=' + hex32(readU32(bytes, 0x08)) +
      ' field30=' + hex32(readU32(bytes, 0x30)) +
      ' field34=' + hex32(readU32(bytes, 0x34)) +
      ' bytes=' + hexBytes(bytes);
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
