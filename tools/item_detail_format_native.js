"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function address32(pointer) {
  return Number(pointer.sub(moduleBase).add(0x400000)) >>> 0;
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function hexBytes(pointer, length) {
  let result = "";
  for (let index = 0; index < length; index += 1)
    result += pointer.add(index).readU8().toString(16).padStart(2, "0");
  return result;
}

function event(text) {
  if (events.length !== 0) events += ";";
  events += text;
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
  Interceptor.replace(
      address(va), makeThiscallCallbackWrapper(callback, argumentCount));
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
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const classifyCategory = new NativeCallback(item => {
  event("classify:" + hex32(item));
  return current.category >>> 0;
}, "uint", ["uint"], "mscdecl");

const bandBelowTwo = new NativeCallback(record => {
  event("band:" + hex32(address32(record)));
  return current.band >>> 0;
}, "uint", ["pointer"], "mscdecl");

const scaledCount = new NativeCallback((record, state) => {
  event("scaled:" + hex32(address32(record)) + ":" + hex32(state & 0xff));
  return current.scaled & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");

const formatQuantity = new NativeCallback((item, output) => {
  event("quantity:" + hex32(item));
  output.writeUtf8String("Q:" + hex32(current.quantity));
  return current.quantity >>> 0;
}, "uint", ["int", "pointer"], "mscdecl");

const formatItemLabel = new NativeCallback((output, item) => {
  event("item-label:" + hex32(item));
  output.writeUtf8String("L:" + hex32(item));
}, "void", ["pointer", "int"], "mscdecl");

const copyText = new NativeCallback((output, source) => {
  event("copy:" + hex32(address32(source)));
  output.writeUtf8String("MISSING_EFFECT");
  return output;
}, "pointer", ["pointer", "pointer"], "mscdecl");

const format = new NativeCallback((output, formatText, prefix, value) => {
  const formatWord = address32(formatText);
  const prefixWord = address32(prefix);
  if (formatWord === 0x004b6900) {
    event("format-empty:" + hex32(formatWord));
    output.writeUtf8String("MISSING_DETAIL");
  } else if (formatWord === 0x0048e68c) {
    event("format-count:" + hex32(formatWord) + ":" +
          hex32(prefixWord & 0xff));
    output.writeUtf8String("N:" + hex32(formatWord) + ":" +
                           hex32(prefixWord & 0xff));
  } else {
    event("format-prefixed:" + hex32(formatWord) + ":" +
          hex32(prefixWord) + ":" + hex32(value & 0xff));
    output.writeUtf8String("F:" + hex32(formatWord) + ":" +
                           hex32(prefixWord) + ":" + hex32(value & 0xff));
  }
  return 1;
}, "int", ["pointer", "pointer", "pointer", "uint"], "mscdecl");

keepAlive.push(classifyCategory, bandBelowTwo, scaledCount, formatQuantity,
               formatItemLabel, copyText, format);
Interceptor.replace(address(0x40681a), classifyCategory);
install(0x40c74c, bandBelowTwo, 0);
install(0x40c674, scaledCount, 1);
Interceptor.replace(address(0x4621bb), formatQuantity);
Interceptor.replace(address(0x461ef3), formatItemLabel);
Interceptor.replace(address(0x47fc7d), copyText);
address(0x4862c0).writePointer(format);
Interceptor.flush();

const formatDetail = new NativeFunction(
    address(0x462005), "void", ["pointer", "int", "uint8"], "mscdecl");
const formatEffect = new NativeFunction(
    address(0x4620ff), "void", ["pointer", "int", "uint8"], "mscdecl");
keepAlive.push(formatDetail, formatEffect);

function snapshot(vector) {
  current = vector;
  events = "";
  const output = Memory.alloc(32);
  output.writeByteArray(new Array(32).fill(0x23));
  if (vector.operation === "detail") {
    formatDetail(output, vector.item | 0, vector.state & 0xff);
  } else if (vector.operation === "effect") {
    formatEffect(output, vector.item | 0, vector.state & 0xff);
  } else {
    events = "bad-operation";
  }
  return "case=" + vector.name + "|result=00000000|text=" +
      output.readUtf8String() + "|buffer=" + hexBytes(output, 32) +
      "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
