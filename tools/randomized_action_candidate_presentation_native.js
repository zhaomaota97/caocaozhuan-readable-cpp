const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function original(value) {
  return (value.toUInt32() - moduleBase.toUInt32() + 0x400000) >>> 0;
}
function hex(value, size) {
  return (value >>> 0).toString(16).padStart(size, '0');
}
function hex8(value) { return hex(value, 2); }
function hex32(value) { return hex(value, 8); }
function hex64(value) {
  return BigInt.asUintN(64, BigInt(value)).toString(16).padStart(16, '0');
}
function event(text) { events += text + ';'; }
function sequenceValue(values, index, fallback) {
  return values.length === 0 ? fallback :
      values[Math.min(index, values.length - 1)];
}
function contains(values, value) { return values.indexOf(value) >= 0; }
function recordAt(index) { return address(0x4b2c50 + index * 0x24); }
function recordIndex(record) {
  return ((original(record) - 0x4b2c50) / 0x24) & 0xff;
}
function tag(value) {
  if (value.equals(current.state)) return 'state';
  const va = original(value);
  if (va === 0x4b3d08) return 'condition';
  if (va === 0x4b4250) return 'camera';
  if (va === 0x4b69b0) return 'sound';
  if (va === 0x4b1b18) return 'timing';
  if (va >= 0x4b2c50 && va < 0x4b2c50 + 0x73 * 0x24)
    return 'record:' + hex8(recordIndex(value));
  return hex32(va);
}

function makeThiscallWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function installThis(va, callback, argumentCount) {
  Interceptor.replace(address(va),
      makeThiscallWrapper(callback, argumentCount));
}

function installThisWithHiddenEdx(va, callback) {
  const code = [0x55, 0x89, 0xe5, 0x52,
                0xff, 0x75, 8, 0x51,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0,
                0x83, 0xc4, 0x0c, 0xc9, 0xc2, 0x04, 0x00];
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(9).writePointer(callback);
  keepAlive.push(stub, callback);
  Interceptor.replace(address(va), stub);
}

const configurationByte = new NativeCallback(record => {
  const index = recordIndex(record);
  current.scanIndex = index;
  current.configQueries += 1;
  return contains(current.vector.configured, index) ? 2 : 0;
}, 'uint8', ['pointer'], 'mscdecl');
const conditionMatches = new NativeCallback((action, source) => {
  action &= 0xff;
  source &= 0xff;
  const result = contains(current.vector.eligible, current.scanIndex) ? 1 : 0;
  current.matchQueries += 1;
  event('condition-match:' + hex8(current.scanIndex) + ':' + hex8(action) +
        ':' + hex8(source) + ':' + hex8(result));
  return result;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const randomModulo = new NativeCallback(limit => {
  const value = sequenceValue(current.vector.random_classes,
                              current.randomIndex++, 0);
  event('random:' + hex8(current.state.add(0x0c).readU8()) + ':' +
        hex32(limit) + ':' + hex32(value));
  return value;
}, 'uint', ['uint'], 'mscdecl');
const actionValue = new NativeCallback((record, action, unit, adjustment) => {
  action &= 0xff;
  unit &= 0xff;
  const value = sequenceValue(current.vector.action_values,
                              current.actionIndex++, 0);
  event('action-value:' + hex8(current.state.add(0x0c).readU8()) + ':' +
        hex8(action) + ':' + hex8(unit) + ':' + hex32(adjustment) + ':' +
        hex32(value));
  return value;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'mscdecl');
const effectScore = new NativeCallback((state, candidate) => {
  candidate &= 0xff;
  const value = sequenceValue(current.vector.effects,
                              current.effectIndex++, 0);
  event('effect:' + tag(state) + ':' + hex8(candidate) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const conditionWeight = new NativeCallback(state => {
  const value = sequenceValue(current.vector.conditions,
                              current.conditionIndex++, 0);
  event('condition:' + tag(state) + ':' +
        hex8(current.state.add(0x0c).readU8()) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const selectionWeight = new NativeCallback((state, candidate) => {
  candidate &= 0xff;
  const value = sequenceValue(current.vector.weights,
                              current.weightIndex++, 0);
  event('weight:' + tag(state) + ':' + hex8(candidate) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const prepareVisual = new NativeCallback(state => {
  event('prepare-visual:' + tag(state));
}, 'void', ['pointer'], 'mscdecl');
const sortUnits = new NativeCallback(state => {
  event('sort:' + tag(state));
}, 'void', ['pointer'], 'mscdecl');
const conditionByte = new NativeCallback(state => {
  event('byte:' + tag(state) + ':' + hex8(current.conditionByte));
  return current.conditionByte;
}, 'uint8', ['pointer'], 'mscdecl');
const advanceCondition = new NativeCallback(state => {
  event('advance:' + tag(state) + ':' + hex8(current.conditionByte));
  current.conditionByte = (current.conditionByte + 1) & 7;
}, 'void', ['pointer'], 'mscdecl');
const refreshMap = new NativeCallback(state => {
  event('refresh:' + tag(state));
}, 'void', ['pointer'], 'mscdecl');
const applyDirection = new NativeCallback((action, candidate) => {
  action &= 0xff;
  candidate &= 0xff;
  event('direction:' + hex8(action) + ':' + hex8(candidate));
}, 'void', ['uint', 'uint'], 'mscdecl');
const applyProperties = new NativeCallback((action, candidate) => {
  action &= 0xff;
  candidate &= 0xff;
  event('properties:' + hex8(action) + ':' + hex8(candidate));
}, 'void', ['uint', 'uint'], 'mscdecl');
const recordValue = new NativeCallback(record => {
  const value = sequenceValue(current.vector.record_values,
                              current.recordIndex++, 0);
  event('record-value:' + tag(record) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const applyRecordCap = new NativeCallback((record, value, hiddenEdx) => {
  event('cap-edx:' + tag(record) + ':' + hex8(hiddenEdx));
  event('cap:' + tag(record) + ':' + hex32(value));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const waitForTiming = new NativeCallback(() => {
  event('wait');
}, 'void', [], 'mscdecl');
const playSound = new NativeCallback((state, sound, restart) => {
  event('sound:' + tag(state) + ':' + hex32(sound) + ':' + hex32(restart));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const setDeadline = new NativeCallback((state, amount) => {
  event('deadline:' + tag(state) + ':' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const coordinates = new NativeCallback(record => {
  if (current.vector.coordinates.length > 0) {
    const value = current.vector.coordinates[Math.min(
        current.coordinateIndex, current.vector.coordinates.length - 1)];
    current.coordinates.writeU8(value[0]);
    current.coordinates.add(1).writeU8(value[1]);
  }
  current.coordinateIndex += 1;
  event('coordinates:' + tag(record) + ':' +
        hex8(current.coordinates.readU8()) + ':' +
        hex8(current.coordinates.add(1).readU8()));
  return current.coordinates;
}, 'pointer', ['pointer'], 'mscdecl');
const copyCoordinates = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy:' + hex8(source.readU8()) + ':' +
        hex8(source.add(1).readU8()));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const setMapOrigin = new NativeCallback((state, x, y) => {
  x &= 0xff;
  y &= 0xff;
  event('origin:' + tag(state) + ':' + hex8(x) + ':' + hex8(y));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const resolveMapCursor = new NativeCallback((state, position) => {
  event('cursor:' + tag(state) + ':' + hex8(position.readU8()) + ':' +
        hex8(position.add(1).readU8()));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const tileOrigin = new NativeCallback(packed => {
  packed &= 0xffff;
  const value = sequenceValue(current.vector.tile_origins,
                              current.tileIndex++, 0);
  event('tile:' + hex32(packed) + ':' + hex64(value));
  return value;
}, 'uint64', ['uint'], 'mscdecl');
const drawUnit = new NativeCallback((x, y, candidate) => {
  candidate &= 0xff;
  event('draw:' + hex32(x) + ':' + hex32(y) + ':' + hex8(candidate));
}, 'void', ['int', 'int', 'uint'], 'mscdecl');

keepAlive.push(configurationByte, conditionMatches, randomModulo, actionValue,
               effectScore, conditionWeight, selectionWeight, prepareVisual,
               sortUnits, conditionByte, advanceCondition, refreshMap,
               applyDirection, applyProperties, recordValue, applyRecordCap,
               waitForTiming, playSound, setDeadline, coordinates,
               copyCoordinates, setMapOrigin, resolveMapCursor, tileOrigin,
               drawUnit);
installThis(0x418c90, configurationByte, 0);
Interceptor.replace(address(0x42097a), conditionMatches);
Interceptor.replace(address(0x47fb13), randomModulo);
installThis(0x43c548, actionValue, 3);
installThis(0x420efb, effectScore, 1);
installThis(0x42128b, conditionWeight, 0);
installThis(0x4213a3, selectionWeight, 1);
installThis(0x4214bf, prepareVisual, 0);
installThis(0x425452, sortUnits, 0);
installThis(0x41c2d0, conditionByte, 0);
installThis(0x406730, advanceCondition, 0);
installThis(0x453b13, refreshMap, 0);
Interceptor.replace(address(0x420cb2), applyDirection);
Interceptor.replace(address(0x420e25), applyProperties);
installThis(0x472c90, recordValue, 0);
installThisWithHiddenEdx(0x43f6cd, applyRecordCap);
Interceptor.replace(address(0x42c4e0), waitForTiming);
installThis(0x47467a, playSound, 2);
installThis(0x403340, setDeadline, 1);
installThis(0x403360, coordinates, 0);
installThis(0x4065a0, copyCoordinates, 1);
installThis(0x45503f, setMapOrigin, 2);
installThis(0x4544d3, resolveMapCursor, 1);
Interceptor.replace(address(0x44fa7e), tileOrigin);
Interceptor.replace(address(0x43eb1f), drawUnit);
Interceptor.flush();

const initializePresentation = new NativeFunction(
    address(0x424810), 'void', ['pointer'], 'thiscall');
keepAlive.push(initializePresentation);

function words(object, offset, count) {
  const values = [];
  for (let index = 0; index < count; index += 1)
    values.push(hex32(object.add(offset + index * 4).readU32()));
  return values.join(',');
}
function bytes(object, offset, count) {
  const values = [];
  for (let index = 0; index < count; index += 1)
    values.push(hex8(object.add(offset + index).readU8()));
  return values.join(',');
}

function run(vector) {
  const state = Memory.alloc(0x4b4);
  state.writeByteArray(new Uint8Array(0x4b4).fill(0xa5));
  state.writeU8(vector.action);
  state.add(1).writeU8(vector.source);
  state.add(0x0c).writeU8(vector.selected);
  for (let index = 0; index < 17; index += 1)
    state.add(0x0d + index).writeU8(0xff);
  for (let index = 0; index < 16; index += 1) {
    state.add(0x255 + index).writeU8(0xee);
    state.add(0x84 + index * 4).writeU32(0xcccccccc);
    state.add(0x2d8 + index * 4).writeU32(0xdddddddd);
  }
  state.add(0x2d0).writeU32(vector.effect_stored);
  state.add(0x2d4).writeU32(vector.condition_stored);
  state.add(0x4ac).writeU32(0x99999999);
  current = {
    vector,
    state,
    coordinates: Memory.alloc(2),
    scanIndex: 0,
    conditionByte: vector.condition_byte,
    configQueries: 0,
    matchQueries: 0,
    randomIndex: 0,
    effectIndex: 0,
    conditionIndex: 0,
    weightIndex: 0,
    actionIndex: 0,
    recordIndex: 0,
    coordinateIndex: 0,
    tileIndex: 0,
  };
  current.coordinates.writeU8(0);
  current.coordinates.add(1).writeU8(0);
  events = '';
  initializePresentation(state);

  let result = 'name:' + vector.case_name;
  result += ' events:' + events;
  result += ' configs:' + current.configQueries;
  result += ' matches:' + current.matchQueries;
  result += ' selected:' + hex8(state.add(0x0c).readU8());
  result += ' slots:' + bytes(state, 0x0d, 16);
  result += ' scores:' + words(state, 0x84, 16);
  result += ' classes:' + bytes(state, 0x255, 16);
  result += ' effect:' + hex32(state.add(0x2d0).readU32());
  result += ' condition:' + hex32(state.add(0x2d4).readU32());
  result += ' weights:' + words(state, 0x2d8, 16);
  result += ' copy:' + bytes(state, 0x2cb, 2);
  result += ' condition-byte:' + hex8(current.conditionByte);
  result += ' completion:' + hex32(state.add(0x4ac).readU32());
  return result;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '|' + events});
}
