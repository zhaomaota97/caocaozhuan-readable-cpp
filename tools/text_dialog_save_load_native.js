const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let currentObject = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }
function label(object) {
  return currentObject !== null && object.equals(currentObject)
      ? hex32(0x53000000) : hex32(object.toUInt32());
}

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

let currentHandle = null;
let currentData = null;
let currentSource = null;
let currentPath = null;
let statusCount = 0;
let actionCount = 0;

const initHandle = new NativeCallback(handle => {
  event('init:handle=' + hex32(0x53000000));
  handle.writeU32(0);
}, 'void', ['pointer'], 'mscdecl');

const formatDialog = new NativeCallback((output, _format, index, text) => {
  event('format:index=' + hex32(index) + ':slot=' + text.readUtf8String());
  const value = 'dialog-' + (index | 0);
  output.writeUtf8String(value);
  return value.length;
}, 'int', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');

const confirmDialog = new NativeCallback(() => {
  event('confirm');
  return current.confirm >>> 0;
}, 'uint', ['pointer', 'pointer', 'pointer', 'uint'], 'mscdecl');

const errorDialog = new NativeCallback(() => {
  event('error-dialog');
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');

const formatStage = new NativeCallback((output, index, kind) => {
  event('stage:index=' + hex32(index) + ':kind=' + hex32(kind));
  output.writeUtf8String('stage-' + (index >>> 0) + '-' + (kind | 0));
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');

const openFile = new NativeCallback((_handle, _path, mode) => {
  event('open:mode=' + hex32(mode));
  if (mode === 0) return current.open_zero >>> 0;
  if (mode === 2) return current.open_editor >>> 0;
  return 0;
}, 'uint', ['pointer', 'pointer', 'uint'], 'mscdecl');

const readFile = new NativeCallback((_handle, buffer, bytes) => {
  event('read:bytes=' + hex32(bytes));
  if (buffer.isNull())
    throw new Error('read buffer is null: handle=' + hex32(_handle) +
                    ' bytes=' + hex32(bytes));
  if (bytes === 0x23) buffer.writeU8(current.header & 0xff);
  return bytes;
}, 'uint', ['pointer', 'pointer', 'uint'], 'mscdecl');

const releaseFile = new NativeCallback(() => {
  event('release');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const closeFile = new NativeCallback(() => {
  event('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const resetStatus = new NativeCallback(() => {
  event('reset-status');
}, 'void', [], 'mscdecl');

const getSaveSource = new NativeCallback(() => {
  event('source');
  return currentSource;
}, 'pointer', ['pointer'], 'mscdecl');

const copyBytes = new NativeCallback((source, destination, bytes) => {
  event('copy:bytes=' + hex32(bytes));
  if (!source.equals(currentData) || !destination.equals(currentSource))
    throw new Error('copy pointers source=' + source + ' expected=' +
                    currentData + ' destination=' + destination +
                    ' expected=' + currentSource);
  Memory.copy(destination, source, bytes);
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');

const copyString = new NativeCallback((destination, source) => {
  event('string:' + hex32(source.sub(currentData).toUInt32()));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const decodeAction = new NativeCallback((_record, source) => {
  event('decode-action');
  return source.add(0x20);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const decodeConfig = new NativeCallback((_config, source) => {
  event('decode-config');
  address(0x4ac63c).writeU8(source.readU8());
  address(0x4ac63d).writeU8(source.add(1).readU8());
  return source.add(2);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const unpackStatus = new NativeCallback((_status, source) => {
  statusCount += 1;
  return source.add(0x24);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const deserializeAction = new NativeCallback((_record, source) => {
  actionCount += 1;
  return source.add(0x20);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const updateCursor = new NativeCallback(cursor => {
  event('cursor=' + hex32(cursor));
}, 'void', ['int'], 'mscdecl');

const loadScene = new NativeCallback(() => {
  event('load-scene');
  return 1;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const editorMode = new NativeCallback(() => {
  event('editor');
  return current.editor >>> 0;
}, 'uint', [], 'mscdecl');

const destroyWindow = new NativeCallback(() => {
  event('destroy-window');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const readModeByte = new NativeCallback(() => {
  event('mode-byte');
  return 0x2a;
}, 'uint8', ['pointer'], 'mscdecl');

const forwardWindowMode = new NativeCallback((_window, value) => {
  event('forward-mode=' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const renderActionText = new NativeCallback(() => {
  event('render-text');
}, 'void', ['pointer'], 'mscdecl');

const currentDirectoryPath = new NativeCallback(() => {
  event('current-path');
  return currentPath;
}, 'pointer', ['pointer'], 'mscdecl');

const createFile = new NativeCallback(() => {
  event('create');
  return 1;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const readStateStream = new NativeCallback(() => {
  event('read-state');
}, 'void', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(initHandle, formatDialog, confirmDialog, errorDialog,
               formatStage, openFile, readFile, releaseFile, closeFile,
               resetStatus, getSaveSource, copyBytes, copyString,
               decodeAction, decodeConfig, unpackStatus, deserializeAction,
               updateCursor, loadScene, editorMode, destroyWindow,
               readModeByte, forwardWindowMode, renderActionText,
               currentDirectoryPath, createFile, readStateStream);

muteNativeAudioImports();
const formatSlot = moduleBase.add(iat.wsprintfA);
Memory.protect(formatSlot, Process.pointerSize, 'rw-');
formatSlot.writePointer(formatDialog);

Interceptor.replace(address(0x403320),
                    makeThiscallCallbackWrapper(initHandle, 0, 0));
Interceptor.replace(address(0x474b0f), confirmDialog);
Interceptor.replace(address(0x474b78), errorDialog);
Interceptor.replace(address(0x41a995), formatStage);
Interceptor.replace(address(0x418f5c),
                    makeThiscallCallbackWrapper(openFile, 2, 2));
Interceptor.replace(address(0x419167),
                    makeThiscallCallbackWrapper(readFile, 2, 2));
Interceptor.replace(address(0x418f49),
                    makeThiscallCallbackWrapper(releaseFile, 0, 0));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeFile, 0, 0));
Interceptor.replace(address(0x426c32), resetStatus);
Interceptor.replace(address(0x40e090),
                    makeThiscallCallbackWrapper(getSaveSource, 0, 0));
Interceptor.replace(address(0x47fcfd), copyBytes);
Interceptor.replace(address(0x47fc7d), copyString);
Interceptor.replace(address(0x40cc65),
                    makeThiscallCallbackWrapper(decodeAction, 1, 1));
Interceptor.replace(address(0x40dc60),
                    makeThiscallCallbackWrapper(decodeConfig, 1, 1));
Interceptor.replace(address(0x42a5c3),
                    makeThiscallCallbackWrapper(unpackStatus, 1, 1));
Interceptor.replace(address(0x409188),
                    makeThiscallCallbackWrapper(deserializeAction, 1, 1));
Interceptor.replace(address(0x42b81b), updateCursor);
Interceptor.replace(address(0x417a54),
                    makeThiscallCallbackWrapper(loadScene, 1, 1));
Interceptor.replace(address(0x40b922), editorMode);
Interceptor.replace(address(0x474619),
                    makeThiscallCallbackWrapper(destroyWindow, 0, 0));
Interceptor.replace(address(0x41c2b0),
                    makeThiscallCallbackWrapper(readModeByte, 0, 0));
Interceptor.replace(address(0x4745fe),
                    makeThiscallCallbackWrapper(forwardWindowMode, 1, 1));
Interceptor.replace(address(0x47650f), renderActionText);
Interceptor.replace(address(0x418ed4), currentDirectoryPath);
Interceptor.replace(address(0x4190bb),
                    makeThiscallCallbackWrapper(createFile, 1, 1));
Interceptor.replace(address(0x44f6e6),
                    makeThiscallCallbackWrapper(readStateStream, 1, 1));
Interceptor.flush();

const loadProgress = new NativeFunction(
    address(0x41ad06), 'uint', ['pointer', 'uint'], 'thiscall');
keepAlive.push(loadProgress);

function fnv1a(pointer, size) {
  let hash = 2166136261;
  for (let index = 0; index < size; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 16777619);
  }
  return hash >>> 0;
}

function snapshot(vector) {
  current = vector;
  currentObject = null;
  events = '';
  statusCount = 0;
  actionCount = 0;
  const object = Memory.alloc(0x280);
  currentObject = object;
  object.writeByteArray(new Array(0x280).fill(0));
  object.add(0x0c).writePointer(ptr(0x61000000));
  for (let slot = 0; slot < 10; slot += 1)
    object.add(0x78 + slot * 0x32).writeUtf8String('SLOT' + slot);

  currentHandle = Memory.alloc(4);
  currentHandle.writeU32(0);
  currentData = Memory.alloc(0x56dc);
  currentData.writeByteArray(new Array(0x56dc).fill(0));
  address(0x496f60).writePointer(currentData);
  currentSource = Memory.alloc(0x5000);
  currentSource.writeByteArray(new Array(0x5000).fill(0));
  currentPath = Memory.alloc(0x104);
  currentPath.writeByteArray(new Array(0x104).fill(0));
  currentData.add(0x2da).writeU8(vector.config_first & 0xff);
  currentData.add(0x2db).writeU8(vector.config_second & 0xff);

  address(0x4abf9c).writeU32(vector.transition_seed >>> 0);
  address(0x497738).writeU32(vector.flag_seed >>> 0);
  address(0x48baec).writeU32(vector.map_seed >>> 0);
  address(0x4aab94).writeU8(0);
  address(0x48b4c8).writeU32(0);
  address(0x4ac63c).writeU8(0);
  address(0x4ac63d).writeU8(0);
  address(0x48bae0).writeU32(0);
  address(0x48bae4).writeU32(0);
  address(0x48bae8).writeU32(0);

  const result = loadProgress(object, vector.index >>> 0) >>> 0;
  keepAlive.push(object, currentHandle, currentSource, currentPath);
  return events + 'result=' + hex32(result) +
      ':status-count=' + hex32(statusCount) +
      ':action-count=' + hex32(actionCount) +
      ':scene=' + hex32(address(0x4aab94).readU8()) +
      ':dialog-status=' + hex32(address(0x48b4c8).readU32()) +
      ':transition=' + hex32(address(0x4abf9c).readU32()) +
      ':flag=' + hex32(address(0x497738).readU32()) +
      ':map=' + hex32(address(0x48baec).readU32()) +
      ':config=' + hex32(address(0x4ac63c).readU8()) + ',' +
      hex32(address(0x4ac63d).readU8()) +
      ':menu=' + hex32(address(0x48bae0).readU32()) + ',' +
      hex32(address(0x48bae4).readU32()) + ',' +
      hex32(address(0x48bae8).readU32()) +
      ':data=' + hex32(fnv1a(currentData, 0x5000));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
