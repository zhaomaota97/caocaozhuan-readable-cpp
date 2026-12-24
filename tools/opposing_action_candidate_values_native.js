const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) & 0xff).toString(16).padStart(2, '0');
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function original(value) {
  return (u32(value) - u32(moduleBase) + 0x400000) >>> 0;
}
function event(text) { events += text + ';'; }
function sequenceValue(values, index, fallback) {
  return values.length === 0 ? fallback >>> 0 :
      values[Math.min(index, values.length - 1)] >>> 0;
}
function unitRecord(index) {
  return address(0x4b2c50 + index * 0x24);
}
function unitIndex(pointer) {
  return ((original(pointer) - 0x4b2c50) / 0x24) & 0xff;
}
function actionIndex(pointer) {
  return ((original(pointer) - 0x4a1b68) / 0x48) & 0xff;
}
function sideOf(index) {
  for (const pair of current.vector.sides) {
    if (pair[0] === index) return pair[1] & 0xff;
  }
  return 0;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, 'rw-');
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function installThis(va, callback, argumentCount) {
  Interceptor.replace(address(va),
      makeThiscallWrapper(callback, argumentCount));
}

muteNativeAudioImports();

const configurationClass = new NativeCallback(record => {
  const index = unitIndex(record);
  current.configurationQueries += 1;
  const value = current.vector.configured.includes(index) ? 2 : 1;
  if (value === 2) event('config:' + hex8(index));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const unitSide = new NativeCallback(record => {
  const index = unitIndex(record);
  current.sideQueries += 1;
  const value = sideOf(index);
  event('side:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const conditionMatches = new NativeCallback((action, candidate) => {
  current.conditionQueries += 1;
  const value = current.vector.eligible.includes(candidate & 0xff) ? 1 : 0;
  event('condition:' + hex8(action) + ':' + hex8(candidate) + ':' +
        hex8(value));
  return value;
}, 'uint', ['uint8', 'uint8'], 'mscdecl');
const actionRecordIndex = new NativeCallback(() => {
  const value = sequenceValue(
      current.vector.actionIndices, current.actionIndex++, 0);
  event('action-index:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const actionPriority = new NativeCallback(
    (acting, target, targetAction, action, deterministic) => {
  const value = sequenceValue(
      current.vector.priorities, current.priorityIndex++, 0);
  event('priority:' + hex8(unitIndex(acting)) + ':' +
        hex8(unitIndex(target)) + ':' + hex8(actionIndex(targetAction)) + ':' +
        hex8(action) + ':' + hex32(deterministic) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'pointer', 'pointer', 'uint8', 'int'], 'mscdecl');
const effectScore = new NativeCallback((_object, candidate) => {
  const value = sequenceValue(
      current.vector.effects, current.effectIndex++, 0);
  event('effect:' + hex8(candidate) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint8'], 'mscdecl');
const conditionWeight = new NativeCallback(() => {
  const value = sequenceValue(
      current.vector.conditions, current.conditionIndex++, 0);
  event('condition-weight:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const selectionWeight = new NativeCallback((_object, candidate) => {
  const value = sequenceValue(
      current.vector.weights, current.weightIndex++, 0);
  event('weight:' + hex8(candidate) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint8'], 'mscdecl');
const attackEffect = new NativeCallback(() => event('attack-effect'),
                                         'void', ['pointer'], 'mscdecl');
const prepareVisual = new NativeCallback(() => event('prepare-visual'),
                                          'void', ['pointer'], 'mscdecl');
const prepareChoice = new NativeCallback(() => event('prepare-choice'),
                                          'void', ['pointer'], 'mscdecl');

keepAlive.push(configurationClass, unitSide, conditionMatches,
               actionRecordIndex, actionPriority, effectScore,
               conditionWeight, selectionWeight, attackEffect, prepareVisual,
               prepareChoice);
installThis(0x418c90, configurationClass, 0);
installThis(0x406710, unitSide, 0);
Interceptor.replace(address(0x42097a), conditionMatches);
installThis(0x45f670, actionRecordIndex, 0);
installThis(0x43bfaa, actionPriority, 4);
installThis(0x420efb, effectScore, 1);
installThis(0x42128b, conditionWeight, 0);
installThis(0x4213a3, selectionWeight, 1);
installThis(0x4218d6, attackEffect, 0);
installThis(0x4214bf, prepareVisual, 0);
installThis(0x4224a8, prepareChoice, 0);
Interceptor.flush();

const initializeOpposingCandidates = new NativeFunction(
    address(0x42423a), 'void', ['pointer'], 'thiscall');
keepAlive.push(initializeOpposingCandidates);

function bytes(object, offset, count) {
  const values = [];
  for (let index = 0; index < count; index += 1)
    values.push(hex8(object.add(offset + index).readU8()));
  return values.join(',');
}
function words(object, offset, count) {
  const values = [];
  for (let index = 0; index < count; index += 1)
    values.push(hex32(object.add(offset + index * 4).readU32()));
  return values.join(',');
}

function run(vector) {
  const state = Memory.alloc(0x4b4);
  state.writeByteArray(new Uint8Array(0x4b4).fill(0xa5));
  state.add(0x0d).writeByteArray(new Uint8Array(0x247).fill(0xff));
  state.add(0x255).writeByteArray(new Uint8Array(0x74).fill(0xee));
  state.add(0x00).writeU8(vector.action & 0xff);
  state.add(0x01).writeU8(vector.source & 0xff);
  state.add(0x08).writePointer(unitRecord(vector.reference));
  for (let index = 0; index < 16; index += 1) {
    state.add(0x84 + index * 4).writeU32(0xcccccccc);
    state.add(0x2d8 + index * 4).writeU32(0xdddddddd);
  }
  state.add(0x2d0).writeU32(vector.effectStored >>> 0);
  state.add(0x2d4).writeU32(vector.conditionStored >>> 0);
  state.add(0x4ac).writeU32(0x99999999);

  current = {
    vector: vector,
    state: state,
    configurationQueries: 0,
    sideQueries: 0,
    conditionQueries: 0,
    actionIndex: 0,
    priorityIndex: 0,
    effectIndex: 0,
    conditionIndex: 0,
    weightIndex: 0,
  };
  events = '';
  initializeOpposingCandidates(state);

  return 'name=' + vector.name + ' events=' + events +
      ' configs=' + current.configurationQueries +
      ' sides=' + current.sideQueries +
      ' conditions=' + current.conditionQueries +
      ' selected=' + hex8(state.add(0x0c).readU8()) +
      ' slots=' + bytes(state, 0x0d, 16) +
      ' scores=' + words(state, 0x84, 16) +
      ' classes=' + bytes(state, 0x255, 16) +
      ' effect=' + hex32(state.add(0x2d0).readU32()) +
      ' condition=' + hex32(state.add(0x2d4).readU32()) +
      ' weights=' + words(state, 0x2d8, 16) +
      ' c8=' + hex8(state.add(0x2c8).readU8()) +
      ' completion=' + hex32(state.add(0x4ac).readU32());
}

send({rows: vectors.map(run)});
