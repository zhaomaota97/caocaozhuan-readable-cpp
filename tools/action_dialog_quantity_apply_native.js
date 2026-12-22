const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actionTable = 0x004a1140;
let current = null;
let events = "";
let currentCalls = 0;
let bindingCalls = 0;
let selected = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function replaceImport(dllName, importedName, replacement) {
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String();
      if (imported === importedName) {
        target.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
  throw new Error("import not found: " + dllName + "!" + importedName);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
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
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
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
  keepAlive.push(stub);
  return stub;
}

function install(va, callback, argumentCount) {
  Interceptor.replace(address(va),
                      makeThiscallCallbackWrapper(callback, argumentCount));
}

muteNativeAudioImports();

const condition = new NativeCallback((entry, modifier) => {
  const action = ((u32(entry) - actionTable) / 0x19) & 0xff;
  event("cost:" + hex8(action) + ":" + hex32(modifier) + ":" +
        hex32(current.cost));
  return current.cost >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const currentValue = new NativeCallback(() => {
  const value = currentCalls++ === 0 ? current.currentBefore
                                     : current.currentAfter;
  event("current:" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const readBinding = new NativeCallback((_state, action) => {
  const value = bindingCalls++ === 0 ? current.bindingFirst
                                     : current.bindingSecond;
  event("binding-read:" + hex8(action) + ":" + hex8(value));
  return value & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const writeBinding = new NativeCallback((_state, action, value) => {
  event("binding-write:" + hex8(action) + ":" + hex32(value));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const initializeObject = new NativeCallback(object => {
  event("object-new");
  return object;
}, "pointer", ["pointer"], "mscdecl");
const destroyObject = new NativeCallback(() => { event("object-destroy"); },
                                         "void", ["pointer"], "mscdecl");
const beginCapture = new NativeCallback(() => { event("begin"); },
                                        "void", ["pointer"], "mscdecl");
const endCapture = new NativeCallback(() => { event("end"); },
                                      "void", ["pointer"], "mscdecl");
const beginUpdate = new NativeCallback(() => { event("update-begin"); },
                                       "void", ["pointer"], "mscdecl");
const endUpdate = new NativeCallback(() => { event("update-end"); },
                                     "void", ["pointer"], "mscdecl");

const calculate = new NativeCallback((_object, window, action, factor, flag) => {
  event("calculate:" + hex32(window) + ":" + hex8(action) + ":" +
        hex8(factor) + ":" + hex32(flag) + ":" + hex32(current.quantity));
  return current.quantity | 0;
}, "int", ["pointer", "pointer", "uint", "uint8", "uint"], "mscdecl");

const redraw = new NativeCallback((_receiver, record) => {
  event("redraw:" + hex8(ptr(record).readU8()));
}, "void", ["pointer", "pointer"], "mscdecl");
const remove = new NativeCallback((_receiver, record) => {
  event("delete:" + hex8(ptr(record).readU8()));
}, "void", ["pointer", "pointer"], "mscdecl");
const layout = new NativeCallback(() => { event("layout"); },
                                  "void", ["pointer"], "mscdecl");
const add = new NativeCallback((_state, value) => {
  event("add:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const setDialogValue = new NativeCallback((dialog, control, value, signed) => {
  event("dialog:" + hex32(dialog) + ":" + hex32(control) + ":" +
        hex32(value) + ":" + hex32(signed));
  return 1;
}, "int", ["pointer", "int", "uint", "int"], "stdcall");

keepAlive.push(condition, currentValue, readBinding, writeBinding,
               initializeObject, destroyObject, beginCapture, endCapture,
               beginUpdate, endUpdate, calculate, redraw, remove, layout, add,
               setDialogValue);
replaceImport("user32.dll", "SetDlgItemInt", setDialogValue);

install(0x40c7a9, condition, 1);
install(0x40e1d0, currentValue, 0);
install(0x40db3e, readBinding, 1);
install(0x40dafb, writeBinding, 2);
install(0x472e50, initializeObject, 0);
install(0x472ef0, destroyObject, 0);
install(0x463e67, beginCapture, 0);
install(0x46dd57, calculate, 4);
install(0x463e95, endCapture, 0);
install(0x464060, redraw, 1);
install(0x463f36, beginUpdate, 0);
install(0x463dfa, remove, 1);
install(0x4640cd, layout, 0);
install(0x463f67, endUpdate, 0);
install(0x40dbed, add, 1);
Interceptor.flush();

const applyQuantity = new NativeFunction(
    address(0x46b479), "void", ["pointer", "pointer"], "thiscall");
keepAlive.push(applyQuantity);

function snapshot(vector) {
  current = vector;
  events = "";
  currentCalls = 0;
  bindingCalls = 0;
  const receiver = Memory.alloc(0x40);
  receiver.writeByteArray(new Array(0x40).fill(0));
  receiver.add(0x0c).writeU32(vector.window >>> 0);
  selected = Memory.alloc(3);
  selected.writeByteArray([vector.action & 0xff, 1, 2]);
  applyQuantity(receiver, selected);
  return events + "state=" + hex32(fnv1a(receiver, 0x40));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
