'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
let buffer = null;
let characterTypes = null;
let classificationTable = null;
let classificationData = null;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function pointerAt(offset) {
  return buffer.add(offset);
}

function fill(bytes, offset) {
  const data = new Uint8Array(bytes.length / 2);
  for (let index = 0; index < data.length; index += 1) {
    data[index] = parseInt(bytes.substr(index * 2, 2), 16);
  }
  buffer.add(offset).writeByteArray(data);
}

function bufferDigest() {
  const bytes = buffer.readByteArray(0x80);
  let digest = 14695981039346656037n;
  for (const value of new Uint8Array(bytes)) {
    digest ^= BigInt(value);
    digest = BigInt.asUintN(64, digest * 1099511628211n);
  }
  return digest.toString(16).padStart(16, '0');
}

function characterTypeText() {
  let text = '';
  for (let index = 0; index < 8; index += 1) {
    text += characterTypes.add(index * 2).readU16().toString(16)
      .padStart(4, '0');
  }
  return text;
}

function resetState() {
  buffer = Memory.alloc(0x200);
  buffer.writeByteArray(new Uint8Array(0x200).fill(0x5a));
  characterTypes = Memory.alloc(0x200);
  characterTypes.writeByteArray(new Uint8Array(0x200).fill(0xa5));
  classificationTable = Memory.alloc(0x202);
  for (let index = 0; index <= 0x100; index += 1) {
    classificationTable.add(index * 2).writeU16(index);
  }
  classificationData = Memory.alloc(0x4c);
  classificationData.writeByteArray(new Uint8Array(0x4c).fill(0));
  classificationData.add(4).writeU32(936);
  classificationData.add(0x48).writePointer(classificationTable);
}

function call(address, returnType, signature, args) {
  return new NativeFunction(base.add(address), returnType, signature,
                            'mscdecl')(...args);
}

function execute(operation) {
  const parts = operation.split(':');
  let result = 0xffffffff;
  let extra = 0;
  if (parts[0] === 'fill') {
    fill(parts[2], parseHex(parts[1]));
  } else if (parts[0] === 'ansi') {
    result = call(0x5bf9, 'int', ['uint32'], [parseHex(parts[1])]) >>> 0;
  } else if (parts[0] === 'parse') {
    result = call(0x5b71, 'int', ['pointer'], [
      pointerAt(parseHex(parts[1])),
    ]) >>> 0;
  } else if (parts[0] === 'classify') {
    result = call(0x5e05, 'uint32',
                  ['pointer', 'uint32', 'uint32'],
                  [classificationData, parseHex(parts[1]),
                   parseHex(parts[2])]) >>> 0;
  } else if (parts[0] === 'gettype') {
    result = call(0x4f48, 'int',
                  ['uint32', 'pointer', 'int', 'pointer', 'uint32', 'uint32',
                   'int'],
                  [parseHex(parts[1]), pointerAt(parseHex(parts[2])),
                   parseHex(parts[3]), characterTypes, parseHex(parts[4]),
                   parseHex(parts[5]), parseHex(parts[6])]) >>> 0;
  } else if (parts[0] === 'map') {
    result = call(0x5190, 'int',
                  ['uint32', 'uint32', 'pointer', 'int', 'pointer', 'int',
                   'uint32', 'int'],
                  [parseHex(parts[1]), parseHex(parts[2]),
                   pointerAt(parseHex(parts[3])), parseHex(parts[4]),
                   pointerAt(parseHex(parts[5])), parseHex(parts[6]),
                   parseHex(parts[7]), parseHex(parts[8])]) >>> 0;
  } else if (parts[0] === 'convert') {
    const length = Memory.alloc(4);
    length.writeU32(parseHex(parts[4]));
    const output = call(0x5c3c, 'pointer',
                        ['uint32', 'uint32', 'pointer', 'pointer', 'pointer',
                         'int'],
                        [parseHex(parts[1]), parseHex(parts[2]),
                         pointerAt(parseHex(parts[3])), length,
                         pointerAt(parseHex(parts[5])), parseHex(parts[6])]);
    result = output.isNull()
      ? 0xffffffff
      : output.sub(buffer).toInt32() >>> 0;
    extra = length.readU32();
  } else {
    throw new Error('unknown AutoDLL locale operation');
  }
  return [result, extra];
}

try {
  const rows = vectors.map(vector => {
    resetState();
    let result = 0xffffffff;
    let extra = 0;
    for (const operation of vector.operations.split(';')) {
      if (operation.length) [result, extra] = execute(operation);
    }
    const row = vector.name + ' ' + hex32(result) + ' ' + hex32(extra) +
      ' ' + characterTypeText() + ' ' + bufferDigest();
    send({progress: vector.name + ':done'});
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
