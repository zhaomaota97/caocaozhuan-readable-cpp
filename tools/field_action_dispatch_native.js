const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let actionIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) {
  return (value & 0xff).toString(16).padStart(2, '0').toUpperCase();
}
function hex32(value) {
  return value.toUInt32().toString(16).padStart(8, '0').toUpperCase();
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function install(rva, callback, externalArguments) {
  Interceptor.replace(address(rva),
      makeThiscallCallbackWrapper(callback, externalArguments));
}
function makeThiscallInvoker(target, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x0c + index * 4);
  }
  code.push(0x8b, 0x4d, 0x08, 0xb8, 0, 0, 0, 0, 0xff, 0xd0);
  code.push(0x5d, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7 + externalArguments * 3).writePointer(target);
  keepAlive.push(stub);
  return stub;
}

const queryMask = new NativeCallback((state, mask) => {
  const byte = state.add(0x1e).readU8();
  const result = byte & (mask & 0xff);
  trace += 'mask:' + hex8(byte) + ':' + hex8(mask) + ':' + hex8(result) + '/';
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const queryCompletion = new NativeCallback((state, mask) => {
  const byte = state.add(0x0d).readU8();
  const result = (byte & (mask & 0xff)) === (mask & 0xff) ? 1 : 0;
  trace += 'complete:' + hex8(byte) + ':' + hex8(mask) + ':' +
      hex8(result) + '/';
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const readAction = new NativeCallback(state => {
  const action = actionIndex < current.actions.length
      ? current.actions[actionIndex] : 0xff;
  actionIndex++;
  trace += 'read:' + hex8(action) + '/';
  return action;
}, 'uint', ['pointer'], 'mscdecl');
const startAction = new NativeCallback((state, action) => {
  trace += 'start:' + hex8(action) + '/';
  if (current.start_sets_completion !== 0) state.add(0x0d).writeU8(2);
}, 'void', ['pointer', 'uint'], 'mscdecl');
const stopSound = new NativeCallback((receiver, route, immediate) => {
  trace += 'stop:' + hex32(receiver) + ':' + hex8(route) + ':' +
      hex8(immediate) + '/';
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const setTitleMode = new NativeCallback(mode => {
  trace += 'title:' + hex8(mode) + '/';
  return 1;
}, 'uint', ['uint'], 'mscdecl');

install(0x004066e0, queryMask, 1);
install(0x00425af0, queryCompletion, 1);
Interceptor.replace(address(0x004664cb), readAction);
install(0x0043dc99, startAction, 1);
install(0x0047467a, stopSound, 2);
Interceptor.replace(address(0x0042f699), setTitleMode);
Interceptor.flush();

const dispatchActions = new NativeFunction(
    makeThiscallInvoker(address(0x0043dc21), 0),
    'void', ['pointer'], 'mscdecl');
keepAlive.push(dispatchActions);

function run(vector) {
  current = vector;
  trace = '';
  actionIndex = 0;
  const state = Memory.alloc(0x1f);
  state.writeByteArray(new Uint8Array(0x1f));
  state.add(0x0d).writeU8(vector.completion_mask & 0xff);
  state.add(0x1e).writeU8(vector.block_mask & 0xff);
  dispatchActions(state);
  trace += 'state:' + hex8(state.add(0x1e).readU8()) + ':' +
      hex8(state.add(0x0d).readU8()) + '/';
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
