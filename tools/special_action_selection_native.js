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
function wordHex(value) {
  return u32(value).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }

function fixedOffset(value, base, length) {
  const relative = (u32(value) - base) >>> 0;
  return relative < length ? 'fixed:' + wordHex(relative) : 'other';
}
function fixedLabel(value, base, length) {
  return fixedOffset(value, base, length).startsWith('fixed:') ? 'fixed' : 'other';
}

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

const prepare = new NativeCallback((_unit) => {
  event('prepare');
}, 'void', ['pointer'], 'mscdecl');

const readMode = new NativeCallback((_unit) => {
  const value = current.mode_index++ === 0
      ? current.mode1 : current.mode2;
  event('mode=' + byteHex(value));
  return value & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');

const selectRange = new NativeCallback(
    (map, unitIndex, mode, friendly, sentinel) => {
      event('range=' + fixedLabel(map, 0x004b4250, 1) + ':' +
            byteHex(unitIndex) + ':' + byteHex(mode) + ':' +
            byteHex(friendly) + ':' + byteHex(sentinel));
      return current.selection1 & 0xff;
    }, 'uchar', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const setSelection = new NativeCallback((unitIndex, selection) => {
  event('set=' + byteHex(unitIndex) + ':' + byteHex(selection));
}, 'void', ['uint', 'uint'], 'mscdecl');

const applySelection = new NativeCallback((table, unitIndex, selection) => {
  event('apply=' + fixedLabel(table, 0x004927f0, 1) + ':' +
        byteHex(unitIndex) + ':' + byteHex(selection));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const isAvailable = new NativeCallback((record) => {
  event('available=' + fixedOffset(record, 0x004b2c50, 0x2400) + ':' +
        byteHex(current.available));
  return current.available & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const hasMarker = new NativeCallback((record, marker) => {
  event("marker='" + String.fromCharCode(marker & 0xff) + "':" +
        fixedOffset(record, 0x004a1b68, 0x4800) + ':' +
        byteHex(current.marker));
  return current.marker & 0xff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const resolveBuffer = new NativeCallback((owner, offset, secondary, alignment) => {
  event('buffer=' + fixedLabel(owner, 0x004aeb38, 1) + ':' +
        wordHex(offset) + ':' + wordHex(secondary) + ':' +
        wordHex(alignment));
  return ptr(0x004e0000 + (u32(offset) & 0xffff));
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const fillMap = new NativeCallback((buffer, length, value) => {
  event('fill=' + fixedLabel(buffer, 0x004e12c0, 1) + ':' +
        wordHex(length) + ':' + byteHex(value));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const click = new NativeCallback((_unit, coordinate, mode, selectionMode, flag) => {
  event('click=' + byteHex(coordinate.readU8()) + ':' +
        byteHex(coordinate.add(1).readU8()) + ':' + byteHex(mode) + ':' +
        byteHex(selectionMode) + ':' + byteHex(flag));
  return current.selection2 & 0xff;
}, 'uchar', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const setMask = new NativeCallback((_unit, mask) => {
  mask &= 0xff;
  event('mask=' + byteHex(mask));
  unit.add(0x0d).writeU8(unit.add(0x0d).readU8() & ~mask);
  unit.add(0x0d).writeU8(unit.add(0x0d).readU8() | mask);
}, 'void', ['pointer', 'uint'], 'mscdecl');

const refreshMap = new NativeCallback((_map) => {
  event('refresh');
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(prepare, readMode, selectRange, setSelection, applySelection,
               isAvailable, hasMarker, resolveBuffer, fillMap, click, setMask,
               refreshMap);
muteAudio();
Interceptor.replace(address(0x43f917), makeThiscallWrapper(prepare, 0, 0));
Interceptor.replace(address(0x43f8be), makeThiscallWrapper(readMode, 0, 0));
Interceptor.replace(address(0x45533d), makeThiscallWrapper(selectRange, 4, 4));
Interceptor.replace(address(0x435829), makeCdeclWrapper(setSelection, 2));
Interceptor.replace(address(0x4064f1), makeThiscallWrapper(applySelection, 2, 2));
Interceptor.replace(address(0x472c90), makeThiscallWrapper(isAvailable, 0, 0));
Interceptor.replace(address(0x407a09), makeThiscallWrapper(hasMarker, 1, 1));
Interceptor.replace(address(0x47fa40), makeThiscallWrapper(resolveBuffer, 3, 3));
Interceptor.replace(address(0x47fd13), makeCdeclWrapper(fillMap, 3));
Interceptor.replace(address(0x436586), makeThiscallWrapper(click, 4, 4));
Interceptor.replace(address(0x442718), makeThiscallWrapper(setMask, 1, 1));
Interceptor.replace(address(0x453b13), makeThiscallWrapper(refreshMap, 0, 0));
Interceptor.flush();

const runSelection = new NativeFunction(
    address(0x43dada), 'void', ['pointer', 'pointer'], 'fastcall');
keepAlive.push(runSelection);

function snapshot(vector) {
  current = Object.assign({}, vector, {mode_index: 0});
  events = '';
  unit = Memory.alloc(0x20);
  unit.writeByteArray(new Array(0x20).fill(0));
  unit.writeU32(vector.action);
  unit.add(4).writeU8(vector.unit_index);
  unit.add(6).writeU8(vector.coordinate_x);
  unit.add(7).writeU8(vector.coordinate_y);
  unit.add(0x0d).writeU8(0x91);
  runSelection(unit, ptr(0));
  return 'name=' + vector.name + ' trace=' + events + ' unit=' +
      wordHex(vector.action) + ':' + byteHex(unit.add(4).readU8()) + ':' +
      byteHex(unit.add(6).readU8()) + ':' +
      byteHex(unit.add(7).readU8()) + ':' +
      byteHex(unit.add(0x0d).readU8());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
