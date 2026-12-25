'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let profileIndex = 0;

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function hexBytes(text) {
  const result = [];
  for (let index = 0; index < text.length; index += 2) {
    result.push(parseInt(text.substr(index, 2), 16));
  }
  return result;
}

function hexText(pointer, size) {
  return Array.from(new Uint8Array(pointer.readByteArray(size)), value =>
    value.toString(16).padStart(2, '0')).join('');
}

const getModuleFileName = new NativeCallback((ignored, path, capacity) => {
  trace += 'module:' + current.moduleResult + ';';
  if (current.moduleResult === 0) return 0;
  const bytes = hexBytes(current.modulePathHex);
  path.writeByteArray(bytes);
  path.add(bytes.length).writeU8(0);
  return current.moduleResult >>> 0;
}, 'uint32', ['pointer', 'pointer', 'uint32'], 'stdcall');

const getPrivateProfileInt = new NativeCallback(
    (section, key, defaultValue, fileName) => {
  trace += 'ini:' + section.readUtf8String() + ':' + key.readUtf8String() +
      ':' + (defaultValue | 0) + ':' + fileName.readUtf8String() + ';';
  return current.profileValues[profileIndex++] >>> 0;
}, 'uint32', ['pointer', 'pointer', 'int32', 'pointer'], 'stdcall');

keepAlive.push(getModuleFileName, getPrivateProfileInt);
replaceSlot(base.add(0x7004), getModuleFileName);
replaceSlot(base.add(0x7000), getPrivateProfileInt);
Interceptor.flush();

try {
  const loadConfiguration = new NativeFunction(
      base.add(0x1000), 'void', [], 'mscdecl');
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    profileIndex = 0;
    base.add(0x9950).writeByteArray(new Uint8Array(0x7d0));
    base.add(0x9030).writeU32(0);
    base.add(0x9034).writeU32(0);
    base.add(0x9038).writeU16(0);
    base.add(0x903c).writeU32(0);
    loadConfiguration();
    const pathLength = base.add(0x9950).readUtf8String().length;
    return 'name=' + vector.name + ' trace=' + trace +
        ' path=' + hexText(base.add(0x9950), pathLength) +
        ' fast=' + base.add(0x9039).readU8() +
        ' hot=' + base.add(0x9030).readU32() +
        ' delay=' + base.add(0x9034).readU32() +
        ' autosave=' + base.add(0x9038).readU8() +
        ' slot=' + base.add(0x903c).readS32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
