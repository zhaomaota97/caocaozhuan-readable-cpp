const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function event(value) {
  events += value;
}

function rectText(rectangle) {
  return hex8(rectangle.readS32()) + ":" +
      hex8(rectangle.add(4).readS32()) + ":" +
      hex8(rectangle.add(8).readS32()) + ":" +
      hex8(rectangle.add(12).readS32());
}

function writeRect(rectangle, source) {
  rectangle.writeS32(source.left | 0);
  rectangle.add(4).writeS32(source.top | 0);
  rectangle.add(8).writeS32(source.right | 0);
  rectangle.add(12).writeS32(source.bottom | 0);
}

function samePointer(value, expected) {
  return ptr(value).toUInt32() === (expected >>> 0);
}

const coordinateBytes = Memory.alloc(2);

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x1004) {
    if (!samePointer(window, 0x7000)) throw new Error("count window");
    event("c:" + hex8(current.count) + "/");
    return current.count | 0;
  }
  if (message === 0x1007) {
    if (!samePointer(window, 0x7000) || (wparam >>> 0) !== 0) {
      throw new Error("layout message target");
    }
    const values = ptr(lparam);
    event("i:");
    for (let index = 0; index < 9; index += 1) {
      event(hex8(values.add(index * 4).readU32()) +
            (index === 8 ? "/" : ":"));
    }
    return 1;
  }
  if (message === 0x100e) {
    if (!samePointer(window, 0x7000) || (wparam >>> 0) !== 0) {
      throw new Error("item rectangle target");
    }
    const rectangle = ptr(lparam);
    event("g/");
    writeRect(rectangle, current.itemRectangle);
    event("G:" + rectText(rectangle) + "/");
    return current.itemResult | 0;
  }
  if (message === 0x1008) {
    if (!samePointer(window, 0x7000) || (wparam >>> 0) !== 0) {
      throw new Error("empty notification target");
    }
    event("z/");
    return 1;
  }
  throw new Error("unexpected battle-status message " + hex8(message));
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

const showScrollBar = new NativeCallback((window, bar, show) => {
  if (!samePointer(window, 0x7000)) throw new Error("scroll window");
  event("b:" + hex8(bar) + ":" + hex8(show) + "/");
  return 1;
}, "int", ["pointer", "int", "int"], "stdcall");

const getClientRectangle = new NativeCallback((window, rectangle) => {
  if (!samePointer(window, 0x7000)) throw new Error("client window");
  writeRect(ptr(rectangle), current.clientRectangle);
  event("cc:" + rectText(ptr(rectangle)) + "/");
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const getWindowRectangle = new NativeCallback((window, rectangle) => {
  let value;
  let label;
  if (samePointer(window, 0x6000)) {
    value = current.mainRectangle;
    label = "m";
  } else if (samePointer(window, 0x7000)) {
    value = current.listRectangle;
    label = "l";
  } else if (samePointer(window, 0x7100)) {
    value = current.childRectangle;
    label = "h";
  } else {
    throw new Error("unexpected rectangle window " + window);
  }
  writeRect(ptr(rectangle), value);
  event("w:" + label + ":" + rectText(ptr(rectangle)) + "/");
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const setWindowPosition = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  if (!insertAfter.isNull()) throw new Error("insert-after target");
  event("p:" + hex8(window.toUInt32()) + ":" + hex8(x) + ":" + hex8(y) + ":" +
        hex8(width) + ":" + hex8(height) + ":" + hex8(flags) + "/");
  return 1;
}, "int", ["pointer", "pointer", "int", "int", "int", "int", "uint"],
    "stdcall");

const getDialogItem = new NativeCallback((dialog, item) => {
  if (!samePointer(dialog, 0x6000) || item !== 2) {
    throw new Error("dialog item request");
  }
  event("di:" + hex8(item) + "/");
  return ptr(0x7100);
}, "pointer", ["pointer", "int"], "stdcall");

const screenToClient = new NativeCallback((window, point) => {
  if (!samePointer(window, 0x6000)) throw new Error("screen-to-client window");
  const value = ptr(point);
  event("st:" + hex8(value.readS32()) + ":" + hex8(value.add(4).readS32()) + "/");
  value.writeS32(value.readS32() + current.screenClientDx);
  value.add(4).writeS32(value.add(4).readS32() + current.screenClientDy);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const clientToScreen = new NativeCallback((window, point) => {
  if (!samePointer(window, 0x8000)) throw new Error("client-to-screen window");
  const value = ptr(point);
  event("ct:" + hex8(value.readS32()) + ":" + hex8(value.add(4).readS32()) + "/");
  value.writeS32(value.readS32() + current.windowClientDx);
  value.add(4).writeS32(value.add(4).readS32() + current.windowClientDy);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const getParent = new NativeCallback(window => {
  if (!samePointer(window, 0x6000)) throw new Error("parent window");
  event("pa:" + hex8(current.parent) + "/");
  return ptr(current.parent >>> 0);
}, "pointer", ["pointer"], "stdcall");

const unitCoordinates = new NativeCallback(record => {
  if (!samePointer(record, 0x5000)) throw new Error("unit record");
  coordinateBytes.writeU8(current.unitX & 0xff);
  coordinateBytes.add(1).writeU8(current.unitY & 0xff);
  event("u:" + hex8(current.unitX & 0xff) + ":" +
        hex8(current.unitY & 0xff) + "/");
  return coordinateBytes;
}, "pointer", ["pointer"], "thiscall");

const mapOriginX = new NativeCallback(() => {
  event("x0:" + hex8(current.mapOriginX) + "/");
  return current.mapOriginX >>> 0;
}, "uint", ["pointer"], "thiscall");

const mapGridX = new NativeCallback(() => {
  event("x1:" + hex8(current.mapGridX) + "/");
  return current.mapGridX >>> 0;
}, "uint", ["pointer"], "thiscall");

const mapOriginY = new NativeCallback(() => {
  event("y0:" + hex8(current.mapOriginY) + "/");
  return current.mapOriginY >>> 0;
}, "uint", ["pointer"], "thiscall");

const mapGridY = new NativeCallback(() => {
  event("y1:" + hex8(current.mapGridY) + "/");
  return current.mapGridY >>> 0;
}, "uint", ["pointer"], "thiscall");

const screenWidth = new NativeCallback(() => {
  event("sw:" + hex8(current.screenWidth) + "/");
  return current.screenWidth >>> 0;
}, "uint", ["pointer"], "thiscall");

const screenHeight = new NativeCallback(() => {
  event("sh:" + hex8(current.screenHeight) + "/");
  return current.screenHeight >>> 0;
}, "uint", ["pointer"], "thiscall");

keepAlive.push(sendMessage, showScrollBar, getClientRectangle,
    getWindowRectangle, setWindowPosition, getDialogItem, screenToClient,
    clientToScreen, getParent, unitCoordinates, mapOriginX, mapGridX,
    mapOriginY, mapGridY, screenWidth, screenHeight);

for (const [rva, callback] of [
  [0x00403360, unitCoordinates],
  [0x00451a4f, mapOriginX],
  [0x00451a93, mapGridX],
  [0x00451a60, mapOriginY],
  [0x00451aa4, mapGridY],
  [0x00455e44, screenWidth],
  [0x00455e6b, screenHeight],
]) {
  Interceptor.replace(address(rva), callback);
}

function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(callback);
}

for (const [name, callback] of [
  ["SendMessageA", sendMessage],
  ["ShowScrollBar", showScrollBar],
  ["GetClientRect", getClientRectangle],
  ["GetWindowRect", getWindowRectangle],
  ["SetWindowPos", setWindowPosition],
  ["GetDlgItem", getDialogItem],
  ["ScreenToClient", screenToClient],
  ["ClientToScreen", clientToScreen],
  ["GetParent", getParent],
]) {
  replaceImport(name, callback);
}

const layoutWindow = new NativeFunction(
    address(0x00465ff9), "uint64", ["pointer", "pointer", "pointer"],
    "mscdecl");
keepAlive.push(layoutWindow);

function snapshot(vector) {
  current = vector;
  events = "";
  const result = layoutWindow(ptr(0x5000), ptr(0x6000), ptr(0x7000));
  const packed = result.toString(16).padStart(16, "0");
  const low = packed.slice(8);
  const high = packed.slice(0, 8);
  const resultText = vector.itemResult === 0 ? "unstable" : low + ":" + high;
  return "name=" + vector.name + " result=" + resultText +
      " events=" + events;
}

send({ done: true, rows: vectors.map(snapshot) });
