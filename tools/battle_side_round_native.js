const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const unitRecordBase = 0x4b2c50;
const unitStride = 0x24;
const unitCount = 0x73;
let current = null;
let events = '';
let pumpCount = 0;
let cleanupCount = 0;
let state = null;
let records = null;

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

function makeThiscallEntry(target, argumentCount) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d,
                0xc2, argumentCount * 4, 0];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(7).writePointer(target);
  keepAlive.push(stub);
  return stub;
}

function preferredVa(pointer) {
  return ((pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0);
}

function recordIndex(pointer) {
  const va = preferredVa(pointer);
  if (va < unitRecordBase ||
      va >= unitRecordBase + unitCount * unitStride ||
      (va - unitRecordBase) % unitStride !== 0) return 0xff;
  return ((va - unitRecordBase) / unitStride) >>> 0;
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
  for (let descriptor = moduleBase.add(importRva);;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0;; index += 1) {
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

const pumpWindowMessage = new NativeCallback(() => {
  event('pump:' + hex32(pumpCount));
  pumpCount += 1;
  if (u32(current.interrupt_after_pumps) === pumpCount) {
    state.add(1).writeU8(1);
    event('interrupt');
  }
}, 'void', [], 'mscdecl');

const renderPhaseTransition = new NativeCallback(
    (_object, stage, enemyPhase, preserveUnits) => {
      event('transition:00000001:' + hex32(stage & 0xff) + ':' +
            hex32(enemyPhase) + ':' + hex32(preserveUnits));
    }, 'void', ['pointer', 'uchar', 'int', 'int'], 'mscdecl');

const pollFixedScene = new NativeCallback(
    () => { event('poll'); }, 'void', [], 'mscdecl');
const addAvailableActions = new NativeCallback(pointer => {
  event('add:' + hex32(recordIndex(pointer)));
}, 'void', ['pointer'], 'mscdecl');
const cycleUnitActionSlots = new NativeCallback(pointer => {
  event('cycle:' + hex32(recordIndex(pointer)));
}, 'void', ['pointer'], 'mscdecl');
const applySideUnitDamage = new NativeCallback((_object, side) => {
  event('damage:' + hex32(side));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const applyOutcomeDelta = new NativeCallback(pointer => {
  event('outcome:' + hex32(recordIndex(pointer)));
}, 'void', ['pointer'], 'mscdecl');
const assignBattleOrder = new NativeCallback((_object, side) => {
  event('assign:' + hex32(side));
}, 'void', ['pointer', 'uint'], 'mscdecl');

function recordByte(pointer, offset) {
  const index = recordIndex(pointer);
  return index < unitCount ? records.add(index * unitStride + offset).readU8() : 0;
}

const readConfiguration = new NativeCallback(pointer => {
  const index = recordIndex(pointer);
  event('config:' + hex32(index));
  return recordByte(pointer, 0x0c);
}, 'uchar', ['pointer'], 'mscdecl');

const readDefaultActionState = new NativeCallback(pointer => {
  const index = recordIndex(pointer);
  event('action-state:' + hex32(index));
  return recordByte(pointer, 0x0b);
}, 'uchar', ['pointer'], 'mscdecl');

const readUnitStatus = new NativeCallback(pointer => {
  const index = recordIndex(pointer);
  event('status:' + hex32(index));
  return recordByte(pointer, 0x0e);
}, 'uchar', ['pointer'], 'mscdecl');

const testUnitMask = new NativeCallback((pointer, mask) => {
  const index = recordIndex(pointer);
  event('mask:' + hex32(index) + ':' + hex32(mask));
  return index < unitCount &&
      (recordByte(pointer, 0x0d) & (mask & 0xff)) === (mask & 0xff) ? 1 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const readMapFlags = new NativeCallback(() => {
  event('map-flags');
  return moduleBase.add(0x4b4230 - 0x400000).readU8();
}, 'uint', [], 'mscdecl');
const updateGameWindowCursor = new NativeCallback(value => {
  event('cursor:' + hex32(value));
}, 'void', ['uint'], 'mscdecl');

const completeActionUnitUpdate = new NativeCallback(pointer => {
  const index = recordIndex(pointer);
  event('complete:' + hex32(index));
  if (u32(current.complete_sets_candidate) !== 0 && index < unitCount) {
    records.add(index * unitStride + 0x0d).writeU8(
        records.add(index * unitStride + 0x0d).readU8() | 0x02);
  }
}, 'void', ['pointer'], 'mscdecl');

const readGameWindow = new NativeCallback(() => {
  event('game-window');
  return moduleBase.add(0x4b6a68 - 0x400000).readU32();
}, 'uint', [], 'mscdecl');

const sendWindowMessage = new NativeCallback((window, message, first, second) => {
  event('send:' + hex32(window) + ':' + hex32(message) + ':' +
        hex32(first) + ':' + hex32(second));
  return 0;
}, 'uint', ['uint', 'uint', 'uint', 'uint'], 'stdcall');

const executeSelectedUnitAction = new NativeCallback((_object, index) => {
  event('execute:' + hex32(0x4b5df0) + ':' + hex32(index & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const cleanupInactiveUnits = new NativeCallback(() => {
  event('cleanup');
  cleanupCount += 1;
  if (u32(current.reset_after_cleanup) === cleanupCount) {
    state.add(0x504).writeU32(1);
    event('request-dispatch');
  }
}, 'void', [], 'mscdecl');

const refreshActionMap = new NativeCallback(pointer => {
  event('refresh-map:' + hex32(recordIndex(pointer)));
}, 'void', ['pointer'], 'mscdecl');

const thiscallReplacements = [
  [0x44ac28, makeThiscallWrapper(renderPhaseTransition, 3, 3)],
  [0x44c601, makeThiscallWrapper(pollFixedScene, 0, 0)],
  [0x43c7d6, makeThiscallWrapper(addAvailableActions, 0, 0)],
  [0x43c975, makeThiscallWrapper(cycleUnitActionSlots, 0, 0)],
  [0x44df61, makeThiscallWrapper(applySideUnitDamage, 1, 1)],
  [0x43cddd, makeThiscallWrapper(applyOutcomeDelta, 0, 0)],
  [0x44da7a, makeThiscallWrapper(assignBattleOrder, 1, 1)],
  [0x418c90, makeThiscallWrapper(readConfiguration, 0, 0)],
  [0x425ab0, makeThiscallWrapper(readDefaultActionState, 0, 0)],
  [0x425ad0, makeThiscallWrapper(readUnitStatus, 0, 0)],
  [0x425af0, makeThiscallWrapper(testUnitMask, 1, 1)],
  [0x43ad1c, makeThiscallWrapper(completeActionUnitUpdate, 0, 0)],
  [0x45b5fe, makeThiscallWrapper(executeSelectedUnitAction, 1, 1)],
  [0x44cc03, makeThiscallWrapper(cleanupInactiveUnits, 0, 0)],
  [0x43fcc9, makeThiscallWrapper(refreshActionMap, 0, 0)],
];
for (const [rva, replacement] of thiscallReplacements)
  Interceptor.replace(address(rva), replacement);

const cdeclReplacements = [
  [0x47eac4, makeCdeclWrapper(pumpWindowMessage, 0)],
  [0x42b81b, makeCdeclWrapper(updateGameWindowCursor, 1)],
];
for (const [rva, replacement] of cdeclReplacements)
  Interceptor.replace(address(rva), replacement);

function replaceImport(rva, callback) {
  const slot = moduleBase.add(rva - 0x400000);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
replaceImport(0x4862f4, sendWindowMessage);

muteAudio();
Interceptor.flush();

const executeSideRoundStub = makeThiscallEntry(address(0x44e851), 1);
const executeSideRound = new NativeFunction(
    executeSideRoundStub, 'void', ['pointer'], 'stdcall');
keepAlive.push(executeSideRound);

function fnv1aBytes(bytes) {
  let hash = 0x811c9dc5;
  for (const byte of bytes) {
    hash ^= byte;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function configureRecord(vector, prefix) {
  const index = u32(vector[prefix + '_index']);
  if (index >= unitCount) return;
  const base = index * unitStride;
  records.add(base + 0x0c).writeU8(2);
  records.add(base + 0x0b).writeU8(u32(vector[prefix + '_action_state']) & 0xff);
  records.add(base + 0x0e).writeU8(u32(vector[prefix + '_status']) & 0xff);
  let mask = 0;
  if (u32(vector[prefix + '_mask4']) !== 0) mask |= 0x04;
  if (u32(vector[prefix + '_mask2']) !== 0) mask |= 0x02;
  records.add(base + 0x0d).writeU8(mask);
}

function snapshot(vector) {
  current = vector;
  events = '';
  pumpCount = 0;
  cleanupCount = 0;
  records = Memory.alloc(unitCount * unitStride);
  records.writeByteArray(new Uint8Array(unitCount * unitStride));
  configureRecord(vector, 'phase0');
  configureRecord(vector, 'phase1');
  moduleBase.add(0x4b4230 - 0x400000).writeU8(vector.map_flags & 0xff);
  moduleBase.add(0x4b6a68 - 0x400000).writeU32(u32(vector.game_window));
  state = Memory.alloc(0x524);
  state.writeByteArray(new Uint8Array(0x524).fill(0xa5));
  state.add(1).writeU8(vector.state_flag & 0xff);
  state.add(2).writeU8(vector.state_stage & 0xff);
  executeSideRound(state);
  const eventBytes = Array.from({length: events.length},
                                (_, index) => events.charCodeAt(index));
  return 'name=' + vector.name + ' events=' + hex32(fnv1aBytes(eventBytes)) +
      ' state=' + hex32(fnv1aBytes(new Uint8Array(
          state.readByteArray(0x524)))) +
      ' units=' + hex32(fnv1aBytes(new Uint8Array(
          records.readByteArray(unitCount * unitStride))));
}

setTimeout(() => {
  try {
    const rows = [];
    for (const vector of vectors) {
      send({progress: vector.name});
      rows.push(snapshot(vector));
      send({trace: 'case-events:' + vector.name + '=' + events});
    }
    send({done: true, rows});
  } catch (error) {
    send({error: (error.stack || String(error)) + ' events=' + events});
  }
}, 0);
