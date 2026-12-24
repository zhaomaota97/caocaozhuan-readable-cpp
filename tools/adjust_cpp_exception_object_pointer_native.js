const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}

const invoke = new NativeFunction(
    address(0x004826f0), 'uint32', ['uint32', 'pointer'], 'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  const object = Memory.alloc(64);
  const virtualBase = Memory.alloc(32);
  object.writeByteArray(new Array(64).fill(0));
  virtualBase.writeByteArray(new Array(32).fill(0xa5));
  if (vector.virtualBaseIndex >= 0) {
    const virtualBaseEntry = virtualBase.add(8);
    object.add(vector.virtualBaseIndex).writePointer(virtualBaseEntry);
    virtualBaseEntry.add(vector.virtualBaseDelta).writeS32(vector.value | 0);
  }
  const adjustment = Memory.alloc(12);
  adjustment.writeU32(vector.baseOffset >>> 0);
  adjustment.add(4).writeS32(vector.virtualBaseIndex | 0);
  adjustment.add(8).writeS32(vector.virtualBaseDelta | 0);
  const base = object.toUInt32();
  const result = invoke(base, adjustment) >>> 0;
  keepAlive.push(object, virtualBase, adjustment);
  return 'name=' + vector.name + ' delta=' + hex8(result - base);
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
