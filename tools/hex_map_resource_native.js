const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let resource = null;
let image = null;
let destination = null;
let source = null;
let widthByte = null;
let heightByte = null;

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
  if (pointer.equals(resource)) return 'RESOURCE';
  if (pointer.equals(image)) return 'IMAGE';
  if (pointer.equals(destination)) return 'DEST';
  if (pointer.equals(source)) return 'SOURCE';
  return pointer.isNull() ? 'NULL' : 'MISMATCH';
}

const construct = new NativeCallback(receiver => {
  resource = receiver;
  trace += 'construct:MATCH/';
  return receiver;
}, 'pointer', ['pointer'], 'mscdecl');
const open = new NativeCallback((receiver, path) => {
  trace += 'open:' + (receiver.equals(resource) ? 'MATCH' : 'MISMATCH') + ':';
  trace += path.readCString() === 'HEXZMAP.E5' ? 'HEXZMAP.E5/' : 'WRONG/';
  return 1;
}, 'uchar', ['pointer', 'pointer'], 'mscdecl');
const getImage = new NativeCallback(receiver => {
  trace += receiver.equals(address(0x004ae4c8)) ? 'image:FIXED/' :
      'image:MISMATCH/';
  return image;
}, 'pointer', ['pointer'], 'mscdecl');
const decode = new NativeCallback((receiver, index, output) => {
  trace += 'decode:' + (receiver.equals(resource) ? 'MATCH' : 'MISMATCH') +
      ':' + hex2(index) + ':';
  trace += output.equals(image) ? 'IMAGE/' : 'MISMATCH/';
  return 4;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const close = new NativeCallback(receiver => {
  trace += 'close:' + (receiver.equals(resource) ? 'MATCH' : 'MISMATCH') + '/';
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const container = new NativeCallback((receiver, offset, first, count) => {
  let name = 'MISMATCH';
  if (receiver.equals(address(0x004ae4c8))) name = 'IMAGE';
  else if (receiver.equals(address(0x004aeb38))) name = 'TILE';
  trace += 'container:' + name + ':' + hex8(offset) + ':' + hex8(first) +
      ':' + hex8(count) + '/';
  if (receiver.equals(address(0x004ae4c8)) && offset === 0) return widthByte;
  if (receiver.equals(address(0x004ae4c8)) && offset === 1) return heightByte;
  if (receiver.equals(address(0x004ae4c8)) && offset === 2) return source;
  if (receiver.equals(address(0x004aeb38)) && offset === 0x640) return destination;
  return ptr(0);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const copy = new NativeCallback((input, target, size) => {
  trace += 'copy:' + pointerName(input) + ':' + pointerName(target) + ':' +
      hex8(size);
  if (size !== 0) {
    const bytes = new Uint8Array(input.readByteArray(size));
    target.writeByteArray(bytes);
    let hash = 0;
    for (const value of bytes) hash = (Math.imul(hash, 33) ^ value) >>> 0;
    trace += ':' + hex8(hash) + ':' + hex2(bytes[0]) + ':' +
        hex2(bytes[size - 1]);
  } else {
    trace += ':EMPTY';
  }
  trace += '/';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const destroy = new NativeCallback(receiver => {
  trace += 'destroy:' + (receiver.equals(resource) ? 'MATCH' : 'MISMATCH') + '/';
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(construct, open, getImage, decode, close, container, copy,
               destroy);
install(0x004032b0, construct, 0, true);
install(0x0041fb35, open, 1, true);
install(0x0040e090, getImage, 0, true);
install(0x0041fc89, decode, 2, true);
install(0x004192c5, close, 0, true);
install(0x0047fa40, container, 3, true);
install(0x0047fcfd, copy, 3, false);
install(0x004032d0, destroy, 0, true);
Interceptor.flush();

const initialize = new NativeFunction(
    makeThiscallInvoker(address(0x0044c1cb), 0),
    'void', ['pointer'], 'mscdecl');
keepAlive.push(initialize);

function run(vector) {
  current = vector;
  trace = '';
  resource = Memory.alloc(0x110);
  resource.writeByteArray(new Uint8Array(0x110));
  image = Memory.alloc(0x200);
  destination = Memory.alloc(0x2000);
  source = Memory.alloc(0x2000);
  destination.writeByteArray(new Uint8Array(0x2000).fill(0xa5));
  const sourceBytes = new Uint8Array(0x2000);
  for (let index = 0; index < sourceBytes.length; ++index) {
    sourceBytes[index] = (index * 17 + vector.state + vector.width_byte) & 0xff;
  }
  source.writeByteArray(sourceBytes);
  widthByte = Memory.alloc(1);
  heightByte = Memory.alloc(1);
  widthByte.writeU8(vector.width_byte & 0xff);
  heightByte.writeU8(vector.height_byte & 0xff);
  const state = Memory.alloc(1);
  state.writeU8(vector.state & 0xff);
  address(0x004b422c).writeU8(0xbb);
  address(0x004b422d).writeU8(0xaa);
  initialize(state);
  trace += 'size:' + hex2(address(0x004b422c).readU8()) + ':' +
      hex2(address(0x004b422d).readU8()) + '/';
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
