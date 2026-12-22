const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let receiver = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { trace += text + ';'; }
function receiverState(received) {
  return received.equals(receiver) ? 'receiver' : 'other';
}
function targetOffset(target) {
  return hex32(target.sub(receiver).toUInt32());
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9,
            0xC2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

const reset = new NativeCallback((received, target) => {
  event('reset=' + receiverState(received) + ':' + targetOffset(target));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const shared = new NativeCallback((received, first, second, value, flag) => {
  event('command-shared=' + receiverState(received) + ':' + hex32(flag) + ':' +
        targetOffset(first) + ':' + targetOffset(second) + ':' +
        hex32(value));
}, 'void', ['pointer', 'pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
function valued(name) {
  return new NativeCallback((received, first, second, value) => {
    event(name + '=' + receiverState(received) + ':' + targetOffset(first) +
          ':' + targetOffset(second) + ':' + hex32(value));
  }, 'void', ['pointer', 'pointer', 'pointer', 'uint'], 'mscdecl');
}
const pair = new NativeCallback((received, first, second) => {
  event('clear-two=' + receiverState(received) + ':' + targetOffset(first) +
        ':' + targetOffset(second));
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');

Interceptor.replace(address(0x445c81),
                    makeThiscallCallbackWrapper(reset, 1));
Interceptor.replace(address(0x44620b),
                    makeThiscallCallbackWrapper(shared, 5));
Interceptor.replace(address(0x446613),
                    makeThiscallCallbackWrapper(valued('command-two'), 4));
Interceptor.replace(address(0x4469eb),
                    makeThiscallCallbackWrapper(valued('command-three'), 4));
Interceptor.replace(address(0x446db6),
                    makeThiscallCallbackWrapper(valued('command-four'), 4));
Interceptor.replace(address(0x44711f),
                    makeThiscallCallbackWrapper(valued('clear-zero'), 4));
Interceptor.replace(address(0x4475be),
                    makeThiscallCallbackWrapper(valued('clear-one'), 4));
Interceptor.replace(address(0x448004),
                    makeThiscallCallbackWrapper(pair, 3));
Interceptor.flush();

const command = new NativeFunction(
    address(0x448394), 'void', ['pointer', 'uint', 'uint', 'uint'],
    'thiscall');
const clear = new NativeFunction(
    address(0x44847b), 'void', ['pointer', 'uint', 'uint', 'uint'],
    'thiscall');
keepAlive.push(command, clear);
receiver = Memory.alloc(0x80);

function snapshot(vector) {
  current = vector;
  trace = '';
  for (let index = 0; index < 0x80; ++index) receiver.add(index).writeU8(0xcc);
  const entry = vector.entry === 'command' ? command : clear;
  entry(receiver, vector.side >>> 0, vector.action & 0xff,
        vector.value >>> 0);
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
