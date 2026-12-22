const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actionTable = 0x004a1140;
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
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

function actionIndex(entry) {
  return ((u32(entry) - u32(actionTable)) / 0x19) & 0xff;
}

muteNativeAudioImports();

const conditionClass = new NativeCallback(action => {
  event("class:" + hex8(action) + ":" + hex8(current.condition_class));
  return current.condition_class >>> 0;
}, "uint", ["uint"], "mscdecl");

const band = new NativeCallback(entry => {
  event("band:" + hex8(actionIndex(entry)) + ":" +
        hex8(current.band_below_two));
  return current.band_below_two >>> 0;
}, "uint", ["pointer"], "mscdecl");

const value15 = new NativeCallback(entry => {
  event("value15:" + hex8(actionIndex(entry)) + ":" +
        hex8(current.value_15));
  return current.value_15 & 0xff;
}, "uint8", ["pointer"], "mscdecl");

const scaled = new NativeCallback((entry, unit) => {
  event("scaled:" + hex8(actionIndex(entry)) + ":" + hex8(unit) + ":" +
        hex8(current.scaled_value));
  return current.scaled_value & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const early = new NativeCallback(entry => {
  event("early:" + hex8(actionIndex(entry)) + ":" +
        hex8(current.early_flag));
  return current.early_flag >>> 0;
}, "uint", ["pointer"], "mscdecl");

const branch = new NativeCallback(action => {
  event("branch:" + hex8(action) + ":" + hex8(current.branch_class));
  return current.branch_class >>> 0;
}, "uint", ["uint"], "mscdecl");

const value16 = new NativeCallback(entry => {
  event("value16:" + hex8(actionIndex(entry)) + ":" +
        hex8(current.value_16));
  return current.value_16 & 0xff;
}, "uint8", ["pointer"], "mscdecl");

keepAlive.push(conditionClass, band, value15, scaled, early, branch, value16);
Interceptor.replace(address(0x40681a), conditionClass);
install(0x40c74c, band, 0);
install(0x41dd70, value15, 0);
install(0x40c674, scaled, 1);
install(0x40c76e, early, 0);
Interceptor.replace(address(0x40678e), branch);
install(0x41ddb0, value16, 0);
Interceptor.flush();

const stat = new NativeFunction(
    address(0x461e1b), "uint", ["int", "uint8", "uint"]);

function snapshot(vector) {
  current = vector;
  events = "";
  const result = stat(vector.action | 0, vector.unit & 0xff,
                      vector.class_code >>> 0);
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
