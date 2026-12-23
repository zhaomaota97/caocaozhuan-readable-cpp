const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let iteration = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

function hex2(value) {
  return (ptr(value).toUInt32() & 0xff).toString(16)
      .padStart(2, '0').toUpperCase();
}

function append(value) {
  if (trace.length !== 0) trace += ',';
  trace += value;
}

function applyMutation(value) {
  if (value !== null) address(0x4ABF9C).writeU32(value >>> 0);
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}

const transition = address(0x4ABF9C);
const sceneMode = address(0x4AF4BC);

const initialize = new NativeCallback(() => {
  append('i');
}, 'void', [], 'mscdecl');
const readInput = new NativeCallback(() => {
  iteration += 1;
  append('a=' + hex2(current.input));
  if (iteration > 16) transition.writeU32(transition.readU32() | 0x6e);
  return current.input & 0xff;
}, 'uint8', [], 'mscdecl');
const submitInput = new NativeCallback((object, value) => {
  append('n=' + hex2(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const prepareScene = new NativeCallback(() => {
  append('p');
}, 'void', [], 'mscdecl');
const queryMode = new NativeCallback(() => {
  append('m');
  return current.queryResult >>> 0;
}, 'uint', [], 'mscdecl');
const maintainStatus = new NativeCallback(() => {
  append('s');
}, 'void', [], 'mscdecl');
const refreshResource = new NativeCallback(() => {
  append('r');
}, 'void', [], 'mscdecl');
const updateScene = new NativeCallback(() => {
  append('u=' + hex8(current.updateResult) + '@' +
         hex8(sceneMode.readU32()));
  if (iteration - 1 === current.updateAt) {
    applyMutation(current.updateWrite);
  }
  if (iteration > 16) transition.writeU32(transition.readU32() | 0x6e);
  return current.updateResult >>> 0;
}, 'uint', [], 'mscdecl');
const updateStatus = new NativeCallback(() => {
  append('t');
}, 'void', [], 'mscdecl');
const renderFront = new NativeCallback(() => {
  append('f');
}, 'void', [], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  append('R');
}, 'void', [], 'mscdecl');
const renderBack = new NativeCallback(() => {
  append('b');
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  append('E');
}, 'void', [], 'mscdecl');
const setWindowState = new NativeCallback((first, second) => {
  append('w=' + hex8(first) + '/' + hex8(second));
}, 'void', ['uint', 'uint'], 'mscdecl');
const updateEnvironment = new NativeCallback(() => {
  append('e');
  if (iteration - 1 === current.frameAt) {
    applyMutation(current.frameWrite);
  }
  if (iteration > 16) transition.writeU32(transition.readU32() | 0x6e);
}, 'void', [], 'mscdecl');
keepAlive.push(initialize, readInput, submitInput, prepareScene, queryMode,
               maintainStatus, refreshResource, updateScene, updateStatus,
               renderFront, retainFrame, renderBack, releaseFrame,
               setWindowState, updateEnvironment);
Interceptor.replace(address(0x00426BA3), initialize);
Interceptor.replace(address(0x0041C310),
                    makeThiscallCallbackWrapper(readInput, 0));
Interceptor.replace(address(0x00403340),
                    makeThiscallCallbackWrapper(submitInput, 1));
Interceptor.replace(address(0x00425BC2),
                    makeThiscallCallbackWrapper(prepareScene, 0));
Interceptor.replace(address(0x0042C56B), queryMode);
Interceptor.replace(address(0x00429D71), maintainStatus);
Interceptor.replace(address(0x00429F30), refreshResource);
Interceptor.replace(address(0x004299BD), updateScene);
Interceptor.replace(address(0x00429C95), updateStatus);
Interceptor.replace(address(0x00427F8E), renderFront);
Interceptor.replace(address(0x0041E5DB), retainFrame);
Interceptor.replace(address(0x00427FF2), renderBack);
Interceptor.replace(address(0x0041E5F6), releaseFrame);
Interceptor.replace(address(0x00429733), setWindowState);
Interceptor.replace(address(0x0042C4E0), updateEnvironment);
Interceptor.flush();

const runSceneMainLoop = new NativeFunction(
    address(0x00429908), 'uint', [], 'mscdecl');
keepAlive.push(runSceneMainLoop);

function run(vector) {
  current = vector;
  trace = '';
  iteration = 0;
  sceneMode.writeU32(0xa5a5a5a5);
  transition.writeU32(vector.initialTransition >>> 0);
  const result = runSceneMainLoop();
  const sep = ' ';
  return vector.name + sep + 'result=' + hex8(result) + sep +
      'mode=' + hex8(sceneMode.readU32()) + sep +
      'transition=' + hex8(transition.readU32()) + sep +
      'iterations=' + iteration + sep + 'trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
