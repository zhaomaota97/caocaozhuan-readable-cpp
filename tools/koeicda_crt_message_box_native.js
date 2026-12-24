'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function findImport(dllName, procedureName) {
  const nt = base.add(base.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = base.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    if (base.add(nameRva).readUtf8String().toLowerCase() !==
        dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = base.add(lookupRva || firstThunkRva);
    const iat = base.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = base.add((thunk & 0x7fffffff) + 2).readUtf8String();
      if (name === procedureName) return iat.add(index * 4);
    }
  }
  throw new Error('missing import ' + dllName + '!' + procedureName);
}

const loadLibrary = new NativeCallback(path => {
  event('load=' + path.readUtf8String());
  return current.libraryPresent ? ptr(0x70000000) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');

const getProcAddress = new NativeCallback((_module, name) => {
  const procedure = name.readUtf8String();
  event('proc=' + procedure);
  if (procedure === 'MessageBoxA') {
    return current.messagePresent ? ptr(messageBox) : ptr(0);
  }
  if (procedure === 'GetActiveWindow') {
    return current.activePresent ? ptr(getActiveWindow) : ptr(0);
  }
  if (procedure === 'GetLastActivePopup') {
    return current.popupPresent ? ptr(getLastActivePopup) : ptr(0);
  }
  if (procedure === 'GetUserObjectInformationA') {
    return current.informationPresent ? ptr(getUserObjectInformation) : ptr(0);
  }
  return current.stationPresent ? ptr(getProcessWindowStation) : ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const getActiveWindow = new NativeCallback(() => {
  event('active');
  return ptr(current.activeResult >>> 0);
}, 'pointer', [], 'stdcall');

const getLastActivePopup = new NativeCallback(activeWindow => {
  event('popup=' + hex32(activeWindow.toInt32() >>> 0));
  return ptr(current.popupResult >>> 0);
}, 'pointer', ['pointer'], 'stdcall');

const getProcessWindowStation = new NativeCallback(() => {
  event('station');
  return ptr(current.stationResult >>> 0);
}, 'pointer', [], 'stdcall');

const getUserObjectInformation = new NativeCallback(
    (object, informationClass, information, length, needed) => {
  event('info=' + hex32(object.toInt32() >>> 0) + ':' +
        hex32(informationClass) + ':' + hex32(length));
  if (!information.isNull() && length >= 12) {
    information.add(0).writeU32(0);
    information.add(4).writeU32(0);
    information.add(8).writeU32(current.informationFlags >>> 0);
  }
  if (!needed.isNull()) needed.writeU32(12);
  return current.informationResult | 0;
}, 'int', ['pointer', 'int', 'pointer', 'uint', 'pointer'], 'stdcall');

const messageBox = new NativeCallback((owner, text, caption, type) => {
  const result = current.messageResult | 0;
  event('box=' + hex32(owner.toInt32() >>> 0) + ':' +
        hex32(text.toInt32() >>> 0) + ':' +
        hex32(caption.toInt32() >>> 0) + ':' + hex32(type) + ':' +
        hex32(result));
  return result;
}, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');

keepAlive.push(loadLibrary, getProcAddress, getActiveWindow,
               getLastActivePopup, getProcessWindowStation,
               getUserObjectInformation, messageBox);
function replaceImport(dllName, procedureName, replacement) {
  const slot = findImport(dllName, procedureName);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
replaceImport('KERNEL32.dll', 'LoadLibraryA', loadLibrary);
replaceImport('KERNEL32.dll', 'GetProcAddress', getProcAddress);
Interceptor.flush();

const cachedMessageBox = base.add(0x8c44);
const cachedGetActiveWindow = base.add(0x8c48);
const cachedGetLastActivePopup = base.add(0x8c4c);
const cachedGetProcessWindowStation = base.add(0x8c50);
const cachedGetUserObjectInformation = base.add(0x8c54);
const showMessageBox = new NativeFunction(
    base.add(0x4497), 'int',
    ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(showMessageBox);

function run(vector) {
  current = vector;
  trace = '';
  base.add(0x8920).writeU32(vector.heapType >>> 0);
  base.add(0x892c).writeU32(vector.version >>> 0);
  if (vector.preload) {
    cachedMessageBox.writePointer(messageBox);
    cachedGetActiveWindow.writePointer(getActiveWindow);
    cachedGetLastActivePopup.writePointer(getLastActivePopup);
    cachedGetProcessWindowStation.writePointer(
        vector.stationPresent ? getProcessWindowStation : ptr(0));
    cachedGetUserObjectInformation.writePointer(
        vector.informationPresent ? getUserObjectInformation : ptr(0));
  } else {
    cachedMessageBox.writePointer(ptr(0));
    cachedGetActiveWindow.writePointer(ptr(0));
    cachedGetLastActivePopup.writePointer(ptr(0));
    cachedGetProcessWindowStation.writePointer(ptr(0));
    cachedGetUserObjectInformation.writePointer(ptr(0));
  }
  const text = ptr(vector.text >>> 0);
  const caption = ptr(vector.caption >>> 0);
  const first = showMessageBox(
      text, caption, vector.type >>> 0, vector.heapType >>> 0,
      vector.version >>> 0);
  const second = showMessageBox(
      text, caption, vector.type >>> 0, vector.heapType >>> 0,
      vector.version >>> 0);
  return vector.name + '|' + trace + 'results=' + hex32(first >>> 0) + ':' +
      hex32(second >>> 0) + ';';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
