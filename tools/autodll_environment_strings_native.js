'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

function hexBytes(pointer, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}

function parseHex(text) {
  const result = [];
  for (let index = 0; index < text.length; index += 2) {
    result.push(parseInt(text.substring(index, index + 2), 16));
  }
  return result;
}

let trace = '';
let current = null;
let currentWide = null;
let currentAnsi = null;
let allocation = null;
let allocationSize = 0;

const getWide = new NativeCallback(() => {
  trace += 'get-wide;';
  return current.wideAvailable ? currentWide : ptr(0);
}, 'pointer', [], 'stdcall');
const getAnsi = new NativeCallback(() => {
  trace += 'get-ansi;';
  return current.ansiAvailable ? currentAnsi : ptr(0);
}, 'pointer', [], 'stdcall');
const freeWide = new NativeCallback(() => {
  trace += 'free-wide;';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const freeAnsi = new NativeCallback(() => {
  trace += 'free-ansi;';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const convert = new NativeCallback((_codePage, _flags, wide, count, output) => {
  if (output.isNull()) {
    trace += 'wide-size:' + count + ';';
    return current.conversionMode === 0 ? 0 : count;
  }
  trace += 'wide-convert:' + count + ';';
  if (current.conversionMode === 2) return 0;
  for (let index = 0; index < count; index += 1) {
    output.add(index).writeU8(wide.add(index * 2).readU8());
  }
  return count;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'pointer',
           'pointer'], 'stdcall');
const getLastError = new NativeCallback(() => {
  trace += 'last-error:' + current.lastError + ';';
  return current.lastError >>> 0;
}, 'uint', [], 'stdcall');
const allocate = new NativeCallback(size => {
  trace += 'alloc:' + (size >>> 0) + ';';
  if (!current.allocationAvailable) return ptr(0);
  allocationSize = size >>> 0;
  allocation = Memory.alloc(Math.max(allocationSize, 1));
  keepAlive.push(allocation);
  return allocation;
}, 'pointer', ['uint'], 'mscdecl');
const release = new NativeCallback(pointer => {
  trace += pointer.equals(allocation) ? 'release-converted;' :
      'release-other;';
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(getWide, getAnsi, freeWide, freeAnsi, convert, getLastError,
               allocate, release);

Memory.protect(base.add(0x7000), Process.pageSize, 'rw-');
base.add(0x7084).writePointer(getWide);
base.add(0x7080).writePointer(convert);
base.add(0x707c).writePointer(freeWide);
base.add(0x7078).writePointer(getAnsi);
base.add(0x7074).writePointer(freeAnsi);
base.add(0x7048).writePointer(getLastError);
Interceptor.replace(base.add(0x3e52), allocate);
Interceptor.replace(base.add(0x1a99), release);
Interceptor.flush();

const convertEnvironment = new NativeFunction(
    base.add(0x20e4), 'pointer', [], 'mscdecl');
keepAlive.push(convertEnvironment);
const modeSlot = base.add(0xa298);

try {
  const rows = vectors.map(vector => {
    const wideBytes = parseHex(vector.wideHex);
    const ansiBytes = parseHex(vector.ansiHex);
    currentWide = Memory.alloc(Math.max(wideBytes.length, 1));
    currentAnsi = Memory.alloc(Math.max(ansiBytes.length, 1));
    if (wideBytes.length !== 0) currentWide.writeByteArray(wideBytes);
    if (ansiBytes.length !== 0) currentAnsi.writeByteArray(ansiBytes);
    keepAlive.push(currentWide, currentAnsi);
    current = vector;
    allocation = null;
    allocationSize = 0;
    modeSlot.writeU32(vector.mode >>> 0);
    trace = '';
    const result = convertEnvironment();
    const rendered = result.isNull() ? 'null' :
        hexBytes(result, allocationSize);
    return 'name=' + vector.name + ' trace=' + trace + ' result=' +
        rendered + ' mode=' + modeSlot.readU32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
