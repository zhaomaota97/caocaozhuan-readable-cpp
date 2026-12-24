const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex16(value) { return (u32(value) & 0xffff).toString(16).padStart(4, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function original(value) {
  return (u32(value) - u32(moduleBase) + 0x400000) >>> 0;
}
function tag(value) {
  if (value !== null && !value.equals(current.state)) return hex32(original(value));
  return "object";
}
function event(text) { events += text + ";"; }
function sequenceValue(values, index) {
  return index < values.length ? values[index] : values[values.length - 1];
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
  keepAlive.push(stub, callback);
  return stub;
}
function installThis(va, callback, count) {
  Interceptor.replace(address(va),
      makeThiscallCallbackWrapper(callback, count));
}

const method = new NativeCallback(object => {
  event("method:" + tag(object));
}, "void", ["pointer"], "mscdecl");
const sceneFrame = new NativeCallback(object => {
  event("scene-frame:" + hex32(original(object)) + ":" +
        hex8(current.scene_frame));
  return current.scene_frame;
}, "uint", ["pointer"], "mscdecl");
const advanceFrame = new NativeCallback(object => {
  event("advance-frame:" + hex32(original(object)));
}, "void", ["pointer"], "mscdecl");
const selectAction = new NativeCallback((object, action, mode) => {
  event("select:" + hex32(original(object)) + ":" + hex8(action) + ":" +
        hex32(mode));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const indicator = new NativeCallback((kind, action) => {
  event("indicator:" + hex8(kind) + ":" + hex8(action));
}, "void", ["uint", "uint"], "mscdecl");
const actionMetric = new NativeCallback(object => {
  const value = sequenceValue(current.metrics, current.metricIndex);
  current.metricIndex += 1;
  event("metric:" + hex32(original(object)) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const clearStatus = new NativeCallback((object, value) => {
  event("clear:" + hex32(original(object)) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const acquireHandle = new NativeCallback((object, first, second, kind) => {
  event("image-handle:" + hex32(original(object)) + ":" + hex32(first) + ":" +
        hex32(second) + ":" + hex32(kind));
  return 0x13579bdf;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const loadImage = new NativeCallback((object, resource, index, handle, limit) => {
  event("image-load:" + hex32(original(object)) + ":" +
        resource.readUtf8String() + ":" + hex8(index) + ":" + hex32(handle) +
        ":" + hex32(limit));
}, "void", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
const imageAvailable = new NativeCallback((object, action) => {
  const value = current.image_visible >>> 0;
  event("image-available:" + hex32(original(object)) + ":" + hex8(action) + ":" +
        hex32(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");
const renderImage = new NativeCallback((object, contextValue, finalize) => {
  event("image-render:" + hex32(original(object)) + ":" + hex32(contextValue) +
        ":" + hex32(finalize));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const finalizeImage = new NativeCallback(object => {
  event("image-finalize:" + hex32(original(object)));
}, "void", ["pointer"], "mscdecl");
const coordinates = new NativeCallback(record => {
  current.coordinateMemory.writeU16(current.coordinate);
  event("coordinates:" + hex32(original(record)));
  return current.coordinateMemory;
}, "pointer", ["pointer"], "mscdecl");
const tileOrigin = new NativeCallback(input => {
  event("tile-origin:" + hex16(input) + ":" + current.tile_hex);
  return uint64("0x" + current.tile_hex);
}, "uint64", ["uint"], "mscdecl");
const cameraCoordinate = new NativeCallback((output, input) => {
  event("camera-coordinate:" + hex16(input) + ":" + hex16(current.relative));
  output.writeU16(current.relative);
}, "void", ["pointer", "uint"], "mscdecl");
const noArg = new NativeCallback(() => { event("no-arg"); },
                                 "void", [], "mscdecl");
const drawTile = new NativeCallback((x, y) => {
  event("draw-tile:" + hex8(x) + ":" + hex8(y));
}, "void", ["uint", "uint"], "mscdecl");
const drawUnit = new NativeCallback((low, high, action) => {
  event("draw-unit:" + hex32(low) + ":" + hex32(high) + ":" + hex8(action));
}, "void", ["uint", "uint", "uint"], "mscdecl");
const deadline = new NativeCallback((object, value) => {
  event("deadline:" + hex32(original(object)) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const drawCard = new NativeCallback((unit, mode, attack, movement,
                                     fifth, sixth, score, restore) => {
  event("card:" + hex8(unit) + ":" + hex8(mode) + ":" + hex32(attack) + ":" +
        hex32(movement) + ":" + hex32(fifth) + ":" + hex32(sixth) + ":" +
        hex32(score) + ":" + hex32(restore));
}, "void", ["uint", "uint", "int", "int", "uint", "uint", "uint", "int"],
   "mscdecl");
const capAttack = new NativeCallback((object, value) => {
  event("cap-attack:" + hex32(original(object)) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const movement = new NativeCallback(object => {
  const value = sequenceValue(current.movements, current.movementIndex);
  current.movementIndex += 1;
  event("movement:" + hex32(original(object)) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const capMove = new NativeCallback((object, value) => {
  event("cap-move:" + hex32(original(object)) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const actionClass = new NativeCallback(object => {
  const value = sequenceValue(current.classes, current.classIndex);
  current.classIndex += 1;
  event("class:" + hex32(original(object)) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const marker = new NativeCallback((object, markerId) => {
  const value = current.marker >>> 0;
  event("marker:" + hex32(original(object)) + ":" + hex8(markerId) + ":" +
        hex32(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");
const byte5Zero = new NativeCallback(object => {
  const value = current.byte_5_zero >>> 0;
  event("byte5-zero:" + hex32(original(object)) + ":" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");
const binding = new NativeCallback((object, value) => {
  event("binding:" + hex32(original(object)) + ":" + hex32(value) + ":" +
        hex8(current.binding));
  return current.binding;
}, "uint8", ["pointer", "uint"], "mscdecl");
const sound = new NativeCallback((object, soundId, action, zero, restart) => {
  event("sound:" + hex32(original(object)) + ":" + hex8(soundId) + ":" +
        hex8(action) + ":" + hex32(zero) + ":" + hex32(restart));
  return 1;
}, "uint", ["pointer", "uint", "uint", "int", "int"], "mscdecl");
const score = new NativeCallback((object, mode, value) => {
  event("score:" + hex32(original(object)) + ":" + hex32(mode) + ":" +
        hex32(value));
}, "void", ["pointer", "uint", "int"], "mscdecl");
const toggle = new NativeCallback(action => {
  event("toggle:" + hex32(action));
}, "void", ["uint"], "mscdecl");

keepAlive.push(method, sceneFrame, advanceFrame, selectAction, indicator,
               actionMetric, clearStatus, acquireHandle, loadImage,
               imageAvailable, renderImage, finalizeImage, coordinates,
               tileOrigin, cameraCoordinate, noArg, drawTile, drawUnit,
               deadline, drawCard, capAttack, movement, capMove, actionClass,
               marker, byte5Zero, binding, sound, score, toggle);

installThis(0x425452, method, 0);
installThis(0x41c2d0, sceneFrame, 0);
installThis(0x406730, advanceFrame, 0);
installThis(0x453b13, method, 0);
installThis(0x454f10, selectAction, 2);
Interceptor.replace(address(0x420cb2), indicator);
Interceptor.replace(address(0x420e25), indicator);
installThis(0x472c90, actionMetric, 0);
installThis(0x406690, clearStatus, 1);
installThis(0x47fa40, acquireHandle, 3);
installThis(0x4014f8, loadImage, 4);
installThis(0x401e3c, imageAvailable, 1);
installThis(0x401e5c, renderImage, 2);
installThis(0x4016ab, finalizeImage, 0);
installThis(0x403360, coordinates, 0);
Interceptor.replace(address(0x44fa7e), tileOrigin);
Interceptor.replace(address(0x44fa1f), cameraCoordinate);
Interceptor.replace(address(0x41e5db), noArg);
Interceptor.replace(address(0x4036f9), drawTile);
Interceptor.replace(address(0x43eb1f), drawUnit);
Interceptor.replace(address(0x41e5f6), noArg);
installThis(0x403340, deadline, 1);
Interceptor.replace(address(0x42c4e0), noArg);
Interceptor.replace(address(0x450984), drawCard);
installThis(0x43f6cd, capAttack, 1);
installThis(0x472840, movement, 0);
installThis(0x43f70e, capMove, 1);
installThis(0x45f670, actionClass, 0);
installThis(0x407a09, marker, 1);
installThis(0x43ff54, byte5Zero, 0);
installThis(0x40db3e, binding, 1);
installThis(0x41dc43, sound, 4);
installThis(0x4082d6, score, 2);
Interceptor.replace(address(0x479a01), toggle);
Interceptor.flush();

const prepare = new NativeFunction(
    address(0x4224a8), "void", ["pointer"], "thiscall");
keepAlive.push(prepare);

function run(vector) {
  const state = Memory.alloc(0x4b0);
  state.writeByteArray(new Uint8Array(0x4b0).fill(0xa5));
  state.writeU8(vector.action_class);
  state.add(1).writeU8(vector.source);
  state.add(0x2ca).writeU8(vector.restore_source_byte);
  for (let index = 0; index < 0x74; index += 1) state.add(0x0d + index).writeU8(0xff);
  for (let index = 0; index < 3; index += 1) {
    state.add(0x0d + index).writeU8(vector.slots[index]);
    state.add(0x255 + index).writeU8(vector.selectors[index]);
    state.add(0x84 + index * 4).writeU32(vector.attacks[index]);
    state.add(0x88 + index * 4).writeU32(vector.heights[index]);
    state.add(0x2d8 + index * 4).writeU32(vector.scores[index]);
  }
  current = {
    state,
    scene_frame: vector.scene_frame,
    metrics: vector.metrics,
    movements: vector.movements,
    classes: vector.classes,
    marker: vector.marker,
    byte_5_zero: vector.byte_5_zero,
    binding: vector.binding,
    image_visible: vector.image_visible,
    coordinate: vector.coordinate,
    coordinateMemory: Memory.alloc(2),
    tile_hex: vector.tile_hex,
    relative: vector.relative,
    metricIndex: 0,
    movementIndex: 0,
    classIndex: 0,
  };
  events = "";
  prepare(state);
  return "name=" + vector.name + " events=" + events + "state:c=" +
      hex8(state.add(0x0c).readU8());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "|" + events});
}
