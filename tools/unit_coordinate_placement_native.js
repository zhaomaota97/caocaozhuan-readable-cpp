const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let receiver = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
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
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9, 0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function receiverToken(pointer) {
  return pointer.equals(receiver) ? 'unit' : 'other';
}
function bytesHex(pointer, size) {
  let output = '';
  for (let index = 0; index < size; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
}

const targetAvailability = new NativeCallback((object, coordinates) => {
  trace += 'availability=' + receiverToken(object) + ':' +
      coordinates.add(0).readU8().toString(16).padStart(2, '0') + ':' +
      coordinates.add(1).readU8().toString(16).padStart(2, '0') + ':' +
      hex32(current.availability) + ';';
  return current.availability;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x4401a8),
                    makeThiscallCallbackWrapper(targetAvailability, 1));

const placeCoordinate = new NativeFunction(
    address(0x44268c), 'void', ['pointer', 'uint8', 'uint8'], 'thiscall');
keepAlive.push(placeCoordinate);

function snapshot(vector) {
  current = vector;
  trace = '';
  receiver = Memory.alloc(16);
  receiver.writeByteArray(new Uint8Array(16).fill(vector.seed));
  address(0x4b422c).writeU8(vector.width);
  address(0x4b422d).writeU8(vector.height);
  placeCoordinate(receiver, vector.x, vector.y);
  return 'name=' + vector.name + ' trace=' + trace + ' bytes=' +
      bytesHex(receiver, 16);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
