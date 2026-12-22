const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const iat = __IAT__;
const vectors = __VECTORS__;
const keepAlive = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dll = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dll !== 'winmm.dll' && dll !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const targetRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : targetRva);
    const target = moduleBase.add(targetRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dll === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

let active = null;
let events = '';
let textObject = null;
let compositeObject = null;

function objectLabel(object) {
  if (textObject !== null && object.equals(textObject)) return '51000040';
  if (compositeObject !== null && object.equals(compositeObject)) return '51000000';
  return hex8(object.toUInt32());
}

const editorMode = new NativeCallback(() => {
  events += 'editor=' + hex8(active.editor_mode) + ';';
  return active.editor_mode >>> 0;
}, 'uint', [], 'mscdecl');
const fixedState = new NativeCallback(object => {
  events += 'fixed:object=' + hex8(object.toUInt32()) + ';';
  return active.fixed_zero >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const getWindowRect = new NativeCallback((window, rectangle) => {
  events += 'getrect:window=' + hex8(window.toUInt32()) + ';';
  rectangle.writeU32(0x11111111);
  rectangle.add(4).writeU32(0x22222222);
  rectangle.add(8).writeU32(0x33333333);
  rectangle.add(12).writeU32(0x44444444);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const showFixed = new NativeCallback((window, text, field14, field0c) => {
  events += 'plain:window=' + hex8(window.toUInt32()) + ':text=' + hex8(text) +
      ':field14=' + hex8(field14) + ':field0c=' + hex8(field0c) + ';';
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const confirmFixed = new NativeCallback((window, text, alternate, field0c) => {
  events += 'confirm:window=' + hex8(window.toUInt32()) + ':text=' + hex8(text) +
      ':alternate=' + hex8(alternate) + ':field0c=' + hex8(field0c) + ';';
  return active.confirm_result >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const constructText = new NativeCallback(object => {
  textObject = object;
  events += 'construct-text:object=51000040;';
  return object;
}, 'pointer', ['pointer'], 'thiscall');
const constructComposite = new NativeCallback(object => {
  compositeObject = object;
  events += 'construct-composite:object=51000000;';
  return object;
}, 'pointer', ['pointer'], 'thiscall');
const createChild = new NativeCallback((object, parent, field) => {
  events += 'create:object=' + objectLabel(object) + ':parent=' +
      hex8(parent.toUInt32()) + ':field=' + hex8(field.toUInt32()) + ';';
  return ptr(0);
}, 'pointer', ['pointer', 'pointer', 'pointer'], 'thiscall');
const renderFragment = new NativeCallback((object, text) => {
  events += 'render:text=' + hex8(text.toUInt32()) + ';';
}, 'void', ['pointer', 'pointer'], 'thiscall');
const pump = new NativeCallback(object => {
  events += 'pump:object=' + objectLabel(object) + ';';
  return 0;
}, 'uint', ['pointer'], 'thiscall');
const destroyChild = new NativeCallback(object => {
  events += 'destroy-child:object=' + objectLabel(object) + ';';
}, 'void', ['pointer'], 'thiscall');
const destroyBase = new NativeCallback(object => {
  events += 'destroy-base:object=' + objectLabel(object) + ';';
  return 0;
}, 'uint', ['pointer'], 'thiscall');
const initializeQuantity = new NativeCallback(
    (object, resource, window, text, flag) => {
      events += 'quantity:object=' + objectLabel(object) + ':resource=' +
          hex8(resource) + ':window=' + hex8(window.toUInt32()) + ':text=' +
          hex8(text.toUInt32()) + ':flag=' + hex8(flag) + ';';
      return active.quantity_result | 0;
    }, 'int', ['pointer', 'uint', 'pointer', 'pointer', 'uint'], 'thiscall');
const destroyMembers = new NativeCallback(object => {
  events += 'destroy-members:object=' + objectLabel(object) + ';';
}, 'void', ['pointer'], 'thiscall');

keepAlive.push(editorMode, fixedState, getWindowRect, showFixed, confirmFixed,
               constructText, constructComposite, createChild, renderFragment,
               pump, destroyChild, destroyBase, initializeQuantity,
               destroyMembers);
replaceIat('GetWindowRect', getWindowRect);
Interceptor.replace(address(0x40b922), editorMode);
Interceptor.replace(address(0x41a0a4), fixedState);
Interceptor.replace(address(0x474b78), showFixed);
Interceptor.replace(address(0x474b0f), confirmFixed);
Interceptor.replace(address(0x472ed0), constructText);
Interceptor.replace(address(0x472e90), constructComposite);
Interceptor.replace(address(0x46d3d2), createChild);
Interceptor.replace(address(0x46d43a), renderFragment);
Interceptor.replace(address(0x46d4d7), pump);
Interceptor.replace(address(0x46d3f9), destroyChild);
Interceptor.replace(address(0x40df90), destroyBase);
Interceptor.replace(address(0x46dc1c), initializeQuantity);
Interceptor.replace(address(0x472f10), destroyMembers);

const dispatch = new NativeFunction(
    address(0x46d9a4), 'uint', ['pointer', 'uint', 'pointer', 'int'], 'mscdecl');
keepAlive.push(dispatch);
Interceptor.flush();

function snapshot(vector) {
  active = vector;
  events = '';
  textObject = null;
  compositeObject = null;
  const result = dispatch(ptr(vector.window), vector.field_2,
                          ptr(vector.text), vector.mode);
  return events + 'result=' + hex8(result);
}

send({done: true, rows: vectors.map(snapshot)});
