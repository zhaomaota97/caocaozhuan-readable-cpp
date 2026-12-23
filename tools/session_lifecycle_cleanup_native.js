const vectors = __VECTORS__;
const showWindowIat = __SHOW_WINDOW_IAT__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let trace = "";
let queryIndex = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function pointerHex(pointer) {
  return hex32(pointer.toUInt32());
}

function event(text) {
  trace += text;
}

function replaceFunction(rva, replacement) {
  Interceptor.replace(address(rva), replacement);
}

const readSavedMode = new NativeCallback(() => {
  const value = address(0x497738).readU32();
  event("read-mode=" + hex32(value) + ";");
  return value >>> 0;
}, "uint", [], "stdcall");

const writeSavedMode = new NativeCallback(value => {
  address(0x497738).writeU32(value >>> 0);
  event("write-mode=" + hex32(value) + ";");
}, "void", ["uint"], "stdcall");

const clearDismissedFlag = new NativeCallback(() => {
  address(0x4aab94).writeU8(0);
  event("clear-flag;");
}, "void", [], "stdcall");

function stateCallback(name, prefix) {
  return new NativeCallback(state => {
    event(name + "=self;");
    if (prefix) state.add(1).writeU8(current.initialized_state_byte & 0xff);
  }, "void", ["pointer"], "thiscall");
}

const resumeSession = stateCallback("resume", true);
const resetSession = stateCallback("reset", true);

const enableMapOverlay = new NativeCallback(() => {
  event("overlay=self;");
}, "void", ["pointer"], "thiscall");

const initializeMapWindow = new NativeCallback(() => {
  event("map-window=self;");
}, "void", ["pointer"], "thiscall");

const queryPendingWork = new NativeCallback(state => {
  const value = (current.drain_pattern >>> (queryIndex & 31)) & 1;
  event("query=" + hex32(queryIndex) + ":" + hex32(value) + ":" +
        pointerHex(state) + ";");
  queryIndex += 1;
  return value >>> 0;
}, "uint", ["pointer"], "thiscall");

const serviceSequence = new NativeCallback((state, selector) => {
  event("sequence=" + pointerHex(state) + ":" + hex32(selector) + ";");
  return 0;
}, "int", ["pointer", "uint"], "thiscall");

const pumpMessage = new NativeCallback(() => {
  event("pump;");
}, "void", [], "mscdecl");

const loadWeather = new NativeCallback(() => {
  event("weather=self;");
}, "void", ["pointer"], "thiscall");

const drawOverlay = new NativeCallback(() => {
  event("draw=self;");
}, "void", ["pointer"], "thiscall");

const forwardReceiverPair = new NativeCallback(state => {
  const bytes = new Uint8Array(state.readByteArray(4));
  event("forward=" + hex32(bytes[2]) + ":" + hex32(bytes[3]) + ";");
}, "void", ["pointer"], "thiscall");

const renderNotice = new NativeCallback(() => {
  event("notice=self;");
}, "void", ["pointer"], "thiscall");

const activateTitleContent = new NativeCallback((state, selector) => {
  event("activate=" + pointerHex(state) + ":" + hex32(selector) + ";");
  return 0;
}, "uint", ["pointer", "uint"], "thiscall");

const readStatusWord = new NativeCallback(state => {
  event("status=" + pointerHex(state) + ";");
  return current.status_word & 0xffff;
}, "uint16", ["pointer"], "thiscall");

const initializeMapRender = new NativeCallback(() => {
  event("render=self;");
}, "void", ["pointer"], "thiscall");

const fixedWindow = new NativeCallback(() => {
  const value = address(0x4b5fd8).readU32();
  event("window-read=" + hex32(value) + ";");
  return ptr(value >>> 0);
}, "pointer", [], "stdcall");

const showWindow = new NativeCallback((window, command) => {
  event("show=" + pointerHex(window) + ":" + hex32(command) + ";");
  return 1;
}, "int", ["pointer", "int"], "stdcall");

const refreshMapViewport = new NativeCallback(() => {
  event("viewport=self;");
}, "void", ["pointer"], "thiscall");

const finishCleanup = new NativeCallback((state, savedMode) => {
  event("finish=" + hex32(savedMode) + ";");
  state.add(1).writeU8(current.final_state_byte & 0xff);
  return current.final_state_byte & 0xff;
}, "uchar", ["pointer", "uint"], "thiscall");

keepAlive.push(readSavedMode, writeSavedMode, clearDismissedFlag,
               resumeSession, resetSession, enableMapOverlay,
               initializeMapWindow, queryPendingWork, serviceSequence,
               pumpMessage, loadWeather, drawOverlay, forwardReceiverPair,
               renderNotice, activateTitleContent, readStatusWord,
               initializeMapRender, fixedWindow, showWindow,
               refreshMapViewport, finishCleanup);

replaceFunction(0x44d092, resumeSession);
replaceFunction(0x44d427, resetSession);
replaceFunction(0x44a3f6, enableMapOverlay);
replaceFunction(0x44a971, initializeMapWindow);
replaceFunction(0x44f7b0, queryPendingWork);
replaceFunction(0x4180c1, serviceSequence);
replaceFunction(0x47eac4, pumpMessage);
replaceFunction(0x449ef0, loadWeather);
replaceFunction(0x44a2fc, drawOverlay);
replaceFunction(0x449eca, forwardReceiverPair);
replaceFunction(0x449ea4, renderNotice);
replaceFunction(0x476176, activateTitleContent);
replaceFunction(0x42a910, readStatusWord);
replaceFunction(0x44a88a, initializeMapRender);
replaceFunction(0x44a6db, refreshMapViewport);
replaceFunction(0x44eec5, finishCleanup);

moduleBase.add(showWindowIat).writePointer(showWindow);
Interceptor.flush();

const cleanup = new NativeFunction(
    address(0x44f053), "uchar", ["pointer"], "thiscall");
keepAlive.push(cleanup);

function stateMemory() {
  const memory = new Uint8Array(current.state.readByteArray(4));
  const viewport = new Uint8Array(current.state.add(0x51c).readByteArray(4));
  const first = Array.from(memory,
      value => value.toString(16).padStart(2, "0")).join("");
  const second = Array.from(viewport,
      value => value.toString(16).padStart(2, "0")).join("");
  return first + ":51c=" + second;
}

function snapshot(vector) {
  current = vector;
  trace = "";
  queryIndex = 0;
  current.state = Memory.alloc(0x520);
  const memory = new Uint8Array(0x520);
  memory[0] = vector.state_seed & 0xff;
  memory[1] = vector.state_byte & 0xff;
  memory[2] = vector.state_second & 0xff;
  memory[3] = vector.state_third & 0xff;
  memory[0x51c] = vector.viewport_initial & 0xff;
  memory[0x51d] = (vector.viewport_initial >>> 8) & 0xff;
  memory[0x51e] = (vector.viewport_initial >>> 16) & 0xff;
  memory[0x51f] = (vector.viewport_initial >>> 24) & 0xff;
  current.state.writeByteArray(memory);
  address(0x497738).writeU32(vector.saved_mode >>> 0);
  address(0x4aab94).writeU8(vector.dismissed_initial & 0xff);
  address(0x4b0770).writeU16(vector.status_word & 0xffff);
  address(0x4b5fd8).writePointer(ptr(vector.fixed_window >>> 0));

  const result = cleanup(current.state) & 0xff;
  const savedMode = address(0x497738).readU32();
  const dismissedFlag = address(0x4aab94).readU8();
  return vector.case + "|result=" + hex32(result) + ";globals=" +
      hex32(savedMode) + ":" + hex32(dismissedFlag) + ";memory=" +
      stateMemory() + ";trace=" + trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + " vector=" +
        (current && current.case) + " events=" + trace});
}
