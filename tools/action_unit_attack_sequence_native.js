const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let receiver = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function pointerValue(pointer) { return pointer.toUInt32(); }
function event(text) { trace += text + ';'; }
function objectState(object) {
  return object.equals(receiver) ? 'object' : 'other';
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9,
            0xC2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 8 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, stackArgumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(
        lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith('mci') ? noMci :
          (importedName.includes('sound') ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();
send({checkpoint: 'audio-muted'});

const selectAttackAction = new NativeCallback(function(
    unit, interactionMode, rangeMode, classIndex) {
  const map = this.context.ecx;
  const result = current.selectResult & 0xff;
  event('select=' + (map.toUInt32() === 0x4b4250 ? 'map' : 'other') + ':' +
        hex32(unit & 0xff) + ':' + hex32(interactionMode & 0xff) + ':' +
        hex32(rangeMode & 0xff) + ':' + hex32(classIndex & 0xff) + ':' +
        hex32(result));
  return result;
}, 'uint8', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
const actionClass = new NativeCallback(record => {
  event('class=' + hex32(record) + ':' + hex32(current.classIndex));
  return current.classIndex >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const checkAvailability = new NativeCallback((sound, unit, suppressErrors) => {
  event('availability=' + hex32(sound & 0xff) + ':' +
        hex32(unit & 0xff) + ':' +
        hex32(suppressErrors) + ':' + hex32(current.availability));
  return current.availability >>> 0;
}, 'uint', ['uint', 'uint', 'int'], 'mscdecl');
const displayDelta = new NativeCallback((object, itemIndex) => {
  event('delta=' + hex32(object) + ':' + hex32(itemIndex & 0xff) + ':' +
        hex32(current.delta));
  return current.delta >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const showEffect = new NativeCallback((object, effect) => {
  event('effect=' + objectState(object) + ':' + hex32(effect & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const recordCoordinates = new NativeCallback(record => {
  event('coordinates=' + hex32(record));
  return ptr(0x33445566);
}, 'pointer', ['pointer'], 'mscdecl');
const copyCoordinates = new NativeCallback((destination, source) => {
  destination.writeU8(current.coordinateX & 0xff);
  destination.add(1).writeU8(current.coordinateY & 0xff);
  event('copy=' + hex32(destination.sub(receiver).toUInt32()) + ':' +
        hex32(source));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const followUnit = new NativeCallback((map, x, y, unit) => {
  event('follow=' + (map.toUInt32() === 0x4b4250 ? 'map' : 'other') + ':' +
        hex32(x & 0xff) + ':' + hex32(y & 0xff) + ':' +
        hex32(unit & 0xff));
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const drawActionCard = new NativeCallback(
    (unit, mode, attackDelta, movementDelta, secondaryDelta,
     firstExtra, secondExtra, delayed) => {
  event('draw=' + hex32(unit & 0xff) + ':' + hex32(mode & 0xff) + ':' +
        hex32(attackDelta) + ':' + hex32(movementDelta) + ':' +
        hex32(secondaryDelta) + ':' + hex32(firstExtra) + ':' +
        hex32(secondExtra) + ':' + hex32(delayed));
}, 'void', ['uint', 'uint', 'int', 'int', 'uint', 'uint', 'uint', 'int'],
   'mscdecl');
const currentAttack = new NativeCallback(record => {
  event('attack=' + hex32(record) + ':' + hex32(current.currentAttack));
  return current.currentAttack >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const applyAttackLimit = new NativeCallback((record, limit) => {
  event('limit=' + hex32(record) + ':' + hex32(limit));
}, 'void', ['pointer', 'uint'], 'mscdecl');

function install(addressValue, replacement, checkpoint) {
  Interceptor.replace(addressValue, replacement);
  send({checkpoint: checkpoint});
}

install(address(0x45533d), selectAttackAction, 'installed-select');
install(address(0x45f670),
        makeThiscallCallbackWrapper(actionClass, 0), 'installed-class');
install(address(0x41c4e9),
        makeCdeclCallbackWrapper(checkAvailability, 3),
        'installed-availability');
install(address(0x43c42e),
        makeThiscallCallbackWrapper(displayDelta, 1), 'installed-delta');
install(address(0x41c762),
        makeThiscallCallbackWrapper(showEffect, 1), 'installed-effect');
install(address(0x403360),
        makeThiscallCallbackWrapper(recordCoordinates, 0),
        'installed-coordinates');
install(address(0x4065a0),
        makeThiscallCallbackWrapper(copyCoordinates, 1), 'installed-copy');
install(address(0x455123),
        makeThiscallCallbackWrapper(followUnit, 3), 'installed-follow');
install(address(0x450984),
        makeCdeclCallbackWrapper(drawActionCard, 8), 'installed-draw');
install(address(0x472c90),
        makeThiscallCallbackWrapper(currentAttack, 0), 'installed-attack');
install(address(0x43f6cd),
        makeThiscallCallbackWrapper(applyAttackLimit, 1), 'installed-limit');
Interceptor.flush();
send({checkpoint: 'interceptors-installed'});

const resolveAttack = new NativeFunction(
    address(0x41ccdf), 'void', ['pointer', 'int'], 'thiscall');
keepAlive.push(resolveAttack);
receiver = Memory.alloc(0x80);

function writeU32(offset, value) {
  receiver.add(offset).writeU32(value >>> 0);
}

function snapshot(vector) {
  current = vector;
  trace = '';
  for (let index = 0; index < 0x80; ++index) receiver.add(index).writeU8(0xa5);
  receiver.writeU8(vector.sound & 0xff);
  receiver.add(1).writeU8(0x3f);
  receiver.add(2).writeU8(vector.unit & 0xff);
  writeU32(0x04, vector.sourceUnit);
  writeU32(0x0c, vector.sourceAction);
  receiver.add(0x18).writeU8(vector.interactionMode & 0xff);
  resolveAttack(receiver, vector.mode | 0);
  let bytes = '';
  for (let index = 0; index < 0x80; ++index) {
    bytes += receiver.add(index).readU8().toString(16).padStart(2, '0');
  }
  return 'name=' + vector.name + ' trace=' + trace + ' bytes=' + bytes;
}

try {
  send({checkpoint: 'before-snapshots'});
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
