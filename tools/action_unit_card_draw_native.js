const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const packedStorage = Memory.alloc(2);
let current = null;
let events = "";
let blankCalls = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex(value, width) {
  return u32(value).toString(16).padStart(width, "0");
}
function hex8(value) { return hex(u32(value) & 0xff, 2); }
function hex16(value) { return hex(value, 4); }
function hex32(value) { return hex(value, 8); }
function event(text) { events += text + ";"; }
function unitIndex(record) {
  return (u32(record) - 0x4b2c50) / 0x24;
}
function actionIndex(record) {
  return (u32(record) - 0x4a1b68) / 0x48;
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

function makeEntryWrapper(callback, stackArgumentCount) {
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
function installEntry(va, callback, stackArgumentCount) {
  Interceptor.replace(address(va),
      makeEntryWrapper(callback, stackArgumentCount));
}

muteNativeAudioImports();

const blank = new NativeCallback((record) => {
  const value = blankCalls++ === 0 ? current.blank_first : current.blank_second;
  event("blank:" + hex8(unitIndex(record)) + ":" + hex8(value));
  return value & 0xff;
}, "uint", ["pointer"], "mscdecl");
const recordClass = new NativeCallback(() => {
  event("class:" + hex32(current.class_id));
  return current.class_id >>> 0;
}, "uint", [], "mscdecl");
const coordinates = new NativeCallback(() => {
  packedStorage.writeU16(current.packed);
  event("coords:" + hex16(current.packed));
  return packedStorage;
}, "pointer", [], "mscdecl");
const clampCoordinates = new NativeCallback(
    (output, packed, width, height, selection) => {
      event("clamp:" + hex16(u32(packed)) + ":" + hex32(width) + ":" +
            hex8(height) + ":" + hex8(selection));
      output.writeU8(current.clamped_x);
      output.add(1).writeU8(current.clamped_y);
      event("clamped:" + hex8(current.clamped_x) + ":" +
            hex8(current.clamped_y));
      return output;
    }, "pointer", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const cameraX = new NativeCallback(() => {
  event("camera-x:" + hex32(current.camera_x));
  return current.camera_x >>> 0;
}, "uint", [], "mscdecl");
const cameraY = new NativeCallback(() => {
  event("camera-y:" + hex32(current.camera_y));
  return current.camera_y >>> 0;
}, "uint", [], "mscdecl");
const attackValue = new NativeCallback(() => {
  event("attack-value:" + hex32(current.attack_base));
  return current.attack_base >>> 0;
}, "uint", [], "mscdecl");
const movementValue = new NativeCallback(() => {
  event("movement-value:" + hex32(current.movement_base));
  return current.movement_base >>> 0;
}, "uint", [], "mscdecl");
const recordState = new NativeCallback(() => {
  event("state:" + hex8(current.state));
  return current.state & 0xff;
}, "uint8", [], "mscdecl");

const setTextState = new NativeCallback((_object, value) => {
  event("text-state:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const setShadow = new NativeCallback((_object, value) => {
  event("shadow:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const setTail = new NativeCallback((_object, value) => {
  event("tail:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const setColor = new NativeCallback((_object, value) => {
  event("color:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const setShadowIndex = new NativeCallback((_object, value) => {
  event("shadow-index:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const moveText = new NativeCallback((_object, x, y) => {
  event("move:" + hex32(x) + ":" + hex32(y));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const actionName = new NativeCallback(() => {
  event("name");
  return ptr("0x620000");
}, "pointer", [], "mscdecl");
const actionByte2c = new NativeCallback(() => {
  event("action-byte-2c:" + hex8(current.action_byte_2c));
  return current.action_byte_2c & 0xff;
}, "uint8", [], "mscdecl");
const actionClass = new NativeCallback((record) => {
  event("action-class:" + hex8(unitIndex(record)) + ":" +
        hex8(current.action_class));
  return current.action_class & 0xff;
}, "uint8", ["pointer"], "mscdecl");
const classText = new NativeCallback((index) => {
  event("class-text:" + hex32(index));
  return ptr("0x630000").add((index & 0xff) * 4);
}, "pointer", ["uint"], "mscdecl");
const drawText = new NativeCallback((_object, format, value) => {
  event("text:" + hex32(format) + ":" + hex32(value));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const retain = new NativeCallback(() => { event("retain"); },
    "void", [], "mscdecl");
const release = new NativeCallback(() => { event("release"); },
    "void", [], "mscdecl");
const deadline = new NativeCallback((_state, amount) => {
  event("deadline:" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const wait = new NativeCallback(() => { event("wait"); },
    "void", [], "mscdecl");

const mapRegion = new NativeCallback((_map, x, y, width, height) => {
  event("region:" + hex8(x) + ":" + hex8(y) + ":" +
        hex32(width) + ":" + hex32(height));
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const storeMap = new NativeCallback((_map, value) => {
  event("store:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const mapCursor = new NativeCallback((_map, coordinatesPtr) => {
  event("cursor:" + hex16(coordinatesPtr.readU16()));
}, "void", ["pointer", "pointer"], "mscdecl");
const prepareMap = new NativeCallback(() => { event("prepare-map"); },
    "void", [], "mscdecl");
const refreshMap = new NativeCallback(() => { event("refresh-map"); },
    "void", [], "mscdecl");
const lookup = new NativeCallback((container, offset, first, count) => {
  const name = u32(container) === 0x4aeb50 ? "bitmap" : "image";
  event("lookup:" + name + ":" + hex32(offset) + ":" + hex32(first) + ":" +
        hex32(count));
  return ptr("0x61000000").add(offset >>> 0);
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  event("capture:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex32(u32(bitmap) - 0x61000000));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event("bitmap:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex32(u32(bitmap) - 0x61000000));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const drawMapBitmap = new NativeCallback(
    (x, y, width, height, bitmap, surfaceState) => {
      event("map-bitmap:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
            ":" + hex32(height) + ":" +
            hex32(u32(bitmap) - 0x61000000) + ":" + hex32(surfaceState));
    }, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");

const gauge = new NativeCallback((mode, x, y, action, value) => {
  event("gauge:" + hex32(mode) + ":" + hex32(x) + ":" + hex32(y) + ":" +
        hex8(actionIndex(action)) + ":" + hex32(value));
}, "void", ["uint", "uint", "int", "pointer", "uint"], "mscdecl");
const special = new NativeCallback(
    (unit, mode, attack, movement, secondary, first, second, delayed) => {
      event("special:" + hex8(unit) + ":" + hex8(mode) + ":" +
            hex32(attack) + ":" + hex32(movement) + ":" + hex32(secondary) +
            ":" + hex32(first) + ":" + hex32(second) + ":" +
            hex32(delayed));
    }, "void",
    ["uint", "uint", "int", "int", "uint", "uint", "uint", "int"],
    "mscdecl");

installEntry(0x43ff54, blank, 0);
install(0x45f670, recordClass, 0);
install(0x403360, coordinates, 0);
Interceptor.replace(address(0x44fc4b), clampCoordinates);
install(0x451a4f, cameraX, 0);
install(0x451a60, cameraY, 0);
install(0x472c90, attackValue, 0);
install(0x472840, movementValue, 0);
install(0x43fc1a, recordState, 0);
install(0x40ed36, setTextState, 1);
install(0x40ed0a, setShadow, 1);
install(0x40ecbc, setTail, 1);
install(0x40ec84, setColor, 1);
install(0x40ecf4, setShadowIndex, 1);
install(0x40ebd7, moveText, 2);
install(0x4430e0, actionName, 0);
install(0x4065d0, actionByte2c, 0);
installEntry(0x41df70, actionClass, 0);
Interceptor.replace(address(0x40faa0), drawText);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
install(0x403340, deadline, 1);
Interceptor.replace(address(0x42c4e0), wait);
install(0x453c17, mapRegion, 4);
install(0x453e81, storeMap, 1);
install(0x4544d3, mapCursor, 1);
install(0x45461c, prepareMap, 0);
install(0x453e32, refreshMap, 0);
install(0x47fa40, lookup, 3);
Interceptor.replace(address(0x47e251), capture);
Interceptor.replace(address(0x47e09b), drawBitmap);
Interceptor.replace(address(0x451913), drawMapBitmap);
Interceptor.replace(address(0x45119f), gauge);
Interceptor.replace(address(0x450036), special);
Interceptor.flush();

const run = new NativeFunction(address(0x450984), "void",
    ["uint", "uint", "int", "int", "uint", "uint", "uint", "int"], "mscdecl");
keepAlive.push(run);

function snapshot(vector) {
  current = vector;
  events = "";
  blankCalls = 0;
  packedStorage.writeU16(0);
  address(0x48bea8).add((vector.action_class & 0xff) * 4)
      .writePointer(ptr("0x630000"));
  run(vector.unit, vector.mode, vector.attack_delta, vector.movement_delta,
      vector.secondary_delta, vector.first_extra, vector.second_extra,
      vector.delayed);
  return `name=${vector.name} events=${events}`;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
