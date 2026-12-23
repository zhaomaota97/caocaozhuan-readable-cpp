const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const receiverSize = 0x700;
const orderOffset = 0x0c;
const auxiliaryOffset = 0x254;
const firstWordOffset = 0x80;
const secondWordOffset = 0x2d4;
const unitRecordBase = 0x004b2c50;
const unitRecordStride = 0x24;

function address(va) { return moduleBase.add(va - 0x400000); }
function hex2(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(() => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(() => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let callback = noAudio;
      if (name === 'winmm.dll') {
        callback = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String() ===
                   'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(callback);
    }
  }
}

function recordSlotCount(receiver) {
  let count = 0;
  while (count < 18 && receiver.add(orderOffset + count).readU8() !== 0xff) {
    count += 1;
  }
  if (count >= 18) {
    let bytes = '';
    for (let index = 0; index < 24; index += 1) {
      bytes += hex2(receiver.add(orderOffset + index).readU8());
    }
    throw new Error('unit order terminator is absent: ' + bytes);
  }
  return count;
}

function snapshot(vector) {
  const receiver = Memory.alloc(receiverSize);
  receiver.writeByteArray(new Array(receiverSize).fill(0xa5));
  const units = address(unitRecordBase);
  units.writeByteArray(new Array(0x24 * 256).fill(0));
  for (const coordinate of vector.coordinates) {
    const record = units.add(coordinate.unit * unitRecordStride);
    record.add(6).writeU8(coordinate.x);
    record.add(7).writeU8(coordinate.y);
  }
  for (let index = 0; index < vector.order.length; index += 1) {
    receiver.add(orderOffset + index).writeU8(vector.order[index]);
    receiver.add(auxiliaryOffset + index).writeU8((0x40 + index) & 0xff);
    receiver.add(firstWordOffset + index * 4).writeU32((0x80000000 + index) >>> 0);
    receiver.add(secondWordOffset + index * 4).writeU32((0x40000000 + index) >>> 0);
  }

  target(receiver);
  const count = recordSlotCount(receiver);
  let trace = 'name=' + vector.name + ' order=';
  for (let index = 0; index < count; index += 1) {
    trace += hex2(receiver.add(orderOffset + index).readU8());
  }
  trace += ' aux=';
  for (let index = 0; index < count; index += 1) {
    trace += hex2(receiver.add(auxiliaryOffset + index).readU8());
  }
  trace += ' first=';
  for (let index = 0; index < count; index += 1) {
    trace += hex8(receiver.add(firstWordOffset + index * 4).readU32());
  }
  trace += ' second=';
  for (let index = 0; index < count; index += 1) {
    trace += hex8(receiver.add(secondWordOffset + index * 4).readU32());
  }
  return trace;
}

muteAudio();
const callStub = Memory.alloc(32);
Memory.patchCode(callStub, 15, code => code.writeByteArray([
  0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08, 0xb8,
  0, 0, 0, 0, 0xff, 0xd0, 0x5d, 0xc3,
]));
callStub.add(7).writePointer(address(0x425452));
const target = new NativeFunction(
    callStub, 'void', ['pointer'], 'mscdecl');
keepAlive.push(callStub, target);

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
