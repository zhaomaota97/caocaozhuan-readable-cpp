const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let state = null;
let record = null;
let container = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9,
            0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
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
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}
function blockId(pointer) {
  const value = pointer.toUInt32();
  if (state !== null && pointer.equals(state)) return 'state';
  if (container !== null && pointer.equals(container)) return 'container';
  if (value >= 0x23000000 && value < 0x23000100) return 'decoded';
  if (value >= 0x20000000 && value < 0x20010000)
    return 'allocated+' + hex32(value - 0x20000000);
  if (value >= 0x21000000 && value < 0x21004000)
    return 'source+' + hex32(value - 0x21000000);
  if (value >= 0x22000000 && value < 0x22001000)
    return 'reversed+' + hex32(value - 0x22000000);
  return 'other';
}

muteNativeAudioImports();

const initializeState = new NativeCallback(
    resource => {
      state = resource;
      trace += 'init=' + blockId(resource) + ';';
      return resource.toUInt32();
    }, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4032B0),
                    makeThiscallCallbackWrapper(initializeState, 0));

const selectIcon = new NativeCallback(
    (actionRecord, selector) => {
      trace += 'icon=' +
          (actionRecord.equals(record) ? 'record' : 'other') + ':' +
          hex32(selector) + ';';
      return current.icon;
    }, 'uint32', ['pointer', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x43FC48),
                    makeThiscallCallbackWrapper(selectIcon, 1));

const openResource = new NativeCallback(
    (resource, path) => {
      trace += 'open=' + blockId(resource) + ':' + path.readUtf8String() + ';';
      return current.open;
    }, 'uint32', ['pointer', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x41FB35),
                    makeThiscallCallbackWrapper(openResource, 1));

const containerExtent = new NativeCallback(
    (object, offset, firstIndex, count) => {
      trace += 'container=' +
          (object.equals(container) ? 'container' : 'other') + ':' +
          hex32(offset) + ':' + hex32(firstIndex) + ':' +
          hex32(count) + ';';
      switch (offset >>> 0) {
        case 0x37800: return 0x23000000;
        case 0: return 0x20000000;
        case 0x3F800: return 0x21000000;
        case 0x43800: return 0x22000000;
        default: return 0x24000000;
      }
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(containerExtent, 3));

const decodeResource = new NativeCallback(
    (resource, index, output) => {
      trace += 'decode=' + blockId(resource) + ':' + hex32(index) + ':' +
          blockId(output) + ';';
      return 1;
    }, 'uint32', ['pointer', 'uint32', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x41FC89),
                    makeThiscallCallbackWrapper(decodeResource, 2));

const closeResource = new NativeCallback(
    resource => {
      trace += 'close=' + blockId(resource) + ';';
      return 1;
    }, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4192C5),
                    makeThiscallCallbackWrapper(closeResource, 0));

const reverseRows = new NativeCallback(
    (width, rows, source, destination) => {
      trace += 'reverse=' + hex32(width) + ':' + hex32(rows) + ':' +
          blockId(source) + ':' + blockId(destination) + ';';
    }, 'void', ['uint32', 'uint32', 'pointer', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x41EE53), makeCdeclWrapper(reverseRows, 4));

const magnify = new NativeCallback(
    (source, destination, width, height) => {
      trace += 'magnify=' + blockId(source) + ':' + blockId(destination) + ':' +
          hex32(width) + ':' + hex32(height) + ';';
    }, 'void', ['pointer', 'pointer', 'uint32', 'uint32'], 'mscdecl');
Interceptor.replace(address(0x430A76), makeCdeclWrapper(magnify, 4));

const releaseState = new NativeCallback(
    resource => {
      trace += 'release=' + blockId(resource) + ';';
      return 1;
    }, 'uint32', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x4032D0),
                    makeThiscallCallbackWrapper(releaseState, 0));
Interceptor.flush();

const resetTarget = new NativeFunction(
    address(0x445C81), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(resetTarget);

function snapshot(vector) {
  current = vector;
  trace = '';
  state = null;
  record = Memory.alloc(0x20);
  container = address(0x4AE4C8);
  const target = Memory.alloc(0x20);
  target.add(4).writePointer(record);
  target.add(0x0D).writeU8(vector.selector);
  target.add(0x0E).writeU8(vector.orient);
  resetTarget(NULL, target);
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
