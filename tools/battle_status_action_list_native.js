const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = [];
let fieldCall = 0;
const actionText = Memory.allocUtf8String("Fight");
const selectedCoordinates = Memory.alloc(2);
const neighborOutputs = Array.from({length: 4}, () => Memory.alloc(2));
const layoutResult = Memory.alloc(8);

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function event(value) {
  events.push(value);
}

function samePointer(value, expected) {
  return ptr(value).toUInt32() === (expected >>> 0);
}

function selectedUnit(record) {
  return samePointer(record, 0x5000);
}

function candidateSlot(record) {
  const offset = ptr(record).sub(address(0x004af4c0)).toUInt32();
  return Math.floor(offset / 0x46);
}

function actionIndexForClassRecord(record) {
  const offset = ptr(record).sub(address(0x004a1b68)).toUInt32();
  return Math.floor(offset / 0x48);
}

function makeLayoutReplacement(callback) {
  const code = [
    0xb8, 0, 0, 0, 0,
    0xff, 0xd0,
    0xa1, 0, 0, 0, 0,
    0x8b, 0x15, 0, 0, 0, 0,
    0xc3,
  ];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(1).writePointer(callback);
  stub.add(8).writePointer(layoutResult);
  stub.add(14).writePointer(layoutResult.add(4));
  return stub;
}

function makeCdeclReplacement(callback, stackArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArguments * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(4 + stackArguments * 3).writePointer(callback);
  return stub;
}

function makeThiscallReplacement(callback, stackArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArguments + 1) * 4, 0xc9);
  if (stackArguments === 0) {
    code.push(0xc3);
  } else {
    code.push(0xc2, stackArguments * 4, 0);
  }
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArguments * 3).writePointer(callback);
  return stub;
}

const assignLayout = new NativeCallback((object, count, values) => {
  const source = ptr(values);
  event("al:" + hex8(count) + ":" + hex8(source.readU32()) + ":" +
        hex8(source.add(4).readU32()) + ":" +
        hex8(source.add(8).readU32()) + "/");
}, "void", ["pointer", "uchar", "pointer"], "mscdecl");

const refreshColumns = new NativeCallback(() => {
  event("rc/");
}, "void", ["pointer"], "mscdecl");

const actionClass = new NativeCallback(record => {
  if (selectedUnit(record)) {
    event("c:s/" + (current.selectedClass & 0xff) + "/");
    return current.selectedClass & 0xff;
  }
  event("c:o:" + hex8(ptr(record).toUInt32()) + "/");
  return current.occupantClass & 0xff;
}, "uchar", ["pointer"], "mscdecl");

const unitActionIndex = new NativeCallback(record => {
  if (selectedUnit(record)) {
    event("u:s/");
    return current.selectedActionIndex >>> 0;
  }
  event("u:o/");
  return current.occupantActionIndex >>> 0;
}, "uint", ["pointer"], "mscdecl");

const validateClassRecord = new NativeCallback((record, marker) => {
  event("v:" + hex8(marker) + "/");
  return current.validation >>> 0;
}, "uint", ["pointer", "int"], "mscdecl");

const unitCoordinates = new NativeCallback(record => {
  event("uc/");
  selectedCoordinates.writeU8(current.selectedPosition[0] & 0xff);
  selectedCoordinates.add(1).writeU8(current.selectedPosition[1] & 0xff);
  return selectedCoordinates;
}, "pointer", ["pointer"], "mscdecl");

const neighborCoordinates = new NativeCallback((coordinates, direction) => {
  const point = ptr(coordinates);
  const index = direction & 0xff;
  event("n:" + hex8(index) + ":" + hex8(point.readU8()) + ":" +
        hex8(point.add(1).readU8()) + "/");
  if (index >= 4) throw new Error("unexpected neighbor direction " + index);
  const output = neighborOutputs[index];
  output.writeU8(current.directions[index][0] & 0xff);
  output.add(1).writeU8(current.directions[index][1] & 0xff);
  return output;
}, "pointer", ["pointer", "uint"], "mscdecl");

const copyCoordinates = new NativeCallback((destination, source) => {
  const input = ptr(source);
  event("cp:" + hex8(input.readU8()) + ":" +
        hex8(input.add(1).readU8()) + "/");
  ptr(destination).writeU8(input.readU8());
  ptr(destination).add(1).writeU8(input.add(1).readU8());
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");

const tileOccupant = new NativeCallback(coordinates => {
  const point = ptr(coordinates);
  for (let index = 0; index < 4; index += 1) {
    const direction = current.directions[index];
    if ((point.readU8() & 0xff) === (direction[0] & 0xff) &&
        (point.add(1).readU8() & 0xff) === (direction[1] & 0xff)) {
      event("t:" + hex8(index) + ":" + hex8(current.occupants[index]) + "/");
      return current.occupants[index] & 0xff;
    }
  }
  event("t:x/");
  return 0xff;
}, "uchar", ["pointer"], "mscdecl");

const slotByte = new NativeCallback((record, classIndex) => {
  const slot = candidateSlot(record);
  event("b:" + hex8(slot) + ":" + hex8(classIndex) + "/");
  if ((classIndex & 0xff) === (current.occupantClass & 0xff)) {
    return current.occupantSlots[slot] & 0xff;
  }
  return current.selectedSlots[slot] & 0xff;
}, "uint", ["pointer", "uint"], "mscdecl");

const classLimit = new NativeCallback(record => {
  const index = actionIndexForClassRecord(record);
  event("l:" + hex8(index) + "/");
  if (index === (current.occupantActionIndex >>> 0)) {
    return current.occupantLimit & 0xff;
  }
  return current.selectedLimit & 0xff;
}, "uchar", ["pointer"], "mscdecl");

const appendAction = new NativeCallback((object, actionIndex, actionRecord) => {
  event("a:" + hex8(actionIndex) + ":" + hex8(ptr(actionRecord).toUInt32()) + "/");
}, "void", ["pointer", "uint", "pointer"], "mscdecl");

const dispatchAction = new NativeCallback((object, value, preserveValue) => {
  event("d:" + hex8(value) + ":" + hex8(preserveValue) + "/");
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const selectedActionText = new NativeCallback(() => {
  event("at/");
  return actionText;
}, "pointer", ["pointer"], "mscdecl");

const scoreLimit = new NativeCallback(() => {
  event("q/");
  return current.scoreLimit >>> 0;
}, "uint", ["pointer"], "mscdecl");

const unitField14 = new NativeCallback(() => {
  event("f/");
  return fieldCall++ === 0 ? current.unitFieldFirst >>> 0 :
      current.unitFieldSecond >>> 0;
}, "uint", ["pointer"], "mscdecl");

const storeThree = new NativeCallback((destination, first, second, third) => {
  event("w:" + hex8(first) + ":" + hex8(second) + ":" + hex8(third) + "/");
  const output = ptr(destination);
  output.writeU32(first >>> 0);
  output.add(4).writeU32(second >>> 0);
  output.add(8).writeU32(third >>> 0);
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");

const layoutCalled = new NativeCallback(() => {
  event("lay/");
}, "void", [], "mscdecl");

const setDialogText = new NativeCallback((dialog, item, text) => {
  event("st:" + hex8(item) + ":" + ptr(text).readUtf8String() + "/");
  return 1;
}, "int", ["pointer", "int", "pointer"], "stdcall");

const getDialogItem = new NativeCallback((dialog, item) => {
  event("gi:" + hex8(item) + "/");
  return ptr((0x9000 + (item >>> 0)) >>> 0);
}, "pointer", ["pointer", "int"], "stdcall");

const getWindowRectangle = new NativeCallback((window, rectangle) => {
  const identifier = ptr(window).toUInt32();
  const output = ptr(rectangle);
  output.writeS32(0x100 + identifier);
  output.add(4).writeS32(0x200 + identifier);
  output.add(8).writeS32(0x300 + identifier);
  output.add(12).writeS32(0x400 + identifier);
  event("gr:" + hex8(identifier) + "/");
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const screenToClient = new NativeCallback((window, point) => {
  const output = ptr(point);
  event("sc:" + hex8(output.readS32()) + ":" + hex8(output.add(4).readS32()) + "/");
  output.writeS32(output.readS32() + 7);
  output.add(4).writeS32(output.add(4).readS32() + 11);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const setWindowPosition = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  event("sp:" + hex8(ptr(window).toUInt32()) + ":" +
        hex8(ptr(insertAfter).toUInt32()) + ":" + hex8(x) + ":" + hex8(y) +
        ":" + hex8(width) + ":" + hex8(height) + ":" + hex8(flags) + "/");
  return 1;
}, "int", ["pointer", "pointer", "int", "int", "int", "int", "uint"],
    "stdcall");

const sendListMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("m:" + hex8(message) + ":" + hex8(wparam) + ":" + hex8(lparam) + "/");
  return 1;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

keepAlive.push(assignLayout, refreshColumns, actionClass, unitActionIndex,
    validateClassRecord, unitCoordinates, neighborCoordinates, copyCoordinates,
    tileOccupant, slotByte, classLimit, appendAction, dispatchAction,
    selectedActionText, scoreLimit, unitField14, storeThree, layoutCalled,
    setDialogText, getDialogItem, getWindowRectangle, screenToClient,
    setWindowPosition, sendListMessage);

for (const [rva, callback, stackArguments] of [
  [0x00463cfb, assignLayout, 2],
  [0x004654e1, refreshColumns, 0],
  [0x0041df70, actionClass, 0],
  [0x0045f670, unitActionIndex, 0],
  [0x00407a09, validateClassRecord, 1],
  [0x00403360, unitCoordinates, 0],
  [0x004065a0, copyCoordinates, 1],
  [0x00409580, slotByte, 1],
  [0x004065d0, classLimit, 0],
  [0x00463d83, appendAction, 2],
  [0x00464d2b, dispatchAction, 2],
  [0x004430e0, selectedActionText, 0],
  [0x0040724a, scoreLimit, 0],
  [0x00472840, unitField14, 0],
  [0x00461448, storeThree, 3],
]) {
  const replacement = makeThiscallReplacement(callback, stackArguments);
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

for (const [rva, callback, stackArguments] of [
  [0x004359f5, neighborCoordinates, 2],
  [0x00435884, tileOccupant, 1],
]) {
  const replacement = makeCdeclReplacement(callback, stackArguments);
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const layoutReplacement = makeLayoutReplacement(layoutCalled);
keepAlive.push(layoutReplacement);
Interceptor.replace(address(0x00465ff9), layoutReplacement);

function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(callback);
}

for (const [name, callback] of [
  ["SendMessageA", sendListMessage],
  ["SetDlgItemTextA", setDialogText],
  ["GetDlgItem", getDialogItem],
  ["GetWindowRect", getWindowRectangle],
  ["ScreenToClient", screenToClient],
  ["SetWindowPos", setWindowPosition],
]) {
  replaceImport(name, callback);
}

const refresh = new NativeFunction(
    address(0x00465a40), "void", ["pointer"], "thiscall");
keepAlive.push(refresh);

function snapshot(vector) {
  current = vector;
  events = [];
  fieldCall = 0;
  layoutResult.writeU32(vector.layoutLow >>> 0);
  layoutResult.add(4).writeU32(0);
  const receiver = Memory.alloc(0x60);
  receiver.writeByteArray(new Uint8Array(0x60));
  receiver.add(0x0c).writePointer(ptr(0x6000));
  receiver.add(0x10).writePointer(ptr(0x7000));
  receiver.add(0x14).writeU8(vector.statusMode & 0xff);
  receiver.add(0x50).writePointer(ptr(0x5000));
  refresh(receiver);
  return "name=" + vector.name + " result=00000000 events=" + events.join("") +
      " fields=" + hex8(receiver.add(0x54).readU32()) + ":" +
      hex8(receiver.add(0x58).readU32()) + ":" +
      hex8(receiver.add(0x5c).readU32());
}

send({done: true, rows: vectors.map(snapshot)});
