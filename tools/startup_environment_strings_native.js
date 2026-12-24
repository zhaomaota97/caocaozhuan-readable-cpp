const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }

function parseHex(text) {
  const result = [];
  for (let index = 0; index < text.length; index += 2) {
    result.push(parseInt(text.substring(index, index + 2), 16));
  }
  return result;
}

function hexMemory(pointer, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}

let trace = '';
let currentVector = null;
let currentWide = null;
let currentAnsi = null;
let currentAllocation = null;
let allocationSize = 0;

const getWide = new NativeCallback(() => {
  trace += 'get-wide;';
  return currentVector.wideAvailable ? currentWide : ptr(0);
}, 'pointer', [], 'stdcall');
const getAnsi = new NativeCallback(() => {
  trace += 'get-ansi;';
  return currentVector.ansiAvailable ? currentAnsi : ptr(0);
}, 'pointer', [], 'stdcall');
const freeWide = new NativeCallback(() => {
  trace += 'free-wide;';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const freeAnsi = new NativeCallback(() => {
  trace += 'free-ansi;';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const wideToAnsi = new NativeCallback((_codePage, _flags, wide, wideCount,
                                      output) => {
  if (output.isNull()) {
    trace += 'wide-size:' + wideCount + ';';
    return currentVector.conversionMode === 0 ? 0 : wideCount;
  }
  trace += 'wide-convert:' + wideCount + ';';
  if (currentVector.conversionMode === 2) return 0;
  for (let index = 0; index < wideCount; index += 1) {
    output.add(index).writeU8(wide.add(index * 2).readU8());
  }
  return wideCount;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'pointer',
           'pointer'], 'stdcall');
const allocate = new NativeCallback(size => {
  trace += 'alloc:' + (size >>> 0) + ';';
  if (!currentVector.allocationAvailable) return ptr(0);
  allocationSize = size >>> 0;
  currentAllocation = Memory.alloc(Math.max(allocationSize, 1));
  keepAlive.push(currentAllocation);
  return currentAllocation;
}, 'pointer', ['uint'], 'mscdecl');
const release = new NativeCallback(pointer => {
  trace += pointer.equals(currentAllocation) ?
      'release-converted;' : 'release-other;';
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(getWide, getAnsi, freeWide, freeAnsi, wideToAnsi, allocate,
               release);

address(0x486170).writePointer(getWide);
address(0x486174).writePointer(getAnsi);
address(0x486178).writePointer(freeWide);
address(0x486180).writePointer(freeAnsi);
address(0x48616c).writePointer(wideToAnsi);
Interceptor.replace(address(0x482890), allocate);
Interceptor.replace(address(0x482940), release);
const convertEnvironment = new NativeFunction(
    address(0x483370), 'pointer', [], 'mscdecl');
keepAlive.push(convertEnvironment);
const modeSlot = address(0x4bcde0);

try {
  const rows = vectors.map(vector => {
    const wideBytes = parseHex(vector.wideHex);
    const ansiBytes = parseHex(vector.ansiHex);
    currentWide = Memory.alloc(Math.max(wideBytes.length, 1));
    currentAnsi = Memory.alloc(Math.max(ansiBytes.length, 1));
    currentWide.writeByteArray(wideBytes);
    currentAnsi.writeByteArray(ansiBytes);
    keepAlive.push(currentWide, currentAnsi);
    currentVector = vector;
    currentAllocation = null;
    allocationSize = 0;
    modeSlot.writeU32(vector.mode >>> 0);
    trace = '';

    const result = convertEnvironment();
    let rendered = 'null';
    if (!result.isNull()) rendered = hexMemory(result, allocationSize);
    return 'name=' + vector.name + ' trace=' + trace + ' result=' + rendered +
        ' mode=' + modeSlot.readU32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
