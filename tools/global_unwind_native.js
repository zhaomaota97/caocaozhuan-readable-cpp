const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) {
  return value.toUInt32().toString(16).padStart(8, '0').toUpperCase();
}
function makeStdcallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0xc9, 0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  stub.add(code.length - 2).writeU16(argumentCount * 4);
  keepAlive.push(stub, callback);
  return stub;
}

const unwind = new NativeCallback(
    (frame, continuation, exceptionRecord, returnValue) => {
      const frameLabel = frame.equals(current.frame) ? 'FRAME' : 'MISMATCH';
      trace += 'unwind:' + frameLabel + ':' + hex8(continuation) + ':' +
          hex8(exceptionRecord) + ':' + hex8(returnValue) + '/';
    },
    'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(unwind);
Interceptor.replace(address(0x00484ed0),
                    makeStdcallCallbackWrapper(unwind, 4));
Interceptor.flush();

const invoke = new NativeFunction(address(0x00480ef0), 'void', ['pointer'],
                                  'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  current = vector;
  trace = '';
  current.frame = ptr(vector.frame >>> 0);
  invoke(current.frame);
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
