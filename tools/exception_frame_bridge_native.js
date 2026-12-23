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

const dispatch = new NativeCallback(
    (exceptionRecord, targetFrame, context, frameFlags, dispatcherData,
     object, frame, state) => {
      trace += 'dispatch:';
      trace += label(exceptionRecord, current.exceptionRecord, 'RECORD');
      trace += ':' + label(targetFrame, current.targetFrame, 'TARGET');
      trace += ':' + hex8(context) + ':' + hex8(frameFlags);
      trace += ':' + label(dispatcherData, current.dispatcherData, 'DATA');
      trace += ':' + label(object, current.object, 'OBJECT');
      trace += ':' + label(frame, current.frame, 'FRAME');
      trace += ':' + hex8(state) + '/';
      return 0;
    },
    'uint32',
    ['pointer', 'pointer', 'uint32', 'uint32', 'pointer', 'pointer',
     'pointer', 'uint32'],
    'mscdecl');
keepAlive.push(dispatch);
Interceptor.replace(address(0x00481D20), dispatch);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x00480CE0), 'void', ['pointer', 'pointer', 'uint32'], 'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  const frame = Memory.alloc(0x14);
  frame.add(0x08).writeU32(vector.dispatcherData >>> 0);
  frame.add(0x0C).writeU32(vector.targetFrame >>> 0);
  frame.add(0x10).writeU32(vector.object >>> 0);
  const exceptionRecord = Memory.alloc(4);
  current = {
    exceptionRecord,
    frame,
    targetFrame: ptr(vector.targetFrame >>> 0),
    dispatcherData: ptr(vector.dispatcherData >>> 0),
    object: ptr(vector.object >>> 0),
  };
  trace = '';
  invoke(exceptionRecord, frame, vector.context >>> 0);
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
