const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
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

const ratio = new NativeCallback(_receiver => {
  event("ratio:" + hex32(current.ratio));
  return current.ratio >>> 0;
}, "uint", ["pointer"], "mscdecl");

const random = new NativeCallback(threshold => {
  event("random:" + hex32(threshold));
  return current.random & 0xff;
}, "uint8", ["uint"], "mscdecl");

keepAlive.push(ratio, random);
install(0x405ce6, ratio, 0);
Interceptor.replace(address(0x47fb32), random);
Interceptor.flush();

const check = new NativeFunction(
    address(0x406181), "uint", ["pointer"], "thiscall");
keepAlive.push(check);

function run(vector) {
  current = vector;
  events = "";
  address(0x492e04).writeU32(vector.global_gate >>> 0);
  const receiver = Memory.alloc(0x620);
  receiver.writeByteArray(new Array(0x620).fill(0));
  receiver.add(1).writeU8(0xa5);
  receiver.add(0x10).writeU8(0x37);
  receiver.add(0x604).writeU32(0xa1b2c3d4);
  receiver.add(0x608).writeU8(vector.byte608);
  const result = check(receiver);
  return "name=" + vector.name + " result=" + hex32(result) + " first=" +
      hex32(receiver.add(1).readU8()) + " flag604=" +
      hex32(receiver.add(0x604).readU32()) + " events=" + events;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
