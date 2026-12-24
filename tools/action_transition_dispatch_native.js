const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function original(value) {
  return (value.toUInt32() - moduleBase.toUInt32() + 0x400000) >>> 0;
}
function hex8(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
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

const unit = Memory.alloc(0x24);
const initializeState = new NativeCallback(
    (state, action, source) => {
  state.writeU8(action & 0xff);
  state.add(1).writeU8(source & 0xff);
  state.add(8).writePointer(unit);
  state.add(0x4ac).writeU32(0);
  event('init:' + hex8(action) + ':' + hex8(source));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const unitStatus = new NativeCallback(() => {
  const value = current.status & 0xff;
  event('unit-status:' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const validateAction = new NativeCallback((action, source, show) => {
  const value = current.validation >>> 0;
  event('validate:' + hex8(action) + ':' + hex8(source) + ':' +
        hex8(show) + ':' + hex32(value));
  return value;
}, 'uint', ['uint', 'uint', 'int'], 'mscdecl');
const loadScene = new NativeCallback((_state, request) => {
  const value = current.sceneResult >>> 0;
  event('scene:' + hex32(request) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const terminateScene = new NativeCallback(
    scene => event('terminate:' + hex32(original(scene))),
    'void', ['pointer'], 'mscdecl');
const applyCost = new NativeCallback(state => {
  event('apply:' + hex32(state.add(0x4ac).readU32()) + ':' +
        hex32(state.add(0x4b0).readU32()));
}, 'void', ['pointer'], 'mscdecl');

function branchCallback(name, parameter) {
  return new NativeCallback(state => {
    let text = 'branch:' + name + ':' + hex8(state.add(0x254).readU8());
    if (parameter !== null) text += ':' + hex32(parameter);
    event(text);
    state.add(0x4ac).writeU32(current.branchCompletion >>> 0);
  }, 'void', ['pointer'], 'mscdecl');
}

function parameterBranchCallback(name, parameter) {
  return new NativeCallback((state, actual) => {
    event('branch:' + name + ':' + hex8(state.add(0x254).readU8()) + ':' +
          hex32(actual));
    state.add(0x4ac).writeU32(current.branchCompletion >>> 0);
  }, 'void', ['pointer', 'uint'], 'mscdecl');
}

const initializeCandidates = branchCallback('candidates', null);
const initializeOpposing = branchCallback('opposing', null);
const initializeProbabilistic = parameterBranchCallback('probabilistic', 0);
const initializeScored = parameterBranchCallback('scored', 0);
const initializeNegative = branchCallback('negative', null);
const initializeRandomizedPresentation = branchCallback(
    'random-presentation', null);
const initializeSlotLayout = branchCallback('slot-layout', null);
const initializeSelected = branchCallback('selected-display', null);
const initializeTransition = branchCallback('transition', null);
const initializeVisual = branchCallback('visual-layout', null);
const initializeRandomPreviews = branchCallback('random-previews', null);
const initializeSameSide = branchCallback('same-side', null);

installThis(0x004251e1, initializeState, 2);
installThis(0x00425ad0, unitStatus, 0);
Interceptor.replace(address(0x0041fec9), validateAction);
installThis(0x004217ff, loadScene, 1);
installThis(0x0040269b, terminateScene, 0);
installThis(0x00422f0d, applyCost, 0);
installThis(0x0042313e, initializeCandidates, 0);
installThis(0x0042423a, initializeOpposing, 0);
installThis(0x0042335b, initializeProbabilistic, 1);
installThis(0x00423549, initializeScored, 1);
installThis(0x0042378d, initializeNegative, 0);
installThis(0x00423edc, initializeRandomizedPresentation, 0);
installThis(0x00423960, initializeSlotLayout, 0);
installThis(0x00423b2f, initializeSelected, 0);
installThis(0x00423cc0, initializeTransition, 0);
installThis(0x00423d6c, initializeVisual, 0);
installThis(0x00424e9e, initializeRandomPreviews, 0);
installThis(0x00424810, initializeRandomizedPresentation, 0);
installThis(0x00424513, initializeSameSide, 0);
Interceptor.flush();

keepAlive.push(initializeState, unitStatus, validateAction, loadScene,
               terminateScene, applyCost, initializeCandidates,
               initializeOpposing, initializeProbabilistic, initializeScored,
               initializeNegative, initializeRandomizedPresentation,
               initializeSlotLayout, initializeSelected, initializeTransition,
               initializeVisual, initializeRandomPreviews, initializeSameSide);

const invoke = new NativeFunction(
    makeThiscallInvoker(address(0x00425627), 2),
    'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  current = vector;
  events = '';
  const state = Memory.alloc(0x4b4);
  state.writeByteArray(new Uint8Array(0x4b4).fill(0xa5));
  state.add(0x4b0).writeU32(0x99999999);
  state.add(0x4ac).writeU32(0x88888888);
  address(0x004866c0).add(vector.action & 0xff)
      .writeU8(vector.actionClass & 0xff);
  const result = invoke(state, vector.action & 0xff, vector.source & 0xff);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + events + ' selected-class=' +
      hex8(state.add(0x254).readU8()) + ' scene=' +
      hex32(state.add(0x4b0).readU32()) + ' completion=' +
      hex32(state.add(0x4ac).readU32());
}

try {
  send({rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + events});
}
