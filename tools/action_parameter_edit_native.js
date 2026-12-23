const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let command = null;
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

function recordIndex(receiver) {
  const base = address(0x4a1b68);
  const delta = (u32(receiver) - u32(base)) >>> 0;
  return hex32(Math.floor(delta / 0x48));
}

const selectValue = new NativeCallback((receiver, selector) => {
  event('select:' + hex32(selector));
  switch (u32(selector)) {
    case 2: return current.index_result | 0;
    case 0x23: return current.field_result | 0;
    case 0x34: return current.operation_result | 0;
    case 4: return current.value_result | 0;
    default: return 0x7fffffff;
  }
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const configurationIsThree = new NativeCallback(() => {
  event('configuration:' + hex32(current.config_result));
  return current.config_result | 0;
}, 'uint', [], 'mscdecl');
const validateIdentity = new NativeCallback(holder => {
  event('identity:' +
        (holder.equals(address(0x4b5df0)) ? 'fixed' : 'other'));
  return current.identity_result | 0;
}, 'uint', ['pointer'], 'mscdecl');
const storeBoundedParameter = new NativeCallback((receiver, field, value) => {
  event('store:' + recordIndex(receiver) + ':' + hex32(u32(field) & 0xff) + ':' +
        hex32(value));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const incrementParameter = new NativeCallback((receiver, field, amount) => {
  event('increment:' + recordIndex(receiver) + ':' +
        hex32(u32(field) & 0xff) + ':' +
        hex32(amount));
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');
const readParameter = new NativeCallback((receiver, field) => {
  event('read:' + recordIndex(receiver) + ':' + hex32(u32(field) & 0xff));
  return current.current_field | 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const subtractFromParameter = new NativeCallback((first, second) => {
  const lhs = u32(first);
  const rhs = u32(second);
  const result = lhs > rhs ? (lhs - rhs) >>> 0 : 0;
  event('subtract:' + hex32(lhs) + ':' + hex32(rhs) + ':' + hex32(result));
  return result;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const toggleSelection = new NativeCallback(index => {
  event('toggle:' + hex32(index));
}, 'void', ['uint'], 'mscdecl');

keepAlive.push(selectValue, configurationIsThree, validateIdentity,
               storeBoundedParameter, incrementParameter, readParameter,
               subtractFromParameter, toggleSelection);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(configurationIsThree, 0));
Interceptor.replace(address(0x45602b),
                    makeThiscallWrapper(validateIdentity, 0, 0));
Interceptor.replace(address(0x406f54),
                    makeThiscallWrapper(storeBoundedParameter, 2, 2));
Interceptor.replace(address(0x406e17),
                    makeThiscallWrapper(incrementParameter, 2, 2));
Interceptor.replace(address(0x406d87),
                    makeThiscallWrapper(readParameter, 1, 1));
Interceptor.replace(address(0x47fa9e),
                    makeCdeclWrapper(subtractFromParameter, 2));
Interceptor.replace(address(0x479a01),
                    makeCdeclWrapper(toggleSelection, 1));
Interceptor.flush();

const applyParameter = new NativeFunction(
    address(0x412006), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(applyParameter);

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
  command = Memory.alloc(0x2040);
  command.writeByteArray(new Array(0x2040).fill(vector.command_seed & 0xff));
  const result = applyParameter(command);
  traces.push(events);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(eventsHash()) +
      ' command=' + hex32(fnv1a(command, 0x2040));
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error)});
}
