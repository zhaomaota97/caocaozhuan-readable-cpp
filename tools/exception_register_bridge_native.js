const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

function label(actual, expected, name) {
  return actual.equals(expected) ? name : 'MISMATCH';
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

const dispatch = new NativeCallback(
    (exceptionRecord, frame, context, frameFlags, incomingRegister,
     dispatcherData, object, state) => {
      trace += 'dispatch:';
      trace += label(exceptionRecord, current.exceptionRecord, 'RECORD');
      trace += ':' + label(frame, current.frame, 'FRAME');
      trace += ':' + hex8(context) + ':' + hex8(frameFlags) + ':';
      trace += label(incomingRegister, current.incomingRegister, 'INCOMING');
      trace += ':' + (dispatcherData.isNull() ? 'NULL' : 'MISMATCH');
      trace += ':' + (object.isNull() ? 'NULL' : 'MISMATCH');
      trace += ':' + hex8(state) + '/';
      return current.result >>> 0;
    },
    'uint32',
    ['pointer', 'pointer', 'uint32', 'uint32', 'pointer', 'pointer',
     'pointer', 'uint32'],
    'mscdecl');
keepAlive.push(dispatch);
Interceptor.replace(address(0x00481D20), dispatch);
Interceptor.flush();

const invokeCode = [
  0x55, 0x89, 0xe5, 0xfc,
  0x8b, 0x45, 0x08,
  0xff, 0x75, 0x18,
  0xff, 0x75, 0x14,
  0xff, 0x75, 0x10,
  0xff, 0x75, 0x0c,
];
const callOffset = invokeCode.length;
invokeCode.push(0xe8, 0, 0, 0, 0);
const nextOffset = invokeCode.length;
invokeCode.push(0x83, 0xc4, 0x10, 0x5d, 0xc3);
const invokeStub = Memory.alloc(invokeCode.length);
Memory.patchCode(invokeStub, invokeCode.length,
                 cursor => cursor.writeByteArray(invokeCode));
invokeStub.add(callOffset + 1).writeS32(
    address(0x00480C40).sub(invokeStub.add(nextOffset)).toInt32());
const invoke = new NativeFunction(
    invokeStub, 'uint32',
    ['uint32', 'pointer', 'pointer', 'uint32', 'uint32'], 'mscdecl');
keepAlive.push(invokeStub, invoke);

muteNativeAudioImports();

function run(vector) {
  const exceptionRecord = ptr(vector.exceptionRecord >>> 0);
  const frame = ptr(vector.frame >>> 0);
  const incomingRegister = ptr(vector.incomingRegister >>> 0);
  current = {
    exceptionRecord,
    frame,
    incomingRegister,
    result: vector.result >>> 0,
  };
  trace = '';
  const result = invoke(
      vector.incomingRegister >>> 0, exceptionRecord, frame,
      vector.context >>> 0, vector.frameFlags >>> 0) >>> 0;
  return 'name=' + vector.name + ' trace=' + trace + 'result=' + hex8(result);
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
