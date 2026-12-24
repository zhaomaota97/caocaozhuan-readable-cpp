'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
let buffer = null;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function pointerAt(offset) {
  return buffer.add(offset);
}

function offsetOf(pointer) {
  return pointer.sub(buffer).toInt32() >>> 0;
}

function fill(bytes, offset) {
  const data = new Uint8Array(bytes.length / 2);
  for (let index = 0; index < data.length; index += 1) {
    data[index] = parseInt(bytes.substr(index * 2, 2), 16);
  }
  buffer.add(offset).writeByteArray(data);
}

function fields(operation) {
  return operation.split(':');
}

const operations = {
  memset: 0x3cb0,
  strcpy: 0x3e70,
  strcat: 0x3e80,
  strlen: 0x3f70,
  memmove: 0x4000,
  strncpy: 0x4750,
  memmove_duplicate: 0x5550,
};

function execute(operation) {
  const parts = fields(operation);
  if (parts[0] === 'fill') {
    fill(parts[2], parseHex(parts[1]));
    return 0xffffffff;
  }
  if (parts[0] === 'strlen') {
    return new NativeFunction(
        base.add(operations.strlen), 'uint32', ['pointer'], 'mscdecl')(
            pointerAt(parseHex(parts[1])));
  }
  let signature;
  let args;
  if (parts[0] === 'memset') {
    signature = ['pointer', 'int', 'uint32'];
    args = [pointerAt(parseHex(parts[1])), parseHex(parts[2]),
            parseHex(parts[3])];
  } else if (parts[0] === 'memmove' ||
             parts[0] === 'memmove_duplicate') {
    signature = ['pointer', 'pointer', 'uint32'];
    args = [pointerAt(parseHex(parts[1])), pointerAt(parseHex(parts[2])),
            parseHex(parts[3])];
  } else if (parts[0] === 'strncpy') {
    signature = ['pointer', 'pointer', 'uint32'];
    args = [pointerAt(parseHex(parts[1])), pointerAt(parseHex(parts[2])),
            parseHex(parts[3])];
  } else if (parts[0] === 'strcpy' || parts[0] === 'strcat') {
    signature = ['pointer', 'pointer'];
    args = [pointerAt(parseHex(parts[1])), pointerAt(parseHex(parts[2]))];
  } else {
    throw new Error('unknown AutoDLL CRT operation');
  }
  const address = base.add(operations[parts[0]]);
  return offsetOf(new NativeFunction(address, 'pointer', signature,
                                     'mscdecl')(...args));
}

function bufferText() {
  const bytes = buffer.readByteArray(0x40);
  return Array.from(new Uint8Array(bytes), value =>
    value.toString(16).padStart(2, '0')).join('');
}

try {
  const rows = vectors.map(vector => {
    buffer = Memory.alloc(0x100);
    buffer.writeByteArray(new Uint8Array(0x100).fill(0x5a));
    let result = 0xffffffff;
    for (const operation of vector.operations.split(';')) {
      if (operation.length) result = execute(operation);
    }
    const row = vector.name + ' ' + hex32(result) + ' ' + bufferText();
    send({progress: vector.name + ':done'});
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
