const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const kernel32 = Process.getModuleByName('kernel32.dll');
const createFileA = new NativeFunction(
    kernel32.getExportByName('CreateFileA'), 'pointer',
    ['pointer', 'uint', 'uint', 'pointer', 'uint', 'uint', 'pointer'],
    'stdcall');
const setFilePointer = new NativeFunction(
    kernel32.getExportByName('SetFilePointer'), 'uint',
    ['pointer', 'int', 'pointer', 'uint'], 'stdcall');
const writeFile = new NativeFunction(
    kernel32.getExportByName('WriteFile'), 'int',
    ['pointer', 'pointer', 'uint', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(createFileA, setFilePointer, writeFile);
let current = null;
let unit = null;
let trace = '';
let rangeIndex = 0;
let pathBuffer = null;
const resultPath = __RESULT_PATH__;
const resultPathBuffer = Memory.allocUtf8String(resultPath);
const resultHandle = createFileA(
    resultPathBuffer, 0x40000000, 1, ptr(0), 2, 0x80, ptr(0));

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function byteHex(value) {
  return (u32(value) & 0xff).toString(16).toUpperCase().padStart(2, '0');
}
function writeResult(text) {
  const buffer = Memory.allocUtf8String(text);
  const written = Memory.alloc(4);
  setFilePointer(resultHandle, 0, ptr(0), 0);
  writeFile(resultHandle, buffer, text.length, written, ptr(0));
}
function event(value) { trace += value + ';'; }
function recordBase() { return address(0x4b2c50); }
function record(index) { return recordBase().add((index & 0xff) * 0x24); }
function recordName(value) {
  const pointer = u32(value);
  if (pointer === u32(address(0x4b313c))) return 'r7';
  const base = u32(recordBase());
  if (pointer < base || pointer >= base + 8 * 0x24) return 'u';
  return 'r' + Math.floor((pointer - base) / 0x24);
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
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function wrapper(callback, stackCount, cleanup, includeEcx) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  if (includeEcx) code.push(0x51);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + (includeEcx ? 1 : 0)) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3);
  else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + (includeEcx ? 2 : 1)).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function installThiscall(value, callback, stackCount, cleanup) {
  Interceptor.replace(address(value),
                      wrapper(callback, stackCount, cleanup, true));
}

function patchCall(value, callback, stackCount, cleanup, includeEcx) {
  const stub = wrapper(callback, stackCount, cleanup, includeEcx);
  const relative = stub.toInt32() -
      address(value + 5).toInt32();
  const bytes = [0xe8, relative & 0xff, (relative >>> 8) & 0xff,
                 (relative >>> 16) & 0xff, (relative >>> 24) & 0xff];
  Memory.protect(address(value), 5, 'rwx');
  Memory.patchCode(address(value), 5, cursor => cursor.writeByteArray(bytes));
}

muteAudio();

const pointerSelfCallback = new NativeCallback(receiver => {
  event('self');
  return receiver;
}, 'pointer', ['pointer'], 'mscdecl');

const maskCallback = new NativeCallback((receiver, mask) => {
  const lowMask = u32(mask) & 0xff;
  const result = (receiver.add(0x0d).readU8() & lowMask) === lowMask ? 1 : 0;
  event('mask=' + recordName(receiver) + ':' + byteHex(mask) + ':' + result);
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const scoreCallback = new NativeCallback(receiver => {
  event('score=' + byteHex(current.score));
  return current.score & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const identityCallback = new NativeCallback((receiver, identity) => {
  event('identity=' + byteHex(identity));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const configurationCallback = new NativeCallback(receiver => {
  const value = receiver.add(0x0c).readU8();
  event('config=' + recordName(receiver) + ':' + byteHex(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const statusCallback = new NativeCallback(receiver => {
  const value = receiver.add(0x0e).readU8();
  event('status=' + recordName(receiver) + ':' + byteHex(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const statusMaskCallback = new NativeCallback((receiver, mask) => {
  const value = receiver.add(0x1e).readU8();
  const result = (value & (u32(mask) & 0xff)) !== 0 ? 1 : 0;
  event('status-mask=' + byteHex(mask) + ':' + result);
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const friendlyCallback = new NativeCallback(receiver => {
  const result = receiver.add(4).readU8() < 0x23 ? 1 : 0;
  event('friendly=' + result);
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const coordinatesCallback = new NativeCallback(receiver => {
  const value = receiver.add(6);
  event('coordinate=' + recordName(receiver) + ':' +
        byteHex(value.readU8()) + ',' + byteHex(value.add(1).readU8()));
  return value;
}, 'pointer', ['pointer'], 'mscdecl');

const copyPairCallback = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy=' + byteHex(source.readU8()) + ',' +
        byteHex(source.add(1).readU8()) + '=' +
        byteHex(destination.readU8()) + ',' +
        byteHex(destination.add(1).readU8()));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const rebuildCallback = new NativeCallback((receiver, ignored) => {
  event('rebuild=' + byteHex(ignored));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const fillCallback = new NativeCallback((coordinate, amount, unitIndex) => {
  event('fill=' + byteHex(coordinate.readU8()) + ',' +
        byteHex(coordinate.add(1).readU8()) + ':' + (amount | 0) + ':' +
        byteHex(unitIndex));
}, 'void', ['pointer', 'int', 'uint'], 'mscdecl');

const rangeCallback = new NativeCallback(
    (receiver, coordinate, budget, flags, referenceX, referenceY,
     adjacencyMode) => {
      const result = rangeIndex < current.rangeReturns.length
          ? current.rangeReturns[rangeIndex++] : 0xff;
      event('range=' + byteHex(coordinate.readU8()) + ',' +
            byteHex(coordinate.add(1).readU8()) + ':' + byteHex(budget) + ':' +
            byteHex(flags) + ':' + byteHex(referenceX) + ',' +
            byteHex(referenceY) + ':' + (adjacencyMode | 0) + '=' +
            byteHex(result));
      return result;
    }, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint', 'uint', 'int'],
    'mscdecl');

const pathCallback = new NativeCallback(
    (receiver, target, start, budget, finalizeMode) => {
      event('path=' + byteHex(target.readU8()) + ',' +
            byteHex(target.add(1).readU8()) + ':' + byteHex(start.readU8()) +
            ',' + byteHex(start.add(1).readU8()) + ':' + byteHex(budget) + ':' +
            byteHex(finalizeMode));
      return pathBuffer;
    }, 'pointer', ['pointer', 'pointer', 'pointer', 'uint', 'uint'],
    'mscdecl');

const routeCallback = new NativeCallback((receiver, budget) => {
  event('restore=' + byteHex(budget));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const commitCallback = new NativeCallback(receiver => {
  event('commit');
}, 'void', ['pointer'], 'mscdecl');

const neighborCallback = new NativeCallback(receiver => {
  event('neighbor');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const selectNeighborCallback = new NativeCallback(receiver => {
  event('select-neighbor');
}, 'void', ['pointer'], 'mscdecl');

const panelCallback = new NativeCallback(
    (receiver, mode, unitIndex, selectedIndex) => {
      event('panel=' + byteHex(mode) + ':' + byteHex(unitIndex) + ':' +
            byteHex(selectedIndex));
    }, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const fieldCallback = new NativeCallback((receiver, action) => {
  event('field=' + byteHex(action));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const bitsCallback = new NativeCallback((receiver, bits) => {
  receiver.add(0x0d).writeU8(
      receiver.add(0x0d).readU8() | (u32(bits) & 0xff));
  event('bits=' + byteHex(bits));
}, 'void', ['pointer', 'uint'], 'mscdecl');

keepAlive.push(pointerSelfCallback, maskCallback, scoreCallback,
               identityCallback, configurationCallback, statusCallback,
               statusMaskCallback, friendlyCallback, coordinatesCallback,
               copyPairCallback, rebuildCallback, fillCallback, rangeCallback,
               pathCallback, routeCallback, commitCallback, neighborCallback,
               selectNeighborCallback, panelCallback, fieldCallback,
               bitsCallback);

const hookSpecs = [
  ['thiscall', 0x425af0, maskCallback, 1, 1],
  ['thiscall', 0x43f74f, scoreCallback, 0, 0],
  ['thiscall', 0x45f710, pointerSelfCallback, 0, 0],
  ['thiscall', 0x45f650, identityCallback, 1, 1],
  ['thiscall', 0x418c90, configurationCallback, 0, 0],
  ['attach-store-status', 0x442669, null, 0, 0],
  ['thiscall', 0x4066e0, statusMaskCallback, 1, 1],
  ['thiscall', 0x406710, friendlyCallback, 0, 0],
  ['thiscall', 0x403360, coordinatesCallback, 0, 0],
  ['thiscall', 0x4065a0, copyPairCallback, 1, 1],
  ['attach-copy-word', 0x43b490, null, 0, 0],
  ['thiscall', 0x425ad0, statusCallback, 0, 0],
];
const callPatchSpecs = [
    [[0x43ae07], rebuildCallback, 1, 1, true],
    [[0x43aeb5, 0x43b0eb, 0x43b126], fillCallback, 3, 0, false],
    [[0x43aedb, 0x43af08, 0x43af4e, 0x43af98, 0x43b0b2, 0x43b10f,
      0x43b14c, 0x43b179, 0x43b1bf, 0x43b209, 0x43b22e, 0x43b258,
      0x43b2ca, 0x43b2ff, 0x43b341],
     rangeCallback, 6, 6, true],
    [[0x43af2d, 0x43af77, 0x43b19e, 0x43b1e8],
     pathCallback, 4, 4, true],
    [[0x43af5c, 0x43afa6, 0x43b1cd, 0x43b320],
     routeCallback, 1, 1, true],
    [[0x43b35a], commitCallback, 0, 0, true],
    [[0x43b362], neighborCallback, 0, 0, true],
    [[0x43b39b], selectNeighborCallback, 0, 0, true],
    [[0x43b3b5], panelCallback, 3, 3, true],
    [[0x43b3c3], fieldCallback, 1, 1, true],
    [[0x43b403], bitsCallback, 1, 1, true],
];
for (const spec of callPatchSpecs) {
  for (const call of spec[0])
    patchCall(call, spec[1], spec[2], spec[3], spec[4]);
}
for (const hook of hookSpecs) {
  if (hook[0] === 'thiscall') {
    installThiscall(hook[1], hook[2], hook[3], hook[4]);
  } else if (hook[0] === 'attach-store-status') {
    Interceptor.attach(address(hook[1]), {
      onEnter() {
        const value = this.context.esp.add(4).readU32();
        event('store-status=' + byteHex(value));
      }
    });
  } else if (hook[0] === 'attach-copy-word') {
    Interceptor.attach(address(hook[1]), {
      onEnter() {
        const receiver = this.context.ecx;
        event('word=' + byteHex(receiver.add(9).readU8()) + ',' +
              byteHex(receiver.add(10).readU8()));
      }
    });
  }
}
Interceptor.attach(address(0x43ad68), {
  onEnter() { event('clear-route'); }
});
Interceptor.attach(address(0x43b3d5), {
  onEnter() { event('special'); }
});
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x43ad1c), 'void', ['pointer'], 'thiscall');
keepAlive.push(invoke);

function prepare(vector) {
  current = vector;
  trace = '';
  rangeIndex = 0;
  pathBuffer = Memory.alloc(4);
  pathBuffer.writeU8(0x11);
  pathBuffer.add(1).writeU8(0);
  pathBuffer.add(2).writeU8(0);
  pathBuffer.add(3).writeU8(0);

  unit = Memory.alloc(0x50);
  unit.writeByteArray(new Uint8Array(0x50));
  recordBase().writeByteArray(new Uint8Array(8 * 0x24));

  unit.writeU32(vector.identity);
  unit.add(4).writeU8(vector.byte4);
  unit.add(6).writeU8(vector.unitX);
  unit.add(7).writeU8(vector.unitY);
  unit.add(8).writeU8(vector.index8);
  unit.add(9).writeU8(vector.savedX);
  unit.add(10).writeU8(vector.savedY);
  unit.add(0x0c).writeU8(vector.unitConfiguration);
  unit.add(0x0d).writeU8(vector.unitFlags);
  unit.add(0x0e).writeU8(vector.unitStatus);
  unit.add(0x1e).writeU8(vector.statusMask);

  record(0).add(6).writeU8(1);
  record(0).add(7).writeU8(2);
  if (vector.index8 < 8) {
    const selected = record(vector.index8);
    selected.add(6).writeU8(3);
    selected.add(7).writeU8(4);
    selected.add(9).writeU8(0x21);
    selected.add(10).writeU8(0x22);
    selected.add(0x0c).writeU8(vector.selectedConfiguration);
    selected.add(0x0e).writeU8(vector.selectedStatus);
  }
  record(7).add(6).writeU8(5);
  record(7).add(7).writeU8(6);
  record(7).add(0x0c).writeU8(vector.alternateConfiguration);
  record(7).add(0x0e).writeU8(2);
  const alternate = address(0x4b313c);
  alternate.writeByteArray(new Uint8Array(0x24));
  alternate.add(6).writeU8(5);
  alternate.add(7).writeU8(6);
  alternate.add(0x0c).writeU8(vector.alternateConfiguration);
  alternate.add(0x0e).writeU8(2);

  const state = address(0x4b2c20);
  state.writeByteArray(new Uint8Array(0x30));
  state.add(0x00).writeU8(0x70);
  state.add(0x01).writeU8(0x71);
  state.add(0x04).writeU8(vector.actionFlag);
  state.add(0x08).writeU8(vector.matched);
  state.add(0x18).writeU8(vector.boundaryX);
  state.add(0x19).writeU8(vector.boundaryY);
  state.add(0x24).writeU8(vector.chosen);
  state.add(0x2c).writeU8(0x33);
  address(0x4b2c1c).writeU32(0xffffffff);
  address(0x4b420c).writeU32(0);
}

function run(vector) {
  prepare(vector);
  invoke(unit);
  const state = address(0x4b2c20);
  const result = 'name=' + vector.name + ' events=' + trace + 'unit=' +
      byteHex(unit.add(0x0d).readU8()) + ',' + byteHex(unit.add(4).readU8()) +
      ',' + byteHex(unit.add(8).readU8()) + ',' +
      byteHex(unit.add(0x0c).readU8()) + ',' +
      byteHex(unit.add(0x0e).readU8()) + ',' +
      byteHex(unit.add(0x1e).readU8()) + ' state=' +
      byteHex(state.add(0).readU8()) + ',' +
      byteHex(state.add(1).readU8()) + ',' +
      byteHex(state.add(0x18).readU8()) + ',' +
      byteHex(state.add(0x19).readU8()) + ',' +
      byteHex(state.add(0x24).readU8()) + ',' +
      byteHex(state.add(4).readU8()) + ' route=' +
      address(0x4b2c1c).readU32().toString() + ' special=' +
      address(0x4b420c).readU32().toString();
  return result;
}

try {
  const rows = vectors.map(run);
  writeResult(JSON.stringify(rows));
} catch (error) {
  const message = String(error) + '\n' + error.stack + '\n' + trace;
  writeResult(JSON.stringify({error: message}));
}
