const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let events = '';
let modeCalls = 0;
let lastConditionIndex = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function recordOffset(record, base) {
  return hex32(record.sub(address(base)).toUInt32());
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

const selectValue = new NativeCallback((_receiver, selector) => {
  event('select:' + hex32(selector));
  switch (u32(selector)) {
    case 2: return current.action_index_result | 0;
    case 3: return current.selector_result | 0;
    default: return 0x7fffffff;
  }
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const configurationIsThree = new NativeCallback(() => {
  const value = modeCalls++ === 0 ? current.first_mode_result
                                  : current.second_mode_result;
  event('mode:' + hex32(value));
  return value | 0;
}, 'uint', [], 'mscdecl');
const validateIdentity = new NativeCallback((holder) => {
  event('identity:' +
        (holder.equals(address(0x4b5df0)) ? 'fixed' : 'other'));
  return current.validated_identity | 0;
}, 'uint', ['pointer'], 'mscdecl');
const storeConditionSelector = new NativeCallback((record, value) => {
  event('store:' + recordOffset(record, 0x4a1b68) + ':' +
        hex32(u32(value) & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const copyCondition = new NativeCallback((record, second, third) => {
  const output = typeof second.writeByteArray === 'function' ? second : third;
  const index = typeof second.writeByteArray === 'function' ? third : second;
  const indexByte = u32(index) & 0xff;
  const seed = (current.condition_seed + indexByte * 3) & 0xff;
  lastConditionIndex = indexByte;
  event('copy:' + recordOffset(record, 0x4a1b68) + ':' +
        hex32(indexByte) + ':' + hex32(seed));
  output.writeByteArray([seed, (seed + 1) & 0xff, (seed + 2) & 0xff]);
  return output;
}, 'pointer', ['pointer', 'pointer', 'uint'], 'mscdecl');
const evaluateCondition = new NativeCallback((record, condition) => {
  event('evaluate:' + recordOffset(record, 0x4a1b68) + ':' +
        hex32(u32(condition) & 0xff));
  if (lastConditionIndex === 0) return current.condition_0_result | 0;
  if (lastConditionIndex === 1) return current.condition_1_result | 0;
  if (lastConditionIndex === 2) return current.condition_2_result | 0;
  return 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const clearCondition = new NativeCallback((record, index) => {
  event('clear:' + recordOffset(record, 0x4a1b68) + ':' +
        hex32(u32(index) & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const findUnit = new NativeCallback((record) => {
  event('find:' + recordOffset(record, 0x4a1b68));
  return current.unit_index_result & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
const prepareMovementImage = new NativeCallback((record) => {
  event('prepare:' + recordOffset(record, 0x4b2c50));
}, 'void', ['pointer'], 'mscdecl');
const refreshActionMap = new NativeCallback((record) => {
  event('refresh-map:' + recordOffset(record, 0x4b2c50));
}, 'void', ['pointer'], 'mscdecl');
const refreshSelection = new NativeCallback((actionIndex) => {
  event('refresh-selection:' + hex32(actionIndex));
}, 'void', ['uint'], 'mscdecl');

keepAlive.push(selectValue, configurationIsThree, validateIdentity,
               storeConditionSelector, copyCondition, evaluateCondition,
               clearCondition, findUnit, prepareMovementImage,
               refreshActionMap, refreshSelection);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(configurationIsThree, 0));
Interceptor.replace(address(0x45602b),
                    makeThiscallWrapper(validateIdentity, 0, 0));
Interceptor.replace(address(0x40dff0),
                    makeThiscallWrapper(storeConditionSelector, 1, 1));
Interceptor.replace(address(0x40e030),
                    makeThiscallWrapper(copyCondition, 2, 2));
Interceptor.replace(address(0x407907),
                    makeThiscallWrapper(evaluateCondition, 1, 1));
Interceptor.replace(address(0x407dc4),
                    makeThiscallWrapper(clearCondition, 1, 1));
Interceptor.replace(address(0x477adc),
                    makeThiscallWrapper(findUnit, 0, 0));
Interceptor.replace(address(0x43fe2c),
                    makeThiscallWrapper(prepareMovementImage, 0, 0));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallWrapper(refreshActionMap, 0, 0));
Interceptor.replace(address(0x479a01),
                    makeCdeclWrapper(refreshSelection, 1));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x414d15), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(dispatch);

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function eventsHash() {
  let hash = 0x811c9dc5;
  for (let index = 0; index < events.length; index += 1) {
    hash ^= events.charCodeAt(index) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function snapshot(vector) {
  current = vector;
  events = '';
  modeCalls = 0;
  lastConditionIndex = 0;
  const command = Memory.alloc(0x80);
  command.writeByteArray(new Array(0x80).fill(vector.command_seed & 0xff));
  const result = dispatch(command);
  traces.push(events);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(eventsHash()) +
      ' command=' + hex32(fnv1a(command, 0x80));
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error)});
}
