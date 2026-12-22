const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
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

const initHandle = new NativeCallback(self => {
  event('init');
  self.writeU32(0);
  return self;
}, 'pointer', ['pointer'], 'mscdecl');

const openResource = new NativeCallback(() => {
  event('open');
  return current.open !== 0 ? 1 : 0;
}, 'uint8', ['pointer', 'pointer'], 'mscdecl');

const decodeResource = new NativeCallback((_resource, index, output) => {
  event('decode:index=' + hex32(index) + ':output=' +
        (output.isNull() ? 'no' : 'yes'));
  if (!output.isNull()) output.writeU8(0xa5);
  return current.decoded_size >>> 0;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');

const closeHandle = new NativeCallback(() => {
  event('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const destroyHandle = new NativeCallback(() => {
  event('destroy');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

keepAlive.push(initHandle, openResource, decodeResource, closeHandle,
               destroyHandle);
muteNativeAudioImports();
Interceptor.replace(address(0x4032b0),
                    makeThiscallCallbackWrapper(initHandle, 0, 0));
Interceptor.replace(address(0x41fb35),
                    makeThiscallCallbackWrapper(openResource, 1, 1));
Interceptor.replace(address(0x41c350),
                    makeThiscallCallbackWrapper(decodeResource, 2, 2));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeHandle, 0, 0));
Interceptor.replace(address(0x4032d0),
                    makeThiscallCallbackWrapper(destroyHandle, 0, 0));
Interceptor.flush();

const loadResource = new NativeFunction(
    address(0x41b51e), 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
keepAlive.push(loadResource);
const path = Memory.allocUtf8String('progress.e5s');
keepAlive.push(path);

function snapshot(vector) {
  current = vector;
  events = '';
  const output = Memory.alloc(0x20);
  output.writeByteArray(new Array(0x20).fill(0));
  const argument = vector.output_present !== 0 ? output : ptr(0);
  const result = loadResource(path, vector.index | 0, argument) >>> 0;
  keepAlive.push(output);
  return events + 'result=' + hex32(result) +
      ':output=' + hex32(output.readU8());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
