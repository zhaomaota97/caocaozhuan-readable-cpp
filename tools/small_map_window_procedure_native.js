const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let hostWindow = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) { return typeof value === "number" ? value >>> 0 : value.toUInt32(); }
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function fixed(value, expected) { return u32(value) === expected ? "1" : "0"; }
function sameWindow(value) { return u32(value) === u32(hostWindow) ? "1" : "0"; }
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
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, c => c.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteAudio();
const marker = new NativeCallback(receiver => {
  event("marker=" + fixed(receiver, 0x004b5f80) + ":" + hex8(current.marker));
  return current.marker >>> 0;
}, "uint", ["pointer"], "mscdecl");
const active = new NativeCallback(receiver => {
  event("active=" + fixed(receiver, 0x004b3d08) + ":" + hex8(current.drag_active));
  return current.drag_active >>> 0;
}, "uint", ["pointer"], "mscdecl");
const drag = new NativeCallback((receiver, window, point) => {
  event("drag=" + fixed(receiver, 0x004b5f80) + ":" + sameWindow(window) +
        ":" + hex8(point));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const capture = new NativeCallback((receiver, window, point) => {
  event("capture=" + fixed(receiver, 0x004b5f80) + ":" + sameWindow(window) +
        ":" + hex8(point));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const finish = new NativeCallback(receiver => {
  event("finish=" + fixed(receiver, 0x004b5f80));
}, "void", ["pointer"], "mscdecl");
const repaint = new NativeCallback((window, extra) => {
  event("repaint=" + sameWindow(window) + ":" + hex8(extra));
}, "void", ["pointer", "uint"], "mscdecl");
const show = new NativeCallback((window, command) => {
  event("show=" + sameWindow(window) + ":" + hex8(command));
  return 1;
}, "int", ["pointer", "int"], "stdcall");
const defaultProc = new NativeCallback((window, message, wparam, lparam) => {
  event("default=" + sameWindow(window) + ":" + hex8(message) + ":" +
        hex8(wparam) + ":" + hex8(lparam));
  return current.default_result >>> 0;
}, "uint", ["pointer", "uint", "uint", "int"], "mscdecl");
keepAlive.push(marker, active, drag, capture, finish, repaint, show, defaultProc);
Interceptor.replace(address(0x41a170), thiscall(marker, 0, 0));
Interceptor.replace(address(0x44f920), thiscall(active, 0, 0));
Interceptor.replace(address(0x460ec2), thiscall(drag, 2, 2));
Interceptor.replace(address(0x460cb1), thiscall(capture, 2, 2));
Interceptor.replace(address(0x461157), thiscall(finish, 0, 0));
Interceptor.replace(address(0x47257e), repaint);
Interceptor.replace(address(0x47ef5f), defaultProc);
address(0x4862e0).writePointer(show);
address(0x486378).writePointer(defaultProc);
Interceptor.flush();

const target = new NativeFunction(
    address(0x4603c1), "uint", ["pointer", "uint", "uint", "int"], "stdcall");
keepAlive.push(target);
function snapshot(vector) {
  current = vector;
  events = "";
  hostWindow = Memory.alloc(4);
  hostWindow.writeU32(0xa5a5a5a5);
  const result = target(hostWindow, vector.message, vector.wparam, vector.lparam);
  return "name=" + vector.name + " result=" + hex8(result) +
         " events=" + events;
}
try { send({done:true, rows:vectors.map(snapshot)}); }
catch (error) { send({error:String(error)+"\n"+error.stack}); }
