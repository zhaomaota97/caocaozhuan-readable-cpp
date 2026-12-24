const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function hex8(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function actionValue(action) {
  return 'action';
}
function event(text) { events += text + ';'; }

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

function makeThiscallInvoker(target, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 0x0c + index * 4);
  code.push(0x8b, 0x4d, 0x08, 0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7 + argumentCount * 3).writePointer(target);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const actionClass = new NativeCallback(action => {
  const value = current.actionClass & 0xff;
  event('class:' + actionValue(action) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const actionCode = new NativeCallback(coordinates => {
  const value = current.actionCode & 0xff;
  event('code:' + hex8(coordinates.readU8()) + ':' +
        hex8(coordinates.add(1).readU8()) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const actionRange = new NativeCallback(coordinates => {
  const value = current.inRange >>> 0;
  event('range:' + hex8(coordinates.readU8()) + ':' +
        hex8(coordinates.add(1).readU8()) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const score500 = new NativeCallback(action => {
  const value = current.score500 >>> 0;
  event('score500:' + actionValue(action) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const weight = new NativeCallback(code => {
  let value = 0;
  switch (code & 0xff) {
    case 0x12: value = 0x19; break;
    case 0x13: case 0x14: case 0x16: value = 0x14; break;
    case 0x15: value = 0x0f; break;
    default: break;
  }
  event('weight:' + hex8(code) + ':' + hex32(value));
  return value;
}, 'uint', ['uint'], 'mscdecl');
function markerBit(marker) {
  const bit = (marker & 0xff) - 0x12;
  return bit >= 0 && bit < 6 && (current.markerMask & (1 << bit)) !== 0;
}
const markerQuery = new NativeCallback((action, marker) => {
  const value = markerBit(marker) ? 1 : 0;
  event('marker:' + hex8(marker) + ':' + hex32(value) + ':' +
        actionValue(action));
  return value;
}, 'uint', ['pointer', 'int'], 'mscdecl');
const markerValue = new NativeCallback((action, marker) => {
  let value = 0;
  switch (marker & 0xff) {
    case 0x12: value = current.divisor12; break;
    case 0x13: value = current.divisor13; break;
    case 0x15: value = current.divisor15; break;
    case 0x16: value = current.divisor16; break;
    case 0x17: value = current.divisor17; break;
    default: break;
  }
  event('value:' + hex8(marker) + ':' + hex8(value) + ':' +
        actionValue(action));
  return value & 0xff;
}, 'uint8', ['pointer', 'int'], 'mscdecl');
const score250 = new NativeCallback(action => {
  const value = current.score250 >>> 0;
  event('score250:' + actionValue(action) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const active = new NativeCallback(unit => {
  const value = current.active >>> 0;
  event('active:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const floorScore = new NativeCallback(action => {
  const value = current.floorScore & 0xff;
  event('floor:' + actionValue(action) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const mapOrigin = new NativeCallback((map, x, y) => {
  event('map:' + hex32(map.toUInt32()) + ':' + hex8(x) + ':' + hex8(y));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const card = new NativeCallback((unit, mode, attack, movement, primary,
                                 firstSecondary, secondSecondary, delayed) => {
  event('card:' + hex8(unit) + ':' + hex8(mode) + ':' + hex32(attack) + ':' +
        hex32(movement) + ':' + hex32(primary) + ':' +
        hex32(firstSecondary) + ':' + hex32(secondSecondary) + ':' +
        hex32(delayed));
}, 'void', ['uint', 'uint', 'int', 'int', 'uint', 'uint', 'uint', 'int'],
 'mscdecl');
const recordDigit = new NativeCallback(action => {
  const value = current.recordDigit & 0xff;
  event('digit:' + actionValue(action) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const setDigit = new NativeCallback((action, value, refresh) => {
  event('set:' + hex32(value) + ':' + hex32(refresh) + ':' +
        actionValue(action));
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');
const setSecondary = new NativeCallback((action, lane, value) => {
  event('secondary:' + hex32(lane) + ':' + hex32(value) + ':' +
        actionValue(action));
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');

installThis(0x00418c90, actionClass, 0);
Interceptor.replace(address(0x00435991), actionCode);
Interceptor.replace(address(0x004351c0), actionRange);
installThis(0x0040721b, score500, 0);
Interceptor.replace(address(0x0043d0b1), weight);
installThis(0x00407a09, markerQuery, 1);
installThis(0x00407af2, markerValue, 1);
installThis(0x0040724a, score250, 0);
installThis(0x0043ff54, active, 0);
installThis(0x004072bd, floorScore, 0);
installThis(0x0045503f, mapOrigin, 2);
Interceptor.replace(address(0x00450984), card);
installThis(0x00406650, recordDigit, 0);
installThis(0x00408950, setDigit, 2);
installThis(0x004082d6, setSecondary, 2);
Interceptor.flush();

keepAlive.push(actionClass, actionCode, actionRange, score500, weight,
               markerQuery, markerValue, score250, active, floorScore,
               mapOrigin, card, recordDigit, setDigit, setSecondary);

const invoke = new NativeFunction(
    makeThiscallInvoker(address(0x0043cddd), 0),
    'void', ['pointer'], 'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  current = vector;
  events = '';
  const unit = Memory.alloc(0x24);
  unit.writeByteArray(new Uint8Array(0x24).fill(0xa5));
  unit.writeU32(0);
  unit.add(4).writeU8(vector.source & 0xff);
  unit.add(6).writeU8(vector.x & 0xff);
  unit.add(7).writeU8(vector.y & 0xff);
  unit.add(0x10).writeU32(vector.field10 >>> 0);
  unit.add(0x14).writeU32(vector.field14 >>> 0);
  const action = address(0x004a1b68);
  Memory.protect(action, 0x48, 'rw-');
  action.add(0x0c).writeU8(vector.actionClass & 0xff);
  invoke(unit);
  return 'name=' + vector.name + ' field10=' +
         hex32(unit.add(0x10).readU32()) + ' field14=' +
         hex32(unit.add(0x14).readU32()) + ' events=' + events;
}

try {
  send({rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + events});
}
