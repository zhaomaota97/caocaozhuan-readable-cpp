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
function tag(value) {
  if (value !== null && value.equals(current.state)) return 'object';
  if (value !== null && value.equals(current.receiver)) return 'receiver';
  return hex32(original(value));
}
function sourceTag(source) {
  if ((u32(source) & 0xffffff00) === (u32(current.state) & 0xffffff00))
    return hex8(source);
  return 'other:' + hex32(source);
}
function event(text) { events += text + ';'; }
function sequenceValue(values, index) {
  return index < values.length ? values[index] : values[values.length - 1];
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
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).
            readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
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

const selectAction = new NativeCallback((map, unit, rangeMode,
                                         interactionMode, actionClass) => {
  const value = current.vector.selection;
  event('select:' + hex32(original(map)) + ':' + hex8(unit) + ':' +
        hex8(rangeMode) + ':' + hex8(interactionMode) + ':' +
        hex8(actionClass) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const validateAction = new NativeCallback((actionClass, source, candidate,
                                           selector) => {
  const value = current.vector.validation >>> 0;
  event('validate:' + hex8(actionClass) + ':' + hex8(source) + ':' +
        hex8(candidate) + ':' + hex32(selector) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['uint', 'uint', 'uint', 'int'], 'mscdecl');
const filterCandidates = new NativeCallback((object, mode) => {
  event('filter:' + tag(object) + ':' + hex8(mode));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const randomBelow = new NativeCallback(limit => {
  const value = sequenceValue(current.vector.random, current.randomIndex);
  current.randomIndex += 1;
  event('random:' + hex32(limit) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['uint'], 'mscdecl');
const unitAction = new NativeCallback(unit => {
  const value = sequenceValue(
      current.vector.unitActions, current.unitActionIndex);
  current.unitActionIndex += 1;
  event('unit-action:' + hex32(original(unit)) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const candidateScore = new NativeCallback((receiver, unit, actionRecord,
                                           actionClass, deterministic) => {
  const value = sequenceValue(current.vector.scores, current.scoreIndex);
  current.scoreIndex += 1;
  event('score:' + tag(receiver) + ':' + hex32(original(unit)) + ':' +
        hex32(original(actionRecord)) + ':' + hex8(actionClass) + ':' +
        hex32(deterministic) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer', 'pointer', 'pointer', 'uint', 'int'], 'mscdecl');
const candidateValue = new NativeCallback((unit, actionClass, source,
                                           finalAdjustment) => {
  const value = sequenceValue(current.vector.values, current.valueIndex);
  current.valueIndex += 1;
  event('value:' + hex32(original(unit)) + ':' + hex8(actionClass) + ':' +
        sourceTag(source) + ':' + hex32(finalAdjustment) + ':' +
        hex32(value));
  return value >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'mscdecl');
const effectScore = new NativeCallback((object, candidate) => {
  const value = sequenceValue(current.vector.effects, current.effectIndex);
  current.effectIndex += 1;
  event('effect:' + tag(object) + ':' + hex8(candidate) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const conditionWeight = new NativeCallback(object => {
  const value = sequenceValue(
      current.vector.conditions, current.conditionIndex);
  current.conditionIndex += 1;
  event('condition:' + tag(object) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const selectionWeight = new NativeCallback((object, candidate) => {
  const value = sequenceValue(current.vector.weights, current.weightIndex);
  current.weightIndex += 1;
  event('weight:' + tag(object) + ':' + hex8(candidate) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const prepareVisual = new NativeCallback(object => {
  event('prepare-visual:' + tag(object));
}, 'void', ['pointer'], 'mscdecl');
const preparePresentation = new NativeCallback(object => {
  event('prepare-presentation:' + tag(object));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(selectAction, validateAction, filterCandidates, randomBelow,
               unitAction, candidateScore, candidateValue, effectScore,
               conditionWeight, selectionWeight, prepareVisual,
               preparePresentation);
installThis(0x45533d, selectAction, 4);
Interceptor.replace(address(0x420422), validateAction);
installThis(0x425349, filterCandidates, 1);
Interceptor.replace(address(0x47fb13), randomBelow);
installThis(0x45f670, unitAction, 0);
installThis(0x43bfaa, candidateScore, 4);
installThis(0x43c548, candidateValue, 3);
installThis(0x420efb, effectScore, 1);
installThis(0x42128b, conditionWeight, 0);
installThis(0x4213a3, selectionWeight, 1);
installThis(0x4214bf, prepareVisual, 0);
installThis(0x4224a8, preparePresentation, 0);
Interceptor.flush();
muteNativeAudioImports();

const initializeRandomizedCandidates = new NativeFunction(
    address(0x423edc), 'void', ['pointer'], 'thiscall');
keepAlive.push(initializeRandomizedCandidates);

function words(object, offset, count) {
  const values = [];
  for (let index = 0; index < count; index += 1)
    values.push(hex32(object.add(offset + index * 4).readU32()));
  return values.join(',');
}
function bytes(object, offset, count) {
  const values = [];
  for (let index = 0; index < count; index += 1)
    values.push(hex8(object.add(offset + index).readU8()));
  return values.join(',');
}

function run(vector) {
  const state = Memory.alloc(0x4b4);
  const receiver = Memory.alloc(0x20);
  state.writeByteArray(new Uint8Array(0x4b4).fill(0xa5));
  receiver.writeByteArray(new Uint8Array(0x20).fill(0x5a));
  state.writeU8(vector.actionClass);
  state.add(1).writeU8(vector.source);
  state.add(8).writePointer(receiver);
  for (let index = 0; index < 5; index += 1) {
    state.add(0x0d + index).writeU8(vector.slots[index]);
    state.add(0x84 + index * 4).writeU32(0xcccccccc);
    state.add(0x2d8 + index * 4).writeU32(0xdddddddd);
    state.add(0x255 + index).writeU8(0xee);
  }
  state.add(0x0d + 5).writeU8(0xff);
  state.add(0x2d0).writeU32(vector.storedEffect);
  state.add(0x2d4).writeU32(vector.storedCondition);
  state.add(0x4a8).writeU32(vector.selector);
  state.add(0x4ac).writeU32(0x99999999);
  current = {
    vector,
    state,
    receiver,
    randomIndex: 0,
    unitActionIndex: 0,
    scoreIndex: 0,
    valueIndex: 0,
    effectIndex: 0,
    conditionIndex: 0,
    weightIndex: 0,
  };
  events = '';
  initializeRandomizedCandidates(state);
  return 'name=' + vector.name + ' events=' + events +
      'state:selected=' + hex8(state.add(0x0c).readU8()) +
      ' scores=' + words(state, 0x84, 5) +
      ' classes=' + bytes(state, 0x255, 5) +
      ' effect=' + hex32(state.add(0x2d0).readU32()) +
      ' condition=' + hex32(state.add(0x2d4).readU32()) +
      ' weights=' + words(state, 0x2d8, 5) +
      ' enabled=' + hex32(state.add(0x4ac).readU32());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '|' + events});
}
