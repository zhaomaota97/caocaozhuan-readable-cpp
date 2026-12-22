const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function pointerValue(pointer) {
  return parseInt(pointer.toString(), 16) >>> 0;
}
function itemPointer(identifier) {
  return ptr((0x1000 + (identifier & 0xffff)) >>> 0);
}
function itemIdentifier(pointer) {
  return pointerValue(pointer) & 0xffff;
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

function replaceImport(dllName, importedName, replacement) {
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const moduleNameRva = descriptor.add(12).readU32();
    if (moduleNameRva === 0) break;
    const moduleName = moduleBase.add(moduleNameRva).readUtf8String()
        .toLowerCase();
    if (moduleName !== dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) === 0) continue;
      const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
      if (name === importedName) {
        target.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  replaceImport('winmm.dll', 'mciSendCommandA', noMci);
  replaceImport('winmm.dll', 'mciSendStringA', noMci);
  replaceImport('winmm.dll', 'sndPlaySoundA', noSound);
  replaceImport('koeicda.dll', 'PlaySound', noAudio);
}

muteNativeAudioImports();

const descriptorTexts = ['mode-zero', 'mode-one', 'mode-two', 'mode-three',
                         'mode-four'].map(text => Memory.allocUtf8String(text));
keepAlive.push(...descriptorTexts);

const getItem = new NativeCallback((_parent, identifier) => {
  event('get-item:id=' + hex32(identifier));
  return itemPointer(identifier);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  let lparamText = hex32(pointerValue(lparam));
  if (message === 0x143 && !lparam.isNull())
    lparamText = lparam.readUtf8String();
  event('send:item=' + hex32(itemIdentifier(window)) +
        ':message=' + hex32(message) + ':wparam=' + hex32(wparam) +
        ':lparam=' + lparamText);
  return message === 0x147 ? current.mode_requested : 0;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const endDialog = new NativeCallback((_window, result) => {
  event('end-dialog:result=' + hex32(result));
  return result;
}, 'int', ['pointer', 'int'], 'stdcall');
const invalidateRect = new NativeCallback((window, rectangle, erase) => {
  event('invalidate:window=' + hex32(pointerValue(window)) +
        ':rectangle=' + hex32(pointerValue(rectangle)) +
        ':erase=' + hex32(erase));
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const updateWindow = new NativeCallback(window => {
  event('update:window=' + hex32(pointerValue(window)));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const queryStateMask = new NativeCallback((_state, mask) => {
  event('query-mask:mask=' + hex32(mask));
  return (current.mask_bits & mask) !== 0 ? 1 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const readChoice = new NativeCallback(() => {
  event('read-choice');
  return current.choice;
}, 'uint8', ['pointer'], 'mscdecl');
const readType = new NativeCallback(() => {
  event('read-type');
  return current.type;
}, 'uint8', ['pointer'], 'mscdecl');
const readResourceMode = new NativeCallback(() => {
  event('read-resource-mode');
  return current.current_mode;
}, 'uint8', ['pointer'], 'mscdecl');
const setSessionEnd = new NativeCallback((item, ending) => {
  event('session:item=' + hex32(itemIdentifier(item)) +
        ':state=' + hex32(ending !== 0 ? 1 : 0));
}, 'void', ['pointer', 'int'], 'mscdecl');
const applySelection = new NativeCallback(parent => {
  event('apply-selection:parent=' + hex32(pointerValue(parent)));
}, 'void', ['pointer'], 'mscdecl');
const reparent = new NativeCallback(parent => {
  event('reparent:parent=' + hex32(pointerValue(parent)));
}, 'void', ['pointer'], 'mscdecl');
const repaint = new NativeCallback(window => {
  event('repaint:window=' + hex32(pointerValue(window)) +
        ':ignored=' + hex32(current.wparam));
}, 'void', ['pointer'], 'mscdecl');
const applyMode = new NativeCallback((_state, value, mode) => {
  event('apply-mode:value=' + hex32(value & 0xff) + ':mode=' + hex32(mode));
  return current.mode_previous;
}, 'uint8', ['pointer', 'uint', 'uint'], 'mscdecl');
const drawBorder = new NativeCallback((deviceContext, window, mode,
                                       rectangle) => {
  event('draw-border:dc=' + hex32(pointerValue(deviceContext)) +
        ':window=' + hex32(pointerValue(window)) + ':mode=' + hex32(mode) +
        ':rectangle=' + hex32(pointerValue(rectangle)));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const drawStyled = new NativeCallback((deviceContext, window, mode,
                                       rectangle) => {
  event('draw-styled:dc=' + hex32(pointerValue(deviceContext)) +
        ':window=' + hex32(pointerValue(window)) + ':mode=' + hex32(mode) +
        ':rectangle=' + hex32(pointerValue(rectangle)));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const drawOwner = new NativeCallback((deviceContext, window, mode,
                                      parameters, rectangle) => {
  event('draw-owner:dc=' + hex32(pointerValue(deviceContext)) +
        ':window=' + hex32(pointerValue(window)) + ':mode=' + hex32(mode) +
        ':parameters=' + hex32(pointerValue(parameters)) +
        ':rectangle=' + hex32(pointerValue(rectangle)));
}, 'void', ['pointer', 'pointer', 'int', 'pointer', 'pointer'], 'mscdecl');
const drawList = new NativeCallback((item, mode, point) => {
  event('draw-list:item=' + hex32(pointerValue(item)) + ':mode=' +
        hex32(mode) + ':point=' + hex32(pointerValue(point)));
}, 'void', ['pointer', 'int', 'pointer'], 'mscdecl');
const itemCount = new NativeCallback(() => {
  event('item-count');
  return 5;
}, 'uint8', [], 'mscdecl');
const itemDescriptor = new NativeCallback(selector => {
  return descriptorTexts[selector < 5 ? selector : 3];
}, 'pointer', ['uint'], 'mscdecl');

keepAlive.push(getItem, sendMessage, endDialog, invalidateRect, updateWindow,
               queryStateMask, readChoice, readType, readResourceMode,
               setSessionEnd, applySelection, reparent, repaint, applyMode,
               drawBorder, drawStyled, drawOwner, drawList, itemCount,
               itemDescriptor);

replaceImport('user32.dll', 'GetDlgItem', getItem);
replaceImport('user32.dll', 'SendMessageA', sendMessage);
replaceImport('user32.dll', 'EndDialog', endDialog);
replaceImport('user32.dll', 'InvalidateRect', invalidateRect);
replaceImport('user32.dll', 'UpdateWindow', updateWindow);
address(0x4862dc).writePointer(getItem);
address(0x4862f4).writePointer(sendMessage);
address(0x4862d4).writePointer(endDialog);
address(0x4862a4).writePointer(invalidateRect);
address(0x4862a8).writePointer(updateWindow);

Interceptor.replace(address(0x40db83),
                    makeThiscallCallbackWrapper(queryStateMask, 1, 1));
Interceptor.replace(address(0x41c330),
                    makeThiscallCallbackWrapper(readChoice, 0, 0));
Interceptor.replace(address(0x41c310),
                    makeThiscallCallbackWrapper(readType, 0, 0));
Interceptor.replace(address(0x40b8b0), readResourceMode);
Interceptor.replace(address(0x41b8cf), setSessionEnd);
Interceptor.replace(address(0x41b92d), applySelection);
Interceptor.replace(address(0x47252b), reparent);
Interceptor.replace(address(0x47257e), repaint);
Interceptor.replace(address(0x40af77),
                    makeThiscallCallbackWrapper(applyMode, 2, 2));
Interceptor.replace(address(0x47128b), drawBorder);
Interceptor.replace(address(0x47158b), drawStyled);
Interceptor.replace(address(0x471981), drawOwner);
Interceptor.replace(address(0x471fde), drawList);
Interceptor.replace(address(0x41c3b0), itemCount);
Interceptor.replace(address(0x40af14), itemDescriptor);
Interceptor.flush();

const procedure = new NativeFunction(
    address(0x41badd), 'int', ['pointer', 'uint', 'uint', 'pointer'],
    'stdcall');
const initialize = new NativeFunction(
    address(0x41bdb1), 'void', ['pointer'], 'mscdecl');
const selectionProcedure = new NativeFunction(
    address(0x41c069), 'int', ['pointer', 'uint', 'uint', 'pointer'],
    'stdcall');
keepAlive.push(procedure, initialize, selectionProcedure);

function snapshot(vector) {
  current = vector;
  events = '';
  const parent = itemPointer(0x777);
  let output = 0;
  if (vector.function === 0x41badd) {
    output = procedure(parent, vector.message, vector.wparam,
                       ptr(vector.lparam >>> 0)) & 0xffffffff;
  } else if (vector.function === 0x41bdb1) {
    initialize(parent);
  } else if (vector.function === 0x41c069) {
    address(0x49773c).writeU32(0xf0f0f0f0);
    output = selectionProcedure(parent, vector.message, vector.wparam,
                                ptr(vector.lparam >>> 0)) & 0xffffffff;
    return events + 'output=' + hex32(output) + ';selection=' +
           hex32(address(0x49773c).readU32());
  } else {
    return 'unsupported-function';
  }
  return events + 'output=' + hex32(output);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
