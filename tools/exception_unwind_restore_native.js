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

function makeStdcallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  stub.add(code.length - 2).writeU16(argumentCount * 4);
  keepAlive.push(stub, callback);
  return stub;
}

function makeNativeThunk(code) {
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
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

const getExceptionList = new NativeFunction(
    makeNativeThunk([0x64, 0xa1, 0, 0, 0, 0, 0xc3]),
    'pointer', [], 'mscdecl');
const setExceptionList = new NativeFunction(
    makeNativeThunk([0x8b, 0x44, 0x24, 0x04, 0x64, 0xa3, 0, 0, 0, 0, 0xc3]),
    'void', ['pointer'], 'mscdecl');
keepAlive.push(getExceptionList, setExceptionList);

const unwind = new NativeCallback(
    (targetFrame, continuation, exceptionRecord, returnValue) => {
      trace += 'unwind:';
      trace += label(targetFrame, current.targetFrame, 'TARGET');
      trace += ':' + hex8(continuation);
      trace += ':' + label(exceptionRecord, current.exceptionRecord, 'RECORD');
      trace += ':' + (returnValue.isNull() ? 'NULL' : 'MISMATCH');
      trace += '/';
      setExceptionList(ptr(current.previous.readU32()));
    },
    'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'mscdecl');
const unwindWrapper = makeStdcallCallbackWrapper(unwind, 4);
keepAlive.push(unwind);
Interceptor.replace(address(0x00484ED0), unwindWrapper);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x00480BE0), 'void', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(invoke);

muteNativeAudioImports();

function run(vector) {
  const exceptionRecord = Memory.alloc(8);
  exceptionRecord.add(4).writeU32(vector.exceptionFlags >>> 0);
  const previous = getExceptionList();
  const previousNext = ptr(previous.readU32());
  current = {
    targetFrame: ptr(vector.targetFrame >>> 0),
    exceptionRecord,
    previous,
  };
  trace = '';
  invoke(current.targetFrame, exceptionRecord);
  const restored = getExceptionList().equals(previous) ? 'YES' : 'NO';
  const chain = ptr(previous.readU32()).equals(previousNext) ? 'YES' : 'NO';
  return 'name=' + vector.name + ' trace=' + trace + 'restored=' + restored +
      ' chain=' + chain + ' flags=' + hex8(exceptionRecord.add(4).readU32());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
