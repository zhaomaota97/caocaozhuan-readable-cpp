const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hexByte(value) {
  return value.toString(16).padStart(2, '0');
}

const resetCommandState = new NativeFunction(
    address(0x0045D7F4), 'void', ['pointer'], 'thiscall');

const rows = vectors.map(vector => {
  const memory = Memory.alloc(0x110);
  const bytes = new Uint8Array(memory.readByteArray(0x110));
  for (let index = 0; index < bytes.length; index++) {
    bytes[index] = (vector.seed + index * 73 + (index >> 3)) & 0xff;
  }
  memory.writeByteArray(bytes);
  resetCommandState(memory);
  const output = new Uint8Array(memory.readByteArray(0x110));
  let encoded = '';
  for (const value of output) encoded += hexByte(value);
  return vector.name + '|' + encoded;
});

send({rows});
