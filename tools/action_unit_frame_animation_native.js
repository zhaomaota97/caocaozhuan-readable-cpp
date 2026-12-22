const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const actorCoordinates = Memory.alloc(2);
const selectedCoordinates = Memory.alloc(2);
let current = null;
let events = "";
let scratch = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex(value, width) {
  return u32(value).toString(16).padStart(width, "0");
}
function hex8(value) { return hex(u32(value) & 0xff, 2); }
function hex32(value) { return hex(value, 8); }
function event(text) { events += text + ";"; }
function unitIndex(record) { return (u32(record) - 0x4b2c50) / 0x24; }
function imageId(pointer) { return hex32(u32(pointer) - 0x61000000); }
function pixelId(pointer) {
  return scratch !== null && u32(pointer) === scratch
      ? "stack" : imageId(pointer);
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
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeMethodWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

function install(va, callback, stackArgumentCount) {
  Interceptor.replace(address(va),
      makeMethodWrapper(callback, stackArgumentCount));
}

muteNativeAudioImports();

const actorDefaultSet = new NativeCallback(() => {
  event("actor-default:" + hex8(current.actor_default_set));
  return current.actor_default_set & 0xff;
}, "uint", ["pointer"], "mscdecl");
const actorClass24 = new NativeCallback(() => {
  event("actor-class24:" + hex8(current.actor_class_two_or_four));
  return current.actor_class_two_or_four & 0xff;
}, "uint", ["pointer"], "mscdecl");
const coordinates = new NativeCallback(object => {
  if (u32(object) === 0x4a1000) {
    actorCoordinates.writeU16(current.actor_packed);
    event("coordinates:actor");
    return actorCoordinates;
  }
  selectedCoordinates.writeU16(current.selected_packed);
  event("coordinates:selected");
  return selectedCoordinates;
}, "pointer", ["pointer"], "mscdecl");
const cameraX = new NativeCallback(() => {
  event("camera-x:" + hex32(current.camera_x));
  return current.camera_x;
}, "uint", ["pointer"], "mscdecl");
const cameraY = new NativeCallback(() => {
  event("camera-y:" + hex32(current.camera_y));
  return current.camera_y;
}, "uint", ["pointer"], "mscdecl");
const actionValue = new NativeCallback(() => {
  event("action-value:" + hex32(current.action_value));
  return current.action_value;
}, "uint", ["pointer"], "mscdecl");
const subtract = new NativeCallback((first, second) => {
  const left = u32(first);
  const right = u32(second);
  const result = left >= right ? (left - right) >>> 0 : 0;
  event("subtract:" + hex32(left) + ":" + hex32(right) + ":" +
        hex32(result));
  return result;
}, "uint", ["uint", "uint"], "mscdecl");
const unitClass = new NativeCallback(() => {
  event("class:" + hex32(current.unit_class));
  return current.unit_class;
}, "uint", ["pointer"], "mscdecl");
const score = new NativeCallback(() => {
  event("score:" + hex32(current.score));
  return current.score;
}, "uint", ["pointer"], "mscdecl");
const classCode = new NativeCallback(unit => {
  event("actor-class-code:" + hex8(unit) + ":" + hex32(current.actor_class));
  return current.actor_class;
}, "uint", ["uint"], "mscdecl");
const setBits = new NativeCallback((record, bits) => {
  event("set-bits:" + hex8(unitIndex(record)) + ":" + hex32(bits));
}, "void", ["pointer", "uint"], "mscdecl");
const incrementFrame = new NativeCallback(() => { event("increment-frame"); },
    "void", [], "mscdecl");
const deadline = new NativeCallback((_timing, amount) => {
  event("deadline:" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const wait = new NativeCallback(() => { event("wait"); }, "void", [], "mscdecl");
const retain = new NativeCallback(() => { event("retain"); },
    "void", [], "mscdecl");
const release = new NativeCallback(() => { event("release"); },
    "void", [], "mscdecl");
const lookup = new NativeCallback((container, offset, first, count) => {
  const name = u32(container) === 0x4ae4c8 ? "image" : "sprite";
  event("lookup:" + name + ":" + hex32(offset) + ":" + hex32(first) + ":" +
        hex32(count));
  return ptr("0x61000000").add(offset >>> 0);
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, pixels) => {
  event("capture:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + imageId(pixels));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const mapBitmap = new NativeCallback(
    (x, y, width, height, pixels, state) => {
      event("map-bitmap:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
            ":" + hex32(height) + ":" + imageId(pixels) + ":" +
            hex32(state));
    }, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const tile = new NativeCallback((x, y) => {
  event("tile:" + hex32(x) + ":" + hex32(y));
}, "void", ["int", "int"], "mscdecl");
const mapUnit = new NativeCallback((x, y, unit) => {
  event("map-unit:" + hex32(x) + ":" + hex32(y) + ":" + hex8(unit));
}, "void", ["int", "int", "uint"], "mscdecl");
const render = new NativeCallback((x, y, width, height, unit, pixels) => {
  event("render:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex8(unit) + ":" + pixelId(pixels));
}, "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");
const sound = new NativeCallback((_state, id, restart) => {
  event("sound:" + hex32(id) + ":" + hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");
const copy = new NativeCallback((source, destination, bytes) => {
  scratch = u32(destination);
  event("copy:" + imageId(source) + ":" + hex32(bytes));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const tint = new NativeCallback((pixels, width, height, amount) => {
  event("tint:" + pixelId(pixels) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex8(amount));
}, "void", ["pointer", "int", "int", "uint8"], "mscdecl");
const adjust = new NativeCallback(
    (pixels, width, height, blue, green, red) => {
      event("adjust:" + pixelId(pixels) + ":" + hex32(width) + ":" +
            hex32(height) + ":" + hex8(blue) + ":" + hex8(green) + ":" +
            hex8(red));
    }, "void", ["pointer", "int", "int", "uint8", "uint8", "uint8"],
    "mscdecl");
const select = new NativeCallback((unit, mode) => {
  event("select:" + hex8(unit) + ":" + hex8(mode));
}, "void", ["uint8", "uint8"], "mscdecl");
const label = new NativeCallback((unit, value, color, shadow) => {
  event("label:" + hex8(unit) + ":" + hex32(value) + ":" + hex8(color) + ":" +
        hex8(shadow));
}, "void", ["uint", "uint", "uint8", "uint8"], "mscdecl");
const preview = new NativeCallback((_receiver, operation) => {
  event("preview:" + hex32(operation));
}, "void", ["pointer", "uint"], "mscdecl");

install(0x4400e1, actorDefaultSet, 0);
install(0x4400a2, actorClass24, 0);
install(0x403360, coordinates, 0);
install(0x451a93, cameraX, 0);
install(0x451aa4, cameraY, 0);
install(0x472c90, actionValue, 0);
Interceptor.replace(address(0x47fa9e), subtract);
install(0x45f670, unitClass, 0);
install(0x40721b, score, 0);
Interceptor.replace(address(0x43e515), classCode);
install(0x442718, setBits, 1);
Interceptor.replace(address(0x406730), incrementFrame);
install(0x403340, deadline, 1);
Interceptor.replace(address(0x42c4e0), wait);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
install(0x47fa40, lookup, 3);
Interceptor.replace(address(0x4519e6), capture);
Interceptor.replace(address(0x451913), mapBitmap);
Interceptor.replace(address(0x4036f9), tile);
Interceptor.replace(address(0x43eb1f), mapUnit);
Interceptor.replace(address(0x45137c), render);
install(0x47467a, sound, 2);
Interceptor.replace(address(0x47fcfd), copy);
Interceptor.replace(address(0x4303c0), tint);
Interceptor.replace(address(0x43053e), adjust);
Interceptor.replace(address(0x435829), select);
Interceptor.replace(address(0x44faf1), label);
install(0x404186, preview, 1);
Interceptor.flush();

const animate = new NativeFunction(
    address(0x4044e9), "void", ["pointer"], "thiscall");
keepAlive.push(animate);

function run(vector) {
  current = vector;
  events = "";
  scratch = null;
  const receiver = Memory.alloc(0x620);
  receiver.writeByteArray(new Array(0x620).fill(0xa5));
  receiver.writeU8(vector.actor & 0xff);
  receiver.add(1).writeU8(vector.selected & 0xff);
  receiver.add(0x0c).writePointer(ptr("0x004a1000"));
  receiver.add(0x84).writeU32(vector.slot84);
  receiver.add(0x254).writeU32(vector.slot254);
  receiver.add(0x604).writeU32(vector.flag604);
  receiver.add(0x60c).writeU32(vector.offset_x);
  receiver.add(0x610).writeU32(vector.offset_y);
  animate(receiver);
  return `name=${vector.name} events=${events}`;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
