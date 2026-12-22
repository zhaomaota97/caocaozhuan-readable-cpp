const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let holder = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function hexByte(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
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

muteNativeAudioImports();

const initHolder = new NativeCallback(self => {
  event('init');
  self.writePointer(ptr(0));
  holder = self;
  return self;
}, 'pointer', ['pointer'], 'mscdecl');
const openExisting = new NativeCallback((_self, filename, mode) => {
  event('open:name=' + filename.readUtf8String() +
        ':mode=' + hex32(mode));
  return current.existing !== 0 ? 1 : 0;
}, 'uint', ['pointer', 'pointer', 'uint'], 'mscdecl');
const currentDirectoryPath = new NativeCallback(filename => {
  event('path:name=' + filename.readUtf8String());
  return fixturePath;
}, 'pointer', ['pointer'], 'mscdecl');
const openOrCreate = new NativeCallback((_self, _path) => {
  event('create');
  return 1;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const writeAt = new NativeCallback((_self, offset, buffer, bytes) => {
  let sum = 0;
  for (let index = 0; index < bytes; index += 1)
    sum = (sum + buffer.add(index).readU8()) & 0xff;
  event('write:offset=' + hex32(offset) + ':length=' + hex32(bytes) +
        ':sum=' + hexByte(sum) + ':content=' +
        hexByte(bytes === 0 ? 0 : buffer.readU8()));
  return bytes;
}, 'uint', ['pointer', 'uint', 'pointer', 'uint'], 'mscdecl');
const readAt = new NativeCallback((_self, offset, buffer, bytes) => {
  event('read:index=' + hex32(offset) + ':length=' + hex32(bytes));
  if (bytes !== 0) {
    buffer.writeU8(current.read_value);
    return 1;
  }
  return 0;
}, 'uint', ['pointer', 'uint', 'pointer', 'uint'], 'mscdecl');
const closeHandle = new NativeCallback((_self) => {
  event('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const releaseHandle = new NativeCallback((_self) => {
  event('release');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const fixturePath = Memory.allocUtf8String('C:\\fixture\\SVCMN.E5S');
keepAlive.push(initHolder, openExisting, currentDirectoryPath, openOrCreate,
               writeAt, readAt, closeHandle, releaseHandle, fixturePath);

Interceptor.replace(address(0x403320),
                    makeThiscallCallbackWrapper(initHolder, 0, 0));
Interceptor.replace(address(0x418f5c),
                    makeThiscallCallbackWrapper(openExisting, 2, 2));
Interceptor.replace(address(0x418ed4), currentDirectoryPath);
Interceptor.replace(address(0x4190bb),
                    makeThiscallCallbackWrapper(openOrCreate, 1, 1));
Interceptor.replace(address(0x41929a),
                    makeThiscallCallbackWrapper(writeAt, 3, 3));
Interceptor.replace(address(0x419184),
                    makeThiscallCallbackWrapper(readAt, 3, 3));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeHandle, 0, 0));
Interceptor.replace(address(0x418f49),
                    makeThiscallCallbackWrapper(releaseHandle, 0, 0));
Interceptor.flush();

const writeBlock = new NativeFunction(
    address(0x41a1b0), 'void', ['uint', 'uint8'], 'mscdecl');
const readBlock = new NativeFunction(
    address(0x41a284), 'uint8', ['uint'], 'mscdecl');
keepAlive.push(writeBlock, readBlock);

function snapshot(vector) {
  current = vector;
  events = '';
  holder = null;
  let output = 0;
  if (vector.function === 0x41a1b0)
    writeBlock(vector.selector, vector.value);
  else if (vector.function === 0x41a284)
    output = readBlock(vector.selector) & 0xff;
  else
    return 'unsupported-function';
  return events + 'output=' + hexByte(output);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
