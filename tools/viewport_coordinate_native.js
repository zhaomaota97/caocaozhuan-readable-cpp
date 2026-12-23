const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let local = null;
const cache = address(0x004b5ddc);

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex2(value) {
  return (value & 0xff).toString(16).padStart(2, '0').toUpperCase();
}
function hex8(value) {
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
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function install(rva, callback, externalArguments, thiscall) {
  Interceptor.replace(address(rva), thiscall
      ? makeThiscallCallbackWrapper(callback, externalArguments)
      : makeCdeclCallbackWrapper(callback, externalArguments));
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
function pointerName(pointer) {
  if (pointer.equals(cache)) return 'CACHE';
  if (local !== null && pointer.equals(local)) return 'LOCAL';
  return pointer.isNull() ? 'NULL' : 'MISMATCH';
}

const identity = new NativeCallback(pointer => {
  if (!pointer.equals(cache) && local === null) local = pointer;
  trace += 'identity:' + pointerName(pointer) + '/';
  return pointer;
}, 'pointer', ['pointer'], 'mscdecl');
const registerExit = new NativeCallback(target => {
  trace += 'register:' + hex8(target) + '/';
  return 0;
}, 'int', ['uint'], 'mscdecl');
const equal = new NativeCallback((left, right) => {
  trace += 'equal:' + pointerName(left) + ':' + pointerName(right) + '/';
  return current.compare_result;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const copy = new NativeCallback((destination, source) => {
  trace += 'copy:' + pointerName(destination) + ':' + pointerName(source) +
      ':' + hex2(source.readU8()) + hex2(source.add(1).readU8()) + '/';
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(identity, registerExit, equal, copy);
install(0x0045f710, identity, 0, true);
install(0x00481100, registerExit, 1, false);
install(0x0043b420, equal, 2, false);
install(0x004065a0, copy, 1, true);
Interceptor.flush();

const invoke = new NativeFunction(
    makeThiscallInvoker(address(0x00453ee3), 0),
    'pointer', ['pointer'], 'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  current = vector;
  trace = '';
  local = null;
  const object = Memory.alloc(0x1b78);
  object.writeByteArray(new Uint8Array(0x1b78));
  object.add(0x1b70).writeU32(vector.x >>> 0);
  object.add(0x1b74).writeU32(vector.y >>> 0);
  object.add(0x3c).writeU32(vector.left >>> 0);
  object.add(0x40).writeU32(vector.top >>> 0);
  object.add(0x14).writeU32(vector.width >>> 0);
  object.add(0x18).writeU32(vector.height >>> 0);
  object.add(0x54).writeU8(vector.flag & 0xff);
  address(0x004b5de0).writeU8(vector.guard & 0xff);
  cache.writeU8(vector.cache_x & 0xff);
  cache.add(1).writeU8(vector.cache_y & 0xff);
  const result = invoke(object);
  trace += 'return:' + pointerName(result) + ':' + hex2(cache.readU8()) + ':' +
      hex2(cache.add(1).readU8()) + ':' +
      hex2(address(0x004b5de0).readU8()) + '/';
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
