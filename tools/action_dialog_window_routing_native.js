const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let receiverBase = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function offset(pointer) {
  return pointer.isNull() ? 0 : (u32(pointer) - receiverBase.toUInt32()) >>> 0;
}
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}
function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function* importDescriptors() {
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    yield({
      descriptor,
      name: moduleBase.add(nameRva).readUtf8String().toLowerCase(),
    });
  }
}

function replaceImport(dllName, importedName, replacement) {
  for (const {descriptor, name} of importDescriptors()) {
    if (name !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String();
      if (imported === importedName) {
        Memory.protect(target.add(index * 4), Process.pointerSize, "rw-");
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
  for (const {descriptor, name} of importDescriptors()) {
    if (name !== "winmm.dll" && name !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = imported.startsWith("mci") ? noMci :
          (imported.includes("sound") ? noSound : noAudio);
      Memory.protect(target.add(index * 4), Process.pointerSize, "rw-");
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const initialize = new NativeCallback(() => {
  event("initialize");
}, "void", ["pointer"], "mscdecl");

const dispatch = new NativeCallback((subobject, window, message, wparam,
                                    lparam) => {
  const childOffset = offset(subobject);
  const primary = childOffset === 0x0c;
  const result = primary ? current.primaryResult : current.secondaryResult;
  const normalizedLparam = message === 0x4e ? current.source : u32(lparam);
  event((primary ? "primary:" : "secondary:") + hex32(childOffset) + ":" +
        hex32(message) + ":" + hex32(wparam) + ":" +
        hex32(normalizedLparam) + ":window=" + hex32(window) +
        ":result=" + hex32(result));
  return result | 0;
}, "int", ["pointer", "pointer", "uint", "uint", "pointer"], "mscdecl");

const store = new NativeCallback((subobject, value) => {
  event("store:" + hex32(offset(subobject)) + ":" +
        hex32(u32(value) - receiverBase.toUInt32()));
}, "void", ["pointer", "pointer"], "mscdecl");

const toggle = new NativeCallback((_receiver, mode) => {
  event("toggle:" + hex32(mode & 0xff));
}, "void", ["pointer", "uint"], "mscdecl");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("send:" + hex32(window) + ":" + hex32(message) + ":" +
        hex32(wparam) + ":" + hex32(lparam));
  return current.sendResult | 0;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

const endDialog = new NativeCallback((dialog, result) => {
  event("end:" + hex32(offset(dialog)) + ":" + hex32(result));
  return 1;
}, "int", ["pointer", "int"], "stdcall");

keepAlive.push(initialize, dispatch, store, toggle, sendMessage, endDialog);
replaceImport("user32.dll", "SendMessageA", sendMessage);
replaceImport("user32.dll", "EndDialog", endDialog);

const primaryDispatch = makeThiscallCallbackWrapper(dispatch, 4, 4);
const secondaryDispatch = makeThiscallCallbackWrapper(dispatch, 4, 4);
Interceptor.replace(address(0x46b931),
                    makeThiscallCallbackWrapper(initialize, 0, 0));
Interceptor.replace(address(0x472a30),
                    makeThiscallCallbackWrapper(store, 1, 1));
Interceptor.replace(address(0x46b9dc),
                    makeThiscallCallbackWrapper(toggle, 1, 1));
Interceptor.flush();

const route = new NativeFunction(address(0x46b7ce), "uint",
    ["pointer", "pointer", "uint", "uint", "pointer"], "thiscall");
keepAlive.push(route);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x700);
  receiverBase = receiver;
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  receiver.writePointer(receiver.add(0x20));

  const primaryVtable = Memory.alloc(0x28);
  const secondaryVtable = Memory.alloc(0x28);
  primaryVtable.writeByteArray(new Array(0x28).fill(0));
  secondaryVtable.writeByteArray(new Array(0x28).fill(0));
  primaryVtable.add(0x24).writePointer(primaryDispatch);
  secondaryVtable.add(0x24).writePointer(secondaryDispatch);
  receiver.add(0x0c).writePointer(primaryVtable);
  receiver.add(0x6a0).writePointer(secondaryVtable);

  let lparam = ptr(0x13572468);
  if (vector.message === 0x4e) {
    lparam = Memory.alloc(0x10);
    lparam.writePointer(ptr(vector.source));
    lparam.add(8).writeU32(vector.marker >>> 0);
  }
  const result = route(receiver, ptr(0x51000000), vector.message >>> 0,
                       vector.wparam >>> 0, lparam);

  receiver.add(0x0c).writeU32(0x7100000c);
  receiver.add(0x6a0).writeU32(0x710006a0);
  return events + "return=" + hex32(result) + " state=" +
      hex32(fnv1a(receiver.add(4), 0x6fc));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
