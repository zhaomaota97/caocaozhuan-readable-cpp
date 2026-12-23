const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function hexBytes(bytes) {
  return Array.from(bytes, value => value.toString(16).padStart(2, '0'))
      .join('').toUpperCase();
}
function cstringHex(pointer) {
  const bytes = [];
  for (let index = 0; index < 32; ++index) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    bytes.push(value);
  }
  bytes.push(0);
  return hexBytes(bytes);
}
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

const constructResource = new NativeCallback(() => {
  trace += 'construct-resource;';
}, 'void', [], 'mscdecl');
const initializeAudio = new NativeCallback(holder => {
  holder.writeU32(0);
  trace += 'initialize-audio;';
}, 'void', ['pointer'], 'mscdecl');
const destroyAudio = new NativeCallback(holder => {
  holder.writeU32(0);
  trace += 'destroy-audio;';
}, 'void', ['pointer'], 'mscdecl');
const destroyResource = new NativeCallback(holder => {
  holder.writeU32(0);
  trace += 'destroy-resource;';
}, 'void', ['pointer'], 'mscdecl');
const stopSound = new NativeCallback(() => {
  trace += 'stop-sound;';
}, 'void', [], 'mscdecl');
const stopCd = new NativeCallback(() => {
  trace += 'stop-cd;';
  return 0;
}, 'uint', [], 'mscdecl');
const selectTrack = new NativeCallback((_receiver, track) => {
  trace += 'track:' + hex32(track) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const sortRecords = new NativeCallback(() => {
  trace += 'sort;';
}, 'void', [], 'mscdecl');
const loadPalette = new NativeCallback((index, mode) => {
  trace += 'palette:' + hex32(index) + ':' + hex32(mode) + ';';
}, 'void', ['uint', 'uint'], 'mscdecl');
const refreshSurface = new NativeCallback(() => {
  trace += 'refresh;';
}, 'void', [], 'mscdecl');
const animatePalette = new NativeCallback(() => {
  trace += 'animate;';
}, 'void', [], 'mscdecl');
const openResource = new NativeCallback((resource, path) => {
  const opened = current.open_ok !== 0;
  const handle = opened ? 0x22222222 : 0;
  resource.writeU32(handle);
  trace += 'open:' + cstringHex(path) + ':' + hex32(handle) + ';';
  return opened ? 1 : 0;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const container = new NativeCallback((_receiver, offset, first, count) => {
  const value = (0x01000000 + u32(offset)) >>> 0;
  trace += 'container:' + hex32(offset) + ':' + hex32(first) + ':' +
      hex32(count) + ':' + hex32(value) + ';';
  return value;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const decodeResource = new NativeCallback((resource, index, output) => {
  trace += 'decode:' + hex32(resource.readU32()) + ':' + hex32(index) +
      ':' + hex32((u32(output) - 0x01000000) >>> 0) + ';';
  return 0;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const closeOwned = new NativeCallback(resource => {
  trace += 'release:' + hex32(resource.readU32()) + ';';
  resource.writeU32(0);
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const selectSurface = new NativeCallback(index => {
  trace += 'surface:' + hex32(index) + ';';
}, 'void', ['uint'], 'mscdecl');
const configurePrimary = new NativeCallback((state, color, tailColor) => {
  trace += 'configure:' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tailColor) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const renderTitle = new NativeCallback(() => {
  trace += 'title;';
}, 'void', [], 'mscdecl');
const setDeadline = new NativeCallback((_receiver, amount) => {
  trace += 'deadline:' + hex32(amount) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitForDeadline = new NativeCallback(() => {
  trace += 'wait;';
}, 'void', [], 'mscdecl');
const renderLogoText = new NativeCallback(() => {
  trace += 'text;';
}, 'void', [], 'mscdecl');
const renderLogoPage = new NativeCallback(page => {
  trace += 'page:' + hex32(page) + ';';
}, 'void', ['uint'], 'mscdecl');
const renderCredits = new NativeCallback(() => {
  trace += 'credits;';
}, 'void', [], 'mscdecl');
const renderLogoFrame = new NativeCallback(page => {
  trace += 'frame:' + hex32(page & 0xff) + ';';
}, 'void', ['uint'], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  trace += 'retain;';
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  trace += 'release-frame;';
}, 'void', [], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'bitmap:' + hex32(x | 0) + ':' + hex32(y | 0) + ':' +
      hex32(width) + ':' + hex32(height | 0) + ':' +
      hex32((u32(bitmap) - 0x01000000) >>> 0) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const restorePalette = new NativeCallback(() => {
  trace += 'restore;';
}, 'void', [], 'mscdecl');
const runCursorHold = new NativeCallback(amount => {
  trace += 'cursor:' + hex32(amount) + ';';
}, 'void', ['uint'], 'mscdecl');

keepAlive.push(
    constructResource, initializeAudio, destroyAudio, destroyResource,
    stopSound, stopCd, selectTrack, sortRecords, loadPalette,
    refreshSurface, animatePalette, openResource, container, decodeResource,
    closeOwned, selectSurface, configurePrimary, renderTitle, setDeadline,
    waitForDeadline, renderLogoText, renderLogoPage, renderCredits,
    renderLogoFrame, retainFrame, releaseFrame, drawBitmap, restorePalette,
    runCursorHold);

install(0x004032b0, constructResource, 0, true);
install(0x00403320, initializeAudio, 0, true);
install(0x00418f49, destroyAudio, 0, true);
install(0x004032d0, destroyResource, 0, true);
install(0x00474652, stopSound, 0, true);
install(0x00474619, stopCd, 0, true);
install(0x004745fe, selectTrack, 1, true);
install(0x004326ac, sortRecords, 0, false);
install(0x0041e050, loadPalette, 2, false);
install(0x0041e68f, refreshSurface, 0, false);
install(0x0041e222, animatePalette, 0, false);
install(0x0041fb35, openResource, 1, true);
install(0x0047fa40, container, 3, true);
install(0x0041fc89, decodeResource, 2, true);
install(0x004192c5, closeOwned, 0, true);
install(0x0047cae3, selectSurface, 1, false);
install(0x0047d1f1, configurePrimary, 3, false);
install(0x00432385, renderTitle, 0, false);
install(0x00403340, setDeadline, 1, true);
install(0x0042c4e0, waitForDeadline, 0, false);
install(0x00431504, renderLogoText, 0, false);
install(0x00431e13, renderLogoPage, 1, false);
install(0x00432546, renderCredits, 0, false);
install(0x00431a3e, renderLogoFrame, 1, false);
install(0x0041e5db, retainFrame, 0, false);
install(0x0041e5f6, releaseFrame, 0, false);
install(0x0047e09b, drawBitmap, 5, false);
install(0x0041e405, restorePalette, 0, false);
install(0x0042c646, runCursorHold, 1, false);
Interceptor.flush();

const initializeLayout = new NativeFunction(
    address(0x00431290), 'void', ['uint'], 'mscdecl');
keepAlive.push(initializeLayout);

function run(vector) {
  current = vector;
  trace = '';
  initializeLayout(vector.page >>> 0);
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
