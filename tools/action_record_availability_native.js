const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actionTable = 0x004a1140;
let current = null;
let events = "";
let actionRecord = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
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

muteNativeAudioImports();

const select = new NativeCallback((_object, index) => {
  event("select:" + hex32(index) + ":" + hex8(actionRecord.readU8()));
  return actionRecord;
}, "pointer", ["pointer", "int"], "mscdecl");

const predicate = new NativeCallback((_object, index) => {
  event("predicate:" + hex32(index) + ":" + hex32(current.predicate));
  return current.predicate >>> 0;
}, "uint", ["pointer", "int"], "mscdecl");

const measure = new NativeCallback(entry => {
  const action = ((u32(entry) - actionTable) / 0x19) & 0xff;
  event("measure:" + hex8(action) + ":" + hex32(current.measure));
  return current.measure >>> 0;
}, "uint", ["pointer"], "mscdecl");

const currentValue = new NativeCallback(() => {
  event("current:" + hex32(current.current));
  return current.current >>> 0;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(select, predicate, measure, currentValue);
install(0x463f9c, select, 1);
install(0x467146, predicate, 1);
install(0x40e070, measure, 0);
install(0x40e1d0, currentValue, 0);
Interceptor.flush();

const available = new NativeFunction(
    address(0x468c09), "uint", ["pointer", "int"], "thiscall");
keepAlive.push(available);

function snapshot(vector) {
  current = vector;
  events = "";
  actionRecord = Memory.alloc(1);
  actionRecord.writeU8(vector.action & 0xff);
  const result = available(ptr(0x12340000), vector.index | 0);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
