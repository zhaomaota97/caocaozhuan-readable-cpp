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
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function yes(value) { return value ? "1" : "0"; }
function event(text) { events += text + ";"; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (stackArgumentCount + 1) * 4, 0xC9);
  if (cleanupArgumentCount === 0) code.push(0xC3);
  else code.push(0xC2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const selectValue = new NativeCallback((object, selector) => {
  const value = current.values[valueIndex++];
  event("select=" + yes(u32(object) === u32(command)) + ":" +
        hex8(selector) + ":" + hex8(value));
  return u32(value);
}, "uint", ["pointer", "uint"], "mscdecl");

const playEvent = new NativeCallback(
    (receiver, action, eventCode, startDelay, finishDelay) => {
      event("event=" + yes(u32(receiver) === 0x004b5df0) + ":" +
            hex8(action) + ":" + hex8(eventCode) + ":" +
            hex8(startDelay) + ":" + hex8(finishDelay));
    }, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

keepAlive.push(selectValue, playEvent);
Interceptor.replace(
    address(0x004183f7), makeThiscallCallbackWrapper(selectValue, 1, 1));
Interceptor.replace(
    address(0x0045778f), makeThiscallCallbackWrapper(playEvent, 4, 4));
Interceptor.flush();

const target = new NativeFunction(address(0x00416129), "uint", ["pointer"]);
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  valueIndex = 0;
  events = "";
  command = Memory.alloc(4);
  command.writeU32(0xa5a5a5a5);
  const result = target(command);
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
