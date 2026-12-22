const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actionTable = 0x004a1140;
let current = null;
let events = "";
let currentCalls = 0;
let bindingCalls = 0;
let loopRecords = null;
let record = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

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
      const imported = moduleBase.add(thunk + 2).readUtf8String();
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
      const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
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

const measure = new NativeCallback(entry => {
  const action = ((u32(entry) - actionTable) / 0x19) & 0xff;
  let value = action === current.action ? current.mainMeasure : 0;
  for (let index = 0; index < 4; index += 1) {
    if (action === current.loopAction[index]) value = current.loopMeasure[index];
  }
  event("measure:" + hex8(action) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const currentValue = new NativeCallback(() => {
  const value = currentCalls++ === 0 ? current.initialCurrent :
      (currentCalls === 2 ? current.oldCurrent : current.newCurrent);
  event("current:" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const readBinding = new NativeCallback((_state, action) => {
  const value = bindingCalls++ === 0 ? current.firstBinding
                                     : current.secondBinding;
  event("binding-read:" + hex8(action) + ":" + hex8(value));
  return value & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const writeBinding = new NativeCallback((_state, action, value) => {
  event("binding-write:" + hex8(action) + ":" + hex32(value));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const subtract = new NativeCallback((_state, value) => {
  event("subtract:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const initializeObject = new NativeCallback(object => {
  event("object-new");
  return object;
}, "pointer", ["pointer"], "mscdecl");

const destroyObject = new NativeCallback(() => {
  event("object-destroy");
}, "void", ["pointer"], "mscdecl");

const beginCapture = new NativeCallback(() => {
  event("begin");
}, "void", ["pointer"], "mscdecl");

const endCapture = new NativeCallback(() => {
  event("end");
}, "void", ["pointer"], "mscdecl");

const calculate = new NativeCallback((_object, window, action, factor, flag) => {
  event("calculate:" + hex32(window) + ":" + hex8(action) + ":" +
        hex8(factor) + ":" + hex32(flag) + ":" +
        hex32(current.quantity));
  return current.quantity | 0;
}, "int", ["pointer", "pointer", "uint", "uint8", "uint"], "mscdecl");

const count = new NativeCallback(() => {
  event("count:" + hex32(current.rowCount));
  return current.rowCount | 0;
}, "int", ["pointer"], "mscdecl");

const select = new NativeCallback((_object, index) => {
  const safe = index >= 0 && index < 4 ? index : 0;
  event("select:" + hex32(index) + ":" + hex8(loopRecords[safe].readU8()));
  return ptr(loopRecords[safe]);
}, "pointer", ["pointer", "int"], "mscdecl");

const redraw = new NativeCallback((_object, value) => {
  event("redraw:" + hex8(ptr(value).readU8()));
}, "void", ["pointer", "pointer"], "mscdecl");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x1015) {
    event("send:" + hex32(window) + ":" + hex32(wparam) + ":" +
          hex32(lparam));
  }
  return 0;
}, "int", ["pointer", "uint", "uint", "pointer"], "stdcall");

const setDialogValue = new NativeCallback((dialog, control, value, signed) => {
  event("dialog:" + hex32(dialog) + ":" + hex32(value));
  return 0;
}, "int", ["pointer", "int", "uint", "int"], "stdcall");

keepAlive.push(measure, currentValue, readBinding, writeBinding, subtract,
               initializeObject, destroyObject, beginCapture, endCapture,
               calculate, count, select, redraw, sendMessage, setDialogValue);
replaceImport("user32.dll", "SendMessageA", sendMessage);
replaceImport("user32.dll", "SetDlgItemInt", setDialogValue);

install(0x40e070, measure, 0);
install(0x40e1d0, currentValue, 0);
install(0x40db3e, readBinding, 1);
install(0x40dafb, writeBinding, 2);
install(0x40dc23, subtract, 1);
install(0x472e50, initializeObject, 0);
install(0x472ef0, destroyObject, 0);
install(0x463e67, beginCapture, 0);
install(0x463e95, endCapture, 0);
install(0x46dd57, calculate, 4);
install(0x41c3c0, count, 0);
install(0x463f9c, select, 1);
install(0x464060, redraw, 1);
Interceptor.flush();

const applyRecord = new NativeFunction(
    address(0x4688eb), "uint", ["pointer", "pointer"], "thiscall");
keepAlive.push(applyRecord);

function snapshot(vector) {
  current = vector;
  events = "";
  currentCalls = 0;
  bindingCalls = 0;
  const receiver = Memory.alloc(0x40);
  receiver.writeByteArray(Array(0x40).fill(0));
  receiver.add(0x0c).writeU32(0x11111111);
  receiver.add(0x10).writeU32(0x22222222);
  record = Memory.alloc(1);
  record.writeU8(vector.action & 0xff);
  loopRecords = [];
  for (let index = 0; index < 4; index += 1) {
    const loopRecord = Memory.alloc(1);
    loopRecord.writeU8(vector.loopAction[index] & 0xff);
    loopRecords.push(loopRecord);
  }
  const result = applyRecord(receiver, record);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
