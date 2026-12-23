const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let buffer = null;
let statePointer = null;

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

const rebuild = new NativeCallback((receiver) => {
  trace += 'rebuild:' + (receiver.equals(statePointer) ? 'MATCH' : 'MISMATCH') +
      ':' + hex8(receiver.readU8()) + '/';
}, 'void', ['pointer'], 'mscdecl');
const allocate = new NativeCallback((receiver, requested, second, third) => {
  trace += 'alloc:' + hex32(receiver) + ':' + hex8(requested >> 8) +
      hex8(requested) + ':' + hex8(second) + ':' + hex8(third) + '/';
  return current.allocator_null === 0 ? buffer : ptr(0);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const fill = new NativeCallback((target, count, value) => {
  const targetName = target.isNull() ? 'NULL'
      : (target.equals(buffer) ? 'BUFFER' : 'MISMATCH');
  trace += 'fill:' + targetName + ':' +
      hex8(count >> 8) + hex8(count) + ':' + hex8(value) + '/';
  if (!target.isNull()) target.writeByteArray(new Uint8Array(count).fill(value));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const refresh = new NativeCallback(() => {
  trace += 'refresh/';
}, 'void', [], 'mscdecl');

install(0x0044c1cb, rebuild, 0);
install(0x0047fa40, allocate, 3);
Interceptor.replace(address(0x0047fd13), fill);
Interceptor.replace(address(0x00456de6), refresh);
Interceptor.flush();

const initialize = new NativeFunction(
    makeThiscallInvoker(address(0x0044c188), 0),
    'void', ['pointer'], 'mscdecl');
keepAlive.push(initialize);

function run(vector) {
  current = vector;
  trace = '';
  buffer = Memory.alloc(0x640);
  const state = Memory.alloc(1);
  statePointer = state;
  state.writeU8(vector.state_byte & 0xff);
  initialize(state);
  trace += 'filled:' + (vector.allocator_null === 0
      ? hex8(buffer.readU8()) + ':' + hex8(buffer.add(0x63f).readU8())
      : 'NULL') + '/';
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
