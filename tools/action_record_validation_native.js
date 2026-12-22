const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let currentCalls = 0;
let receiver = null;
let record = null;
const selectedRecords = [];

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function pointerValue(pointer) {
  return pointer.isNull() ? 0 : parseInt(pointer.toString(), 16) >>> 0;
}
function event(text) { events += text + ";"; }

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
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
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

function actionEntry(action) {
  return address(0x4a1140).add((action & 0xff) * 0x19);
}

function entryAction(entry) {
  const actions = [current.action, ...current.selectedActions];
  for (const action of actions) {
    if (entry.equals(actionEntry(action))) return action & 0xff;
  }
  return -1;
}

muteNativeAudioImports();

const sound = new NativeCallback(() => {
  event("sound");
}, "void", [], "mscdecl");

const measure = new NativeCallback(entry => {
  const action = entryAction(entry);
  let value = 0;
  if (action === (current.action & 0xff)) value = current.measure;
  else {
    const index = current.selectedActions.findIndex(
        item => (item & 0xff) === action);
    if (index >= 0) value = current.selectedCosts[index];
  }
  event("measure:" + (action === (current.action & 0xff) ?
      "primary" : "selected") + ":" + hex8(action) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const currentValue = new NativeCallback(state => {
  const call = currentCalls++;
  const value = call === 0 ? current.currentOld :
      (call === 1 ? current.currentConfirm : current.currentAfter);
  event("current:" + (state.equals(address(0x4b0770)) ? "1" : "0") +
        ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const band = new NativeCallback(entry => {
  event("band:" + (entry.equals(actionEntry(current.action)) ? "1" : "0") +
        ":" + hex8(current.band));
  return current.band & 0xff;
}, "uint8", ["pointer"], "mscdecl");

const controllerField = new NativeCallback(nested => {
  event("controller20:" + (pointerValue(nested) === 0x60606060 ? "1" : "0") +
        ":" + hex32(current.controllerField));
  return current.controllerField >>> 0;
}, "uint", ["pointer"], "mscdecl");

const lookup = new NativeCallback((controller, action) => {
  event("lookup:" + hex32(pointerValue(controller)) + ":" + hex8(action) +
        ":" + hex8(current.lookup));
  return current.lookup & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const allocationCount = new NativeCallback(state => {
  event("allocation:" + (state.equals(address(0x4b0770)) ? "1" : "0") +
        ":" + hex8(current.allocationCount));
  return current.allocationCount & 0xff;
}, "uint8", ["pointer"], "mscdecl");

const secondaryIdentity = new NativeCallback(() => {
  event("identity45f670:" + hex32(current.fullSecondaryField));
  return current.fullSecondaryField >>> 0;
}, "uint", ["pointer"], "mscdecl");

const itemCount = new NativeCallback(() => {
  event("items:" + hex32(current.itemCount));
  return current.itemCount | 0;
}, "int", ["pointer"], "mscdecl");

const select = new NativeCallback((object, index) => {
  const slot = index >>> 0;
  selectedRecords[slot].writeU8(current.selectedActions[slot] & 0xff);
  event("select:" + (object.isNull() ? "0" : "1") + ":" + hex32(index) +
        ":" + hex8(current.selectedActions[slot]));
  return selectedRecords[slot];
}, "pointer", ["pointer", "int"], "mscdecl");

const identity = new NativeCallback(entry => {
  event("identity:" + hex8(pointerValue(entry)));
  return entry;
}, "pointer", ["pointer"], "mscdecl");

const classIndex = new NativeCallback(() => {
  event("class:" + hex32(current.classIndex));
  return current.classIndex >>> 0;
}, "uint", ["pointer"], "mscdecl");

const field = new NativeCallback(() => {
  event("field:" + hex32(current.secondaryField));
  return current.secondaryField >>> 0;
}, "uint", ["pointer"], "mscdecl");

const subtract = new NativeCallback((_state, value) => {
  event("subtract:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const display = new NativeCallback((window, object, text, mode) => {
  const textValue = pointerValue(text);
  const string = text.isNull() ? "null" :
      (textValue === 0x48e720 ? "fixed" : text.readUtf8String());
  event("display:" + hex32(pointerValue(window)) + ":" + hex32(object) +
        ":" + hex32(mode) + ":" + string + ":" +
        hex32(current.displayResult));
  return current.displayResult >>> 0;
}, "uint", ["pointer", "uint", "pointer", "int"], "mscdecl");

const format = new NativeCallback((output, _format, identityValue, value) => {
  const identityNumber = pointerValue(identityValue);
  event("format:" + hex32(identityNumber) + ":" + hex32(value));
  output.writeUtf8String("fmt:" + hex32(identityNumber) + ":" + hex32(value));
  return 0;
}, "int", ["pointer", "pointer", "pointer", "uint"], "mscdecl");

const setDialogInt = new NativeCallback((window, control, value, signedValue) => {
  event("setint:" + hex32(pointerValue(window)) + ":" + hex32(control) + ":" +
        hex32(value) + ":" + hex32(signedValue));
  return 1;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("send:" + hex32(pointerValue(window)) + ":" + hex32(message) + ":" +
        hex32(wparam) + ":" + hex32(lparam));
  return 0;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

const redraw = new NativeCallback((object, value) => {
  event("redraw:" + (object.isNull() ? "0" : "1") + ":" +
        (u32(value) === pointerValue(record) ? "1" : "0"));
  return 1;
}, "uint", ["pointer", "uint"], "mscdecl");

const release = new NativeCallback(object => {
  event("release:" + (object.isNull() ? "0" : "1"));
}, "void", ["pointer"], "mscdecl");

keepAlive.push(sound, measure, currentValue, band, controllerField, lookup,
    allocationCount, secondaryIdentity, itemCount, select, identity, classIndex,
    field, subtract,
    display, format, setDialogInt, sendMessage, redraw, release);

install(0x465392, sound, 0);
install(0x40e070, measure, 0);
install(0x40e1d0, currentValue, 0);
install(0x40c6ea, band, 0);
install(0x472f30, controllerField, 0);
install(0x4065f0, lookup, 1);
install(0x40d6e0, allocationCount, 0);
install(0x45f670, secondaryIdentity, 0);
install(0x41c3c0, itemCount, 0);
install(0x463f9c, select, 1);
install(0x45f710, identity, 0);
install(0x40d28f, classIndex, 0);
install(0x41a170, field, 0);
install(0x40dc23, subtract, 1);
address(0x4862c0).writePointer(format);
address(0x4862e4).writePointer(setDialogInt);
address(0x4862f4).writePointer(sendMessage);
Interceptor.replace(address(0x46d9a4), display);
install(0x464060, redraw, 1);
install(0x463e95, release, 0);
Interceptor.flush();

const validateAction = new NativeFunction(
    address(0x4684cc), "uint", ["pointer", "pointer"], "thiscall");
keepAlive.push(validateAction);

for (let index = 0; index < 3; index += 1) selectedRecords.push(Memory.alloc(8));

function snapshot(vector) {
  current = vector;
  events = "";
  currentCalls = 0;
  receiver = Memory.alloc(0x58);
  receiver.writeByteArray(Array(0x58).fill(0));
  receiver.add(0x0c).writeU32(0x70707070);
  receiver.add(0x10).writeU32(0x70707070);
  receiver.add(0x50).writeU32(0x60606060);
  record = Memory.alloc(8);
  record.writeByteArray(Array(8).fill(0));
  record.writeU8(vector.action & 0xff);
  record.add(4).writeU32(vector.gate >>> 0);
  const result = validateAction(receiver, record);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

send({done: true, rows: vectors.map(snapshot)});
