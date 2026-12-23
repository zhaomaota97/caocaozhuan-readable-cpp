const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0").toUpperCase();
}
function cstringBytes(pointer) {
  const bytes = [];
  for (let index = 0; index < 256; ++index) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    bytes.push(value);
  }
  bytes.push(0);
  return bytes;
}
function hexBytes(bytes) {
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("").toUpperCase();
}
function cstringHex(pointer) { return hexBytes(cstringBytes(pointer)); }
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

const container = new NativeCallback((receiver, offset, first, count) => {
  const value = (0x01000000 + u32(offset)) >>> 0;
  trace += "container:" + hex32(offset) + ":" + hex32(first) + ":" +
      hex32(count) + ":" + hex32(value) + ";";
  return value;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");

const openResource = new NativeCallback((resource, path) => {
  const opened = current.openOk !== 0;
  const handle = opened ? 0x22222222 : 0;
  resource.writeU32(handle);
  trace += "open:" + cstringHex(path) + ":" + hex32(handle) + ";";
  return opened ? 1 : 0;
}, "uint", ["pointer", "pointer"], "mscdecl");

const decodeResource = new NativeCallback((resource, index, output) => {
  trace += "decode:" + hex32(resource.readU32()) + ":" + hex32(index) + ":" +
      hex32((u32(output) - 0x01000000) >>> 0) + ";";
  return 0;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");

const closeOwned = new NativeCallback(handle => {
  trace += "close:" + hex32(handle.readU32()) + ";";
  handle.writeU32(0);
  return 1;
}, "uint", ["pointer"], "mscdecl");

const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "bitmap:" + hex32(x | 0) + ":" + hex32(y | 0) + ":" +
      hex32(width) + ":" + hex32(height | 0) + ":" +
      hex32((u32(bitmap) - 0x01000000) >>> 0) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");

const stringLength = new NativeCallback(text => {
  const value = (cstringHex(text) === "D7DCD6C6D7F700" ?
      current.titleLength : current.authorLength) >>> 0;
  trace += "length:" + cstringHex(text) + ":" + hex32(value) + ";";
  return value;
}, "uint", ["pointer"], "mscdecl");

const configureSecondary = new NativeCallback((state, color, tailColor) => {
  trace += "configure:" + hex32(state) + ":" + hex32(color) + ":" +
      hex32(tailColor) + ";";
}, "void", ["uint", "uint", "uint"], "mscdecl");

const drawOrientedText = new NativeCallback(
    (rectangle, halfWidth, height, text, center, topLeft, length) => {
      trace += "draw:" + hex32(rectangle.readS32()) + ":" +
          hex32(rectangle.add(4).readS32()) + ":" +
          hex32(rectangle.add(8).readS32()) + ":" +
          hex32(rectangle.add(12).readS32()) + ":" + hex32(halfWidth | 0) +
          ":" + hex32(height | 0) + ":" + cstringHex(text) + ":" +
          hex32(center) + ":" + hex32(topLeft) + ":" + hex32(length) + ";";
    }, "void",
    ["pointer", "int", "int", "pointer", "uint", "uint", "uint"], "mscdecl");

const releaseAndFade = new NativeCallback(() => { trace += "release-fade;"; },
                                           "void", [], "mscdecl");
const retainFrame = new NativeCallback(() => { trace += "retain;"; },
                                       "void", [], "mscdecl");
const refreshSurface = new NativeCallback(() => { trace += "refresh;"; },
                                          "void", [], "mscdecl");
const releaseFrame = new NativeCallback(() => { trace += "release;"; },
                                        "void", [], "mscdecl");
const restorePalette = new NativeCallback(() => { trace += "restore;"; },
                                          "void", [], "mscdecl");
const setDeadline = new NativeCallback((receiver, amount) => {
  trace += "deadline:" + hex32(amount) + ";";
}, "void", ["pointer", "uint"], "mscdecl");
const waitForDeadline = new NativeCallback(() => { trace += "wait;"; },
                                           "void", [], "mscdecl");

keepAlive.push(container, openResource, decodeResource, closeOwned,
               drawBitmap, stringLength, configureSecondary,
               drawOrientedText, releaseAndFade, retainFrame, refreshSurface,
               releaseFrame, restorePalette, setDeadline, waitForDeadline);
Interceptor.replace(address(0x0047fa40),
                    makeThiscallCallbackWrapper(container, 3));
Interceptor.replace(address(0x0041fb35),
                    makeThiscallCallbackWrapper(openResource, 1));
Interceptor.replace(address(0x0041fc89),
                    makeThiscallCallbackWrapper(decodeResource, 2));
Interceptor.replace(address(0x004192c5),
                    makeThiscallCallbackWrapper(closeOwned, 0));
Interceptor.replace(address(0x0047e09b),
                    makeCdeclCallbackWrapper(drawBitmap, 5));
Interceptor.replace(address(0x0047fc5a),
                    makeCdeclCallbackWrapper(stringLength, 1));
Interceptor.replace(address(0x0047d239),
                    makeCdeclCallbackWrapper(configureSecondary, 3));
Interceptor.replace(address(0x0041e9b4),
                    makeCdeclCallbackWrapper(drawOrientedText, 7));
Interceptor.replace(address(0x0041e5c2),
                    makeCdeclCallbackWrapper(releaseAndFade, 0));
Interceptor.replace(address(0x0041e5db),
                    makeCdeclCallbackWrapper(retainFrame, 0));
Interceptor.replace(address(0x0041e68f),
                    makeCdeclCallbackWrapper(refreshSurface, 0));
Interceptor.replace(address(0x0041e5f6),
                    makeCdeclCallbackWrapper(releaseFrame, 0));
Interceptor.replace(address(0x0041e405),
                    makeCdeclCallbackWrapper(restorePalette, 0));
Interceptor.replace(address(0x00403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));
Interceptor.replace(address(0x0042c4e0),
                    makeCdeclCallbackWrapper(waitForDeadline, 0));
Interceptor.flush();

const renderFrame = new NativeFunction(
    address(0x00431a3e), "void", ["uint"], "mscdecl");
keepAlive.push(renderFrame);

function run(vector) {
  current = vector;
  trace = "";
  renderFrame(vector.page >>> 0);
  return "name=" + vector.name + " trace=" + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack + "\n" + trace});
}
