const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let layer = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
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
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

const state = new NativeCallback(() => {
  trace += 'state=' + hex32(current.unit) + ';';
  return current.state & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
const lookup = new NativeCallback((container, offset, first, count) => {
  trace += 'lookup=' + hex32(container) + ':' + hex32(offset) + ':' +
      hex32(first) + ':' + hex32(count) + ';';
  return layer;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(state, lookup);
Interceptor.replace(address(0x418C90),
                    makeThiscallCallbackWrapper(state, 0));
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.flush();

const target = new NativeFunction(address(0x435900), 'void',
                                  ['pointer', 'uchar'], 'mscdecl');
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  trace = '';
  layer = Memory.alloc(0x2000);
  const coordinate = Memory.alloc(2);
  coordinate.writeU8(vector.x);
  coordinate.add(1).writeU8(vector.y);
  address(0x4B422C).writeU8(vector.width);
  target(coordinate, vector.unit);
  const index = 0xc80 + vector.x + vector.y * vector.width;
  return 'case=' + vector.case + ' trace=' + trace +
      ' index=' + hex32(index) + ' value=' + hex32(layer.add(index).readU8());
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
