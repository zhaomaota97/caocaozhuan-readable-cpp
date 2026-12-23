const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
const workBuffer = Memory.alloc(60000);
let current = null;
let trace = '';
let neighbors = [];
let occupancies = [];
let neighborCall = 0;
let occupancyCall = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

function hex4(value) {
  const word = ptr(value).toUInt32() & 0xffff;
  return word.toString(16).padStart(4, '0').toUpperCase();
}

function append(value) {
  if (trace.length !== 0) trace += ',';
  trace += value;
}

function parseHex(value) {
  return Number.parseInt(value, 16) >>> 0;
}

function parseNeighbors(value) {
  if (value === '-') return [];
  return value.split(';').map(item => {
    const fields = item.split(':');
    return {
      result: parseHex(fields[0]),
      deltaX: parseHex(fields[1]) & 0xffff,
      deltaY: parseHex(fields[2]) & 0xffff,
    };
  });
}

function parseOccupancies(value) {
  return value === '-' ? [] : value.split(',').map(parseHex);
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}

const allocateGrid = new NativeCallback((thisPointer, first, second, third) => {
  workBuffer.writeByteArray(new Uint8Array(60000).fill(0xa5));
  append('a=' + hex8(first) + '/' + hex8(second) + '/' + hex8(third) +
         '/004AAB68/PTR');
  return workBuffer;
}, 'pointer', ['uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const fillGrid = new NativeCallback((target, count, value) => {
  const length = (count & 0xffffffff) >>> 0;
  append('f=PTR/' + hex8(length) + '/' + hex4(value));
  const bytes = new Uint8Array(length * 2);
  bytes.fill(value & 0xff);
  for (let index = 1; index < bytes.length; index += 2) {
    bytes[index] = (value >>> 8) & 0xff;
  }
  target.writeByteArray(bytes);
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');
const gridDimension = new NativeCallback(selector => {
  append('w=' + hex8(selector) + '/' + hex4(current.width));
  return current.width >>> 0;
}, 'uint', ['uint'], 'mscdecl');
const neighborStep = new NativeCallback((xPointer, yPointer, rangeX, rangeY,
                                         direction) => {
  const index = neighborCall++;
  let result = 0;
  if (index < neighbors.length) {
    const spec = neighbors[index];
    result = spec.result >>> 0;
    if ((result & 0xffff) === 1) {
      xPointer.writeU16((xPointer.readU16() + spec.deltaX) & 0xffff);
      yPointer.writeU16((yPointer.readU16() + spec.deltaY) & 0xffff);
    }
  }
  append('n=' + hex4(xPointer.readU16()) + '/' + hex4(yPointer.readU16()) +
         '/' + hex4(rangeX) + '/' + hex4(rangeY) + '/' +
         hex8(direction) + '/' + hex8(result));
  return result;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const probeOccupancy = new NativeCallback((x, y, rangeX, rangeY, context) => {
  const index = occupancyCall++;
  const result = index < occupancies.length ? occupancies[index] : 1;
  append('o=' + hex4(x) + '/' + hex4(y) + '/' + hex4(rangeX) + '/' +
         hex4(rangeY) + '/' + hex8(context) + '/' + hex8(result));
  return result >>> 0;
}, 'uint', ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(allocateGrid, fillGrid, gridDimension, neighborStep,
               probeOccupancy);

Interceptor.replace(address(0x0047FA40),
                    makeThiscallCallbackWrapper(allocateGrid, 3));
Interceptor.replace(address(0x00426A71), fillGrid);
Interceptor.replace(address(0x00426BB6), gridDimension);
Interceptor.replace(address(0x004281C7), neighborStep);
Interceptor.replace(address(0x004295A6), probeOccupancy);
Interceptor.flush();

const buildCostMap = new NativeFunction(
    address(0x00429266), 'uint',
    ['uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'mscdecl');
keepAlive.push(buildCostMap);

function memoryDigest() {
  const bytes = new Uint8Array(workBuffer.readByteArray(60000));
  let digest = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; index++) {
    digest = Math.imul(digest ^ bytes[index], 16777619) >>> 0;
  }
  return digest;
}

function run(vector) {
  current = vector;
  neighbors = parseNeighbors(vector.neighborSteps);
  occupancies = parseOccupancies(vector.occupancyResults);
  neighborCall = 0;
  occupancyCall = 0;
  trace = '';
  address(0x0049CEE8).writeU16(0xaaaa);
  address(0x0049CEEC).writeU16(0xbbbb);
  const result = buildCostMap(
      vector.targetX, vector.targetY, vector.rangeX, vector.rangeY,
      vector.startX, vector.startY, vector.directTarget,
      vector.occupancyContext);
  return vector.name + ' result=' + hex8(result) +
      ' start=' + hex4(address(0x0049CEE8).readU16()) + '/' +
      hex4(address(0x0049CEEC).readU16()) +
      ' digest=' + hex8(memoryDigest()) + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
