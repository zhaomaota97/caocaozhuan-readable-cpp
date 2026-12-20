const vectors = __VECTORS__;
const objectSize = 0xb00;
const windowValue = 0x004c1000;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function replaceImport(dllName, importedName, replacement) {
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const descriptorName = moduleBase.add(nameRva)
        .readUtf8String().toLowerCase();
    if (descriptorName !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String();
      if (name === importedName) {
        target.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
  throw new Error("import not found: " + dllName + "!" + importedName);
}

const sendMessage = new NativeCallback(
    (window, message, wparam, lparam) => {
      trace += "send=window:" + hex32(window.toUInt32()) +
          ",message:" + hex32(message >>> 0) +
          ",wparam:" + hex32(wparam >>> 0);
      if ((message >>> 0) === 0x1007) {
        trace += ",request:";
        for (let index = 0; index < 9; index += 1)
          trace += hex32(lparam.add(index * 4).readU32());
        trace += ",record:" + hex32(lparam.add(0x20).readU32());
      } else {
        trace += ",lparam:" + hex32(lparam.toUInt32());
      }
      trace += ",result:" + hex32(current.result) + ";";
      return current.result | 0;
    }, "int", ["pointer", "uint", "uint", "pointer"], "stdcall");
keepAlive.push(sendMessage);
replaceImport("user32.dll", "SendMessageA", sendMessage);

const functions = {
  0x00473080: new NativeFunction(
      address(0x00473080), "void", ["pointer", "uint"], "thiscall"),
  0x00475620: new NativeFunction(
      address(0x00475620), "pointer", ["pointer"], "thiscall"),
  0x00475700: new NativeFunction(
      address(0x00475700), "pointer", ["pointer"], "thiscall"),
  0x004757b0: new NativeFunction(
      address(0x004757b0), "pointer", ["pointer"], "thiscall"),
  0x00475850: new NativeFunction(
      address(0x00475850), "pointer", ["pointer"], "thiscall"),
};
keepAlive.push(...Object.values(functions));

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseInt(vector.seed, 16) >>> 0;
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
  }
  object.add(0x10).writeU32(windowValue);
}

function encode() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  current = vector;
  trace = "";
  seedObject(vector);
  address(0x004b68c8).writeU32(0);
  let result = "void";
  if (vector.operation === 0x00473080) {
    functions[vector.operation](object, vector.action_record >>> 0);
  } else if (vector.operation === 0x00475620 ||
             vector.operation === 0x00475700 ||
             vector.operation === 0x004757b0 ||
             vector.operation === 0x00475850) {
    const returned = functions[vector.operation](object);
    result = returned.equals(object) ? "object" : "other";
  } else {
    throw new Error("unsupported operation: " + vector.name);
  }
  const count = address(0x004b68c8).readU32();
  return "name=" + vector.name + " count=" + hex32(count) +
      " result=" + result + " object=" + encode() +
      " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
