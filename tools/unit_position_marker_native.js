const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let unitRecord = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanupWords === 0) code.push(0xc3);
  else code.push(0xc2, cleanupWords * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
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
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function label(pointer) {
  return pointer.equals(unitRecord) ? 'record' : 'other';
}

function recordHex() {
  return Array.from(new Uint8Array(unitRecord.readByteArray(0x80)), byte =>
    byte.toString(16).padStart(2, '0')).join('');
}

const writeOccupancy = new NativeCallback((coordinate, unitIndex) => {
  const coordinateLabel = coordinate.equals(unitRecord.add(6)) ?
      'coordinate' : 'other';
  event('write:' + coordinateLabel + ':' + hex32(u32(unitIndex) & 0xff) + ':' +
        hex32(coordinate.readU8()) + ':' + hex32(coordinate.add(1).readU8()));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const refreshActionMap = new NativeCallback(receiver => {
  event('refresh:' + label(receiver));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(writeOccupancy, refreshActionMap);
muteAudio();
Interceptor.replace(address(0x435900),
                    makeCdeclWrapper(writeOccupancy, 2));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallWrapper(refreshActionMap, 0, 0));
Interceptor.flush();

const refreshMarker = new NativeFunction(
    address(0x442abb), 'void', ['pointer'], 'thiscall');
const clearMarker = new NativeFunction(
    address(0x442ae4), 'void', ['pointer'], 'thiscall');
keepAlive.push(refreshMarker, clearMarker);

const rows = [];
for (const vector of vectors) {
  unitRecord = Memory.alloc(0x80);
  unitRecord.writeByteArray(
      new Array(0x80).fill(u32(vector.record_seed) & 0xff));
  unitRecord.add(4).writeU8(u32(vector.unit_index) & 0xff);
  unitRecord.add(6).writeU8(u32(vector.x) & 0xff);
  unitRecord.add(7).writeU8(u32(vector.y) & 0xff);
  current = vector;
  events = '';
  if (vector.operation === 'refresh') refreshMarker(unitRecord);
  else if (vector.operation === 'clear') clearMarker(unitRecord);
  else throw new Error('unknown unit position marker operation');
  rows.push('name=' + vector.name + ' record=' + recordHex() +
            ' events=' + events);
}

send({done: true, rows});
