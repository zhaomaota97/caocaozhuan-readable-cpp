const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let valueCalls = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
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

function actionIndex(entry) {
  return ((u32(entry) - 0x004a1140) / 0x19) & 0xff;
}

function makeStatCallback(index) {
  return new NativeCallback(() => {
    event("stat:" + hex32(index) + ":" + hex32(current.stats[index]));
    return current.stats[index] >>> 0;
  }, "uint", ["pointer"], "mscdecl");
}

muteNativeAudioImports();

const tripleFirst = new NativeCallback((source, index) => {
  event("triple-first:" + hex32(source) + ":" + hex32(index & 0xff) + ":" +
        hex32(current.triple_first));
  return current.triple_first & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const tripleSecond = new NativeCallback((source, index) => {
  event("triple-second:" + hex32(source) + ":" + hex32(index & 0xff) + ":" +
        hex32(current.triple_second));
  return current.triple_second & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const validate = new NativeCallback((source, action) => {
  event("validate:" + hex32(source) + ":" + hex32(action) + ":" +
        hex32(current.validation));
  return current.validation >>> 0;
}, "uint", ["pointer", "uint8"], "mscdecl");

const band = new NativeCallback(entry => {
  event("band:" + hex32(actionIndex(entry)) + ":" + hex32(current.band));
  return current.band >>> 0;
}, "uint", ["pointer"], "mscdecl");

const byte2c = new NativeCallback(() => {
  event("byte2c:0000002c");
  return 0x2c;
}, "uint8", ["pointer"], "mscdecl");

const value = new NativeCallback((action, unit, classCode) => {
  // Invalid actions take the immediate 0xFF/zero path in 0x00461E1B, so the
  // native caller's uninitialised unit byte is not semantically observable.
  const traceUnit = hex32(action) === "000000ff" ? 0 : unit;
  const result = current.values[valueCalls++];
  event("value:" + hex32(action) + ":" + hex32(traceUnit) + ":" +
        hex32(classCode) + ":" + hex32(result));
  return result >>> 0;
}, "uint", ["int", "uint8", "uint"], "mscdecl");

const stats = [];
for (let index = 0; index < 8; index += 1) stats.push(makeStatCallback(index));

const formatDelta = new NativeCallback((_receiver, output, difference) => {
  event("format:" + hex32(difference));
  if (difference === 0) ptr(output).writeU8(0);
  else ptr(output).writeUtf8String((difference > 0 ? "+" : "") +
                                   difference.toString(10));
  return output;
}, "pointer", ["pointer", "pointer", "int"], "mscdecl");

const getItem = new NativeCallback((_dialog, control) => {
  const value = (0x10000000 + control) >>> 0;
  event("item:" + hex32(control) + ":" + hex32(value));
  return ptr(value);
}, "pointer", ["pointer", "int"], "stdcall");

const syncInt = new NativeCallback((dialog, control, value, flags) => {
  event("sync-int:" + hex32(dialog) + ":" + hex32(control) + ":" +
        hex32(value) + ":" + hex32(flags));
  return 1;
}, "int", ["pointer", "int", "uint", "int"], "mscdecl");

const syncText = new NativeCallback((window, text) => {
  event("sync-text:" + hex32(window) + ":" + ptr(text).readUtf8String());
  return 1;
}, "int", ["pointer", "pointer"], "mscdecl");

keepAlive.push(tripleFirst, tripleSecond, validate, band, byte2c, value,
               ...stats, formatDelta, getItem, syncInt, syncText);
install(0x4065f0, tripleFirst, 1);
install(0x4095e0, tripleSecond, 1);
install(0x407907, validate, 1);
install(0x40c6ea, band, 0);
install(0x4065d0, byte2c, 0);
Interceptor.replace(address(0x461e1b), value);
const statAddresses = [0x40721b, 0x40724a, 0x407126, 0x407188,
                       0x407157, 0x4071b9, 0x4071ea, 0x40727b];
for (let index = 0; index < statAddresses.length; index += 1)
  install(statAddresses[index], stats[index], 0);
install(0x4693cd, formatDelta, 2);
replaceImport("user32.dll", "GetDlgItem", getItem);
Interceptor.replace(address(0x468e1a), syncInt);
Interceptor.replace(address(0x468e67), syncText);
Interceptor.flush();

const display = new NativeFunction(
    address(0x468ebe), "uint", ["pointer", "pointer"], "thiscall");
keepAlive.push(display);

function snapshot(vector) {
  current = vector;
  events = "";
  valueCalls = 0;
  const receiver = Memory.alloc(0x40);
  receiver.writeByteArray(Array(0x40).fill(0));
  receiver.add(4).writeU32(0x11111111);
  receiver.add(0x20).writeU32(0x33333333);
  receiver.add(0x28).writeU8(vector.receiver_index & 0xff);
  const record = Memory.alloc(4);
  record.writeByteArray([vector.current_action & 0xff, 0,
                         vector.class_code & 0xff, 0]);
  const result = display(receiver, record);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
