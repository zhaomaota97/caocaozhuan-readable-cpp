const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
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
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

let trace = '';
let nestedResult = 0;
const terminate = new NativeCallback(() => {
  trace += 'terminate;';
}, 'void', [], 'mscdecl');
const dispatchCpp = new NativeCallback(
    (record, frame, context, unwindData, metadata, flag, object, original) => {
      trace += 'cpp:' + flag + ';';
    }, 'void',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'uint', 'pointer',
     'pointer'], 'mscdecl');
const cleanup = new NativeCallback((frame, state, metadata, stop) => {
  trace += 'cleanup:' + (frame.isNull() ? '0' : 'F') +
      (state.isNull() ? '0' : 'S') + ':' + stop + ';';
}, 'void', ['pointer', 'pointer', 'pointer', 'int'], 'mscdecl');
const nested = new NativeCallback(
    (record, frame, context, unwindData, metadata, object, original, flag) => {
      trace += 'nested;';
      return nestedResult;
    }, 'uint',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer',
     'pointer', 'uint'], 'mscdecl');
keepAlive.push(terminate, dispatchCpp, cleanup, nested);
Interceptor.replace(address(0x482800), terminate);
Interceptor.replace(address(0x481df0), dispatchCpp);
Interceptor.replace(address(0x482170), cleanup);
const target = new NativeFunction(
    address(0x481d20), 'uint',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer',
     'pointer', 'uint'], 'mscdecl');
keepAlive.push(target);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const record = Memory.alloc(0x40);
    record.writeByteArray(new Array(0x40).fill(0));
    const metadata = Memory.alloc(0x10);
    metadata.writeU32(vector.metadataVersion);
    metadata.add(4).writeU32(vector.metadataSecond);
    metadata.add(8).writePointer(ptr(0));
    metadata.add(12).writeU32(vector.metadataFourth);
    record.writeU32(vector.recordCode);
    record.add(4).writeU32(vector.recordFlags);
    record.add(0x10).writeU32(3);
    record.add(0x14).writeU32(vector.informationZero);
    const information = Memory.alloc(0x20);
    information.add(8).writePointer(
        vector.nestedHandlerPresent ? nested : ptr(0));
    record.add(0x1c).writePointer(information);
    trace = '';
    nestedResult = vector.nestedResult >>> 0;
    const result = target(record, Memory.alloc(0x20), ptr(0x11111111), 
        ptr(0x22222222), metadata,
        vector.catchObjectPresent ? Memory.alloc(4) : ptr(0),
        Memory.alloc(0x20), 0x33333333) >>> 0;
    return 'name=' + vector.name + ' result=' + hex32(result) + ' trace=' +
        trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
