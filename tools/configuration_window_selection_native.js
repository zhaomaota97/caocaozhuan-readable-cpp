const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

const parent = ptr(0x00600000);
const state = ptr(0x004b0770);
const sound = ptr(0x004b69b0);
const audio = ptr(0x004b69b8);
const resource = ptr(0x00492e20);
const secondary = ptr(0x00650000);
const toggleIds = [0x40c, 0x40d, 0x40e, 0x3ed, 0x3ee];
const choiceIds = [0x40b, 0x413, 0x409];
const typeIds = [0x40a, 0x414, 0x410];

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function itemFor(id) { return ptr(0x00700000 + (id >>> 0)); }
function idFor(item) { return (item.toUInt32() - 0x00700000) | 0; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (stackArgumentCount + 1) * 4, 0xC9);
  if (cleanupArgumentCount === 0) code.push(0xC3);
  else code.push(0xC2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const getDialogItem = new NativeCallback((dialog, id) => {
  event("get=" + hex8(dialog) + ":" + hex8(id));
  return itemFor(id);
}, "pointer", ["pointer", "int"], "stdcall");
const queryDialogItem = new NativeCallback(item => {
  const id = idFor(item);
  event("query=" + hex8(item));
  if (current.operation === 0x0041b8ef)
    return current.queryResult ? 1 : 0;
  if (toggleIds.includes(id)) return current.queryResult ? 1 : 0;
  if (choiceIds.includes(id))
    return current.choiceIndex === choiceIds.indexOf(id) ? 1 : 0;
  if (typeIds.includes(id))
    return current.typeIndex === typeIds.indexOf(id) ? 1 : 0;
  return 0;
}, "int", ["pointer"], "mscdecl");
const setState = new NativeCallback((receiver, mask) => {
  event("set=" + hex8(receiver) + ":" + hex8(mask));
}, "void", ["pointer", "uint"], "mscdecl");
const clearState = new NativeCallback((receiver, mask) => {
  event("clear=" + hex8(receiver) + ":" + hex8(mask));
}, "void", ["pointer", "uint"], "mscdecl");
const storeChoice = new NativeCallback((receiver, value) => {
  event("choice=" + hex8(receiver) + ":" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");
const storeType = new NativeCallback((receiver, value) => {
  event("type=" + hex8(receiver) + ":" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");
const readWord = new NativeCallback(receiver => {
  event("word=" + hex8(receiver) + ":" + hex8(current.stateWord));
  return current.stateWord & 0xffff;
}, "uint16", ["pointer"], "mscdecl");
const stopSound = new NativeCallback(receiver => {
  event("stop=" + hex8(receiver));
}, "void", ["pointer"], "mscdecl");
const closeAudio = new NativeCallback(receiver => {
  event("close=" + hex8(receiver));
  return 0;
}, "uint", ["pointer"], "mscdecl");
const readChoice = new NativeCallback(receiver => {
  event("sound-choice=" + hex8(receiver) + ":" + hex8(current.soundChoice));
  return current.soundChoice & 0xff;
}, "uint8", ["pointer"], "mscdecl");
const forwardSound = new NativeCallback((receiver, value) => {
  event("sound=" + hex8(receiver) + ":" + hex8(value));
  return 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("message=" + hex8(window) + ":" + hex8(message) + ":" +
        hex8(wparam) + ":" + hex8(lparam));
  return current.requestedMode;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");
const readResourceMode = new NativeCallback(receiver => {
  event("mode-current=" + hex8(receiver) + ":" +
        hex8(current.currentMode & 0xff));
  return current.currentMode & 0xff;
}, "uint8", ["pointer"], "mscdecl");
const applyResourceMode = new NativeCallback((receiver, value, mode) => {
  event("mode-apply=" + hex8(receiver) + ":" + hex8(value) + ":" +
        hex8(mode));
  return 0;
}, "uint", ["pointer", "uint8", "uint"], "mscdecl");
const isVisible = new NativeCallback(window => {
  event("visible=" + hex8(window) + ":" + hex8(current.secondaryVisible));
  return current.secondaryVisible ? 1 : 0;
}, "int", ["pointer"], "stdcall");
const invalidate = new NativeCallback((window, rectangle, erase) => {
  event("invalidate=" + hex8(window) + ":" + hex8(rectangle) + ":" +
        hex8(erase));
  return 1;
}, "int", ["pointer", "pointer", "int"], "stdcall");
const update = new NativeCallback(window => {
  event("update=" + hex8(window));
  return 1;
}, "int", ["pointer"], "stdcall");
keepAlive.push(getDialogItem, queryDialogItem, setState, clearState,
               storeChoice, storeType, readWord, stopSound, closeAudio,
               readChoice, forwardSound, sendMessage, readResourceMode,
               applyResourceMode, isVisible, invalidate, update);

replaceIat("GetDlgItem", getDialogItem);
replaceIat("SendMessageA", sendMessage);
replaceIat("IsWindowVisible", isVisible);
replaceIat("InvalidateRect", invalidate);
replaceIat("UpdateWindow", update);
Interceptor.replace(address(0x41b8af), queryDialogItem);
Interceptor.replace(address(0x40dba3),
                    makeThiscallCallbackWrapper(setState, 1, 1));
Interceptor.replace(address(0x40dbc6),
                    makeThiscallCallbackWrapper(clearState, 1, 1));
Interceptor.replace(address(0x41c2f0),
                    makeThiscallCallbackWrapper(storeChoice, 1, 1));
Interceptor.replace(address(0x443140),
                    makeThiscallCallbackWrapper(storeType, 1, 1));
Interceptor.replace(address(0x42a910),
                    makeThiscallCallbackWrapper(readWord, 0, 0));
Interceptor.replace(address(0x474652),
                    makeThiscallCallbackWrapper(stopSound, 0, 0));
Interceptor.replace(address(0x474619),
                    makeThiscallCallbackWrapper(closeAudio, 0, 0));
Interceptor.replace(address(0x41c2b0),
                    makeThiscallCallbackWrapper(readChoice, 0, 0));
Interceptor.replace(address(0x4745fe),
                    makeThiscallCallbackWrapper(forwardSound, 1, 1));
Interceptor.replace(address(0x40b8b0),
                    makeThiscallCallbackWrapper(readResourceMode, 0, 0));
Interceptor.replace(address(0x40af77),
                    makeThiscallCallbackWrapper(applyResourceMode, 2, 2));
Interceptor.flush();

const callToggle = new NativeFunction(
    address(0x41b8ef), "void", ["pointer", "int", "uint16"], "mscdecl");
const callApply = new NativeFunction(
    address(0x41b92d), "void", ["pointer"], "mscdecl");
keepAlive.push(callToggle, callApply);

function snapshot(vector) {
  current = vector;
  events = "";
  address(0x4b7508).writePointer(secondary);
  if (vector.operation === 0x0041b8ef) {
    callToggle(parent, vector.choiceIndex | 0, vector.mask & 0xffff);
  } else {
    callApply(parent);
  }
  return "name=" + vector.name + " result=void events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error)});
}
