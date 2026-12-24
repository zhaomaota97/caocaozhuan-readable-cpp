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
  if (value !== null && value.equals(current.reference)) return 'reference';
  return hex32(original(value));
}
function unitTag(value) {
  if (value !== null && value.equals(current.reference)) return 'reference';
  const va = original(value);
  if (va >= 0x4b2c50) {
    const offset = va - 0x4b2c50;
    if (offset % 0x24 === 0) return hex8(offset / 0x24);
  }
  return hex32(va);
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
function installFastcall1(va, callback) {
  const code = [0x55, 0x89, 0xe5, 0x51, 0xb8, 0, 0, 0, 0,
                0xff, 0xd0, 0x83, 0xc4, 4, 0xc9, 0xc3];
  const stub = Memory.alloc(32);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(callback);
  keepAlive.push(stub, callback);
  Interceptor.replace(address(va), stub);
}
function installFastcall2(va, callback) {
  const code = [0x55, 0x89, 0xe5, 0xff, 0x75, 0x08, 0x52, 0x51,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x83, 0xc4, 12,
                0xc9, 0xc3];
  const stub = Memory.alloc(32);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(9).writePointer(callback);
  keepAlive.push(stub, callback);
  Interceptor.replace(address(va), stub);
}

const configurationClass = new NativeCallback(record => {
  const va = original(record);
  const index = (va - 0x4b2c50) / 0x24;
  if (!Number.isInteger(index) || index < 0 || index >= 0x73)
    throw new Error('bad class record ' + hex32(u32(record)) + ' base ' +
        hex32(moduleBase) + ' original ' + hex32(va) + ' index ' + index);
  const value = current.records[index].configurationClass;
  event('class:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const unitSide = new NativeCallback(record => {
  if (record.equals(current.reference)) {
    const value = current.vector.referenceSide;
    event('side:reference:' + hex8(value));
    return value;
  }
  const va = original(record);
  const index = (va - 0x4b2c50) / 0x24;
  if (!Number.isInteger(index) || index < 0 || index >= 0x73)
    throw new Error('bad side record ' + hex32(u32(record)) + ' base ' +
        hex32(moduleBase) + ' original ' + hex32(va) + ' index ' + index);
  const value = current.records[index].side;
  event('side:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const conditionMatches = new NativeCallback((action, selector) => {
  const value = sequenceValue(
      current.vector.conditions, current.conditionIndex);
  current.conditionIndex += 1;
  event('condition-match:' + sourceTag(action) + ':' + hex32(selector) + ':' +
        hex32(value));
  return value;
}, 'uint8', ['uint', 'uint'], 'mscdecl');
const candidateValue = new NativeCallback((unit, actionClass, source,
                                           finalAdjustment) => {
  const value = sequenceValue(current.vector.values, current.valueIndex);
  current.valueIndex += 1;
  event('value:' + unitTag(unit) + ':' + hex8(actionClass) + ':' +
        sourceTag(source) + ':' + hex32(finalAdjustment) + ':' +
        hex32(value));
  return value >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'mscdecl');
const candidateProbability = new NativeCallback((receiver, unit, mode,
                                                 action) => {
  const value = sequenceValue(
      current.vector.probabilities, current.probabilityIndex);
  current.probabilityIndex += 1;
  event('probability:' + tag(receiver) + ':' + unitTag(unit) + ':' +
        hex8(mode) + ':' + hex8(action) + ':' + hex32(value));
  return value;
}, 'uint8', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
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
const unitField10 = new NativeCallback(unit => {
  const value = sequenceValue(current.vector.fields, current.fieldIndex);
  current.fieldIndex += 1;
  event('field10:' + unitTag(unit) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const applyScoreCap = new NativeCallback((unit, candidate, limit) => {
  event('cap500:' + unitTag(unit) + ':' + hex8(candidate) + ':' +
        hex32(limit));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const applyActionProperties = new NativeCallback((action, unit) => {
  event('properties:' + sourceTag(action) + ':' + hex8(unit));
}, 'void', ['uint', 'uint'], 'mscdecl');
const prepareVisual = new NativeCallback(object => {
  event('prepare-visual:' + tag(object));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(configurationClass, unitSide, conditionMatches, candidateValue,
               candidateProbability, effectScore, conditionWeight,
               selectionWeight, unitField10, applyScoreCap,
               applyActionProperties, prepareVisual);
installFastcall1(0x418c90, configurationClass);
installFastcall1(0x406710, unitSide);
Interceptor.replace(address(0x42097a), conditionMatches);
installThis(0x43c548, candidateValue, 3);
installThis(0x43b4b0, candidateProbability, 3);
installThis(0x420efb, effectScore, 1);
installFastcall1(0x42128b, conditionWeight);
installThis(0x4213a3, selectionWeight, 1);
installFastcall1(0x4214bf, prepareVisual);
installFastcall1(0x472c90, unitField10);
installFastcall2(0x43f6cd, applyScoreCap);
Interceptor.replace(address(0x420e25), applyActionProperties);
Interceptor.flush();
muteNativeAudioImports();

const initializeSameSideCandidates = new NativeFunction(
    address(0x424513), 'void', ['pointer'], 'thiscall');
keepAlive.push(initializeSameSideCandidates);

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
  const reference = Memory.alloc(0x20);
  state.writeByteArray(new Uint8Array(0x4b4).fill(0xa5));
  reference.writeByteArray(new Uint8Array(0x20).fill(0x3c));
  state.writeU8(vector.action);
  state.add(1).writeU8(vector.source);
  state.add(8).writePointer(reference);
  state.add(0x0c).writeU8(vector.selected);
  state.add(0x254).writeU8(vector.availability);
  for (let index = 0; index < 8; index += 1) {
    state.add(0x0d + index).writeU8(0xff);
    state.add(0x84 + index * 4).writeU32(0xcccccccc);
    state.add(0x2d8 + index * 4).writeU32(0xdddddddd);
    state.add(0x255 + index).writeU8(0xee);
  }
  state.add(0x2d0).writeU32(vector.storedEffect);
  state.add(0x2d4).writeU32(vector.storedCondition);
  state.add(0x4ac).writeU32(0x99999999);
  current = {
    vector,
    state,
    reference,
    records: vector.records,
    valueIndex: 0,
    probabilityIndex: 0,
    fieldIndex: 0,
    effectIndex: 0,
    conditionIndex: 0,
    weightIndex: 0,
  };
  events = '';
  initializeSameSideCandidates(state);
  return 'name=' + vector.name + ' events=' + events +
      'state:selected=' + hex8(state.add(0x0c).readU8()) +
      ' list=' + bytes(state, 0x0d, 8) +
      ' scores=' + words(state, 0x84, 8) +
      ' classes=' + bytes(state, 0x255, 8) +
      ' effect=' + hex32(state.add(0x2d0).readU32()) +
      ' condition=' + hex32(state.add(0x2d4).readU32()) +
      ' weights=' + words(state, 0x2d8, 8) +
      ' enabled=' + hex32(state.add(0x4ac).readU32());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '|' + events});
}
