const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const iat = __IAT__;
const vectors = __VECTORS__;
const keepAlive = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointerValue(value) { return value.isNull() ? 0 : value.toUInt32(); }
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
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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
function makeThiscallWrapper(targetRva, stackArguments) {
  const trampoline = Memory.alloc(48);
  const code = [0x55, 0x89, 0xe5, 0x51, 0x8b, 0x4d, 0x08];
  for (let index = stackArguments; index >= 1; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0, 0x59, 0xc9, 0xc3);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(targetRva);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(callOffset + 5)).toInt32());
  keepAlive.push(trampoline);
  return trampoline;
}

muteNativeAudioImports();

let active = null;
let events = '';
const object = Memory.alloc(0x50);
const vtable = Memory.alloc(0x14);

const sendItem = new NativeCallback((dialog, control, message, wparam, lparam) => {
  events += 'senditem:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ':message=' + hex8(message) + ':wparam=' +
      hex8(wparam) + ':lparam=' + hex8(pointerValue(lparam)) + ';';
  return active.sendResult | 0;
}, 'int', ['pointer', 'int', 'uint', 'uint', 'pointer'], 'stdcall');
const getItem = new NativeCallback((dialog, control) => {
  events += 'getitem:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ';';
  return ptr(active.itemWindow);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setFocus = new NativeCallback(window => {
  events += 'focus:window=' + hex8(window.toUInt32()) + ';';
  return ptr(active.focusResult);
}, 'pointer', ['pointer'], 'stdcall');
const setText = new NativeCallback((dialog, control, text) => {
  events += 'settext:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ':text=' + hex8(text.toUInt32()) + ';';
  return active.setTextResult | 0;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const enable = new NativeCallback((window, enabled) => {
  events += 'enable:window=' + hex8(window.toUInt32()) + ':enabled=' +
      hex8(enabled) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const update = new NativeCallback((receiver, value, translated) => {
  events += 'update:object=51000000:value=' + hex8(value) +
      ':translated=' + hex8(translated) + ';';
}, 'void', ['pointer', 'uint', 'int'], 'thiscall');
const formatWindow = new NativeCallback((window, format, first, second) => {
  events += 'formatwindow:window=' + hex8(window.toUInt32()) + ':format=' +
      hex8(format.toUInt32()) + ':first=' + hex8(first) + ':second=' +
      hex8(second) + ';';
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const condition = new NativeCallback((record, value) => {
  events += 'condition:entry=' + hex8(record.toUInt32()) + ':value=' +
      hex8(value & 0xff) + ';';
  return active.condition >>> 0;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const identity = new NativeCallback(entry => {
  events += 'identity:entry=' + hex8(entry.toUInt32()) + ';';
  return ptr(active.identity);
}, 'pointer', ['pointer'], 'thiscall');
const formatFragment = new NativeCallback((receiver, format, value) => {
  events += 'formatfragment:object=51000000:format=' + hex8(format.toUInt32()) +
      ':value=' + hex8(value) + ';';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const dispatch = new NativeCallback(receiver => {
  events += 'dispatch:object=51000000;';
  return active.dispatchResult >>> 0;
}, 'uint', ['pointer'], 'thiscall');
keepAlive.push(sendItem, getItem, setFocus, setText, enable, update,
               formatWindow, condition, identity, formatFragment, dispatch);
replaceIat('SendDlgItemMessageA', sendItem);
replaceIat('GetDlgItem', getItem);
replaceIat('SetFocus', setFocus);
replaceIat('SetDlgItemTextA', setText);
replaceIat('EnableWindow', enable);
Interceptor.replace(address(0x46e1ac), update);
Interceptor.replace(address(0x461ddc), formatWindow);
Interceptor.replace(address(0x40db3e), condition);
Interceptor.replace(address(0x45f710), identity);
Interceptor.replace(address(0x46dcbb), formatFragment);
vtable.add(0x10).writePointer(dispatch);

const callSetup = new NativeFunction(
    makeThiscallWrapper(0x46dfa0, 0), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(callSetup);

function snapshot(vector) {
  active = vector;
  events = '';
  object.writeByteArray(new Array(0x50).fill(0xa5));
  object.add(0).writePointer(vtable);
  object.add(4).writeU32(vector.dialog >>> 0);
  object.add(0x3c).writeU32(vector.mode >>> 0);
  object.add(0x40).writeU8(vector.quantity & 0xff);
  object.add(0x41).writeU8(vector.factor & 0xff);
  object.add(0x44).writeU32(vector.action >>> 0);
  const result = callSetup(object);
  object.add(0).writeU32(0x12345678);
  let buffer = '';
  for (let offset = 0; offset < 0x50; offset += 1) {
    buffer += object.add(offset).readU8().toString(16).padStart(2, '0');
  }
  return events + 'result=' + hex8(result) + ' buffer=' + buffer;
}
send({done: true, rows: vectors.map(snapshot)});
