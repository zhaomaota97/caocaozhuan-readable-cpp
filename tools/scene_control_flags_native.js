const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let stream = null;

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
function streamToken(pointer) {
  return pointer.equals(stream) ? 'stream' : 'other';
}
function bytesHex(pointer, size) {
  let output = '';
  for (let index = 0; index < size; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
}

const readCommand = new NativeCallback((object, selector) => {
  trace += 'read=' + streamToken(object) + ':' + hex32(selector) + ':' +
      hex32(current.command) + ';';
  return current.command;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(address(0x4183f7),
                    makeThiscallCallbackWrapper(readCommand, 1));

const updateFlags = new NativeFunction(
    address(0x416fd8), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(updateFlags);
const state = address(0x4b0770);

function snapshot(vector) {
  current = vector;
  trace = '';
  stream = Memory.alloc(8);
  state.writeByteArray(new Uint8Array(0x30).fill(vector.seed));
  const result = updateFlags(stream);
  return 'name=' + vector.name + ' ret=' + hex32(result) + ' trace=' +
      trace + ' state=' + bytesHex(state, 0x30);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
