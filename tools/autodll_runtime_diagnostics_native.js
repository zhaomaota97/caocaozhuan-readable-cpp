'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
Memory.protect(base.add(0x7000), 0x2000, 'rwx');

const state = {
  trace: '',
  results: '',
  message: '',
  pathCase: '',
  messageResult: 0,
  writeResult: 0,
  infoResult: 0,
  infoFlags: 0,
  stationResult: 0,
  activeResult: 0,
  popupResult: 0,
  unhandledResult: 0,
  thread: null,
  records: null,
  rangeFirst: 0,
  rangeCount: 0,
};

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function ptr32(pointer) {
  return pointer.isNull() ? 0 : pointer.toUInt32();
}

function readText(pointer) {
  return pointer.isNull() ? '' : pointer.readUtf8String();
}

function hexBytes(text) {
  let result = '';
  for (let index = 0; index < text.length; index += 1) {
    result += (text.charCodeAt(index) & 0xff).toString(16).padStart(2, '0');
  }
  return result;
}

function hexText(pointer) {
  return hexBytes(pointer.isNull() ? '' : pointer.readUtf8String());
}

function fields(operation) {
  return operation.split(':');
}

function appendResult(value) {
  state.results += 'r=' + hex32(value) + ';';
}

function selectedPath(mode) {
  if (mode === 'short') return 'C:\\game\\Ekd5.exe';
  if (mode === 'security-boundary') return 's'.repeat(49);
  if (mode === 'security-long') return 't'.repeat(50);
  if (mode === 'runtime-boundary') return 'r'.repeat(59);
  if (mode === 'runtime-long') return 'u'.repeat(60);
  return '';
}

const loadLibrary = new NativeCallback(path => {
  state.trace += 'load=' + readText(path) + ';';
  return 0;
}, 'pointer', ['pointer'], 'stdcall');

const getProcAddress = new NativeCallback((handle, name) => {
  state.trace += 'proc=' + readText(name) + ';';
  return 0;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const activeWindow = new NativeCallback(() => {
  state.trace += 'active;';
  return makePointer(state.activeResult);
}, 'pointer', [], 'stdcall');

const lastActivePopup = new NativeCallback(owner => {
  state.trace += 'popup=' + hex32(ptr32(owner)) + ';';
  return makePointer(state.popupResult);
}, 'pointer', ['pointer'], 'stdcall');

const windowStation = new NativeCallback(() => {
  state.trace += 'station;';
  return makePointer(state.stationResult);
}, 'pointer', [], 'stdcall');

const userObjectInformation = new NativeCallback(
    (object, informationClass, information, length, needed) => {
      state.trace += 'info=' + hex32(ptr32(object)) + ':' +
          hex32(informationClass >>> 0) + ':' + hex32(length >>> 0) + ';';
      if (!information.isNull()) information.add(8).writeU32(state.infoFlags);
      if (!needed.isNull()) needed.writeU32(length >>> 0);
      state.trace += 'needed=' + (needed.isNull() ? '0;' : '1;');
      return state.infoResult;
    }, 'int', ['pointer', 'int', 'pointer', 'uint32', 'pointer'], 'stdcall');

const rawMessageBox = new NativeCallback(
    (owner, text, caption, type) => {
      state.message = readText(text);
      state.trace += 'raw=' + hexText(text) + ':' + hexText(caption) + ':' +
          hex32(ptr32(owner)) + ':' + hex32(type >>> 0) + ';';
      return state.messageResult;
    }, 'int', ['pointer', 'pointer', 'pointer', 'uint32'], 'stdcall');

const messageBox = new NativeCallback((text, caption, type) => {
  state.message = readText(text);
  state.trace += 'box=' + hexText(text) + ':' + hexText(caption) + ':' +
      hex32(type >>> 0) + ';';
  return state.messageResult;
}, 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');

const standardHandle = new NativeCallback(selector => {
  state.trace += 'std=' + hex32(selector >>> 0) + ';';
  return makePointer(0x70000002);
}, 'pointer', ['uint32'], 'stdcall');

const writeFile = new NativeCallback(
    (handle, bytes, count, written, overlapped) => {
      state.message = bytes.readUtf8String(count >>> 0);
      state.trace += 'write=' + hex32(ptr32(handle)) + ':' +
          hexBytes(state.message) + ';';
      if (!written.isNull()) written.writeU32(count >>> 0);
      state.trace += 'overlapped=' + (overlapped.isNull() ? '0;' : '1;');
      return state.writeResult;
    }, 'int', ['pointer', 'pointer', 'uint32', 'pointer', 'pointer'],
    'stdcall');

const moduleName = new NativeCallback((moduleHandle, path, capacity) => {
  state.trace += 'module=' + hex32(ptr32(moduleHandle)) + ':' +
      hex32(capacity >>> 0) + ';';
  if (state.pathCase === 'missing') return 0;
  const selected = selectedPath(state.pathCase);
  path.writeUtf8String(selected);
  return selected.length;
}, 'uint32', ['pointer', 'pointer', 'uint32'], 'stdcall');

let terminalSent = false;
function terminal(name) {
  terminalSent = true;
  send({done: true, rows: [buildRow(name)]});
  Thread.sleep(10);
}

const exitProcess = new NativeCallback(code => {
  state.trace += 'exit=' + hex32(code >>> 0) + ';';
  terminal(currentVector.name);
}, 'void', ['uint32'], 'stdcall');

const exitHostProcess = new NativeFunction(
    Process.getModuleByName('kernel32.dll').getExportByName('ExitProcess'),
    'void', ['uint32'], 'stdcall');

const fastExit = new NativeCallback(code => {
  state.trace += 'exit=' + hex32(code >>> 0) + ';';
  terminal(currentVector.name);
  // The original routine is intentionally noreturn. Returning from this
  // callback would resume the CRT fast-exit path and eventually execute its
  // guard int3 instruction, which is not observable program behavior.
  exitHostProcess(code >>> 0);
}, 'void', ['uint32'], 'mscdecl');

const unhandledFilter = new NativeCallback(pointers => {
  state.trace += 'unhandled=' + hex32(ptr32(pointers)) + ';';
  return state.unhandledResult;
}, 'int', ['pointer'], 'stdcall');

function makePointer(value) {
  return new NativePointer(value >>> 0);
}

function writeImport(addressRva, callback) {
  base.add(addressRva).writePointer(callback);
}

function writeGlobals() {
  const values = [
    [0xa12c, 0], [0xa130, 0], [0xa138, 0], [0xa144, 0],
    [0xa45c, rawMessageBox], [0xa460, activeWindow],
    [0xa464, lastActivePopup], [0xa468, windowStation],
    [0xa46c, userObjectInformation], [0xa4ec, 0],
    [0x9118, 3], [0x911c, 7], [0x9124, 10],
  ];
  for (const [rva, value] of values) {
    if (value instanceof NativePointer || typeof value === 'object') {
      base.add(rva).writePointer(value);
    } else {
      base.add(rva).writeU32(value >>> 0);
    }
  }
}

writeImport(0x7004, moduleName);
writeImport(0x702c, exitProcess);
writeImport(0x7038, exitProcess);
writeImport(0x7064, standardHandle);
writeImport(0x7094, unhandledFilter);
writeImport(0x7098, writeFile);

let threadRecord = null;
let records = null;
let oneHandler = null;
let contextHandler = null;
let currentVector = null;

function traceHandlerState() {
  state.trace += 'state=' + hex32(threadRecord.add(0x58).readU32()) + ':' +
      hex32(threadRecord.add(0x5c).readU32()) + ';';
}

oneHandler = new NativeCallback(selector => {
  state.trace += 'one=' + hex32(selector >>> 0) + ';';
  traceHandlerState();
  return 0;
}, 'uint32', ['uint32'], 'mscdecl');

contextHandler = new NativeCallback((selector, value) => {
  state.trace += 'context=' + hex32(selector >>> 0) + ':' +
      hex32(value >>> 0) + ';';
  traceHandlerState();
  return 0;
}, 'uint32', ['uint32', 'uint32'], 'mscdecl');

const threadRecordEntry = new NativeCallback(() => threadRecord,
    'pointer', [], 'mscdecl');
Interceptor.replace(base.add(0x17c3), threadRecordEntry);
Interceptor.replace(base.add(0x176a), fastExit);

const showMessageBox = new NativeFunction(
    base.add(0x4657), 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const runtimeMessage = new NativeFunction(
    base.add(0x2691), 'void', ['uint32'], 'mscdecl');
const securityError = new NativeFunction(
    base.add(0x58f3), 'void', ['uint32', 'uint32'], 'mscdecl');
const exceptionFilter = new NativeFunction(
    base.add(0x23bd), 'int', ['uint32', 'pointer'], 'mscdecl');
const initializeRuntimeChecks = new NativeFunction(
    base.add(0x2206), 'void', [], 'mscdecl');

function payloadFromMode(mode, secondary) {
  if (mode === 'callback') {
    return ptr32(secondary === 8 ? contextHandler : oneHandler);
  }
  if (mode === 'five') return 5;
  if (mode === 'one') return 1;
  return 0;
}

function payloadState(payload) {
  if (payload === 0) return 'zero';
  if (payload === 5) return 'five';
  if (payload === 1) return 'one';
  return 'callback';
}

function execute(operation) {
  const parts = fields(operation);
  if (parts[0] === 'box') {
    base.add(0xa138).writeU32(parseHex(parts[1]));
    base.add(0xa144).writeU32(parseHex(parts[2]));
    state.stationResult = parseHex(parts[3]);
    state.infoResult = parseHex(parts[4]) | 0;
    state.infoFlags = parseHex(parts[5]);
    state.activeResult = parseHex(parts[6]);
    state.popupResult = parseHex(parts[7]);
    state.messageResult = parseHex(parts[8]) | 0;
    if (parts[10] !== 'station') {
      base.add(0xa46c).writePointer(makePointer(0));
      base.add(0xa468).writePointer(makePointer(0));
    }
    const text = Memory.allocUtf8String('message');
    const caption = Memory.allocUtf8String('caption');
    appendResult(showMessageBox(text, caption, parseHex(parts[9])));
  } else if (parts[0] === 'runtime') {
    base.add(0xa12c).writeU32(parseHex(parts[1]));
    base.add(0xa130).writeU32(parseHex(parts[2]));
    state.pathCase = parts[3];
    state.writeResult = parseHex(parts[5]) | 0;
    state.messageResult = parseHex(parts[6]) | 0;
    runtimeMessage(parseHex(parts[4]));
    appendResult(0);
  } else if (parts[0] === 'security') {
    base.add(0xa4ec).writePointer(
        parseHex(parts[1]) === 0 ? makePointer(0) : contextHandler);
    state.pathCase = parts[4];
    state.messageResult = parseHex(parts[5]) | 0;
    securityError(parseHex(parts[2]), parseHex(parts[3]));
    appendResult(0);
  } else if (parts[0] === 'exception') {
    records.writeByteArray(new Uint8Array(0x78));
    threadRecord.add(0x54).writePointer(records);
    threadRecord.add(0x58).writeU32(parseHex(parts[7]));
    threadRecord.add(0x5c).writeU32(parseHex(parts[8]));
    base.add(0x9124).writeU32(10);
    base.add(0x9118).writeU32(parseHex(parts[9]));
    base.add(0x911c).writeU32(parseHex(parts[10]));
    state.unhandledResult = parseHex(parts[11]) | 0;
    if (parseHex(parts[1]) !== 0) {
      records.writeU32(parseHex(parts[3]));
      records.add(4).writeU32(parseHex(parts[4]));
      records.add(8).writeU32(payloadFromMode(parts[5], parseHex(parts[4])));
      records.add(12 + 8).writeU32(0x22222222);
      records.add(24 + 8).writeU32(0x33333333);
    }
    appendResult(exceptionFilter(parseHex(parts[2]), makePointer(0x00400000)));
  } else if (parts[0] === 'init') {
    initializeRuntimeChecks();
    appendResult(0);
  } else {
    throw new Error('unknown AutoDLL diagnostics operation');
  }
}

function buildRow(name) {
  return name + ' results=' + state.results + ' trace=' + state.trace +
      ' message=' + hexBytes(state.message) + ' state=' +
      hex32(base.add(0xa12c).readU32()) + ':' +
      hex32(base.add(0xa130).readU32()) + ':' +
      hex32(base.add(0xa138).readU32()) + ':' +
      hex32(base.add(0xa144).readU32()) + ' thread=' +
      hex32(threadRecord.add(0x58).readU32()) + ':' +
      hex32(threadRecord.add(0x5c).readU32()) + ' range=' +
      hex32(base.add(0x9118).readU32()) + ':' +
      hex32(base.add(0x911c).readU32()) + ' payloads=' +
      payloadState(records.add(8).readU32()) + ',' +
      payloadState(records.add(12 + 8).readU32()) + ',' +
      payloadState(records.add(24 + 8).readU32());
}

function resetState() {
  state.trace = '';
  state.results = '';
  state.message = '';
  state.pathCase = '';
  state.messageResult = 0;
  state.writeResult = 0;
  state.infoResult = 0;
  state.infoFlags = 0;
  state.stationResult = 0;
  state.activeResult = 0;
  state.popupResult = 0;
  state.unhandledResult = 0;
  terminalSent = false;
  writeGlobals();
  records.writeByteArray(new Uint8Array(0x78));
  threadRecord.add(0x54).writePointer(records);
  threadRecord.add(0x58).writeU32(0);
  threadRecord.add(0x5c).writeU32(0);
}

try {
  threadRecord = Memory.alloc(0x60);
  records = Memory.alloc(0x78);
  const rows = [];
  for (const vector of vectors) {
    currentVector = vector;
    resetState();
    for (const operation of vector.operations.split(';')) {
      if (operation.length) execute(operation);
    }
    if (!terminalSent) {
      rows.push(buildRow(vector.name));
      send({progress: vector.name + ':done'});
    }
  }
  if (!terminalSent) send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
