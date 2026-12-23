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

const dispatch = new NativeCallback(
    (exceptionRecord, target, context, frameFlags, dispatcherData, object,
     frameObject, state) => {
      trace += 'dispatch:';
      trace += label(exceptionRecord, current.exceptionRecord, 'RECORD');
      trace += ':' + label(target, current.target, 'TARGET');
      trace += ':' + hex8(context) + ':' + hex8(frameFlags) + ':';
      trace += label(dispatcherData, current.dispatcherData, 'DATA');
      trace += ':' + label(object, current.object, 'OBJECT');
      trace += ':' + label(frameObject, current.frameObject, 'FRAME_OBJECT');
      trace += ':' + hex8(state) + '/';
      current.frame.add(0x24).writeU32(current.dispatchedState >>> 0);
      return 0xA5A50000;
    },
    'uint32',
    ['pointer', 'pointer', 'uint32', 'uint32', 'pointer', 'pointer',
     'pointer', 'uint32'],
    'mscdecl');
keepAlive.push(dispatch);
Interceptor.replace(address(0x00481D20), dispatch);

const unwind = new NativeCallback(
    (targetFrame, continuation, exceptionRecord, returnValue) => {
      trace += 'unwind:';
      trace += label(targetFrame, current.frame, 'FRAME');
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

const state = Memory.alloc(0x20);
const exitProcess = new NativeFunction(
    Process.getModuleByName('kernel32.dll').getExportByName('ExitProcess'),
    'void', ['uint32'], 'stdcall');
keepAlive.push(exitProcess);

const finalizer = new NativeCallback(() => {
  try {
    const isTail = state.add(0x18).readU32() !== 0;
    const capturedFrame = ptr(state.add(0x04).readU32());
    const capturedStack = ptr(state.add(0x08).readU32());
    const capturedFramePointer = ptr(state.add(0x0C).readU32());
    const result = isTail ?
        ptr(state.add(0x10).readU32()) : ptr(state.add(0x14).readU32());
    if (!getExceptionList().equals(current.previous)) {
      throw new Error('exception list was not restored for ' + current.name);
    }
    if (!ptr(current.previous.readU32()).equals(current.previousNext)) {
      throw new Error('exception chain changed for ' + current.name);
    }
    function pointerStatus(actual, expected, name) {
      if (actual.isNull()) return 'NONE';
      return actual.equals(expected) ? name : 'MISMATCH';
    }
    const row = 'name=' + current.name + ' trace=' + trace +
        'continuation=' +
        pointerStatus(capturedFrame, current.frame, 'FRAME') + ':' +
        pointerStatus(capturedStack, current.fakeStack.add(0x200000),
                      'STACK') + ':' +
        pointerStatus(capturedFramePointer, current.fakeFramePointer, 'EBP') +
        ' state=' + hex8(current.frame.add(0x24).readU32()) +
        ' flags=' + hex8(current.exceptionRecord.add(4).readU32()) +
        ' result=' + hex8(result);
    send({row, done: true, exit: true});
    recv('ack', () => {}).wait();
    exitProcess(0);
  } catch (error) {
    send({error: String(error) + '\n' + error.stack + '\n' + trace,
          exit: true});
    recv('ack', () => {}).wait();
    exitProcess(1);
  }
}, 'void', ['uint32'], 'mscdecl');
keepAlive.push(finalizer);

const continuationCode = [
  0x89, 0x1d, 0, 0, 0, 0,
  0x89, 0x25, 0, 0, 0, 0,
  0x89, 0x2d, 0, 0, 0, 0,
  0xc7, 0x05, 0, 0, 0, 0, 1, 0, 0, 0,
  0x6a, 0x00,
  0xe8, 0, 0, 0, 0,
  0xcc,
];
const continuation = Memory.alloc(continuationCode.length);
Memory.patchCode(continuation, continuationCode.length,
                 cursor => cursor.writeByteArray(continuationCode));
continuation.add(2).writeU32(state.add(0x04).toUInt32());
continuation.add(8).writeU32(state.add(0x08).toUInt32());
continuation.add(14).writeU32(state.add(0x0C).toUInt32());
continuation.add(20).writeU32(state.add(0x18).toUInt32());
continuation.add(31).writeS32(
    finalizer.sub(continuation.add(35)).toInt32());
keepAlive.push(state, continuation);

const invokeCode = [
  0x55, 0x89, 0xe5,
  0xff, 0x75, 0x10,
  0xff, 0x75, 0x0c,
  0xff, 0x75, 0x08,
  0xe8, 0, 0, 0, 0,
  0xa3, 0, 0, 0, 0,
  0xc7, 0x05, 0, 0, 0, 0, 0, 0, 0, 0,
  0x6a, 0x00,
  0xe8, 0, 0, 0, 0,
  0xcc,
];
const invokeStub = Memory.alloc(invokeCode.length);
Memory.patchCode(invokeStub, invokeCode.length,
                 cursor => cursor.writeByteArray(invokeCode));
invokeStub.add(13).writeS32(
    address(0x00480DE0).sub(invokeStub.add(17)).toInt32());
invokeStub.add(18).writeU32(state.add(0x14).toUInt32());
invokeStub.add(24).writeU32(state.add(0x18).toUInt32());
invokeStub.add(35).writeS32(
    finalizer.sub(invokeStub.add(39)).toInt32());
const invoke = new NativeFunction(
    invokeStub, 'void', ['pointer', 'pointer', 'uint32'], 'mscdecl');
keepAlive.push(invokeStub, invoke);

muteNativeAudioImports();

function run(vector) {
  const exceptionRecord = Memory.alloc(8);
  exceptionRecord.add(4).writeU32(vector.exceptionFlags >>> 0);
  const frame = Memory.alloc(0x28);
  const fakeStack = Memory.alloc(0x400000);
  const fakeFramePointer = Memory.alloc(0x10);
  frame.add(0x08).writeU32(vector.dispatcherData >>> 0);
  frame.add(0x0C).writeU32(vector.target >>> 0);
  frame.add(0x10).writeU32(vector.object >>> 0);
  frame.add(0x14).writeU32(vector.frameObject >>> 0);
  frame.add(0x18).writePointer(continuation);
  frame.add(0x1C).writePointer(fakeStack.add(0x200000));
  frame.add(0x20).writePointer(fakeFramePointer);
  frame.add(0x24).writeU32(0);
  state.add(0x04).writeU32(0);
  state.add(0x08).writeU32(0);
  state.add(0x0C).writeU32(0);
  state.add(0x10).writeU32(vector.continuationResult >>> 0);
  state.add(0x14).writeU32(0);
  state.add(0x18).writeU32(0);
  const previous = getExceptionList();
  const previousNext = ptr(previous.readU32());
  current = {
    name: vector.name,
    exceptionRecord,
    frame,
    target: ptr(vector.target >>> 0),
    dispatcherData: ptr(vector.dispatcherData >>> 0),
    object: ptr(vector.object >>> 0),
    frameObject: ptr(vector.frameObject >>> 0),
    dispatchedState: vector.dispatchedState >>> 0,
    previous,
    previousNext,
    fakeStack,
    fakeFramePointer,
  };
  trace = '';
  invoke(exceptionRecord, frame, 0x12345678);
}

setImmediate(() => {
  try {
    run(vectors[0]);
  } catch (error) {
    send({error: String(error) + '\n' + error.stack + '\n' + trace});
  }
});
