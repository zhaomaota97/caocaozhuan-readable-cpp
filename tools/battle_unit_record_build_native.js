const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const unitRecordBase = moduleBase.add(0x4b2c50 - 0x400000);
const actionRecordBase = moduleBase.add(0x4a1b68 - 0x400000);
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function hex2(value) { return (u32(value) & 0xff).toString(16).padStart(2, '0'); }
function hex8(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function slotOffset(pointer) {
  return u32(pointer.sub(unitRecordBase).toUInt32());
}
function actionOffset(pointer) {
  return u32(pointer.sub(actionRecordBase).toUInt32());
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const extentCallback = new NativeCallback(_ecx => {
  event('extent:' + hex8(current.resourceExtent));
  return current.resourceExtent;
}, 'uint', ['pointer'], 'mscdecl');
const loadResourceCallback = new NativeCallback((_path, index, output) => {
  event('resource:' + hex8(index) + ':' + hex8(output.toUInt32()));
  return 1;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const lookupCallback = new NativeCallback((_ecx, index) => {
  return current.records.get(index) || current.sentinel;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const configurationCallback = new NativeCallback(identity => {
  const clear = current.clearIdentities.has(identity >>> 0);
  event('clear:' + hex8(identity) + ':' + (clear ? '01' : '00'));
  return clear ? 1 : 0;
}, 'int', ['uint'], 'mscdecl');
const actionCallback = new NativeCallback((source, identity, variant) => {
  event('action:' + hex8(source.toUInt32()) + ':' + hex8(identity) + ':' +
        hex2(variant));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const initializeCallback = new NativeCallback(
    (record, identity, flags, x, y) => {
  event('init:' + hex8(slotOffset(record)) + ':' + hex8(identity) + ':' +
        hex8(flags) + ':' + hex2(x) + hex2(y));
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const growthCallback = new NativeCallback((record, mode, count) => {
  event('growth:' + hex8(slotOffset(record)) + ':' + hex2(mode) + ':' +
        hex2(count));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const requestCallback = new NativeCallback(
    (record, selector, index, requested) => {
  event('request:' + hex8(slotOffset(record)) + ':' + hex2(selector) + ':' +
        hex8(index) + ':' + hex2(requested));
  return current.growthResult;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const score500Callback = new NativeCallback(record => {
  event('score500:' + hex8(actionOffset(record)));
  return current.score500;
}, 'uint', ['pointer'], 'mscdecl');
const score250Callback = new NativeCallback(record => {
  event('score250:' + hex8(actionOffset(record)));
  return current.score250;
}, 'uint', ['pointer'], 'mscdecl');
const cap500Callback = new NativeCallback((record, limit) => {
  event('cap500:' + hex8(slotOffset(record)) + ':' + hex8(limit));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const cap250Callback = new NativeCallback((record, limit) => {
  event('cap250:' + hex8(slotOffset(record)) + ':' + hex8(limit));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const commitCallback = new NativeCallback(
    (receiver, identity, selector, configurationIdentity, x, y) => {
  event('commit:' + hex8(receiver.toUInt32()) + ':' + hex8(identity) + ':' +
        hex2(selector) + ':' + hex8(configurationIdentity) + ':' + hex2(x) +
        ':' + hex2(y));
  return 1;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

Interceptor.replace(address(0x40e090),
                    makeThiscallCallbackWrapper(extentCallback, 0));
Interceptor.replace(address(0x41b51e),
                    makeCdeclCallbackWrapper(loadResourceCallback, 3));
Interceptor.replace(address(0x418dd0),
                    makeThiscallCallbackWrapper(lookupCallback, 1));
Interceptor.replace(address(0x41a190),
                    makeCdeclCallbackWrapper(configurationCallback, 1));
Interceptor.replace(address(0x41b606),
                    makeCdeclCallbackWrapper(actionCallback, 3));
Interceptor.replace(address(0x44274c),
                    makeThiscallCallbackWrapper(initializeCallback, 4));
Interceptor.replace(address(0x442890),
                    makeThiscallCallbackWrapper(growthCallback, 2));
Interceptor.replace(address(0x4429f9),
                    makeThiscallCallbackWrapper(requestCallback, 3));
Interceptor.replace(address(0x40721b),
                    makeThiscallCallbackWrapper(score500Callback, 0));
Interceptor.replace(address(0x40724a),
                    makeThiscallCallbackWrapper(score250Callback, 0));
Interceptor.replace(address(0x43f6cd),
                    makeThiscallCallbackWrapper(cap500Callback, 1));
Interceptor.replace(address(0x43f70e),
                    makeThiscallCallbackWrapper(cap250Callback, 1));
Interceptor.replace(address(0x459d8b),
                    makeThiscallCallbackWrapper(commitCallback, 5));

const buildRecords = new NativeFunction(
    address(0x44cc85), 'void', ['pointer'], 'thiscall');
keepAlive.push(buildRecords);
Interceptor.flush();

function writeSource(source) {
  const record = Memory.alloc(0x40);
  record.writeByteArray(new Array(0x40).fill(0));
  record.writeU32(source.identity);
  record.add(4).writeU8(source.x & 0xff);
  record.add(5).writeU8(source.y & 0xff);
  record.add(8).writeU32(source.flags);
  record.add(0x0c).writeU8(source.selector & 0xff);
  record.add(0x0e).writeU16(source.configurationWord & 0xffff);
  record.add(0x10).writeU8(source.growthMode & 0xff);
  record.add(0x11).writeU8(source.growthCount & 0xff);
  record.add(0x14).writeU32(source.value0);
  record.add(0x18).writeU32(source.value1);
  record.add(0x1c).writeU32(source.value2);
  record.add(0x20).writeU8(source.limit0 & 0xff);
  record.add(0x21).writeU8(source.limit1 & 0xff);
  return record;
}

function snapshot(vector) {
  const records = new Map();
  for (const source of vector.sources) records.set(source.index, writeSource(source));
  const sentinel = Memory.alloc(0x40);
  sentinel.writeByteArray(new Array(0x40).fill(0));
  sentinel.writeU16(0xffff);
  current = Object.assign({}, vector, {
    records: records,
    sentinel: sentinel,
    clearIdentities: new Set(vector.clearIdentities),
  });
  events = '';
  try {
    buildRecords(Memory.alloc(4));
    return 'name=' + vector.name + ' events=' + events;
  } catch (error) {
    throw new Error(String(error) + ' events=' + events);
  }
}

try {
  for (const vector of vectors) {
    send({progress: vector.name});
    send({row: snapshot(vector)});
  }
  send({done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
