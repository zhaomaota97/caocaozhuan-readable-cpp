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

const icon = new NativeCallback((record, selector) => {
  event("icon:" + hex32(record) + ":" + hex32(selector) + ":" +
        hex32(current.icon));
  return current.icon & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const state = new NativeCallback(record => {
  event("state:" + hex32(record) + ":" + hex32(current.mode));
  return current.mode & 0xff;
}, "uint8", ["pointer"], "mscdecl");

const lookup = new NativeCallback((container, offset, first, count) => {
  event("lookup:" + hex32(container) + ":" + hex32(offset) + ":" +
        hex32(first) + ":" + hex32(count));
  return (0x20000000 + u32(offset)) >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");

const construct = new NativeCallback(resource => {
  resource.writeU32(0xa1b2c3d4);
  event("construct:a1b2c3d4");
  return resource;
}, "pointer", ["pointer"], "mscdecl");

const open = new NativeCallback((resource, path) => {
  event("open:" + hex32(resource.readU32()) + ":" + path.readUtf8String());
  return 1;
}, "bool", ["pointer", "pointer"], "mscdecl");

const decode = new NativeCallback((resource, index, output) => {
  event("decode:" + hex32(resource.readU32()) + ":" + hex32(index) + ":" +
        hex32(output));
  return 1;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");

const closeResource = new NativeCallback(resource => {
  event("close:" + hex32(resource.readU32()));
  return 1;
}, "uint", ["pointer"], "mscdecl");

const reverse = new NativeCallback((width, rows, source, destination) => {
  event("reverse:" + hex32(width) + ":" + hex32(rows) + ":" +
        hex32(source) + ":" + hex32(destination));
}, "void", ["uint16", "int", "pointer", "pointer"], "mscdecl");

const copy = new NativeCallback((destination, source, size) => {
  event("copy:" + hex32(destination) + ":" + hex32(source) + ":" +
        hex32(size));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

const destroy = new NativeCallback(resource => {
  event("destroy:" + hex32(resource.readU32()));
  return 1;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(icon, state, lookup, construct, open, decode, closeResource,
               reverse, copy, destroy);
install(0x43fc48, icon, 1);
install(0x43e320, state, 0);
install(0x47fa40, lookup, 3);
install(0x4032b0, construct, 0);
install(0x41fb35, open, 1);
install(0x41fc89, decode, 2);
install(0x4192c5, closeResource, 0);
Interceptor.replace(address(0x41ee53), reverse);
Interceptor.replace(address(0x47fcfd), copy);
install(0x4032d0, destroy, 0);
Interceptor.flush();

const preview = new NativeFunction(
    address(0x403d85), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(preview);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x700);
  receiver.writeByteArray(new Array(0x700).fill(0));
  receiver.add(1).writeU8(vector.selector & 0xff);
  const selected = vector.index & 0xff;
  receiver.add(0x84 + selected * 4).writeU32(vector.slot84);
  receiver.add(0x254 + selected * 4).writeU32(vector.slot254);
  receiver.add(0x604).writeU32(vector.flag604);
  preview(receiver, vector.index);
  return "name=" + vector.name + " offsets=" +
      hex32(receiver.add(0x60c).readU32()) + ":" +
      hex32(receiver.add(0x610).readU32()) + " events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
