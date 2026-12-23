const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let command = null;
let valueIndex = 0;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) { return typeof value === "number" ? value >>> 0 : value.toUInt32(); }
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function muteAudio() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(() => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(() => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let d = moduleBase.add(importRva); ; d = d.add(20)) {
    const nr = d.add(12).readU32(); if (nr === 0) break;
    const name = moduleBase.add(nr).readUtf8String().toLowerCase();
    if (name !== "winmm.dll" && name !== "koeicda.dll") continue;
    const lookupRva = d.readU32(), first = d.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || first), iat = moduleBase.add(first);
    for (let i = 0; ; i += 1) {
      const thunk = lookup.add(i * 4).readU32(); if (thunk === 0) break;
      let cb = noAudio;
      if (name === "winmm.dll") cb = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String() === "sndPlaySoundA" ? noSound : noMci;
      iat.add(i * 4).writePointer(cb);
    }
  }
}
function thiscall(callback, stackCount, cleanup) {
  const code = [0x55, 0x89, 0xe5];
  for (let i = stackCount - 1; i >= 0; i -= 1) code.push(0xff, 0x75, 8 + i * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3); else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(64); Memory.patchCode(stub, code.length, c => c.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback); keepAlive.push(stub); return stub;
}
muteAudio();
const select = new NativeCallback((object, selector) => {
  const value = current.values[valueIndex++];
  event("select=" + hex8(selector) + ":" + hex8(value)); return value >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const config = new NativeCallback(() => { event("configuration"); return current.configuration >>> 0; }, "uint", [], "mscdecl");
const center = new NativeCallback((receiver, force) => {
  event("center=" + (u32(receiver) === 0x004b5df0 ? "1" : "0") + ":" + hex8(force));
}, "void", ["pointer", "uint"], "mscdecl");
keepAlive.push(select, config, center);
Interceptor.replace(address(0x4183f7), thiscall(select, 1, 1));
Interceptor.replace(address(0x40b922), config);
Interceptor.replace(address(0x45a0ce), thiscall(center, 1, 1));
Interceptor.flush();
const target = new NativeFunction(address(0x416cbb), "uint", ["pointer"]);
keepAlive.push(target);
function snapshot(vector) {
  current = vector; valueIndex = 0; events = ""; command = Memory.alloc(4); command.writeU32(0xa5a5a5a5);
  address(0x4b3d14).writeByteArray([0xa5, 0xa5, 0xa5, 0xa5]);
  address(0x4b3d10).writeU32(0xa5a5a5a5);
  const result = target(command);
  return "name=" + vector.name + " result=" + hex8(result) + " bytes=" +
      [0,1,2,3].map(i => address(0x4b3d14 + i).readU8().toString(16).padStart(2,"0")).join(",") +
      " forced=" + hex8(address(0x4b3d10).readU32()) + " events=" + events;
}
try { send({done:true, rows:vectors.map(snapshot)}); }
catch (error) { send({error:String(error)+"\n"+error.stack}); }
