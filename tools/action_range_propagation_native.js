const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let bonusCount = 0;
const bonusCalls = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function hexBytes(pointer, count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    values.push(pointer.add(index).readU8().toString(16).padStart(2, "0"));
  }
  return values.join("");
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 8 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, stackArgumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(4 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const mapStorage = Memory.alloc(0x2000);
const rangeBuffer = mapStorage.add(0x12C0);
const occupantBuffer = mapStorage.add(0x0C80);
const originMarker = mapStorage.add(0x1900);
const object = Memory.alloc(0x40);
const start = Memory.alloc(2);
const tileBuffer = Memory.alloc(16);
const adjacentBuffer = Memory.alloc(16);
const movementCosts = Memory.alloc(8);
const neighbors = [];
for (let index = 0; index < 4; index += 1) neighbors.push(Memory.alloc(2));
const unitRecords = address(0x4B2C50);
const actionRecords = address(0x4A1B68);
const actionStates = address(0x4AF4C0);
const primaryActions = address(0x4AC7AC);
const selectionState = address(0x4B2C20);

const mapLookup = new NativeCallback(() => mapStorage, "pointer",
    ["pointer", "uint", "uint", "uint"], "mscdecl");
Interceptor.replace(address(0x47FA40),
                    makeCdeclCallbackWrapper(mapLookup, 4));

const group = new NativeCallback(record =>
    record.add(4).readU8() < 0x23 ? 1 : 0,
    "int", ["pointer"], "thiscall");
Interceptor.replace(address(0x406710), group);

const mask = new NativeCallback((receiver, value) =>
    (receiver.add(0x0D).readU8() & value) === value ? 1 : 0,
    "int", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x425AF0), mask);

const record2b = new NativeCallback(record => record.add(0x2B).readU8(),
    "int", ["pointer"], "thiscall");
Interceptor.replace(address(0x406610), record2b);

const stateIndexed = new NativeCallback((state, index) =>
    state.add(0x11 + (index & 0xFF)).readU8(),
    "int", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x409580), stateIndexed);

const record2c = new NativeCallback(record => record.add(0x2C).readU8(),
    "int", ["pointer"], "thiscall");
Interceptor.replace(address(0x4065D0), record2c);

const initialStatus = new NativeCallback(state => state.add(0x0E).readU8(),
    "int", ["pointer"], "thiscall");
Interceptor.replace(address(0x425AD0), initialStatus);

const tileCode = new NativeCallback(coordinates => {
  const x = coordinates.readU8();
  const y = coordinates.add(1).readU8();
  return x < 4 && y < 4 ? tileBuffer.add(x + y * 4).readU8() : 0xFF;
}, "int", ["pointer"], "mscdecl");
Interceptor.replace(address(0x435991),
                    makeCdeclCallbackWrapper(tileCode, 1));

const movementCost = new NativeCallback((_receiver, action) =>
    movementCosts.add(action & 7).readU8(),
    "int", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x43F7CF), movementCost);

const neighbor = new NativeCallback((coordinates, directionValue) => {
  const direction = directionValue.toUInt32() & 0xFF;
  const result = neighbors[direction & 3];
  let x = coordinates.readU8();
  let y = coordinates.add(1).readU8();
  if (direction === 0) y -= 1;
  if (direction === 1) x += 1;
  if (direction === 2) y += 1;
  if (direction === 3) x -= 1;
  if (x < 0 || x >= 4 || y < 0 || y >= 4) x = 0xFF;
  result.writeU8(x & 0xFF);
  result.add(1).writeU8(y & 0xFF);
  return result;
}, "pointer", ["pointer", "pointer"], "mscdecl");
Interceptor.replace(address(0x4359F5),
                    makeCdeclCallbackWrapper(neighbor, 2));

const adjacent = new NativeCallback((_receiver, coordinates) => {
  const x = coordinates.readU8();
  const y = coordinates.add(1).readU8();
  return x < 4 && y < 4 ? adjacentBuffer.add(x + y * 4).readU8() : 0;
}, "uint", ["pointer", "pointer"], "thiscall");
Interceptor.replace(address(0x437D59), adjacent);

const bonus = new NativeCallback((_receiver, coordinates) => {
  if (bonusCount < 64) {
    bonusCalls.push(coordinates.readU8(), coordinates.add(1).readU8());
  }
  bonusCount += 1;
}, "void", ["pointer", "pointer"], "thiscall");
Interceptor.replace(address(0x43A529), bonus);

keepAlive.push(mapLookup, group, mask, record2b, stateIndexed,
               record2c, initialStatus, tileCode, movementCost, neighbor,
               adjacent, bonus);

const propagation = new NativeFunction(
    address(0x438308), "uint",
    ["pointer", "pointer", "uint", "uint", "uint", "uint", "int"],
    "thiscall");
keepAlive.push(propagation);
Interceptor.flush();

function initialize(vector) {
  object.writeByteArray(Array(0x40).fill(0));
  object.add(4).writeU8(vector.selfGroup);
  object.add(0x0D).writeU8(vector.canLeaveZone ? 0x80 : 0);
  object.add(0x14).writeU8(vector.movementLimit);
  mapStorage.writeByteArray(Array(0x2000).fill(0));
  rangeBuffer.writeByteArray(Array(16).fill(0xAA));
  originMarker.writeU8(0xAA);
  occupantBuffer.writeByteArray(vector.occupants);
  tileBuffer.writeByteArray(vector.tileCodes);
  adjacentBuffer.writeByteArray(vector.adjacent);
  movementCosts.writeByteArray(vector.costs);
  primaryActions.writeByteArray(Array(0x44).fill(0x55));
  selectionState.writeByteArray(Array(0x2D).fill(0xA5));
  for (let unit = 0; unit < 0x74; unit += 1) {
    const record = unitRecords.add(unit * 0x24);
    record.add(4).writeU8(unit < 16 ? vector.groups[unit] : 1);
    record.add(0x0C).writeU8(unit < 16 ? vector.classes[unit] : 0);
  }
  for (let action = 0; action < 0x44; action += 1) {
    const record = actionRecords.add(action * 0x48);
    record.add(0x2B).writeU8(2);
    record.add(0x2C).writeU8(vector.recordLimit);
    const state = actionStates.add(action * 0x46);
    state.add(0x0E).writeU8(vector.initialStatus);
    state.add(0x11 + 2).writeU8(vector.stateAvailable);
  }
  for (const action of vector.enabledActions) {
    actionStates.add(action * 0x46).add(0x11 + 2).writeU8(1);
  }
  address(0x4B422C).writeU8(4);
  address(0x4B422D).writeU8(4);
  start.writeU8(vector.startX);
  start.add(1).writeU8(vector.startY);
  bonusCount = 0;
  bonusCalls.length = 0;
}

function snapshot(vector) {
  current = vector;
  initialize(vector);
  const result = propagation(object, start, vector.budget, vector.flags,
                             vector.referenceX, vector.referenceY,
                             vector.adjacencyMode);
  const kept = Math.min(bonusCount, 64);
  return "name=" + vector.name + " ret=" +
      (result & 0xFF).toString(16).padStart(2, "0") +
      " range=" + hexBytes(rangeBuffer, 16) +
      " marker=" + hexBytes(originMarker, 1) +
      " actions=" + hexBytes(primaryActions, 0x44) +
      " bonuses=" + kept + ":" +
      bonusCalls.slice(0, kept * 2).map(value =>
          value.toString(16).padStart(2, "0")).join("") +
      " selection=" + hexBytes(selectionState, 0x2D);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) +
      " vector=" + (current && current.name)});
}
