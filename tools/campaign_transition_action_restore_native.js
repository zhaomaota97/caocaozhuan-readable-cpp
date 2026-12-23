const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let unit = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function byteHex(value) {
  return (u32(value) & 0xff).toString(16).padStart(2, '0');
}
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

const findUnit = new NativeCallback((identity) => {
  event('find=' + byteHex(identity));
  return current.found === 0 ? ptr(0xffffffff) : unit;
}, 'pointer', ['uint'], 'mscdecl');

const configurationType = new NativeCallback(() => {
  event('config=' + byteHex(current.configuration));
  return current.configuration & 0xff;
}, 'uchar', [], 'mscdecl');

const place = new NativeCallback((_unit, x, y) => {
  x = u32(x) & 0xff;
  y = u32(y) & 0xff;
  event('place=' + byteHex(x) + ',' + byteHex(y));
  unit.add(9).writeU8(x);
  unit.add(10).writeU8(y);
  unit.add(8).writeU8(0xff);
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const applyPosition = new NativeCallback((_unit, x, y, image, skip) => {
  event('apply=' + byteHex(x) + ',' + byteHex(y) + ',' +
        u32(image) + ',' + u32(skip));
  return 1;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const readStatus = new NativeCallback(() => {
  const value = unit.add(0x0e).readU8();
  event('status=' + byteHex(value));
  return value;
}, 'uchar', [], 'mscdecl');

const readBranch = new NativeCallback(() => {
  const value = unit.add(0x0d).readU8();
  event('branch=' + byteHex(value));
  return value;
}, 'uchar', [], 'mscdecl');

const copyCoordinateWord = new NativeCallback((_unit, output) => {
  output.writeU16(unit.add(9).readU8() |
                  (unit.add(10).readU8() << 8));
  event('word=' + byteHex(output.readU8()) +
        byteHex(output.add(1).readU8()));
  return output;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

function clearBits(mask) {
  mask &= 0xff;
  event('clear=' + byteHex(mask));
  unit.add(0x0d).writeU8(unit.add(0x0d).readU8() & ~mask);
}

function setBits(mask) {
  mask &= 0xff;
  event('set=' + byteHex(mask));
  unit.add(0x0d).writeU8(unit.add(0x0d).readU8() | mask);
}

const clearBranchBits = new NativeCallback((_unit, mask) => {
  clearBits(u32(mask));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const setBranchBits = new NativeCallback((_unit, mask) => {
  setBits(u32(mask));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const storeStatusCallback = new NativeCallback((_unit, value) => {
  value = u32(value) & 0xff;
  event('store-status=' + byteHex(value));
  if (value <= 7) unit.add(0x0e).writeU8(value);
}, 'void', ['pointer', 'uint'], 'mscdecl');

const occupant = new NativeCallback((coordinate) => {
  event('occupant=' + byteHex(coordinate.readU8()) + ',' +
        byteHex(coordinate.add(1).readU8()));
  return current.occupant & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');

const actionClass = new NativeCallback(() => {
  event('class=07');
  return 7;
}, 'uint', [], 'mscdecl');

const nearest = new NativeCallback((output, coordinate, value) => {
  event('nearest=' + byteHex(coordinate) + ',' +
        byteHex(u32(coordinate) >> 8) + ',' + byteHex(value));
  output.writeU16(current.nearest_x | (current.nearest_y << 8));
  return output;
}, 'pointer', ['pointer', 'uint', 'uint'], 'mscdecl');

const copyPair = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy=' + byteHex(destination.readU8()) + ',' +
        byteHex(destination.add(1).readU8()));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const completeUpdate = new NativeCallback(() => {
  event('complete');
}, 'void', [], 'mscdecl');

const forwardSaved = new NativeCallback((_unit, coordinate) => {
  const x = coordinate.readU8();
  const y = coordinate.add(1).readU8();
  event('forward=' + byteHex(x) + ',' + byteHex(y));
  unit.add(9).writeU8(x);
  unit.add(10).writeU8(y);
  unit.add(8).writeU8(0xff);
  return 1;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const storeTarget = new NativeCallback((_unit, value) => {
  value &= 0xff;
  event('target=' + byteHex(value));
  unit.add(0x0f).writeU8(value);
}, 'void', ['pointer', 'uint'], 'mscdecl');

const readUnitByte04 = new NativeCallback(() => {
  const value = unit.add(4).readU8();
  event('byte04=' + byteHex(value));
  return value;
}, 'uchar', [], 'mscdecl');

const selectImage = new NativeCallback((unitIndex, mode) => {
  event('select=' + byteHex(unitIndex) + ',' + byteHex(mode));
}, 'void', ['uint', 'uint'], 'mscdecl');

const refreshMap = new NativeCallback(() => {
  event('refresh');
}, 'void', [], 'mscdecl');

keepAlive.push(findUnit, configurationType, place, applyPosition,
               readStatus, readBranch, copyCoordinateWord, clearBranchBits,
               setBranchBits, storeStatusCallback, occupant, actionClass,
               nearest, copyPair, completeUpdate, forwardSaved, storeTarget,
               readUnitByte04, selectImage, refreshMap);
muteAudio();
Interceptor.replace(address(0x456079), makeCdeclWrapper(findUnit, 1));
Interceptor.replace(address(0x418c90), makeThiscallWrapper(configurationType, 0, 0));
Interceptor.replace(address(0x44268c), makeThiscallWrapper(place, 2, 2));
Interceptor.replace(address(0x442b03), makeThiscallWrapper(applyPosition, 4, 4));
Interceptor.replace(address(0x425ad0), makeThiscallWrapper(readStatus, 0, 0));
Interceptor.replace(address(0x425b50), makeThiscallWrapper(readBranch, 0, 0));
Interceptor.replace(address(0x43b490), makeThiscallWrapper(copyCoordinateWord, 1, 1));
Interceptor.replace(address(0x406690), makeThiscallWrapper(clearBranchBits, 1, 1));
Interceptor.replace(address(0x442718), makeThiscallWrapper(setBranchBits, 1, 1));
Interceptor.replace(address(0x442669), makeThiscallWrapper(storeStatusCallback, 1, 1));
Interceptor.replace(address(0x435884), makeCdeclWrapper(occupant, 1));
Interceptor.replace(address(0x43b470), makeThiscallWrapper(actionClass, 0, 0));
Interceptor.replace(address(0x43f040), makeCdeclWrapper(nearest, 3));
Interceptor.replace(address(0x4065a0), makeThiscallWrapper(copyPair, 1, 1));
Interceptor.replace(address(0x43ad1c), makeThiscallWrapper(completeUpdate, 0, 0));
Interceptor.replace(address(0x45b6d0), makeThiscallWrapper(forwardSaved, 1, 1));
Interceptor.replace(address(0x406670), makeThiscallWrapper(storeTarget, 1, 1));
Interceptor.replace(address(0x41c2b0), makeThiscallWrapper(readUnitByte04, 0, 0));
Interceptor.replace(address(0x435829), makeCdeclWrapper(selectImage, 2));
Interceptor.replace(address(0x43fcc9), makeThiscallWrapper(refreshMap, 0, 0));
Interceptor.flush();

const restoreUnit = new NativeFunction(
    address(0x459487), 'int',
    ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(restoreUnit);

function snapshot(vector) {
  current = vector;
  events = '';
  unit = Memory.alloc(0x30);
  unit.writeByteArray(new Array(0x30).fill(0));
  unit.add(4).writeU8(vector.byte04);
  unit.add(6).writeU8(vector.coordinate06);
  unit.add(7).writeU8(vector.coordinate07);
  unit.add(8).writeU8(0xff);
  unit.add(9).writeU8(vector.saved_x);
  unit.add(10).writeU8(vector.saved_y);
  unit.add(11).writeU8(0xa5);
  unit.add(13).writeU8(vector.branch);
  unit.add(14).writeU8(vector.status);
  address(0x4b422c).writeU8(vector.width);
  address(0x4b422d).writeU8(vector.height);
  const result = restoreUnit(
      ptr(0), vector.action, vector.x, vector.y, vector.target);
  let record = '';
  for (const offset of [4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15])
    record += byteHex(unit.add(offset).readU8());
  return 'name=' + vector.name + ' trace=' + events +
      ' result=' + (result | 0) + ' record=' + record;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
