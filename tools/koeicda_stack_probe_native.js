'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function makeProbe(size) {
  const stub = Memory.alloc(64);
  const code = [
    0x53,
    0x89, 0xe3,
    0xb8, size & 0xff, (size >>> 8) & 0xff,
    (size >>> 16) & 0xff, (size >>> 24) & 0xff,
    0xe8, 0, 0, 0, 0,
    0x89, 0xd8,
    0x29, 0xe0,
    0x89, 0xdc,
    0x5b,
    0xc2, 0x04, 0x00,
  ];
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  const returnAddress = stub.add(13);
  const relative = base.add(0x21C0).sub(returnAddress).toInt32();
  stub.add(9).writeS32(relative);
  keepAlive.push(stub);
  return new NativeFunction(stub, 'uint', ['uint'], 'stdcall');
}

try {
  const rows = vectors.map(vector => {
    const probe = makeProbe(vector.size >>> 0);
    keepAlive.push(probe);
    const delta = probe(vector.size >>> 0) >>> 0;
    return 'name=' + vector.name + ' delta=' + hex32(delta);
  });
  send({done: true, rows});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
