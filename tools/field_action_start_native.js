const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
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

const beginTransition = new NativeCallback((_receiver, action, mode) => {
  trace += 'transition:' + hex32(action & 0xff) + ':' +
      hex32(mode & 0xff) + ';';
  return current.transition_result >>> 0;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
const setObjectBits = new NativeCallback((object, bits) => {
  const value = object.readU8() | (bits & 0xff);
  object.writeU8(value);
  trace += 'set-bits:' + hex32(bits) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const refreshEvents = new NativeCallback((_receiver, mode) => {
  trace += 'refresh:' + hex32(mode) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');

install(0x00425627, beginTransition, 2);
install(0x00442718, setObjectBits, 1);
install(0x00455d54, refreshEvents, 1);
Interceptor.flush();

const startAction = new NativeFunction(
    makeThiscallInvoker(address(0x0043dc99), 1),
    'void', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(startAction);

function run(vector) {
  current = vector;
  trace = '';
  const state = Memory.alloc(5);
  state.writeByteArray(Uint8Array.from([0x81, 0, 0, 0,
      vector.source_mode & 0xff]));
  startAction(state, vector.action & 0xff);
  trace += 'state:' + hex32(state.readU8()) + ':' +
      hex32(state.add(4).readU8()) + ';';
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
