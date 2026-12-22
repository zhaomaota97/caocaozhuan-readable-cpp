const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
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
  return (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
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
      const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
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

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

muteNativeAudioImports();

const resolveSelected = new NativeCallback((receiver, index) => {
  event("select=" + hex32(offset(receiver)) + ":" + hex32(index));
  return ptr(current.selected_address);
}, "pointer", ["pointer", "int"], "mscdecl");

const displayDelta = new NativeCallback((controller, record) => {
  let text = "display=";
  if (current.index < 0) {
    text += "synthetic:";
    const bytes = new Uint8Array(record.readByteArray(8));
    for (let index = 0; index < bytes.length; index += 1)
      text += bytes[index].toString(16).padStart(2, "0");
  } else {
    text += "selected:" + hex32(record);
  }
  event(text + ":controller=" + hex32(controller));
  return 0x13572468;
}, "uint", ["pointer", "pointer"], "mscdecl");

keepAlive.push(resolveSelected, displayDelta);
Interceptor.replace(address(0x463f9c),
                    makeThiscallCallbackWrapper(resolveSelected, 1, 1));
Interceptor.replace(address(0x468ebe),
                    makeThiscallCallbackWrapper(displayDelta, 1, 1));
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x4683ef), "void", ["pointer", "int"], "thiscall");
keepAlive.push(invoke);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x80);
  receiverBase = receiver;
  receiver.writeByteArray(new Array(0x80).fill(0xa5));
  receiver.add(0x50).writeU32(0x51515151);
  invoke(receiver, vector.index);
  return events + "state=" + hex32(fnv1a(receiver, 0x80));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
