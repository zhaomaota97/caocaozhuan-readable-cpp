const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const configurationClear = new NativeCallback(index => {
  const enabled = ((current.eligible_mask >>> index) & 1) !== 0;
  event('eligible:index=' + hex32(index) + ':result=' +
        hex32(enabled ? 1 : 0));
  return enabled ? 1 : 0;
}, 'uint8', ['uint'], 'mscdecl');

const recordLevel = new NativeCallback(record => {
  const recordBase = address(0x4a1b68).toUInt32();
  const index = ((record.toUInt32() - recordBase) >>> 0) / 0x48;
  const level = current.levels[index] & 0xff;
  event('level:index=' + hex32(index) + ':result=' + hex32(level));
  return level;
}, 'uint8', ['pointer'], 'mscdecl');

keepAlive.push(configurationClear, recordLevel);
Interceptor.replace(address(0x41a190), configurationClear);
Interceptor.replace(address(0x4065d0),
                    makeThiscallCallbackWrapper(recordLevel, 0, 0));
Interceptor.flush();

const averageLevel = new NativeFunction(
    address(0x40c14f), 'uint8', [], 'mscdecl');
keepAlive.push(averageLevel);

function snapshot(vector) {
  current = vector;
  events = '';
  const result = averageLevel() & 0xff;
  return events + 'result=' + hex32(result);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
