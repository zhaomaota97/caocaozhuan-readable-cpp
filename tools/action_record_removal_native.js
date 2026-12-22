const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let firstCalls = 0;
let scanStub = null;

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

muteNativeAudioImports();

const first = new NativeCallback((object, action) => {
  const value = firstCalls++ === 0 ? current.first : current.secondRead;
  event("first:" + hex32(object) + ":" + hex8(action) + ":" + hex8(value));
  return value & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const second = new NativeCallback((object, action) => {
  event("second:" + hex32(object) + ":" + hex8(action) + ":" +
        hex8(current.second));
  return current.second & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const third = new NativeCallback((object, action) => {
  event("third:" + hex32(object) + ":" + hex8(action) + ":" +
        hex8(current.third));
  return current.third & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const scan = new NativeCallback((_controller, fieldsPointer) => {
  const fields = ptr(fieldsPointer);
  event("scan:44444444:" + hex8(fields.readU8()) + ":" +
        hex8(fields.add(2).readU8()) + ":" + hex8(fields.add(3).readU8()) +
        ":" + hex8(current.scanResult));
  return current.scanResult & 0xff;
}, "uint8", ["pointer", "pointer"], "mscdecl");

const store = new NativeCallback((object, action, one, two, three) => {
  event("store:" + hex32(object) + ":" + hex8(action) + ":" + hex8(one) +
        ":" + hex8(two) + ":" + hex8(three));
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const resolve = new NativeCallback((_receiver, index) => {
  event("resolve:receiver=1:index=" + hex32(index));
  return ptr(current.selected >>> 0);
}, "pointer", ["pointer", "int"], "mscdecl");

const validate = new NativeCallback((_receiver, record) => {
  event("validate:receiver=1:record=" + hex32(pointerValue(record)));
  return current.validateResult >>> 0;
}, "uint", ["pointer", "pointer"], "mscdecl");

const commit = new NativeCallback((controller, record) => {
  event("commit:controller=" + hex32(pointerValue(controller)) +
        ":record=" + hex32(pointerValue(record)));
  return 1;
}, "uint", ["pointer", "pointer"], "mscdecl");

keepAlive.push(first, second, third, scan, store, resolve, validate, commit);
install(0x4065f0, first, 1);
install(0x4095e0, second, 1);
install(0x409680, third, 1);
install(0x407d78, store, 4);
install(0x463f9c, resolve, 1);
install(0x4684cc, validate, 1);
install(0x468d7e, commit, 1);
scanStub = makeThiscallCallbackWrapper(scan, 1);
Interceptor.flush();

const removeAction = new NativeFunction(
    address(0x468cdc), "uint", ["pointer", "uint"], "thiscall");
const submitAction = new NativeFunction(
    address(0x468834), "void", ["pointer", "int"], "thiscall");
keepAlive.push(removeAction, submitAction);

function snapshot(vector) {
  current = vector;
  events = "";
  firstCalls = 0;
  const receiver = Memory.alloc(0x58);
  receiver.writeByteArray(Array(0x58).fill(0));
  receiver.add(0x20).writeU32(0x33333333);
  const controller = Memory.alloc(0x60);
  controller.writeByteArray(Array(0x60).fill(0));
  controller.writePointer(controller);
  controller.add(0x58).writePointer(scanStub);
  receiver.add(0x24).writePointer(controller);
  receiver.add(0x50).writeU32(0x55555555);
  let result = 0;
  if (vector.function === 0x468834) {
    submitAction(receiver, vector.action | 0);
  } else {
    result = removeAction(receiver, vector.action >>> 0);
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
