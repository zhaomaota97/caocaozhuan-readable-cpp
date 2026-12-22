const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function patchTinyCall(target, callback) {
  const stub = Memory.alloc(16);
  const code = [0xe8, 0, 0, 0, 0, 0xc3];
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(1).writeS32(callback.sub(stub.add(5)).toInt32());
  const trampoline = [0xe9, 0, 0, 0, 0];
  Memory.patchCode(address(target), trampoline.length,
                   cursor => cursor.writeByteArray(trampoline));
  const jump = address(target);
  jump.add(1).writeS32(stub.sub(jump.add(5)).toInt32());
  keepAlive.push(stub);
}

const entry = new NativeCallback(() => { events += "entry;"; },
                                 "void", [], "mscdecl");
const exchange = new NativeCallback(value => {
  events += "exchange=" + hex32(u32(value)) + ";";
  return 0;
}, "uint", ["uint"], "mscdecl");
const acknowledge = new NativeCallback(() => {
  events += "acknowledge;";
  return 0;
}, "uint", [], "mscdecl");
const refresh = new NativeCallback(() => { events += "refresh;"; },
                                   "void", [], "mscdecl");
const release = new NativeCallback(() => { events += "release;"; },
                                   "void", [], "mscdecl");
const terminate = new NativeCallback(value => {
  events += "terminate=" + hex32(u32(value)) + ";";
}, "void", ["uint"], "mscdecl");

patchTinyCall(0x47f96b, entry);
Interceptor.replace(address(0x480ff0), exchange);
patchTinyCall(0x48061d, acknowledge);
Interceptor.replace(address(0x47d340), refresh);
Interceptor.replace(address(0x47d107), release);
Interceptor.replace(address(0x47f304), terminate);
keepAlive.push(entry, exchange, acknowledge, refresh, release, terminate);

const finalize = new NativeFunction(
    address(0x480538), "uint",
    ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(finalize);

function snapshot(vector) {
  events = "";
  address(0x4bcbc8).writeU32(vector.handoff >>> 0);
  address(0x4bcbf9).writeU8(vector.flags & 0xff);
  finalize(ptr(0x4bcbc4), vector.exitCode >>> 0,
           vector.releaseSurfaces >>> 0);
  return "name=" + vector.name + " result=00000000" +
         " events=" + events;
}

send({rows: vectors.map(snapshot), done: true});
