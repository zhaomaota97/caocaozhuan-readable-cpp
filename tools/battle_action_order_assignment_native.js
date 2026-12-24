const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const unitRecordBase = moduleBase.add(0x4b2c50 - 0x400000);
const unitStride = 0x24;
const unitCount = 0x73;
const keepAlive = [];
let current = null;
let events = '';
let currentSlot = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function hex2(value) { return (u32(value) & 0xff).toString(16).padStart(2, '0'); }
function event(text) { events += text + ';'; }
function lookup(map, slot, fallback) {
  const value = map[String(slot)];
  return value === undefined ? fallback : value;
}
function recordSlot(pointer) {
  const offset = u32(pointer.sub(unitRecordBase).toUInt32());
  if (offset % unitStride !== 0 || offset / unitStride >= unitCount) {
    throw new Error('unexpected unit record pointer offset ' + offset.toString(16));
  }
  return offset / unitStride;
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

const configurationCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = lookup(current.configurations, currentSlot, 2);
  event('cfg:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const coordinatesCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = lookup(current.coordinates, currentSlot, 0x0201);
  event('coord:' + hex2(currentSlot) + ':' + hex2(value) + hex2(value >>> 8));
  return record.add(6);
}, 'pointer', ['pointer'], 'mscdecl');

const tileActionCallback = new NativeCallback(coordinate => {
  const x = coordinate.readU8();
  const y = coordinate.add(1).readU8();
  const result = current.tileActions.has(currentSlot) ?
      (currentSlot & 1) + 1 : 0;
  event('tile:' + hex2(currentSlot) + ':' + hex2(x) + hex2(y) + ':' +
        hex2(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const actionOrderCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = record.add(0x0b).readU8();
  event('order:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const affordableCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = current.affordable.has(currentSlot) ? 1 : 0;
  event('afford:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const actionRangeCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = current.actionRanges.has(currentSlot) ? 1 : 0;
  event('range:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const actionClassCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = lookup(current.actionClasses, currentSlot, 5);
  event('class:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const classifyCallback = new NativeCallback(value => {
  const result = lookup(current.classified, currentSlot, value & 0xff);
  event('classify:' + hex2(currentSlot) + ':' + hex2(value) + ':' +
        hex2(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');

const sourceClassCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = current.sourceClasses.has(currentSlot) ? 1 : 0;
  event('source:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const physicalClassCallback = new NativeCallback(record => {
  currentSlot = recordSlot(record);
  const value = current.physicalClasses.has(currentSlot) ? 1 : 0;
  event('physical:' + hex2(currentSlot) + ':' + hex2(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const hookDefinitions = [
  ['thiscall', 0x418c90, configurationCallback, 0],
  ['thiscall', 0x403360, coordinatesCallback, 0],
  ['cdecl', 0x4351c0, tileActionCallback, 1],
  ['thiscall', 0x425ab0, actionOrderCallback, 0],
  ['thiscall', 0x43a1f4, affordableCallback, 0],
  ['thiscall', 0x43ffed, actionRangeCallback, 0],
  ['thiscall', 0x41df70, actionClassCallback, 0],
  ['cdecl', 0x406906, classifyCallback, 1],
  ['thiscall', 0x44005d, sourceClassCallback, 0],
  ['thiscall', 0x43ff6e, physicalClassCallback, 0],
];

for (const [convention, rva, callback, stackArgumentCount] of hookDefinitions) {
  const wrapper = convention === 'cdecl'
      ? makeCdeclCallbackWrapper(callback, stackArgumentCount)
      : makeThiscallCallbackWrapper(callback, stackArgumentCount);
  Interceptor.replace(address(rva), wrapper);
}
Interceptor.attach(address(0x44f980), {
  onEnter(args) {
    currentSlot = recordSlot(this.context.ecx);
    event('store:' + hex2(currentSlot) + ':' + hex2(args[0].toUInt32()));
  },
});

const assignOrder = new NativeFunction(
    address(0x44da7a), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(assignOrder);
Interceptor.flush();

function snapshot(vector) {
  for (let slot = 0; slot < unitCount; slot += 1) {
    const record = unitRecordBase.add(slot * unitStride);
    record.writeByteArray(new Array(unitStride).fill(0));
    record.add(0x0b).writeU8(lookup(vector.initialOrders, slot, (0x40 + slot) & 0xff));
    const coordinate = lookup(vector.coordinates, slot, 0x0201);
    record.add(6).writeU16(coordinate);
  }
  current = Object.assign({}, vector, {
    tileActions: new Set(vector.tileActions),
    affordable: new Set(vector.affordable),
    actionRanges: new Set(vector.actionRanges),
    sourceClasses: new Set(vector.sourceClasses),
    physicalClasses: new Set(vector.physicalClasses),
  });
  events = '';
  currentSlot = 0;
  try {
    assignOrder(Memory.alloc(4), vector.side);
    let output = 'name=' + vector.name + ' events=' + events + ' orders=';
    for (let slot = 0; slot < unitCount; slot += 1)
      output += hex2(unitRecordBase.add(slot * unitStride + 0x0b).readU8());
    return output;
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
