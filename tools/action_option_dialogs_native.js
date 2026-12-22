"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";
let kind = "";
let object = null;
let wrapperObject = null;
let parent = null;
let dialogIndex = 0;

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex8(value) {
  return (value & 0xff).toString(16).padStart(2, "0");
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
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

function nextDialogResult() {
  const index = dialogIndex++;
  const values = [current.dialog1, current.dialog2, current.dialog3];
  const result = index < values.length ? values[index] : -1;
  event("prompt:" + index + ":" + hex32(result));
  return result;
}

const constructLayout = new NativeCallback(instance => {
  wrapperObject = instance;
  kind = "layout";
  event("construct:layout");
  return instance;
}, "pointer", ["pointer"], "mscdecl");

const constructComposite = new NativeCallback(instance => {
  wrapperObject = instance;
  kind = "composite";
  event("construct:composite");
  return instance;
}, "pointer", ["pointer"], "mscdecl");

const setText = new NativeCallback((instance, text) => {
  event("set:" + kind + ":" +
        (instance.equals(wrapperObject) ? "" : "bad-object:") +
        text.readUtf8String());
}, "void", ["pointer", "pointer"], "mscdecl");

const open11a = new NativeCallback((instance, parentArgument) => {
  event("open:11a:" +
        (instance.equals(wrapperObject) ? "object" : "bad-object") + ":" +
        (parentArgument.equals(parent) ? "parent" : "bad-parent"));
  return current.dialog1;
}, "int", ["pointer", "pointer"], "mscdecl");

const openF2 = new NativeCallback((instance, parentArgument) => {
  event("open:f2:" +
        (instance.equals(wrapperObject) ? "object" : "bad-object") + ":" +
        (parentArgument.equals(parent) ? "parent" : "bad-parent"));
  return current.dialog1;
}, "int", ["pointer", "pointer"], "mscdecl");

const destroyLayout = new NativeCallback(instance => {
  event("destroy:layout:" +
        (instance.equals(wrapperObject) ? "object" : "bad-object"));
}, "void", ["pointer"], "mscdecl");

const destroyComposite = new NativeCallback(instance => {
  event("destroy:composite:" +
        (instance.equals(wrapperObject) ? "object" : "bad-object"));
}, "void", ["pointer"], "mscdecl");

const prompt = new NativeCallback(() => nextDialogResult(),
                                  "int", ["pointer"], "mscdecl");

const markSound = new NativeCallback((instance, sound) => {
  event("mark:" + (instance.equals(object) ? "object" : "bad-object") + ":" +
        hex8(instance.add(4).readU8()) + ":" + hex8(sound));
}, "void", ["pointer", "uint8"], "mscdecl");

keepAlive.push(constructLayout, constructComposite, setText, open11a, openF2,
               destroyLayout, destroyComposite, prompt, markSound);
install(0x472a50, constructLayout, 0);
install(0x43e340, constructComposite, 0);
install(0x472a10, setText, 1);
install(0x46eafc, open11a, 1);
install(0x46eba9, openF2, 1);
install(0x472b80, destroyLayout, 0);
install(0x43e3a0, destroyComposite, 0);
install(0x43dda8, markSound, 1);
Interceptor.flush();

const text11a = new NativeFunction(
    address(0x4664cb), "uint8", ["pointer"], "mscdecl");
const textF2 = new NativeFunction(
    address(0x43dd2b), "int", ["pointer"], "mscdecl");
const dialogLoop = new NativeFunction(
    address(0x43dcdc), "void", ["pointer"], "thiscall");
keepAlive.push(text11a, textF2, dialogLoop);

function snapshot(vector) {
  current = vector;
  events = "";
  kind = "";
  dialogIndex = 0;
  parent = Memory.alloc(4);
  address(0x4b6a68).writePointer(parent);
  object = Memory.alloc(0x160);
  wrapperObject = object;
  object.writeByteArray(new Array(0x160).fill(0));
  object.add(4).writeU8(0x2a);
  object.add(0x0d).writeU8(vector.initial_bits);

  const text = Memory.allocUtf8String(vector.name);
  let result = 0;
  if (vector.operation === "text11a") {
    result = text11a(text);
  } else if (vector.operation === "textf2") {
    result = textF2(text);
  } else if (vector.operation === "dialogloop") {
    Interceptor.replace(address(0x43dd2b), prompt);
    Interceptor.flush();
    dialogLoop(object);
    Interceptor.revert(address(0x43dd2b));
    Interceptor.flush();
  } else {
    events = "bad-operation";
  }
  address(0x4b6a68).writePointer(ptr(0));

  return "case=" + vector.name + "|result=" + hex32(result) +
      "|bits=" + hex8(object.add(0x0d).readU8()) + "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
