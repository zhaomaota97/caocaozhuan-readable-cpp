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
let handlerResult = 0;
const copy = new NativeCallback((record, frame, handler, descriptor) => {
  trace += 'copy:' + (record.isNull() ? '0' : 'R') +
      (frame.isNull() ? '0' : 'F') + (handler.isNull() ? '0' : 'H') +
      (descriptor.isNull() ? '0' : 'D') + ';';
  return 0;
}, 'uint', ['pointer', 'pointer', 'pointer', 'pointer'], 'mscdecl');
const unwind = new NativeCallback((frame, record) => {
  trace += 'unwind:' + (frame.isNull() ? '0' : 'F') +
      (record.isNull() ? '0' : 'R') + ';';
}, 'void', ['pointer', 'pointer'], 'stdcall');
const cleanup = new NativeCallback((frame, state, table, start) => {
  trace += 'cleanup:' + (frame.isNull() ? '0' : 'F') +
      (state.isNull() ? '0' : 'S') + (table.isNull() ? '0' : 'T') + ':' +
      start + ';';
}, 'void', ['pointer', 'pointer', 'pointer', 'int'], 'mscdecl');
const handler = new NativeCallback(
    (record, frame, catchType, table, callback, state, callType) => {
      trace += 'handler:' + (record.isNull() ? '0' : 'R') +
          (frame.isNull() ? '0' : 'F') + (catchType.isNull() ? '0' : 'C') +
          (table.isNull() ? '0' : 'T') + (callback.isNull() ? '0' : 'B') +
          ':' + state + ':' + callType + ';';
      return handlerResult;
    }, 'uint',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'uint', 'int'],
    'mscdecl');
const resume = new NativeCallback((continuation, registration) => {
  trace += 'resume:' + hex32(continuation) + ':' +
      (registration.isNull() ? '0' : 'F') + ';';
}, 'void', ['pointer', 'pointer'], 'stdcall');
keepAlive.push(copy, unwind, cleanup, handler, resume);

Interceptor.replace(address(0x482460), copy);
Interceptor.replace(address(0x480be0), unwind);
Interceptor.replace(address(0x482170), cleanup);
Interceptor.replace(address(0x4822e0), handler);
Interceptor.replace(address(0x480b90), resume);

const target = new NativeFunction(
    address(0x482250), 'void',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer',
     'pointer', 'pointer', 'uint', 'pointer'], 'mscdecl');
keepAlive.push(target);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    try {
      const frame = Memory.alloc(0x40);
      frame.writeByteArray(new Array(0x40).fill(0));
      const record = Memory.alloc(0x20);
      const catchType = Memory.alloc(0x20);
      const unwindData = Memory.alloc(0x20);
      const table = Memory.alloc(0x20);
      const descriptor = Memory.alloc(0x20);
      descriptor.add(0x0c).writeU32(0x11111111);
      const entry = Memory.alloc(8);
      entry.writeS32(vector.chainNext | 0);
      entry.add(4).writeS32(vector.chainEnd | 0);
      trace = '';
      handlerResult = vector.handlerResult >>> 0;
      target(record, frame, catchType, unwindData, table, descriptor,
             vector.copyPresent ? Memory.alloc(0x20) : ptr(0), entry,
             vector.handlerState >>> 0, vector.unwindFramePresent ?
                 frame.add(4) : ptr(0));
      return 'name=' + vector.name + ' index=' + hex32(frame.add(8).readU32()) +
          ' trace=' + trace;
    } catch (error) {
      throw new Error(vector.name + ': ' + (error.stack || String(error)));
    }
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
