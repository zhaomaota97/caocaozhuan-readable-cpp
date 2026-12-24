const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(va) { return moduleBase.add(va - 0x400000); }

function hexBytes(pointer, count) {
  let result = '';
  for (let index = 0; index < count; index += 1) {
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}

function hexUtf8(pointer) {
  if (pointer.isNull()) return '';
  return hexBytes(pointer, pointer.readUtf8String().length);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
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

muteNativeAudioImports();

const getStandardHandle = new NativeCallback(selector => {
  trace += 'std:' + (selector >>> 0) + ';';
  return current.standardHandle >>> 0;
}, 'uint', ['uint'], 'stdcall');

const writeFile = new NativeCallback((handle, bytes, count, written) => {
  trace += 'write:handle=' + (handle >>> 0) + ':count=' + (count >>> 0) +
      ':hex=' + hexBytes(bytes, count >>> 0) + ':result=' +
      current.writeResult + ';';
  if (!written.isNull()) written.writeU32(count >>> 0);
  return current.writeResult;
}, 'int', ['uint', 'pointer', 'uint', 'pointer', 'pointer'], 'stdcall');

const getModuleFileName = new NativeCallback((module, path, capacity) => {
  trace += 'module:' + (module >>> 0) + ':capacity=' + (capacity >>> 0) +
      ':result=' + current.pathResult + ';';
  if (current.pathResult === 0) return 0;
  const count = Math.min(current.pathBytes.length + 1, capacity >>> 0);
  if (count !== 0) {
    path.writeByteArray(current.pathBytes.slice(0, count - 1));
    path.add(count - 1).writeU8(0);
  }
  return current.pathResult;
}, 'uint', ['uint', 'pointer', 'uint'], 'stdcall');

const messageBox = new NativeCallback((text, caption, type) => {
  trace += 'box:caption=' + hexUtf8(caption) + ':type=' + (type >>> 0) +
      ':text=' + hexUtf8(text) + ':result=' + current.boxResult + ';';
  return current.boxResult;
}, 'int', ['pointer', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(getStandardHandle, writeFile, getModuleFileName, messageBox);
address(0x486158).writePointer(getStandardHandle);
address(0x48610c).writePointer(writeFile);
address(0x486184).writePointer(getModuleFileName);
Interceptor.replace(address(0x484ad0), messageBox);

const reportRuntimeError = new NativeFunction(
    address(0x483c40), 'void', ['uint'], 'mscdecl');
keepAlive.push(reportRuntimeError);
const knownIdentifiers = new Set([
  0x02, 0x08, 0x09, 0x0a, 0x10, 0x11, 0x12, 0x13, 0x18, 0x19, 0x1a,
  0x1b, 0x1c, 0x78, 0x79, 0x7a, 0xfc, 0xff,
]);

try {
  const rows = vectors.map(vector => {
    current = vector;
    current.pathBytes = [];
    for (let index = 0; index < vector.pathHex.length; index += 2) {
      current.pathBytes.push(parseInt(vector.pathHex.substring(index, index + 2), 16));
    }
    trace = '';
    address(0x4bcca0).writeU32(vector.shutdownMode >>> 0);
    address(0x48f324).writeU32(vector.diagnosticMode >>> 0);
    const directMode = vector.shutdownMode === 1 ||
        (vector.shutdownMode === 0 && vector.diagnosticMode === 1);
    if (directMode && knownIdentifiers.has(vector.identifier)) {
      trace += vector.startupPresent
          ? 'stderr:1:' + (vector.startupHandle >>> 0) + ';'
          : 'stderr:0;';
    }
    if (vector.startupPresent) {
      const chunk = Memory.alloc(0x100);
      chunk.add(0x10).writeU32(vector.startupHandle >>> 0);
      address(0x4bd780).writePointer(chunk);
      keepAlive.push(chunk);
    } else {
      address(0x4bd780).writePointer(ptr(0));
    }

    reportRuntimeError(vector.identifier >>> 0);
    return 'name=' + vector.name + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
