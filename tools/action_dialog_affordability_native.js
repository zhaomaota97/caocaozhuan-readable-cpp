const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const entryTable = 0x4a1140;
const secondaryTable = 0x4aeb68;
const dialog = 0x55550000;
const commandReceiver = 0x66660000;
const keepAlive = [];
let current = null;
let events = '';
let currentCalls = 0;
let currentValue = 0;
let classCalls = 0;
let fieldCalls = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function entryIndex(value) {
  return Math.floor(((u32(value) - entryTable) >>> 0) / 0x19);
}
function classIndex(value) {
  return Math.floor(((u32(value) - secondaryTable) >>> 0) / 0x28);
}
function fnv1a(bytes, count) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < count; index += 1) {
    hash ^= bytes.add(index).readU8();
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash >>> 0;
}
function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}
function replaceImport(name, callback) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

const currentField = new NativeCallback(() => {
  if (currentCalls === 0) currentValue = current.current_before >>> 0;
  currentCalls += 1;
  event('current=' + hex32(currentValue));
  return currentValue >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const band = new NativeCallback(() => {
  event('band=' + hex32(current.band));
  return current.band & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const identity = new NativeCallback(object => {
  event('identity=' + hex32(entryIndex(object)));
  return object;
}, 'pointer', ['pointer'], 'mscdecl');
const condition = new NativeCallback((entry, modifier) => {
  event('condition=' + hex32(entryIndex(entry)) + ':' +
        (((modifier & 0xffffff00) >>> 0) ? '1' : '0') + ':' +
        hex32(modifier & 0xff) + ':' + hex32(current.condition));
  return current.condition >>> 0;
}, 'uint32', ['pointer', 'uint32'], 'mscdecl');
const beginCapture = new NativeCallback(() => {
  event('capture');
}, 'void', ['pointer'], 'mscdecl');
const classValue = new NativeCallback(() => {
  const value = classCalls === 0 ? current.class_first : current.class_second;
  classCalls += 1;
  event('class=' + hex32(value));
  return value >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const field = new NativeCallback(object => {
  event('field=' + hex32(classIndex(object)));
  const value = fieldCalls === 0 ? current.object_first : current.object_second;
  fieldCalls += 1;
  return value >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const display = new NativeCallback((window, object, text, mode) => {
  const primary = mode === 2;
  event('display=' + (primary ? 'primary' : 'secondary') + ':' +
        hex32(object) + ':' +
        (text.isNull() ? 'null' : 'formatted') + ':' + hex32(mode));
  return (primary ? current.primary_result : current.secondary_result) >>> 0;
}, 'uint32', ['pointer', 'uint32', 'pointer', 'int'], 'mscdecl');
const beginUpdate = new NativeCallback(() => {
  event('begin-update');
}, 'void', ['pointer'], 'mscdecl');
const deleteByValue = new NativeCallback(() => {
  event('delete=selected');
  return 1;
}, 'uint8', ['pointer'], 'mscdecl');
const layout = new NativeCallback(() => {
  event('layout');
}, 'void', ['pointer'], 'mscdecl');
const endUpdate = new NativeCallback(() => {
  event('end-update');
}, 'void', ['pointer'], 'mscdecl');
const addCurrent = new NativeCallback((object, value) => {
  event('add-current=' + hex32(value));
  currentValue = current.current_after >>> 0;
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const setDialogInt = new NativeCallback((window, identifier, value, signed) => {
  event('set-int=' + hex32(identifier) + ':' + hex32(value) + ':' +
        hex32(signed));
  return 1;
}, 'int', ['pointer', 'int', 'uint32', 'int'], 'stdcall');
const actionIcon = new NativeCallback((object, index) => {
  event('icon=' + hex32(index & 0xff) + ':' + hex32(current.icon));
  return current.icon & 0xff;
}, 'uint8', ['pointer', 'uint32'], 'mscdecl');
const adjust = new NativeCallback((object, value) => {
  event('adjust=' + hex32(value & 0xff) + ':' + hex32(current.adjust));
  return current.adjust & 0xff;
}, 'uint8', ['pointer', 'uint32'], 'mscdecl');
const registerCommand = new NativeCallback((object, value) => {
  event('register=' +
        (u32(object) === commandReceiver ? 'command' : 'other') + ':' +
        hex32(value & 0xff));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const postMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('post=' + hex32(message) + ':' + hex32(wparam) + ':' +
        hex32(lparam));
  return 1;
}, 'int', ['pointer', 'uint32', 'uint32', 'int'], 'stdcall');
const release = new NativeCallback(() => {
  event('release');
}, 'void', ['pointer'], 'mscdecl');
const format = new NativeCallback((output, formatText, third, fourth, fifth) => {
  const rva = ((u32(formatText) - u32(moduleBase)) + 0x400000) >>> 0;
  if (rva === 0x486df8) {
    event('format=primary:' + hex32(entryIndex(third)) + ':' + hex32(fourth));
  } else if (rva === 0x486dd8) {
    event('format=secondary:' + (((third & 0xffffff00) >>> 0) ? '1' : '0') +
          ':' + hex32(third & 0xff) + ':' + hex32(entryIndex(fourth)) + ':' +
          hex32(fifth));
  } else {
    event('format=conversion:' + (((third & 0xffffff00) >>> 0) ? '1' : '0') +
          ':' + hex32(third & 0xff) + ':' + hex32(entryIndex(fourth)) + ':' +
          hex32(entryIndex(fifth)));
  }
  output.writeUtf8String('formatted');
  return 9;
}, 'int', ['pointer', 'pointer', 'uint32', 'uint32', 'uint32'], 'mscdecl');

keepAlive.push(condition, currentField, band, identity, beginCapture, classValue,
               field, display, beginUpdate, deleteByValue, layout, endUpdate,
               addCurrent, actionIcon, adjust, registerCommand, release,
               format);
Interceptor.replace(address(0x40c7a9), makeThiscallReplacement(condition, 1));
Interceptor.replace(address(0x40e1d0), makeThiscallReplacement(currentField, 0));
Interceptor.replace(address(0x40c6ea), makeThiscallReplacement(band, 0));
Interceptor.replace(address(0x45f710), makeThiscallReplacement(identity, 0));
Interceptor.replace(address(0x463e67), makeThiscallReplacement(beginCapture, 0));
Interceptor.replace(address(0x40d28f), makeThiscallReplacement(classValue, 0));
Interceptor.replace(address(0x41a170), makeThiscallReplacement(field, 0));
Interceptor.replace(address(0x46d9a4), display);
Interceptor.replace(address(0x463f36), makeThiscallReplacement(beginUpdate, 0));
Interceptor.replace(address(0x463dfa), makeThiscallReplacement(deleteByValue, 1));
Interceptor.replace(address(0x4640cd), makeThiscallReplacement(layout, 0));
Interceptor.replace(address(0x463f67), makeThiscallReplacement(endUpdate, 0));
Interceptor.replace(address(0x40dbed), makeThiscallReplacement(addCurrent, 1));
Interceptor.replace(address(0x40d51b), makeThiscallReplacement(actionIcon, 1));
Interceptor.replace(address(0x40da45), makeThiscallReplacement(adjust, 1));
Interceptor.replace(address(0x46b6b6), makeThiscallReplacement(registerCommand, 1));
Interceptor.replace(address(0x463e95), makeThiscallReplacement(release, 0));
replaceImport('SetDlgItemInt', setDialogInt);
replaceImport('PostMessageA', postMessage);
replaceImport('wsprintfA', format);
Interceptor.flush();

const applyFunction = new NativeFunction(
    address(0x46b043), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(applyFunction);

function snapshot(vector) {
  current = vector;
  events = '';
  currentCalls = 0;
  currentValue = 0;
  classCalls = 0;
  fieldCalls = 0;
  const receiver = Memory.alloc(0x700);
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  receiver.add(0x0c).writeU32(dialog);
  receiver.add(0x50).writeU32(commandReceiver);
  const selected = Memory.alloc(3);
  selected.writeU8(vector.entry & 0xff);
  selected.add(1).writeU8(vector.slot & 0xff);
  selected.add(2).writeU8(vector.modifier & 0xff);
  applyFunction(receiver, selected);
  events += 'receiver=' + hex32(fnv1a(receiver, 0x700)) + ';';
  return events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
