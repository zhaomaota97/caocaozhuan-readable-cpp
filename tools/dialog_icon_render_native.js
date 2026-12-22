"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let iconAddress = null;
let sourceAddress = null;
let linkedRecordAddress = null;
let currentActionClass = 0;
let currentDispatchAction = null;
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

function event(text) {
  events += text + ";";
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  code.push(0xc2, argumentCount * 4, 0);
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

function containerName(container) {
  const value = address32(container);
  if (value === 0x004ae4c8) return "image";
  if (value === 0x004aab80) return "unit";
  return "bad";
}

function inRegion(pointer, base, size) {
  const distance = pointer.sub(base);
  return distance.compare(ptr(0)) >= 0 && distance.compare(ptr(size)) < 0;
}

const lookup = new NativeCallback((container, offset, first, count) => {
  const name = containerName(container);
  event("lookup:" + name + ":offset=" + hex32(offset) + ":first=" +
        hex32(first) + ":count=" + hex32(count));
  return name === "image" ? iconAddress : sourceAddress;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const clear = new NativeCallback((destination, value, bytes) => {
  event("clear:destination=" +
        (destination.equals(iconAddress) ? "image" : "bad") +
        ":value=" + hex32(value) + ":bytes=" + hex32(bytes));
  return destination;
}, "pointer", ["pointer", "int32", "uint"], "mscdecl");

const magnify = new NativeCallback((source, output, width, height) => {
  event("magnify:source=" + (inRegion(source, sourceAddress, 0x100000) ?
                              "unit" :
                              inRegion(source, iconAddress, 0x60000) ?
                                "image" : "bad") +
        ":output=" + (inRegion(output, iconAddress, 0x60000) ?
                        "image" : "bad") +
        ":width=" + hex32(width) + ":height=" + hex32(height));
}, "void", ["pointer", "pointer", "uint", "uint"], "mscdecl");

const sound = new NativeCallback((state, value, restart) => {
  event("sound:state=" +
        (address32(state) === 0x004b69b0 ? "global" : "bad") +
        ":value=" + hex32(value) + ":restart=" + hex32(restart));
}, "void", ["pointer", "int32", "int32"], "mscdecl");

const retain = new NativeCallback(() => event("retain"), "void", [],
                                  "mscdecl");
const release = new NativeCallback(() => event("release"), "void", [],
                                   "mscdecl");

const refresh = new NativeCallback((record, state) => {
  event("refresh:record=" +
        (record.equals(linkedRecordAddress) ? "linked" : "bad") +
        ":state=" + hex32(state));
}, "void", ["pointer", "uint"], "mscdecl");

const deadline = new NativeCallback((timing, amount) => {
  event("deadline:timing=" +
        (address32(timing) === 0x004b1b18 ? "global" : "bad") +
        ":amount=" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");

const wait = new NativeCallback(() => event("wait"), "void", [], "mscdecl");

const actionClass = new NativeCallback(record => {
  event("action-class:record=" +
        (record.equals(linkedRecordAddress) ? "linked" : "bad"));
  return currentActionClass;
}, "uint8", ["pointer"], "mscdecl");

const actionSound = new NativeCallback(selector => {
  event("action-sound:selector=" + hex32(selector));
}, "void", ["uint"], "mscdecl");

const linkedRecordIcon = new NativeCallback((record, index) => {
  event("record-icon:record=" +
        (record.equals(linkedRecordAddress) ? "linked" : "bad") +
        ":index=" + hex32(index));
  return currentActionClass;
}, "uint8", ["pointer", "uint"], "mscdecl");

const resetResource = new NativeCallback(resource => {
  event("reset-resource");
  return resource;
}, "pointer", ["pointer"], "mscdecl");

const openResource = new NativeCallback((_resource, path) => {
  event("open-resource:path=" + path.readUtf8String());
  return 1;
}, "uint8", ["pointer", "pointer"], "mscdecl");

const decodeResource = new NativeCallback((_resource, index, output) => {
  event("decode-resource:index=" + hex32(index) + ":output=" +
        (inRegion(output, iconAddress, 0x60000) ? "image" : "bad"));
  return 1;
}, "uint", ["pointer", "int32", "pointer"], "mscdecl");

const closeResource = new NativeCallback(() => {
  event("close-resource");
  return 0;
}, "uint", [], "mscdecl");

const destroyResource = new NativeCallback(() => {
  event("destroy-resource");
  return 0;
}, "uint", [], "mscdecl");

const reverseRows = new NativeCallback((width, rows, source, destination) => {
  event("reverse-rows:width=" + hex32(width) + ":rows=" + hex32(rows) +
        ":source=" + (inRegion(source, iconAddress, 0x60000) ?
                        "image" : "bad") +
        ":destination=" + (inRegion(destination, iconAddress, 0x60000) ?
                             "image" : "bad"));
}, "void", ["uint16", "int32", "pointer", "pointer"], "mscdecl");

const selectTrack = new NativeCallback((state, track) => {
  event("select-track:state=" +
        (address32(state) === 0x004b69b8 ? "bridge" : "bad") +
        ":track=" + hex32(track));
  return 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const configure = new NativeCallback((surface, color, mode) => {
  event("configure:" + hex32(surface) + ":" + hex32(color) + ":" +
        hex32(mode));
}, "void", ["uint", "uint", "uint"], "mscdecl");

const surfaceDraw = new NativeCallback((x, y, width, height, pixels) => {
  event("surface-draw:x=" + hex32(x) + ":y=" + hex32(y));
}, "void", ["int32", "int32", "uint", "int32", "pointer"], "mscdecl");

const copy = new NativeCallback((source, destination, bytes) => {
  event("copy:bytes=" + hex32(bytes));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

keepAlive.push(lookup, clear, magnify, sound, retain, release, configure,
               surfaceDraw, copy, refresh, deadline, wait, actionClass,
               actionSound, linkedRecordIcon, resetResource, openResource,
               decodeResource, closeResource, destroyResource, reverseRows,
               selectTrack);
install(0x47fa40, lookup, 3);
Interceptor.replace(address(0x480b30), clear);
Interceptor.replace(address(0x430a76), magnify);
install(0x47467a, sound, 2);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
install(0x43fd34, refresh, 1);
install(0x403340, deadline, 1);
Interceptor.replace(address(0x42c4e0), wait);
install(0x43b470, actionClass, 0);
Interceptor.replace(address(0x43f4d3), actionSound);
install(0x43fc48, linkedRecordIcon, 1);
install(0x4032b0, resetResource, 0);
install(0x41fb35, openResource, 1);
install(0x41fc89, decodeResource, 2);
install(0x4192c5, closeResource, 0);
install(0x4032d0, destroyResource, 0);
Interceptor.replace(address(0x41ee53), reverseRows);
install(0x4745fe, selectTrack, 1);
Interceptor.replace(address(0x47d1f1), configure);
Interceptor.replace(address(0x47e09b), surfaceDraw);
Interceptor.replace(address(0x47fcfd), copy);
Interceptor.flush();

const drawEmpty = new NativeFunction(
    address(0x443d8d), "void", ["pointer", "pointer", "pointer"], "thiscall");
const drawVariantZero = new NativeFunction(
    address(0x443ce6), "void", ["pointer", "pointer", "pointer"], "thiscall");
const drawVariantEleven = new NativeFunction(
    address(0x444243), "void", ["pointer", "pointer", "pointer"], "thiscall");
keepAlive.push(drawEmpty, drawVariantZero, drawVariantEleven);

let dispatchHooksInstalled = false;

function dispatchEvent(index, receiver, state, overlay) {
  const stateOffset = state.sub(receiver).toInt32();
  const overlayOffset = overlay.sub(receiver).toInt32();
  event("dispatch:index=" + hex32(index) + ":state=" +
        (stateOffset === 4 ? "front" : "back") + ":overlay=" +
        (overlayOffset === 0x30 ? "back" : "front"));
}

function makeDispatchProbe(index) {
  return new NativeCallback((receiver, state, overlay) => {
    dispatchEvent(index, receiver, state, overlay);
  }, "void", ["pointer", "pointer", "pointer"], "mscdecl");
}

function installDispatchHooks() {
  if (dispatchHooksInstalled) return;
  dispatchHooksInstalled = true;
  const addresses = [0x443ce6, 0x44ccf, 0x44a7c, 0x44939, 0x44dad,
                     0x443dff, 0x443f51, 0x440f1, 0x442ea, 0x44496,
                     0x446d1, 0x444243, 0x44bbf, 0x443d8d, 0x44eea,
                     0x45943];
  if (currentDispatchAction === null || currentDispatchAction > 0xf) return;
  const callback = makeDispatchProbe(currentDispatchAction);
  keepAlive.push(callback);
  install(addresses[currentDispatchAction], callback, 2);
  Interceptor.flush();
}

function callThiscallTwoArguments(target, receiver, first, second) {
  const code = [0x55, 0x89, 0xe5, 0x68, 0, 0, 0, 0, 0x68, 0, 0, 0, 0,
                0xb9, 0, 0, 0, 0, 0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0xc9,
                0xc3];
  const stub = Memory.alloc(32);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(4).writeU32(second);
  stub.add(9).writeU32(first);
  stub.add(14).writeU32(address32(receiver));
  stub.add(19).writeU32(target);
  const call = new NativeFunction(stub, "void", [], "mscdecl");
  keepAlive.push(stub, call);
  call();
}

function snapshot(vector) {
  events = "";
  const receiver = Memory.alloc(0x84);
  const header = Memory.alloc(0x28);
  const overlay = Memory.alloc(0x28);
  const dispatchState = Memory.alloc(0x84);
  receiver.writeByteArray(new Array(0x84).fill(0xa5));
  header.writeByteArray(new Array(0x28).fill(0xa5));
  overlay.writeByteArray(new Array(0x28).fill(0xa5));
  dispatchState.writeByteArray(new Array(0x84).fill(0xa5));
  receiver.add(0x80).writeU32(vector.receiver_y);
  header.add(0x20).writeU32(vector.bitmap_x);
  header.add(0x0d).writeU8(vector.unit);
  header.add(0x0e).writeU8(vector.direction);
  header.add(4).writeU32(0x11000000);
  dispatchState.add(0x80).writeU32(vector.receiver_y);
  dispatchState.add(0x24).writeU32(vector.bitmap_x);
  dispatchState.add(4).writeU32(0x11000000);
  dispatchState.add(0x0d).writeU8(vector.unit);
  dispatchState.add(0x0e).writeU8(vector.direction);
  iconAddress = Memory.alloc(0x60000);
  iconAddress.writeByteArray(new Array(0x60000).fill(0xa5));
  sourceAddress = ptr("0x10004000");
  linkedRecordAddress = ptr("0x11000000");
  currentActionClass = vector.action_class;
  currentDispatchAction = (vector.action >>> 0) & 0xff;

  if (vector.function === "43D8D") {
    drawEmpty(receiver, header, overlay);
  } else if (vector.function === "43CE6") {
    drawVariantZero(receiver, header, overlay);
  } else if (vector.function === "44243") {
    drawVariantEleven(receiver, header, overlay);
  } else if (vector.function === "44CCF") {
    callThiscallTwoArguments(0x00444ccf, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "44BBF") {
    callThiscallTwoArguments(0x00444bbf, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "44DAD") {
    callThiscallTwoArguments(0x00444dad, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "44939") {
    callThiscallTwoArguments(0x00444939, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "44A7C") {
    callThiscallTwoArguments(0x00444a7c, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "43DFF") {
    callThiscallTwoArguments(0x00443dff, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "43F51") {
    callThiscallTwoArguments(0x00443f51, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "440F1") {
    callThiscallTwoArguments(0x004440f1, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "442EA") {
    callThiscallTwoArguments(0x004442ea, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "44496") {
    callThiscallTwoArguments(0x00444496, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "446D1") {
    callThiscallTwoArguments(0x004446d1, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "44EEA") {
    callThiscallTwoArguments(0x00444eea, receiver, address32(header),
                             address32(overlay));
  } else if (vector.function === "445943") {
    callThiscallTwoArguments(0x00445943, receiver, address32(header),
                             address32(overlay));
  } else {
    installDispatchHooks();
    callThiscallTwoArguments(0x00448524, dispatchState, vector.side,
                             vector.action);
  }
  iconAddress = null;
  sourceAddress = null;
  linkedRecordAddress = null;
  return "case=" + vector.name + "|result=00000000|x=" +
      hex32(vector.function === "448524" ? dispatchState.add(0x24).readU32() :
            header.add(0x20).readU32()) +
      "|direction=" + hex32(header.add(0x0e).readU8()) + "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack + "\nevents=" + events});
}
