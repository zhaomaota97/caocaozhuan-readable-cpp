'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const context = base.add(0x9570);
const keepAlive = [];

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function bytesAsHex(address, size, normalizedPointerOffset = -1) {
  const bytes = new Uint8Array(address.readByteArray(size));
  if (normalizedPointerOffset >= 0) {
    const value = 0x10000000 + (base.add(0x2590).toUInt32() - base.toUInt32());
    bytes[normalizedPointerOffset] = value & 0xff;
    bytes[normalizedPointerOffset + 1] = (value >>> 8) & 0xff;
    bytes[normalizedPointerOffset + 2] = (value >>> 16) & 0xff;
    bytes[normalizedPointerOffset + 3] = (value >>> 24) & 0xff;
  }
  return Array.from(bytes)
      .map(value => value.toString(16).padStart(2, '0')).join('');
}

function makeCaptureWrapper() {
  const trampoline = Memory.alloc(64);
  const code = [
    0x55,
    0x53,
    0x57,
    0x8b, 0x7c, 0x24, 0x10,
    0x8b, 0x44, 0x24, 0x14,
    0x8b, 0x5c, 0x24, 0x18,
    0x8b, 0x4c, 0x24, 0x1c,
    0x8b, 0x6c, 0x24, 0x20,
    0x8b, 0x54, 0x24, 0x24,
    0x52,
    0xe8, 0, 0, 0, 0,
    0x89, 0x07,
    0x89, 0x5f, 0x04,
    0x89, 0x4f, 0x08,
    0x89, 0x57, 0x0c,
    0x89, 0x6f, 0x10,
    0x5f,
    0x5b,
    0x5d,
    0xc3,
  ];
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const callOffset = 28;
  const nextOffset = callOffset + 5;
  trampoline.add(callOffset + 1).writeS32(
      base.add(0x4416).sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32', 'pointer', 'uint32'],
      'mscdecl');
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const wrapper = makeCaptureWrapper();

function snapshot(vector) {
  const registers = Memory.alloc(20);
  registers.writeByteArray(new Uint8Array(20));
  const frame = Memory.alloc(16);
  frame.writeByteArray(new Uint8Array(16).fill(vector.preservation));
  frame.add(8).writeU32(vector.frame_value);
  context.add(4).writeU32(0x11111111);
  context.add(8).writeU32(0x22222222);
  context.add(12).writeU32(0x33333333);

  wrapper(registers, vector.accumulator, vector.preservation,
          vector.selected, frame, 0xdecafbad);

  const returned = registers.readU32();
  const preservedEbx = registers.add(4).readU32();
  const preservedEcx = registers.add(8).readU32();
  const untouchedEdx = registers.add(12).readU32();
  const capturedEbp = registers.add(16).readU32();
  if (returned !== vector.accumulator ||
      preservedEbx !== vector.preservation ||
      preservedEcx !== vector.selected ||
      untouchedEdx !== 0xdecafbad ||
      capturedEbp !== frame.toUInt32()) {
    throw new Error('AutoDLL register contract mismatch for ' + vector.name);
  }

  const accumulator = context.add(4).readU32();
  const selected = context.add(8).readU32();
  const framePointer = context.add(12).readU32();
  if (accumulator !== vector.accumulator ||
      selected !== vector.frame_value ||
      framePointer !== frame.toUInt32()) {
    throw new Error('AutoDLL exception-context mismatch for ' + vector.name);
  }

  return 'name=' + vector.name + ' selected=' + hex32(selected) +
      ' accumulator=' + hex32(accumulator) + ' frame_match=1';
}

try {
  const rows = vectors.map(snapshot);
  rows.push('seh_prolog=' + bytesAsHex(base.add(0x253c), 59, 1));
  rows.push('seh_epilog=' + bytesAsHex(base.add(0x2577), 17));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
