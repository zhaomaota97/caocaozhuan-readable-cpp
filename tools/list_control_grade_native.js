const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function bytes(pointer, count) {
  let result = "";
  for (let index = 0; index < count; index += 1)
    result += hex8(pointer.add(index).readU8());
  return result;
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
    yield {descriptor,
           name: moduleBase.add(nameRva).readUtf8String().toLowerCase()};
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

const query = new NativeCallback((_receiver, first, second) => {
  event("query:" + hex32(first & 0xff) + ":" + hex32(second & 0xff));
  return current.grade | 0;
}, "int", ["pointer", "uint", "uint"], "mscdecl");
const format = new NativeCallback((output, literal) => {
  event("format:" + hex32(literal));
  output.writeByteArray([0x4f, 0x55, 0x54, 0]);
  return 3;
}, "int", ["pointer", "pointer"], "mscdecl");
keepAlive.push(query, format);
replaceImport("user32.dll", "wsprintfA", format);
const queryStub = makeThiscallCallbackWrapper(query, 2, 2);

const formatGrade = new NativeFunction(address(0x46cc75), "uint",
    ["pointer", "pointer", "uint", "uint"], "thiscall");
keepAlive.push(formatGrade);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x10);
  const vtable = Memory.alloc(0x58);
  vtable.writeByteArray(new Array(0x58).fill(0));
  vtable.add(0x54).writePointer(queryStub);
  receiver.writePointer(vtable);
  const output = Memory.alloc(0x10);
  output.writeByteArray(new Array(0x10).fill(0xa5));
  const result = formatGrade(receiver, output, vector.first >>> 0,
                             vector.second >>> 0);
  return events + "result=" + hex32(result) + " buffer=" + bytes(output, 16);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
