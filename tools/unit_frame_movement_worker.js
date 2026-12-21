const vectors = __VECTORS__;
const objectSize = 0x4000;
const workspaceSize = 0x30000;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const workspace = Memory.alloc(workspaceSize);
const object = workspace;
const recordBase = moduleBase.add(0x4a1b68 - 0x400000);
let currentVector = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function objectLabel(pointer) {
  if (pointer.isNull()) return "object:null";
  const value = pointer.toUInt32();
  const base = workspace.toUInt32();
  if (value >= base && value < base + workspaceSize)
    return "object:" + hex32(value - base);
  return "object:" + hex32(value);
}
function recordLabel(pointer) {
  if (pointer.isNull()) return "record:null";
  const value = pointer.toUInt32();
  const base = recordBase.toUInt32();
  if (value >= base) {
    const delta = value - base;
    if (delta % 0x48 === 0) return "record:" + hex32(delta / 0x48);
  }
  return "record:" + hex32(value);
}

const captureAnimation = new NativeCallback((receiver, index) => {
  const low = index & 0xff;
  trace += "capture:index=" + hex32(low) +
      ":x=" + hex32(receiver.add(low * 0x0c + 4).readU32()) +
      ":y=" + hex32(receiver.add(low * 0x0c + 8).readU32()) + ";";
}, "void", ["pointer", "uint32"], "thiscall");
const lookup = new NativeCallback((container, offset, first, count) => {
  const result = workspace.add(offset);
  trace += "lookup:container:" + hex32(container.toUInt32()) +
      ":offset=" + hex32(offset) + ":first=" + hex32(first) +
      ":count=" + hex32(count) + ":result=" + objectLabel(result) + ";";
  return result;
}, "pointer", ["pointer", "uint32", "uint32", "uint32"], "thiscall");
const recordWidth = new NativeCallback(record => {
  trace += "width:record:" + recordLabel(record) + ";";
  return currentVector.width | 0;
}, "int32", ["pointer"], "thiscall");
const decode = new NativeCallback((resource, index, output) => {
  trace += "decode:resource:" + hex32(resource.toUInt32()) +
      ":index=" + hex32(index) + ":output=" + objectLabel(output) + ";";
}, "void", ["pointer", "int32", "pointer"], "thiscall");
const retain = new NativeCallback(() => { trace += "retain;"; },
                                  "void", [], "mscdecl");
const blend = new NativeCallback((width, height, mask, source, destination,
                                  amount, mode, palette, factor) => {
  trace += "blend:width=" + hex32(width) + ":height=" + hex32(height) +
      ":mask=" + objectLabel(mask) + ":source=" + objectLabel(source) +
      ":destination=" + objectLabel(destination) + ":amount=" + hex32(amount) +
      ":mode=" + hex32(mode) + ":palette=" +
      (palette.isNull() ? "null" : objectLabel(palette)) +
      ":factor=" + hex32(factor) + ";";
}, "void", ["int32", "int32", "pointer", "pointer", "pointer", "uint8",
            "int32", "pointer", "uint8"], "mscdecl");
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "draw:x=" + hex32(x) + ":y=" + hex32(y) +
      ":width=" + hex32(width) + ":height=" + hex32(height) +
      ":bitmap=" + objectLabel(bitmap) + ";";
}, "void", ["uint32", "uint32", "uint32", "uint32", "pointer"], "mscdecl");
const release = new NativeCallback(() => { trace += "release;"; },
                                   "void", [], "mscdecl");
const deadline = new NativeCallback((timing, amount) => {
  trace += "deadline:" + hex32(timing.toUInt32()) +
      ":amount=" + hex32(amount) + ";";
}, "void", ["pointer", "uint32"], "thiscall");
const wait = new NativeCallback(() => { trace += "wait;"; },
                                "void", [], "mscdecl");
const drawIndexed = new NativeCallback((receiver, index) => {
  const low = index & 0xff;
  trace += "draw-indexed:index=" + hex32(low) +
      ":x=" + hex32(receiver.add(low * 0x0c + 4).readU32()) +
      ":y=" + hex32(receiver.add(low * 0x0c + 8).readU32()) + ";";
}, "void", ["pointer", "uint32"], "thiscall");
const captureIndexed = new NativeCallback((receiver, index) => {
  const low = index & 0xff;
  trace += "capture-indexed:index=" + hex32(low) +
      ":x=" + hex32(receiver.add(low * 0x0c + 4).readU32()) +
      ":y=" + hex32(receiver.add(low * 0x0c + 8).readU32()) + ";";
}, "void", ["pointer", "uint32"], "thiscall");
const animateIndexed = new NativeCallback((receiver, index, prepare, animate) => {
  void receiver;
  trace += "animate:index=" + hex32(index & 0xff) +
      ":prepare=" + hex32(prepare) + ":animate=" + hex32(animate) + ";";
}, "void", ["pointer", "uint32", "uint32", "uint32"], "thiscall");
const palette = new NativeCallback((first, count, output) => {
  const value = currentVector.width >>> 0;
  output.writeU8(value & 0xff);
  output.add(1).writeU8((value >>> 8) & 0xff);
  output.add(2).writeU8((value >>> 16) & 0xff);
  trace += "palette:first=" + hex32(first) + ":count=" + hex32(count) +
      ":colors=" + hex32(value & 0xff) + "," +
      hex32((value >>> 8) & 0xff) + "," +
      hex32((value >>> 16) & 0xff) + ";";
}, "void", ["int32", "int32", "pointer"], "mscdecl");

keepAlive.push(captureAnimation, lookup, recordWidth, decode, retain, blend,
               draw, release, deadline, wait, drawIndexed, captureIndexed,
               animateIndexed, palette);
Interceptor.replace(address(0x00432E7D), captureAnimation);
Interceptor.replace(address(0x0047FA40), lookup);
Interceptor.replace(address(0x004075A7), recordWidth);
Interceptor.replace(address(0x0041FC89), decode);
Interceptor.replace(address(0x0041E5DB), retain);
Interceptor.replace(address(0x0042FD5A), blend);
Interceptor.replace(address(0x0047E09B), draw);
Interceptor.replace(address(0x0041E5F6), release);
Interceptor.replace(address(0x00403340), deadline);
Interceptor.replace(address(0x0042C4E0), wait);
Interceptor.replace(address(0x00432E21), drawIndexed);
Interceptor.replace(address(0x00432ED9), animateIndexed);
Interceptor.replace(address(0x0047E9F1), palette);
let animateFrameReplaced = true;

const animateFrame = new NativeFunction(
    address(0x00432ED9), "void",
    ["pointer", "uint32", "uint32", "uint32"], "thiscall");
keepAlive.push(animateFrame);
const moveFrame = new NativeFunction(
    address(0x00432AF4), "void",
    ["pointer", "uint32", "int32", "int32"], "thiscall");
keepAlive.push(moveFrame);
const hideFrame = new NativeFunction(
    address(0x00433070), "void", ["pointer", "uint32"], "thiscall");
keepAlive.push(hideFrame);
const showFrame = new NativeFunction(
    address(0x004331BE), "void",
    ["pointer", "uint32", "uint32", "int32"], "thiscall");
keepAlive.push(showFrame);

function seedWorkspace() {
  const bytes = new Uint8Array(workspaceSize);
  for (let index = 0; index < workspaceSize; index++)
    bytes[index] = (index * 37 + 11) & 0xff;
  workspace.writeByteArray(bytes);
}

function encodeObject() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  let text = "";
  for (let index = 0; index < bytes.length; index++)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  currentVector = vector;
  trace = "";
  seedWorkspace();
  for (let index = 0; index < 8; index++)
    object.add(index * 0x0c).writeU32(0x70000000 + index);
  const low = vector.index & 0xff;
  const entry = object.add(low * 0x0c);
  if (vector.operation === "move") entry.writeU32(vector.identity);
  else if (vector.operation === "show") entry.writeU32(0xffff);
  else if (vector.operation === "hide") entry.writeU32(vector.lookup);
  else entry.writeU32(vector.recordIndex);
  entry.add(4).writeU32(vector.x);
  entry.add(8).writeU32(vector.y);
  address(0x0048C930 + low * 4).writeU32(vector.table930);
  address(0x0048C950 + low * 4).writeU32(vector.table950);
  if (vector.operation === "animation" && animateFrameReplaced) {
    Interceptor.revert(address(0x00432ED9));
    animateFrameReplaced = false;
  } else if (vector.operation !== "animation" && !animateFrameReplaced) {
    Interceptor.replace(address(0x00432ED9), animateIndexed);
    animateFrameReplaced = true;
  }
  if (vector.operation === "move") {
    moveFrame(object, vector.lookup, vector.targetX | 0, vector.targetY | 0);
  } else if (vector.operation === "animation") {
    animateFrame(object, vector.index, vector.prepare, vector.animate);
  } else if (vector.operation === "hide") {
    hideFrame(object, vector.lookup);
  } else if (vector.operation === "show") {
    showFrame(object, vector.identity, vector.x, vector.targetY | 0);
  } else {
    throw new Error("unsupported operation: " + vector.operation);
  }
  return "name=" + vector.name + " object=" + encodeObject() +
      " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
