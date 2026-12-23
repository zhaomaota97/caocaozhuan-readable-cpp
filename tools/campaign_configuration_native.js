const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let command = null;
let valueIndex = 0;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex(value, width) {
  return u32(value).toString(16).padStart(width, "0");
}
function event(text) { events += text + ";"; }
function thiscall(callback, stackCount, cleanup) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3);
  else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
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
      const name = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      target.add(index * 4).writePointer(
          name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio));
    }
  }
}

muteNativeAudioImports();

const select = new NativeCallback((object, selector) => {
  const value = current.values[valueIndex++];
  event("select=" + (object.equals(command) ? "1" : "0") + ":" +
        hex(selector, 8) + ":" + hex(value, 8));
  return value >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const storeConfiguration = new NativeCallback((object, value) => {
  const matches = u32(object) === 0x00492f90;
  address(0x496c9e).writeU8(value & 0xff);
  event("config=" + (matches ? "1" : "0") + ":00492f90:" +
        (value & 0xff).toString(16).padStart(2, "0"));
}, "void", ["pointer", "uint"], "mscdecl");
keepAlive.push(select, storeConfiguration);
Interceptor.replace(address(0x4183f7), thiscall(select, 1, 1));
Interceptor.replace(address(0x418df0), thiscall(storeConfiguration, 1, 1));
Interceptor.flush();

const target = new NativeFunction(address(0x4122f1), "uint", ["pointer"],
                                  "mscdecl");
keepAlive.push(target);

function resetGlobals() {
  address(0x494fd0).writeU16(0xaaaa);
  address(0x496c9f).writeU8(0xbb);
  address(0x496c9e).writeU8(0xcc);
  address(0x496e23).writeU8(0xdd);
  address(0x496c94).writeU16(0xeeee);
  address(0x496c96).writeU16(0xffff);
  address(0x496c98).writeU16(0x1111);
  address(0x496c9a).writeU16(0x2222);
  address(0x496e21).writeU8(0x33);
  address(0x496e22).writeU8(0x44);
}

function scalars() {
  return [
    address(0x494fd0).readU16().toString(16).padStart(4, "0"),
    address(0x496c9f).readU8().toString(16).padStart(2, "0"),
    address(0x496c9e).readU8().toString(16).padStart(2, "0"),
    address(0x496e23).readU8().toString(16).padStart(2, "0"),
    address(0x496c94).readU16().toString(16).padStart(4, "0"),
    address(0x496c96).readU16().toString(16).padStart(4, "0"),
    address(0x496c98).readU16().toString(16).padStart(4, "0"),
    address(0x496c9a).readU16().toString(16).padStart(4, "0"),
    address(0x496e21).readU8().toString(16).padStart(2, "0"),
    address(0x496e22).readU8().toString(16).padStart(2, "0"),
  ].join(":");
}

function snapshot(vector) {
  current = vector;
  valueIndex = 0;
  events = "";
  command = Memory.alloc(4);
  command.writeU32(0xa5a5a5a5);
  resetGlobals();
  const result = target(command);
  return "name=" + vector.name + " result=" + hex(result, 8) +
         " trace=" + events + " scalars=" + scalars();
}

try { send({done: true, rows: vectors.map(snapshot)}); }
catch (error) { send({error: String(error) + "\n" + error.stack}); }
