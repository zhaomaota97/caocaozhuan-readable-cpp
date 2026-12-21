const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let queryIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function event(text) { trace += text + ';'; }
function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--)
    code.push(0xFF, 0x75, 0x08 + index * 4);
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xFF, 0x75, 0x08 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9,
            0xC2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const initialize = new NativeCallback(() => event('init'), 'void', [], 'mscdecl');
const prepare = new NativeCallback(() => {
  event('prepare');
  return current.prepare >>> 0;
}, 'uint32', [], 'mscdecl');
const first = new NativeCallback(() => event('first'), 'void', [], 'mscdecl');
const query = new NativeCallback(() => {
  const value = current.queries[queryIndex++] >>> 0;
  event('query' + queryIndex + '=' + hex32(value));
  return value;
}, 'uint32', [], 'mscdecl');
const second = new NativeCallback(() => event('second'), 'void', [], 'mscdecl');
const third = new NativeCallback(() => event('third'), 'void', [], 'mscdecl');
const fourth = new NativeCallback(() => event('fourth'), 'void', [], 'mscdecl');
const finish = new NativeCallback(() => event('finish'), 'void', [], 'mscdecl');
const conditionalA = new NativeCallback(
    () => event('conditional-a'), 'void', [], 'mscdecl');
const conditionalB = new NativeCallback(
    () => event('conditional-b'), 'void', [], 'mscdecl');
const restore = new NativeCallback((receiver, text, mode) => {
  event('restore=' + hex32(receiver) + ':' + hex32(text) + ':' + hex32(mode));
  return 0;
}, 'uint32', ['pointer', 'pointer', 'uint32'], 'mscdecl');
keepAlive.push(initialize, prepare, first, query, second, third, fourth, finish,
               conditionalA, conditionalB, restore);

Interceptor.replace(address(0x434F84), makeCdeclWrapper(initialize, 0));
Interceptor.replace(address(0x433404), makeCdeclWrapper(prepare, 0));
Interceptor.replace(address(0x43353C), makeCdeclWrapper(first, 0));
Interceptor.replace(address(0x4333D2), makeCdeclWrapper(query, 0));
Interceptor.replace(address(0x4337F4), makeCdeclWrapper(second, 0));
Interceptor.replace(address(0x433BC8), makeCdeclWrapper(third, 0));
Interceptor.replace(address(0x43419F), makeCdeclWrapper(fourth, 0));
Interceptor.replace(address(0x433512), makeCdeclWrapper(finish, 0));
Interceptor.replace(address(0x4347FF), makeCdeclWrapper(conditionalA, 0));
Interceptor.replace(address(0x434D33), makeCdeclWrapper(conditionalB, 0));
Interceptor.replace(address(0x45965D), makeThiscallWrapper(restore, 2));
Interceptor.flush();

const renderFlow = new NativeFunction(
    address(0x433359), 'void', [], 'mscdecl');
keepAlive.push(renderFlow);

function snapshot(vector) {
  current = vector;
  trace = '';
  queryIndex = 0;
  address(0x4B2C10).writeU8(vector.flag10 & 0xFF);
  address(0x4B2C08).writeU32(vector.value08 >>> 0);
  renderFlow();
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
