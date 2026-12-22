const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let currentData = null;
let currentPath = null;
let currentTitle = null;
let events = '';
let statusCount = 0;
let actionCount = 0;
let payloadBytes = 0;
let payloadHash = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function fnv1a(pointer, size) {
  let hash = 2166136261;
  for (let index = 0; index < size; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 16777619);
  }
  return hash >>> 0;
}

const initHandle = new NativeCallback(handle => {
  event('init:handle=53000000');
  handle.writeU32(0);
}, 'void', ['pointer'], 'mscdecl');

const formatDialog = new NativeCallback((output, _format, index) => {
  event('format:index=' + hex32(index));
  output.writeUtf8String('dialog-' + (index | 0));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');

const confirmDialog = new NativeCallback(() => {
  event('confirm');
  return current.confirm >>> 0;
}, 'uint', ['pointer', 'pointer', 'pointer', 'uint'], 'mscdecl');

const fixedDialog = new NativeCallback((_window, _text, first, second) => {
  event('fixed-dialog:' + hex32(first) + ':' + hex32(second));
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');

const formatStage = new NativeCallback((output, index, kind) => {
  event('stage:index=' + hex32(index) + ':kind=' + hex32(kind));
  output.writeUtf8String('stage-' + (index >>> 0) + '-' + (kind | 0));
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');

const openFile = new NativeCallback((_handle, _path, mode) => {
  event('open:mode=' + hex32(mode));
  return mode === 1 ? (current.open_state >>> 0) : 1;
}, 'uint', ['pointer', 'pointer', 'uint'], 'mscdecl');

const releaseFile = new NativeCallback(() => {
  event('release');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const closeFile = new NativeCallback(() => {
  event('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const updateCursor = new NativeCallback(cursor => {
  event('cursor=' + hex32(cursor));
}, 'void', ['int'], 'mscdecl');

const readRecordByte = new NativeCallback(() => {
  event('record-byte');
  return current.record_byte & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');

const readConfigFirst = new NativeCallback(() => {
  event('config-first');
  return current.config_first & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');

const readActionState = new NativeCallback(() => {
  event('state-byte');
  return current.config_third >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

const readEditorValue = new NativeCallback(() => {
  event('branch:editor');
  return current.editor_value & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');

const readRegularValue = new NativeCallback(() => {
  event('branch:regular');
  return current.regular_value & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');

const copyString = new NativeCallback((destination, source) => {
  const action = source.equals(address(0x4a1128));
  event(action ? 'string:action' : 'string:notification');
  destination.writeU8(action ? 0x41 : 0x4e);
  destination.add(1).writeU8(0);
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const encodeUnit = new NativeCallback((_record, output) => {
  event('encode-unit');
  output.writeByteArray(new Array(0x2a8).fill(current.unit_fill & 0xff));
  return output.add(0x2a8);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const encodeConfig = new NativeCallback((_config, output) => {
  event('encode-config');
  output.writeU8(0xaa);
  output.add(1).writeU8(0xbb);
  return output.add(2);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const packStatus = new NativeCallback((_status, output) => {
  statusCount += 1;
  output.writeByteArray(new Array(0x24).fill(current.status_fill & 0xff));
  return output.add(0x24);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const serializeAction = new NativeCallback((_record, output) => {
  actionCount += 1;
  output.writeByteArray(new Array(0x20).fill(current.action_fill & 0xff));
  return output.add(0x20);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const saveScene = new NativeCallback(() => {
  event('save-scene');
  return 1;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const writeStateStream = new NativeCallback(() => {
  event('write-state');
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const writeFile = new NativeCallback((_handle, buffer, bytes) => {
  payloadBytes = bytes >>> 0;
  payloadHash = fnv1a(buffer, bytes);
  event('write:bytes=' + hex32(bytes) + ':hash=' + hex32(payloadHash));
  return bytes;
}, 'uint', ['pointer', 'pointer', 'uint'], 'mscdecl');

const writeFileAt = new NativeCallback((_handle, offset, buffer, bytes) => {
  event('write-at:offset=' + hex32(offset) + ':bytes=' + hex32(bytes) +
        ':hash=' + hex32(fnv1a(buffer, bytes)));
  return bytes;
}, 'uint', ['pointer', 'int', 'pointer', 'uint'], 'mscdecl');

const getSceneTitle = new NativeCallback(() => {
  event('scene-title');
  return currentTitle;
}, 'pointer', ['pointer'], 'mscdecl');

const currentDirectoryPath = new NativeCallback(() => {
  event('current-path');
  return currentPath;
}, 'pointer', ['pointer'], 'mscdecl');

const createFile = new NativeCallback(() => {
  event('create');
  return 1;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const editorMode = new NativeCallback(() => {
  event('editor');
  return current.editor >>> 0;
}, 'uint', [], 'mscdecl');

keepAlive.push(initHandle, formatDialog, confirmDialog, fixedDialog,
               formatStage, openFile, releaseFile, closeFile, updateCursor,
               readRecordByte, readConfigFirst, readActionState,
               readEditorValue, readRegularValue, copyString, encodeUnit,
               encodeConfig, packStatus, serializeAction, saveScene,
               writeStateStream, writeFile, writeFileAt, getSceneTitle,
               currentDirectoryPath, createFile, editorMode);

muteNativeAudioImports();
const formatSlot = moduleBase.add(iat.wsprintfA);
Memory.protect(formatSlot, Process.pointerSize, 'rw-');
formatSlot.writePointer(formatDialog);

Interceptor.replace(address(0x403320),
                    makeThiscallCallbackWrapper(initHandle, 0, 0));
Interceptor.replace(address(0x474b0f), confirmDialog);
Interceptor.replace(address(0x474b78), fixedDialog);
Interceptor.replace(address(0x41a995), formatStage);
Interceptor.replace(address(0x418f5c),
                    makeThiscallCallbackWrapper(openFile, 2, 2));
Interceptor.replace(address(0x41927d),
                    makeThiscallCallbackWrapper(writeFile, 2, 2));
Interceptor.replace(address(0x418f49),
                    makeThiscallCallbackWrapper(releaseFile, 0, 0));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeFile, 0, 0));
Interceptor.replace(address(0x42b81b), updateCursor);
Interceptor.replace(address(0x4065d0),
                    makeThiscallCallbackWrapper(readRecordByte, 0, 0));
Interceptor.replace(address(0x40b8b0),
                    makeThiscallCallbackWrapper(readConfigFirst, 0, 0));
Interceptor.replace(address(0x40d28f),
                    makeThiscallCallbackWrapper(readActionState, 0, 0));
Interceptor.replace(address(0x41c2d0),
                    makeThiscallCallbackWrapper(readEditorValue, 0, 0));
Interceptor.replace(address(0x44f9a0),
                    makeThiscallCallbackWrapper(readRegularValue, 0, 0));
Interceptor.replace(address(0x47fc7d), copyString);
Interceptor.replace(address(0x40cf6a),
                    makeThiscallCallbackWrapper(encodeUnit, 1, 1));
Interceptor.replace(address(0x40dc97),
                    makeThiscallCallbackWrapper(encodeConfig, 1, 1));
Interceptor.replace(address(0x42a766),
                    makeThiscallCallbackWrapper(packStatus, 1, 1));
Interceptor.replace(address(0x408f2e),
                    makeThiscallCallbackWrapper(serializeAction, 1, 1));
Interceptor.replace(address(0x417c84),
                    makeThiscallCallbackWrapper(saveScene, 1, 1));
Interceptor.replace(address(0x41c370),
                    makeThiscallCallbackWrapper(getSceneTitle, 0, 0));
Interceptor.replace(address(0x40b922), editorMode);
Interceptor.replace(address(0x44f5be),
                    makeThiscallCallbackWrapper(writeStateStream, 1, 1));
Interceptor.replace(address(0x41929a),
                    makeThiscallCallbackWrapper(writeFileAt, 3, 3));
Interceptor.replace(address(0x418ed4), currentDirectoryPath);
Interceptor.replace(address(0x4190bb),
                    makeThiscallCallbackWrapper(createFile, 1, 1));
Interceptor.flush();

const saveProgress = new NativeFunction(
    address(0x41b16a), 'uint', ['pointer', 'uint'], 'thiscall');
keepAlive.push(saveProgress);

function snapshot(vector) {
  current = vector;
  events = '';
  statusCount = 0;
  actionCount = 0;
  payloadBytes = 0;
  payloadHash = 0;
  const object = Memory.alloc(0x280);
  object.writeByteArray(new Array(0x280).fill(0));
  object.add(0x0c).writePointer(ptr(0x61000000));
  for (let slot = 0; slot < 10; slot += 1)
    object.add(0x78 + slot * 0x32).writeUtf8String('SLOT' + slot);

  currentData = Memory.alloc(0x56dc);
  currentData.writeByteArray(new Array(0x56dc).fill(0));
  address(0x496f60).writePointer(currentData);
  currentPath = Memory.alloc(0x104);
  currentPath.writeByteArray(new Array(0x104).fill(0));
  currentTitle = Memory.alloc(0x1e);
  currentTitle.writeByteArray(new Array(0x1e).fill(0));
  address(0x49773c).writeU32(0);
  address(0x497740).writeU32(0);

  const result = saveProgress(object, vector.index >>> 0) >>> 0;
  keepAlive.push(object, currentData, currentPath, currentTitle);
  return events + 'result=' + hex32(result) +
      ':selected=' + hex32(address(0x49773c).readU32()) +
      ':marker=' + hex32(address(0x497740).readU32()) +
      ':status-count=' + hex32(statusCount) +
      ':action-count=' + hex32(actionCount) +
      ':payload-bytes=' + hex32(payloadBytes) +
      ':payload-hash=' + hex32(payloadHash) +
      ':data=' + hex32(fnv1a(currentData, 0x56dc));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
