const vectors = __VECTORS__;
const mode = __MODE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let record = null;
let receiver = null;
let itemIndex = 0;
let stage = "load";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function pointerEquals(pointer, value) { return pointer.equals(address(value)); }
function itemPointer(index) { return address(0x4af4c0 + index * 0x46); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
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

function makeFastcallEdxWrapper(callback, stackArgumentCount,
                                cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x52, 0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 2) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(6 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const sumCallback = new NativeCallback((first, second, limit) => {
  event("sum:" + hex8(first) + ":" + hex8(second) + ":" + hex8(limit));
  return current.digit >>> 0;
}, "uint", ["uint", "uint", "uint"], "mscdecl");

const recordWordCallback = new NativeCallback(pointer => {
  event("word:record=" + hex8(pointer.equals(record) ? 1 : 0));
  return current.digit;
}, "uint", ["pointer"], "mscdecl");

const indexed02Callback = new NativeCallback((pointer, index) => {
  const value = (current.lookup + index * 7) & 0xff;
  const row = address(0x4abfa0 + current.state2b * 0x1b);
  event("lookup:" + hex8(pointer.equals(row) ? 1 : 0) + ":" +
        hex8(index) + ":" + hex8(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

const indexed11Callback = new NativeCallback((pointer, index) => {
  const value = (current.itemBase + index) & 0xff;
  const indexValue = pointer.sub(address(0x4af4c0)).toUInt32() / 0x46;
  event("item:" + hex8(indexValue) + ":" + hex8(index) + ":" +
        hex8(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

const tierCallback = new NativeCallback((pointer, index) => {
  event("tier:record=" + hex8(pointer.equals(record) ? 1 : 0) + ":" +
        hex8(index) + ":" + hex8(current.tier));
  return current.tier;
}, "uint", ["pointer", "uint"], "mscdecl");

const incrementCallback = new NativeCallback((pointer, field, amount) => {
  event("increment:record=" + hex8(pointer.equals(record) ? 1 : 0) +
        ":field=" + hex8(field) + ":amount=" + hex8(amount >>> 0));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const addProgressCallback = new NativeCallback((pointer, amount, rebuild) => {
  event("add:record=" + hex8(pointer.equals(record) ? 1 : 0) +
        ":amount=" + hex8(amount) + ":rebuild=" + hex8(rebuild >>> 0));
  return current.state2c;
}, "uint", ["pointer", "uint", "uint"], "mscdecl");

const modeCallback = new NativeCallback(() => {
  event("mode");
  return current.active !== 0 ? 1 : 0;
}, "int", [], "mscdecl");

const progressCallback = new NativeCallback(
    (pointer, value, eventCode, first, second) => {
  event("progress:record=" + hex8(pointerEquals(pointer, 0x4b5df0) ? 1 : 0) +
        ":value=" + hex8(value) + ":event=" + hex8(eventCode) + ":" +
        hex8(first) + ":" + hex8(second));
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const soundCallback = new NativeCallback((pointer, sound, restart) => {
  event("sound:state=" + hex8(pointerEquals(pointer, 0x4b69b0) ? 1 : 0) +
        ":sound=" + hex8(sound) + ":restart=" + hex8(restart >>> 0));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const titleCallback = new NativeCallback((mode, text, argument, value) => {
  if (pointerEquals(text, 0x48b150)) {
    event("title4:" + hex8(mode) + ":text=00000001:argument=" +
          hex8(argument.equals(record.add(8)) ? 1 : 0) + ":value=" +
          hex8(value));
  } else if (pointerEquals(text, 0x48b160)) {
    const index = argument.sub(address(0x4af4c0)).toUInt32() / 0x46;
    event("title3:" + hex8(mode) + ":text=00000001:item=" + hex8(index) +
          ":argument=" +
          hex8(argument.equals(itemPointer(index)) ? 1 : 0));
  }
  return 0;
}, "uint", ["uint", "pointer", "pointer", "uint"], "mscdecl");

const selfCallback = new NativeCallback(pointer => {
  itemIndex = pointer.sub(address(0x4af4c0)).toUInt32() / 0x46;
  event("self:item=" + hex8(itemIndex));
  return pointer;
}, "pointer", ["pointer"], "mscdecl");

const triple2fCallback = new NativeCallback((pointer, index) => {
  event("triple2f:" + hex8(pointer.equals(record) ? 1 : 0) + ":" +
        hex8(index));
  return current.digit;
}, "uint", ["pointer", "uint"], "mscdecl");

const triple30Callback = new NativeCallback((pointer, index) => {
  event("triple30:" + hex8(pointer.equals(record) ? 1 : 0) + ":" +
        hex8(index));
  return current.tier;
}, "uint", ["pointer", "uint"], "mscdecl");

const store2fCallback = new NativeCallback((pointer, index, value) => {
  record.add(0x2f + index * 3).writeU8(value & 0xff);
  event("store2f:" + hex8(pointer.equals(record) ? 1 : 0) + ":" +
        hex8(index) + ":" + hex8(value));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const store30Callback = new NativeCallback((pointer, index, value) => {
  record.add(0x30 + index * 3).writeU8(value & 0xff);
  event("store30:" + hex8(pointer.equals(record) ? 1 : 0) + ":" +
        hex8(index) + ":" + hex8(value));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const recordByte2dCallback = new NativeCallback(pointer => {
  event("byte2d:" + hex8(pointer.equals(record) ? 1 : 0));
  return current.digit;
}, "uint", ["pointer"], "mscdecl");

const activeCallback = new NativeCallback(pointer => {
  const index = pointer.sub(address(0x4a1140)).toUInt32() / 0x19;
  event("active:index=" + hex8(index) + ":value=" + hex8(current.active));
  return current.active !== 0 ? 1 : 0;
}, "uint", ["pointer"], "mscdecl");

const actionCallback = new NativeCallback(value => {
  event("action:" + hex8(value));
}, "void", ["uint"], "mscdecl");

const renderCallback = new NativeCallback((panel, mode) => {
  event("render:" + hex8(panel) + ":" + hex8(mode & 0xff));
}, "void", ["uint", "uint"], "mscdecl");

const drawCallback = new NativeCallback(
    (first, second, third, fourth, fifth, sixth, seventh, eighth) => {
  event("draw:" + hex8(first) + ":" + hex8(second) + ":" +
        hex8(third) + ":" + hex8(fourth) + ":" + hex8(fifth) + ":" +
        hex8(sixth) + ":" + hex8(seventh) + ":" + hex8(eighth));
}, "void", ["uchar", "uchar", "int", "int",
              "uint", "uint", "uint", "uint"], "mscdecl");

stage = "intercept";
Interceptor.replace(address(0x47fa89), sumCallback);
Interceptor.replace(
    address(0x409500), makeThiscallCallbackWrapper(recordWordCallback, 0, 0));
Interceptor.replace(
    address(0x4095a0), makeThiscallCallbackWrapper(indexed02Callback, 1, 1));
Interceptor.replace(
    address(0x409580), makeThiscallCallbackWrapper(indexed11Callback, 1, 1));
Interceptor.replace(
    address(0x4072fc), makeThiscallCallbackWrapper(tierCallback, 1, 1));
if (mode !== "increment") {
  Interceptor.replace(address(0x406e17),
      makeThiscallCallbackWrapper(incrementCallback, 2, 2));
}
if (mode === "parents") {
  Interceptor.replace(address(0x4073b8),
      makeThiscallCallbackWrapper(addProgressCallback, 2, 2));
}
Interceptor.replace(address(0x40b922), modeCallback);
Interceptor.replace(
    address(0x45778f), makeThiscallCallbackWrapper(progressCallback, 4, 4));
Interceptor.replace(
    address(0x47467a), makeThiscallCallbackWrapper(soundCallback, 2, 2));
Interceptor.replace(address(0x42f699), titleCallback);
Interceptor.replace(
    address(0x40c76e), makeThiscallCallbackWrapper(activeCallback, 0, 0));
Interceptor.replace(address(0x479a01), actionCallback);
Interceptor.replace(address(0x4083ef), renderCallback);
Interceptor.replace(address(0x450984), drawCallback);
Interceptor.flush();

const calls = {
  "5c6c": new NativeFunction(
      address(0x405c6c), "uint", ["pointer"], "thiscall"),
  "8950": new NativeFunction(
      address(0x408950), "uint", ["pointer", "uint", "uint"], "thiscall"),
  "82d6": new NativeFunction(
      address(0x4082d6), "uint", ["pointer", "uint", "uint"], "thiscall"),
  "73b8": new NativeFunction(
      address(0x4073b8), "uint", ["pointer", "uint", "uint"], "thiscall"),
  "6e17": new NativeFunction(
      address(0x406e17), "uint", ["pointer", "uint", "uint"], "thiscall"),
};
for (const value of Object.values(calls)) keepAlive.push(value);

function snapshot(vector) {
  stage = "snapshot:" + vector.name;
  current = vector;
  events = "";
  itemIndex = 0;
  record = Memory.alloc(0x100);
  receiver = Memory.alloc(0x440);
  record.writeByteArray(Array(0x100).fill(0));
  receiver.writeByteArray(Array(0x440).fill(0));
  record.add(0x2b).writeU8(vector.state2b & 0xff);
  record.add(0x2c).writeU8(vector.state2c & 0xff);
  record.add(0x2d).writeU8(vector.digit & 0xff);
  record.add(0x2e).writeU8(vector.digit & 0xff);
  record.add(0x2f).writeU8(vector.digit & 0xff);
  record.add(0x30).writeU8(vector.tier & 0xff);
  for (let offset = 0x15; offset <= 0x19; offset += 1)
    record.add(offset).writeU8(0x10);
  record.add(0x1c).writeU32(0x64);
  record.add(0x20).writeU8(0x20);
  receiver.writeU8(vector.param1 & 0xff);
  receiver.add(1).writeU8(vector.index & 0xff);
  receiver.add(8).writePointer(record);
  receiver.add(0x428).writeU32(vector.param1 >>> 0);
  receiver.add(0x42c).writeU32(vector.param2 >>> 0);

  const call = calls[vector.function.toLowerCase()];
  let result;
  stage = "call:" + vector.name;
  if (vector.function === "5c6c") result = call(receiver);
  else if (vector.function === "8950")
    result = call(record, vector.param1, vector.param2);
  else if (vector.function === "82d6")
    result = call(record, vector.param1, vector.param2);
  else if (vector.function === "73b8")
    result = call(record, vector.param1, vector.param2);
  else result = call(record, vector.param1, vector.param2);

  // Only 0x004073B8 has a documented return value. The other four native
  // entry points are void, so EAX after their return is not observable state.
  if (vector.function === "73b8") result = u32(result) & 0xff;
  else result = 0;

  const stateOffsets = [0x15, 0x16, 0x17, 0x18, 0x19, 0x20,
                        0x2c, 0x2d, 0x2f, 0x30, 0x32, 0x33];
  const state = stateOffsets.map(offset =>
      record.add(offset).readU8().toString(16).padStart(2, "0")).join("");
  return "name=" + vector.name + " result=" + hex8(result) +
      " state=" + state + ":" + hex8(record.add(0x1c).readU32()) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " stage=" + stage + " events=" + events});
}
