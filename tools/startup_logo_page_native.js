const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let trace = "";
let containerCount = 0;
let selectedRecord = null;
let portrait = null;
let backup = null;
let classSource = null;
let titleSource = null;
const configurationFlag = Memory.alloc(4);

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0").toUpperCase();
}
function hexBytes(bytes) {
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("").toUpperCase();
}
function cstringBytes(pointer, maximum) {
  const bytes = [];
  const limit = maximum || 256;
  for (let index = 0; index < limit; ++index) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    bytes.push(value);
  }
  bytes.push(0);
  return bytes;
}
function cstringHex(pointer) { return hexBytes(cstringBytes(pointer, 64)); }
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
function install(rva, callback, externalArguments, thiscall) {
  Interceptor.replace(address(rva), thiscall
      ? makeThiscallCallbackWrapper(callback, externalArguments)
      : makeCdeclCallbackWrapper(callback, externalArguments));
}
function pointerLabel(pointer) {
  const value = u32(pointer);
  if (value === 0x004AD0A8) return "avatar";
  if (value === 0x004AAB98) return "backup";
  if (value >= 0x02000000 && value < 0x03000000) {
    return "container:" + hex32(value);
  }
  return "pointer:" + hex32(value);
}
function recordDescription(pointer) {
  const record = ptr(pointer);
  const selected = pointer.equals(selectedRecord) ? "selected" : "other";
  return selected + ":" + hex32(record.add(0x27).readU8()) + ":" +
      hex32(record.add(0x29).readU8()) + ":" +
      hex32(record.add(0x2a).readU8()) + ":" +
      hex32(record.add(0x2b).readU8()) + ":" +
      hex32(record.add(0x2c).readU8()) + ":" +
      hexBytes(Array.from(new Uint8Array(record.add(8).readByteArray(16))));
}

const recordWidth = new NativeCallback(record => {
  trace += "width:" + recordDescription(record) + ":" +
      hex32(current.width) + ";";
  return current.width;
}, "int", ["pointer"], "mscdecl");
const traceConfiguration = new NativeCallback(order => {
  trace += "clear:" + hex32(order) + ":" + hex32(current.clear) + ";";
}, "void", ["uint"], "mscdecl");
function makeConfigurationStub(callback, flag) {
  const code = [0x55, 0x89, 0xe5, 0xff, 0x75, 0x08, 0xb8, 0, 0, 0, 0,
                0xff, 0xd0, 0x83, 0xc4, 0x04, 0xa1, 0, 0, 0, 0, 0x5d, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7).writePointer(callback);
  stub.add(17).writeU32(flag.toUInt32());
  keepAlive.push(stub);
  return stub;
}
const configurationStub = makeConfigurationStub(traceConfiguration,
                                                  configurationFlag);
const copyNondigits = new NativeCallback(record => {
  trace += "nondigits:" + recordDescription(record) + ":" +
      hexBytes(current.title) + "00;";
  return titleSource;
}, "pointer", ["pointer"], "mscdecl");
const container = new NativeCallback((receiver, offset, first, count) => {
  const value = (0x02000000 + containerCount++) >>> 0;
  trace += "container:" + hex32(offset) + ":" + hex32(first) + ":" +
      hex32(count) + ":" + hex32(value) + ";";
  return value;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const decodeResource = new NativeCallback((resource, index, output) => {
  trace += "decode:" + hex32(resource) + ":" + hex32(index) + ":" +
      pointerLabel(output) + ";";
  return 0;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");
const captureBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "capture:" + hex32(x | 0) + ":" + hex32(y | 0) + ":" +
      hex32(width) + ":" + hex32(height | 0) + ":" +
      pointerLabel(bitmap) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "bitmap:" + hex32(x | 0) + ":" + hex32(y | 0) + ":" +
      hex32(width) + ":" + hex32(height | 0) + ":" +
      pointerLabel(bitmap) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const fillPixels = new NativeCallback((pixels, count, value) => {
  trace += "fill:" + pointerLabel(pixels) + ":" + hex32(count) + ":" +
      hex32(value) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const grayPixels = new NativeCallback((pixels, width, height) => {
  trace += "gray:" + pointerLabel(pixels) + ":" + hex32(width | 0) + ":" +
      hex32(height | 0) + ";";
}, "void", ["pointer", "int", "int"], "mscdecl");
const copyPixels = new NativeCallback((destination, source, count) => {
  trace += "copy:" + pointerLabel(destination) + ":" +
      pointerLabel(source) + ":" + hex32(count) + ";";
  return destination;
}, "pointer", ["pointer", "pointer", "uint"], "mscdecl");
const blendPixels = new NativeCallback(
    (width, height, first, second, destination, frame, argument, buffer,
     flag) => {
      trace += "blend:" + hex32(width | 0) + ":" + hex32(height | 0) + ":" +
          pointerLabel(first) + ":" + pointerLabel(second) + ":" +
          pointerLabel(destination) + ":" + hex32(frame & 0xff) + ":" +
          hex32(argument | 0) + ":" + pointerLabel(buffer) + ":" +
          hex32(flag & 0xff) + ";";
    }, "void",
    ["int", "int", "pointer", "pointer", "pointer", "uint", "int", "pointer",
     "uint"], "mscdecl");
function textSetter(name) {
  return new NativeCallback((surface, value) => {
    trace += name + ":" + hex32(value) + ";";
  }, "void", ["pointer", "uint"], "mscdecl");
}
const setTextState = textSetter("state");
const setTextShadow = textSetter("shadow");
const setTextColor = textSetter("color");
const setTextShadowColor = textSetter("shadow-color");
const setTextTailColor = textSetter("tail");
const moveText = new NativeCallback((surface, x, y) => {
  trace += "move:" + hex32(x) + ":" + hex32(y) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
function formatArgumentCount(format) {
  const bytes = cstringBytes(format, 64);
  let count = 0;
  for (let index = 0; index + 1 < bytes.length; ++index) {
    if (bytes[index] === 0x25 && bytes[index + 1] === 0x25) {
      ++index;
    } else if (bytes[index] === 0x25) {
      ++count;
    }
  }
  return count;
}
const drawFormatted = new NativeCallback(
    (layout, format, first, second) => {
      const encoded = cstringHex(format);
      const count = formatArgumentCount(format);
      trace += "format:" + encoded + ":";
      if (count === 1 && encoded === "257300") {
        trace += cstringHex(ptr(first));
      } else if (count >= 1) {
        trace += hex32(first);
      }
      if (count >= 2) trace += "," + hex32(second);
      trace += ";";
    }, "void", ["pointer", "pointer", "uint", "uint"], "mscdecl");
const stringLength = new NativeCallback(text => {
  trace += "length:" + cstringHex(text) + ":" +
      hex32(current.titleLength) + ";";
  return current.titleLength;
}, "uint", ["pointer"], "mscdecl");
const retainFrame = new NativeCallback(() => { trace += "retain;"; },
                                       "void", [], "mscdecl");
const releaseFrame = new NativeCallback(() => { trace += "release;"; },
                                        "void", [], "mscdecl");
const setDeadline = new NativeCallback((receiver, amount) => {
  trace += "deadline:" + hex32(amount) + ";";
}, "void", ["pointer", "uint"], "mscdecl");
const waitForDeadline = new NativeCallback(() => { trace += "wait;"; },
                                           "void", [], "mscdecl");

keepAlive.push(recordWidth, traceConfiguration, copyNondigits, container,
    decodeResource, captureBitmap, drawBitmap, fillPixels, grayPixels,
    copyPixels, blendPixels, setTextState, setTextShadow, setTextColor,
    setTextShadowColor, setTextTailColor, moveText, drawFormatted,
    stringLength, retainFrame, releaseFrame, setDeadline, waitForDeadline);

install(0x004075a7, recordWidth, 0, true);
Interceptor.replace(address(0x0041a190), configurationStub);
install(0x00407757, copyNondigits, 0, true);
install(0x0047fa40, container, 3, true);
install(0x0041fc89, decodeResource, 2, true);
install(0x0047e251, captureBitmap, 5, false);
install(0x0047e09b, drawBitmap, 5, false);
install(0x0047fd13, fillPixels, 3, false);
install(0x0043087a, grayPixels, 3, false);
install(0x0047fcfd, copyPixels, 3, false);
install(0x0042fd5a, blendPixels, 9, false);
install(0x0040ed36, setTextState, 1, true);
install(0x0040ed0a, setTextShadow, 1, true);
install(0x0040ec84, setTextColor, 1, true);
install(0x0040ecf4, setTextShadowColor, 1, true);
install(0x0040ecbc, setTextTailColor, 1, true);
install(0x0040ebd7, moveText, 2, true);
install(0x0040faa0, drawFormatted, 4, false);
install(0x0047fc5a, stringLength, 1, false);
install(0x0041e5db, retainFrame, 0, false);
install(0x0041e5f6, releaseFrame, 0, false);
install(0x00403340, setDeadline, 1, true);
install(0x0042c4e0, waitForDeadline, 0, false);
Interceptor.flush();

const actionBase = address(0x004a1b68);
const orderBase = address(0x004b2b30);
const classTable = address(0x0048bea8);
const renderPage = new NativeFunction(
    address(0x00431e13), "void", ["uint"], "mscdecl");
keepAlive.push(renderPage);

function writeRecord(vector) {
  Memory.protect(selectedRecord, 0x48, "rw-");
  selectedRecord.writeByteArray(new Uint8Array(0x48));
  selectedRecord.add(8).writeByteArray(Uint8Array.from(vector.title));
  selectedRecord.add(0x27).writeU8(vector.rank & 0xff);
  selectedRecord.add(0x29).writeU8(vector.rate & 0xff);
  selectedRecord.add(0x2a).writeU8(vector.clear & 0xff);
  selectedRecord.add(0x2b).writeU8(vector.classIndex & 0xff);
  selectedRecord.add(0x2c).writeU8(vector.level & 0xff);
}

function run(vector) {
  current = vector;
  trace = "";
  containerCount = 0;
  configurationFlag.writeU32(vector.clear >>> 0);
  selectedRecord = actionBase.add(vector.order * 0x48);
  portrait = address(0x004ad0a8);
  backup = address(0x004aab98);
  titleSource = Memory.alloc(vector.title.length + 1);
  titleSource.writeByteArray(Uint8Array.from(vector.title.concat([0])));
  classSource = Memory.alloc(vector.className.length + 1);
  classSource.writeByteArray(Uint8Array.from(vector.className.concat([0])));

  Memory.protect(orderBase, 0x1a * 4, "rw-");
  orderBase.writeByteArray(new Uint8Array(0x1a * 4));
  if (vector.page < 0x1a) orderBase.add(vector.page * 4).writeU32(vector.order);
  writeRecord(vector);
  Memory.protect(classTable, 0x400, "rw-");
  classTable.add(vector.classIndex * 4).writePointer(classSource);

  renderPage(vector.page >>> 0);
  return "name=" + vector.name + " trace=" + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack + "\n" + trace});
}
