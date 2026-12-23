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

const exceptionListCode = [0x64, 0xa1, 0, 0, 0, 0, 0xc3];
const exceptionListStub = Memory.alloc(exceptionListCode.length);
Memory.patchCode(exceptionListStub, exceptionListCode.length,
                 cursor => cursor.writeByteArray(exceptionListCode));
const getExceptionList = new NativeFunction(
    exceptionListStub, 'pointer', [], 'mscdecl');
keepAlive.push(exceptionListStub, getExceptionList);

const callSettingFrame = new NativeCallback(
    (callback, frameObject, callType) => {
      const registration = getExceptionList();
      trace += 'call:';
      trace += label(callback, current.callback, 'CALLBACK');
      trace += ':' + label(frameObject, current.frameObject, 'FRAME');
      trace += ':' + hex8(callType);
      trace += ':';
      trace += label(ptr(registration.readU32()), current.previous,
                     'PREVIOUS');
      trace += ':';
      trace += label(registration.add(4).readPointer(), current.handler,
                     'HANDLER');
      trace += ':';
      trace += label(registration.add(8).readPointer(), current.handlerData,
                     'DATA');
      trace += ':';
      trace += label(registration.add(12).readPointer(), current.frameObject,
                     'OBJECT');
      trace += ':';
      trace += registration.add(16).readU32() === current.state
                   ? 'STATE'
                   : 'MISMATCH';
      trace += '/';
      return current.result >>> 0;
    },
    'uint32', ['pointer', 'pointer', 'int'], 'stdcall');
Interceptor.replace(
    address(0x00482720), makeStdcallCallbackWrapper(callSettingFrame, 3));
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x00480C80), 'uint32',
    ['pointer', 'pointer', 'pointer', 'uint32', 'int'], 'mscdecl');
keepAlive.push(invoke);

muteNativeAudioImports();

function run(vector) {
  const frameObject = ptr(vector.frameObject >>> 0);
  const handlerData = ptr(vector.handlerData >>> 0);
  const callback = ptr(vector.callback >>> 0);
  current = {
    frameObject,
    handlerData,
    callback,
    previous: getExceptionList(),
    handler: address(0x00480CE0),
    state: (vector.stateSeed + 1) >>> 0,
    result: vector.result >>> 0,
  };
  trace = '';
  const result = invoke(
      frameObject, handlerData, callback, vector.stateSeed >>> 0,
      vector.callType | 0) >>> 0;
  const restored = label(getExceptionList(), current.previous, 'YES');
  return 'name=' + vector.name + ' trace=' + trace + 'restored=' + restored +
      ' result=' + hex8(result);
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
