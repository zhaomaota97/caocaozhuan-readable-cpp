const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(rva) { return moduleBase.add(rva - 0x400000); }

const formatName = new NativeFunction(
    address(0x41a995), 'void', ['pointer', 'uint', 'int'], 'mscdecl');

function snapshot(vector) {
  const output = Memory.alloc(32);
  output.writeByteArray(new Array(32).fill(0xa5));
  formatName(output, vector.stage >>> 0, vector.kind | 0);
  return Array.from(new Uint8Array(output.readByteArray(32)), value =>
      value.toString(16).padStart(2, '0')).join('').toUpperCase();
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
