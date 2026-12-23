const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let scene = null;
let receiver = null;
let first = null;
let second = null;
let firstRecord = null;
let secondRecord = null;
let resource = null;
let effectContainer = null;
let unitContainer = null;
let deadlineObject = null;
let soundState = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function same(left, right) {
  return left !== null && right !== null && left.equals(right);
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
  stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 8 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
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
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}
function blockId(pointer) {
  if (pointer === null) return 'null';
  const addressValue = pointer.toUInt32();
  if (same(pointer, resource)) return 'resource';
  if (same(pointer, effectContainer)) return 'effect-container';
  if (same(pointer, unitContainer)) return 'unit-container';
  if (same(pointer, deadlineObject)) return 'deadline';
  if (same(pointer, soundState)) return 'sound';
  if (scene !== null) {
    const offset = pointer.sub(scene).toUInt32();
    if (offset < 0x400) {
      if (offset === 0) return 'receiver';
      if (offset === 0x100) return 'first';
      if (offset === 0x200) return 'second';
      if (offset === 0x300) return 'first-record';
      if (offset === 0x350) return 'second-record';
      return 'scene+' + hex32(offset);
    }
  }
  if (addressValue >= 0x50000000 && addressValue < 0x50100000)
    return 'effect+' + hex32(addressValue - 0x50000000);
  if (addressValue >= 0x51000000 && addressValue < 0x51100000)
    return 'unit+' + hex32(addressValue - 0x51000000);
  return 'other';
}

muteNativeAudioImports();

const initializeState = new NativeCallback(received => {
  resource = received;
  trace += 'init=' + blockId(received) + ';';
  return received.toUInt32();
}, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4032B0),
                    makeThiscallCallbackWrapper(initializeState, 0));

const selectIcon = new NativeCallback((record, selector) => {
  trace += 'icon=' + blockId(record) + ':' + hex32(selector) + ';';
  return current.icon;
}, 'uint32', ['pointer', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x43FC48),
                    makeThiscallCallbackWrapper(selectIcon, 1));

const openResource = new NativeCallback((state, path) => {
  trace += 'open=' + blockId(state) + ':' + path.readUtf8String() + ';';
  return current.open;
}, 'uint32', ['pointer', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x41FB35),
                    makeThiscallCallbackWrapper(openResource, 1));

const containerExtent = new NativeCallback(
    (object, offset, firstIndex, count) => {
      trace += 'container=' + blockId(object) + ':' + hex32(offset) + ':' +
          hex32(firstIndex) + ':' + hex32(count) + ';';
      if (same(object, effectContainer)) return 0x50000000 + (offset >>> 0);
      if (same(object, unitContainer)) return 0x51000000 + (offset >>> 0);
      return 0x52000000 + (offset >>> 0);
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(containerExtent, 3));

const decodeResource = new NativeCallback((state, index, output) => {
  trace += 'decode=' + blockId(state) + ':' + hex32(index) + ':' +
      blockId(output) + ';';
  return 1;
}, 'uint32', ['pointer', 'uint32', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x41FC89),
                    makeThiscallCallbackWrapper(decodeResource, 2));

const closeResource = new NativeCallback(state => {
  trace += 'close=' + blockId(state) + ';';
  return 1;
}, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4192C5),
                    makeThiscallCallbackWrapper(closeResource, 0));
const releaseState = new NativeCallback(state => {
  trace += 'release-state=' + blockId(state) + ';';
  return 1;
}, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4032D0),
                    makeThiscallCallbackWrapper(releaseState, 0));

const reverseRows = new NativeCallback((width, rows, source, destination) => {
  trace += 'reverse=' + hex32(width) + ':' + hex32(rows) + ':' +
      blockId(source) + ':' + blockId(destination) + ';';
}, 'void', ['uint32', 'uint32', 'pointer', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x41EE53), makeCdeclWrapper(reverseRows, 4));

const magnify = new NativeCallback((pixels, output, width, height) => {
  trace += 'magnify=' + blockId(pixels) + ':' + blockId(output) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
}, 'void', ['pointer', 'pointer', 'uint32', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x430A76), makeCdeclWrapper(magnify, 4));

const actionClass = new NativeCallback(record => {
  let result = 0xFFFFFFFF;
  if (same(record, firstRecord)) result = current.firstClass;
  else if (same(record, secondRecord)) result = current.secondClass;
  trace += 'class=' + blockId(record) + ':' + hex32(result) + ';';
  return result;
}, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4400A2),
                    makeThiscallCallbackWrapper(actionClass, 0));

const retainFrame = new NativeCallback(() => { trace += 'retain;'; },
                                       'void', [], 'mscdecl');
Interceptor.replace(address(0x41E5DB), makeCdeclWrapper(retainFrame, 0));
const releaseFrame = new NativeCallback(() => { trace += 'release-frame;'; },
                                        'void', [], 'mscdecl');
Interceptor.replace(address(0x41E5F6), makeCdeclWrapper(releaseFrame, 0));

const refreshImage = new NativeCallback((object, requestedState) => {
  trace += 'image-refresh=' + blockId(object) + ':' + hex32(requestedState) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x43FD34),
                    makeThiscallCallbackWrapper(refreshImage, 1));

const drawBitmap = new NativeCallback((received, bitmap, includeBackdrop) => {
  trace += 'draw=' + blockId(received) + ':' + blockId(bitmap) + ':' +
      hex32(includeBackdrop) + ';';
}, 'void', ['pointer', 'pointer', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x443AED),
                    makeThiscallCallbackWrapper(drawBitmap, 2));

const playSound = new NativeCallback((state, sound, restart) => {
  trace += 'sound=' + blockId(state) + ':' + hex32(sound) + ':' +
      hex32(restart) + ';';
}, 'void', ['pointer', 'uint32', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x47467A),
                    makeThiscallCallbackWrapper(playSound, 2));

const copyBytes = new NativeCallback((destination, source, size) => {
  trace += 'copy=' + blockId(destination) + ':' + blockId(source) + ':' +
      hex32(size) + ';';
}, 'void', ['pointer', 'pointer', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x47FCFD), makeCdeclWrapper(copyBytes, 3));

const addTint = new NativeCallback((pixels, width, height, tint) => {
  trace += 'tint=' + blockId(pixels) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(tint) + ';';
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x4303C0), makeCdeclWrapper(addTint, 4));

const blitBitmap = new NativeCallback(
    (received, x, y, width, height, pixels, bitmap) => {
      const sceneValue = scene.toUInt32();
      trace += 'blit=' + blockId(received) + ':' +
          hex32((x >>> 0) - sceneValue) + ':' + hex32(y >>> 0) + ':' +
          hex32(width) + ':' + hex32(height) + ':' + blockId(pixels) + ':' +
          blockId(bitmap) + ';';
    }, 'void', ['pointer', 'int', 'int', 'uint32', 'int', 'pointer', 'pointer'],
    'mscdecl');
Interceptor.replace(address(0x443C1D),
                    makeThiscallCallbackWrapper(blitBitmap, 6));

const setDeadline = new NativeCallback((deadline, amount) => {
  trace += 'deadline=' + blockId(deadline) + ':' + hex32(amount) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));

const waitForTiming = new NativeCallback(() => { trace += 'wait;'; },
                                         'void', [], 'mscdecl');
Interceptor.replace(address(0x42C4E0), makeCdeclWrapper(waitForTiming, 0));
Interceptor.flush();

const prepareTargets = new NativeFunction(
    address(0x445E14), 'void', ['pointer', 'pointer', 'pointer', 'uint32'],
    'thiscall');
const explosionMode = new NativeFunction(
    address(0x44620B), 'void',
    ['pointer', 'pointer', 'pointer', 'uint32', 'uint32'], 'thiscall');
const movementModeTwo = new NativeFunction(
    address(0x446613), 'void',
    ['pointer', 'pointer', 'pointer', 'uint32'], 'thiscall');
const movementModeThree = new NativeFunction(
    address(0x4469EB), 'void',
    ['pointer', 'pointer', 'pointer', 'uint32'], 'thiscall');
const movementModeFour = new NativeFunction(
    address(0x446DB6), 'void',
    ['pointer', 'pointer', 'pointer', 'uint32'], 'thiscall');
const clearModeZero = new NativeFunction(
    address(0x44711F), 'void',
    ['pointer', 'pointer', 'pointer', 'uint32'], 'thiscall');
const clearModeOne = new NativeFunction(
    address(0x4475BE), 'void',
    ['pointer', 'pointer', 'pointer', 'uint32'], 'thiscall');
const clearModeTwo = new NativeFunction(
    address(0x448004), 'void',
    ['pointer', 'pointer', 'pointer'], 'thiscall');
keepAlive.push(prepareTargets, explosionMode, movementModeTwo,
               movementModeThree, movementModeFour, clearModeZero,
               clearModeOne, clearModeTwo);

function snapshot(vector) {
  current = vector;
  trace = '';
  resource = null;
  scene = Memory.alloc(0x400);
  receiver = scene;
  first = scene.add(0x100);
  second = scene.add(0x200);
  firstRecord = scene.add(0x300);
  secondRecord = scene.add(0x350);
  effectContainer = address(0x4AE4C8);
  unitContainer = address(0x4AAB80);
  deadlineObject = address(0x4B1B18);
  soundState = address(0x4B69B0);
  for (let index = 0; index < 0x400; ++index) scene.add(index).writeU8(0);
  first.add(4).writePointer(firstRecord);
  second.add(4).writePointer(secondRecord);
  first.add(0x0D).writeU8(vector.icon);
  second.add(0x0D).writeU8(vector.icon);
  first.add(0x0E).writeU8(vector.orient);
  first.add(0x20).writeU32(scene.add(0x120).toUInt32());
  second.add(0x20).writeU32(scene.add(0x220).toUInt32());
  receiver.add(0x80).writeU32(0x40);
  if (vector.entry === 'prelude') {
    prepareTargets(receiver, first, second, vector.value);
  } else if (vector.entry === 'explosion') {
    explosionMode(receiver, first, second, vector.value, vector.mode);
  } else if (vector.entry === 'mode-two') {
    movementModeTwo(receiver, first, second, vector.value);
  } else if (vector.entry === 'mode-three') {
    movementModeThree(receiver, first, second, vector.value);
  } else if (vector.entry === 'mode-four') {
    movementModeFour(receiver, first, second, vector.value);
  } else if (vector.entry === 'clear-zero') {
    clearModeZero(receiver, first, second, vector.value);
  } else if (vector.entry === 'clear-one') {
    clearModeOne(receiver, first, second, vector.value);
  } else if (vector.entry === 'clear-two') {
    clearModeTwo(receiver, first, second);
  } else {
    throw new Error('unknown sequence effect entry: ' + vector.entry);
  }
  return 'name=' + vector.name + ' trace=' + trace +
      ' first-x=scene+00000120 second-x=scene+00000220' +
      ' receiver-y=' + hex32(0x40);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
