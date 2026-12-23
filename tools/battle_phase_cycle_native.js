const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let stateRecord = null;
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

function preferredVa(pointer) {
  return ((pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0);
}

function receiverName(pointer) {
  if (pointer.equals(stateRecord)) return 'record';
  const va = preferredVa(pointer);
  const unitBase = 0x4b2c50;
  const stride = 0x24;
  if (va >= unitBase && va < unitBase + 0x73 * stride &&
      (va - unitBase) % stride === 0)
    return 'unit:' + hex32((va - unitBase) / stride);
  return 'other';
}

function recordHex() {
  return Array.from(new Uint8Array(stateRecord.readByteArray(0x524)), byte =>
    byte.toString(16).padStart(2, '0')).join('');
}

const refreshRoundIndicator = new NativeCallback(receiver => {
  event('reset:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

const renderPhaseTransition = new NativeCallback(
    (receiver, stage, enemyPhase, preserveUnits) => {
      event('render:' + receiverName(receiver) + ':' + hex32(stage) + ':' +
            hex32(enemyPhase) + ':' + hex32(preserveUnits));
    }, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const pollFixedScene = new NativeCallback(receiver => {
  event('poll:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

const addUnitActions = new NativeCallback(receiver => {
  event('availability:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

const advanceUnitActionSlots = new NativeCallback(receiver => {
  event('advance:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

const prepareUnitActions = new NativeCallback((receiver, enemyPhase) => {
  event('prepare:' + receiverName(receiver) + ':' + hex32(enemyPhase));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const finalizeUnitActions = new NativeCallback(receiver => {
  event('finalize:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

const toggleStatusUi = new NativeCallback(enabled => {
  event('status:' + hex32(enabled));
}, 'void', ['uint'], 'mscdecl');

const executeRoundBody = new NativeCallback(receiver => {
  event('execute:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

const completeRound = new NativeCallback(receiver => {
  event('complete:' + receiverName(receiver));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(refreshRoundIndicator, renderPhaseTransition, pollFixedScene,
               addUnitActions, advanceUnitActionSlots, prepareUnitActions,
               finalizeUnitActions, toggleStatusUi, executeRoundBody,
               completeRound);
muteAudio();
Interceptor.replace(address(0x449eca),
                    makeThiscallWrapper(refreshRoundIndicator, 0, 0));
Interceptor.replace(address(0x44ac28),
                    makeThiscallWrapper(renderPhaseTransition, 3, 3));
Interceptor.replace(address(0x44c601),
                    makeThiscallWrapper(pollFixedScene, 0, 0));
Interceptor.replace(address(0x43c7d6),
                    makeThiscallWrapper(addUnitActions, 0, 0));
Interceptor.replace(address(0x43c975),
                    makeThiscallWrapper(advanceUnitActionSlots, 0, 0));
Interceptor.replace(address(0x44df61),
                    makeThiscallWrapper(prepareUnitActions, 1, 1));
Interceptor.replace(address(0x43cddd),
                    makeThiscallWrapper(finalizeUnitActions, 0, 0));
Interceptor.replace(address(0x449de6),
                    makeCdeclWrapper(toggleStatusUi, 1));
Interceptor.replace(address(0x44e0d9),
                    makeThiscallWrapper(executeRoundBody, 0, 0));
Interceptor.replace(address(0x44e851),
                    makeThiscallWrapper(completeRound, 0, 0));
Interceptor.flush();

const executePhaseCycle = new NativeFunction(
    address(0x44ed93), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(executePhaseCycle);

const rows = [];
for (const vector of vectors) {
  stateRecord = Memory.alloc(0x524);
  stateRecord.writeByteArray(
      new Array(0x524).fill(u32(vector.record_seed) & 0xff));
  stateRecord.add(1).writeU8(u32(vector.flag_byte) & 0xff);
  stateRecord.add(2).writeU8(u32(vector.stage_byte) & 0xff);
  stateRecord.add(3).writeU8(u32(vector.trailing_byte) & 0xff);
  events = '';
  executePhaseCycle(stateRecord, u32(vector.enemy_phase));
  rows.push('name=' + vector.name + ' state=' + recordHex() +
            ' events=' + events);
}

send({done: true, rows});
