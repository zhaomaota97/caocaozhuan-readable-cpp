const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }
function zero(pointer, size) {
  pointer.writeByteArray(new Array(size).fill(0));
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
let callbackResult = 0;
let expectedTable = null;
let expectedFrame = null;
let expectedHandler = null;
let expectedUnwind = null;
const callback = new NativeCallback((code, frame) => {
  trace += 'callback:' + (code >>> 0) + ':' +
      (frame.readPointer().isNull() ? '0' : 'R') + ':' +
      frame.add(4).readU32() + ':' +
      (frame.add(0x10).readPointer().equals(expectedTable) ? 'T' : '0') + ':' +
      (frame.add(0x14).readPointer().equals(expectedFrame) ? 'F' : '0') + ':' +
      (frame.add(0x18).readPointer().equals(expectedHandler) ? 'H' : '0') + ':' +
      (frame.add(0x1C).readPointer().equals(expectedUnwind) ? 'U' : '0') + ':' +
      (frame.add(0x20).readPointer().equals(address(0x480daa)) ? 'C' : '0') +
      ';';
  return callbackResult;
}, 'uint', ['uint', 'pointer'], 'mscdecl');
keepAlive.push(callback);

const target = new NativeFunction(
    address(0x480d10), 'uint',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer',
     'pointer'], 'mscdecl');
keepAlive.push(target);
const callbackSlot = address(0x4bccac);
callbackSlot.writePointer(callback);
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const record = Memory.alloc(4);
    const frame = Memory.alloc(0x40);
    const table = Memory.alloc(0x40);
    const handler = Memory.alloc(0x40);
    const unwind = Memory.alloc(0x40);
    zero(frame, 0x40);
    zero(table, 0x40);
    zero(handler, 0x40);
    zero(unwind, 0x40);
    record.writeU32(vector.exceptionCode);
    expectedTable = table;
    expectedFrame = frame;
    expectedHandler = handler;
    expectedUnwind = unwind;
    callbackResult = vector.callbackResult >>> 0;
    trace = '';
    const result = target(record, frame, ptr(vector.callerContext),
                          ptr(0x55555555), table, handler, unwind) >>> 0;
    return 'name=' + vector.name + ' result=' +
        result.toString(16).padStart(8, '0') + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
