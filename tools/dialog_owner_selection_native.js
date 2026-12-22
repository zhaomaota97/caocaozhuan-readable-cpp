const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let receiver = null;
let children = [];
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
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

function label(object) {
  if (object === null || object.isNull()) return 0;
  if (receiver !== null && object.equals(receiver)) return 0x51000000;
  for (let index = 0; index < children.length; index += 1) {
    if (object.equals(children[index]))
      return current.alloc_sequence[index] >>> 0;
  }
  return object.toUInt32();
}

function valueAt(object, offset) {
  return object.add(offset).readU32() >>> 0;
}

const findOwner = new NativeCallback(window => {
  const numeric = u32(window);
  event('find:window=' + hex32(numeric));
  if (current.enumerating)
    return ptr(current.enum_owner[current.enum_index] >>> 0);
  if (!current.initialOwnerUsed) {
    current.initialOwnerUsed = true;
    return ptr(current.initial_owner >>> 0);
  }
  return ptr(current.owner_sequence[current.owner_index++] >>> 0);
}, 'pointer', ['int'], 'mscdecl');

const probeTracked = new NativeCallback(window => {
  event('probe:window=' + hex32(window));
  if (current.enumerating)
    return current.enum_probe[current.enum_index] >>> 0;
  if (!current.initialProbeUsed) {
    current.initialProbeUsed = true;
    return current.initial_probe >>> 0;
  }
  return 0;
}, 'uint', ['pointer'], 'mscdecl');

const attachWindow = new NativeCallback((object, window) => {
  event('attach:object=' + hex32(label(object)) + ':window=' +
        hex32(window));
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const nodeWindow = new NativeCallback(object => {
  event('nodewindow:object=' + hex32(object));
  return current.node_window_sequence[current.node_index++] >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

const getWindowLong = new NativeCallback((window, index) => {
  event('style:window=' + hex32(window) + ':index=' + hex32(index));
  if (!current.enumerating) return current.style | 0;
  return (current.enum_style[current.enum_index] | 0);
}, 'int', ['pointer', 'int'], 'stdcall');

const isWindowVisible = new NativeCallback(window => {
  event('visible:window=' + hex32(window));
  if (!current.enumerating) return current.visible | 0;
  return current.enum_visible[current.enum_index] | 0;
}, 'int', ['pointer'], 'stdcall');

const getThreadProcessId = new NativeCallback((window, processId) => {
  event('thread:window=' + hex32(window));
  if (!processId.isNull()) processId.writeU32(0);
  return 0x1234;
}, 'uint', ['pointer', 'pointer'], 'stdcall');

const enumerateThreadWindows = new NativeCallback(
    (thread, callback, parameter) => {
      event('enum:thread=' + hex32(thread));
      current.enumerating = true;
      for (let index = 0; index < current.enum_windows.length; index += 1) {
        const enumerate = new NativeFunction(
            callback, 'int', ['pointer', 'pointer'], 'stdcall');
        enumerate(ptr(current.enum_windows[index] >>> 0), parameter);
        current.enum_index += 1;
      }
      current.enumerating = false;
      return 1;
    }, 'int', ['uint', 'pointer', 'pointer'], 'stdcall');

const getParent = new NativeCallback(window => {
  event('parent:window=' + hex32(window));
  return ptr(current.parent_sequence[current.parent_index++] >>> 0);
}, 'pointer', ['pointer'], 'stdcall');

const allocateNode = new NativeCallback(size => {
  event('allocate:size=' + hex32(size));
  if (current.alloc_index >= children.length) return 0;
  return children[current.alloc_index++].toUInt32();
}, 'uint', ['uint'], 'mscdecl');

const constructNode = new NativeCallback(object => {
  event('construct:object=' + hex32(label(object)));
  return object;
}, 'pointer', ['pointer'], 'mscdecl');

keepAlive.push(findOwner, probeTracked, attachWindow, nodeWindow, getWindowLong,
               isWindowVisible, getThreadProcessId, enumerateThreadWindows,
               getParent, allocateNode, constructNode);

Interceptor.replace(address(0x46e7e6), findOwner);
Interceptor.replace(address(0x46e9f9), probeTracked);
Interceptor.replace(address(0x46e70c),
                    makeThiscallCallbackWrapper(attachWindow, 1, 1));
Interceptor.replace(address(0x472c90),
                    makeThiscallCallbackWrapper(nodeWindow, 0, 0));
Interceptor.replace(address(0x480fe0), allocateNode);
Interceptor.replace(address(0x40e410),
                    makeThiscallCallbackWrapper(constructNode, 0, 0));
replaceIat('GetWindowLongA', getWindowLong);
replaceIat('IsWindowVisible', isWindowVisible);
replaceIat('GetWindowThreadProcessId', getThreadProcessId);
replaceIat('EnumThreadWindows', enumerateThreadWindows);
replaceIat('GetParent', getParent);
Interceptor.flush();

const selectOwner = new NativeFunction(
    address(0x46e523), 'void', ['pointer', 'pointer', 'pointer'], 'thiscall');
const enumerateOwner = new NativeFunction(
    address(0x46e5ff), 'int', ['pointer', 'pointer'], 'stdcall');
keepAlive.push(selectOwner, enumerateOwner);

function prepare(vector) {
  current = vector;
  current.initialOwnerUsed = false;
  current.initialProbeUsed = false;
  current.owner_index = 0;
  current.node_index = 0;
  current.enum_index = 0;
  current.parent_index = 0;
  current.alloc_index = 0;
  current.enumerating = false;
  events = '';
  receiver = Memory.alloc(0x30);
  receiver.writeByteArray(new Array(0x30).fill(0xa5));
  children = [];
  for (let index = 0; index < 4; index += 1) {
    const child = Memory.alloc(0x20);
    child.writeByteArray(new Array(0x20).fill(0xa5));
    children.push(child);
  }
  keepAlive.push(receiver, ...children);
}

function snapshot(vector) {
  prepare(vector);
  let result = 0;
  let selection = 0;
  let cursor = 0;
  let linked = 0;
  let inherited = 0;
  if (vector.operation === 0xe523) {
    receiver.add(0x10).writeU32(0xdeadbeef);
    selectOwner(receiver, ptr(vector.selection >>> 0), ptr(vector.window >>> 0));
    selection = valueAt(receiver, 0x10);
  } else {
    receiver.add(0x0c).writeU32(0xdeadbeef);
    receiver.add(0x10).writeU32(vector.cursor_window >>> 0);
    const cursorState = Memory.alloc(4);
    cursorState.writePointer(receiver);
    keepAlive.push(cursorState);
    result = enumerateOwner(ptr(vector.window >>> 0), cursorState) | 0;
    const cursorPointer = cursorState.readPointer();
    cursor = label(cursorPointer);
    const linkedPointer = ptr(valueAt(receiver, 0x0c));
    linked = label(linkedPointer);
    inherited = linked === 0xdeadbeef ? 0xdeadbeef : valueAt(linkedPointer, 0x10);
  }
  return events + 'result=' + hex32(result) + ':selection=' +
      hex32(selection) + ':cursor=' + hex32(cursor) + ':link=' +
      hex32(linked) + ':inherited=' + hex32(inherited);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
