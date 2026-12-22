const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function imageAddress(raw) {
  return ((raw >>> 0) - moduleBase.toUInt32() + 0x400000) >>> 0;
}
function va(pointer) { return imageAddress(pointer.toUInt32()); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function add(name) { trace += name + ';'; }
function addValue(name, value) { trace += name + hex32(value) + ';'; }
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

const construct = new NativeCallback(() => {
  add('construct');
  return ptr(0);
}, 'pointer', ['pointer'], 'mscdecl');
const destroy = new NativeCallback(() => {
  add('destroy');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const close = new NativeCallback(() => {
  add('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const retain = new NativeCallback(() => add('retain'),
                                  'void', [], 'mscdecl');
const release = new NativeCallback(() => add('release'),
                                   'void', [], 'mscdecl');
const background = new NativeCallback(
    (_object, x, y, width, height, style, mode) => {
      trace += 'background=' + hex32(x) + ':' + hex32(y) + ':' +
          hex32(width) + ':' + hex32(height) + ':' + hex32(style) + ':' +
          hex32(mode) + ';';
    }, 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  trace += 'surface=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const line = new NativeCallback((x1, y1, x2, y2, pattern) => {
  trace += 'line=' + hex32(x1) + ':' + hex32(y1) + ':' + hex32(x2) + ':' +
      hex32(y2) + ':' + hex32(pattern) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'uint'], 'mscdecl');
const audio = new NativeCallback((_object, track) => {
  addValue('audio', track);
  return 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const deadline = new NativeCallback((_object, amount) =>
                                    addValue('deadline', amount),
                                    'void', ['pointer', 'uint'], 'mscdecl');
const wait = new NativeCallback(() => add('wait'), 'void', [], 'mscdecl');
const record = new NativeCallback((_object, side, shade) => {
  addValue('record', side);
  addValue('shade', shade);
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const panel = new NativeCallback((_object, side, state) => {
  addValue('panel', side);
  addValue('panel-state', state);
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const label = new NativeCallback(() => add('label'),
                                 'void', ['pointer'], 'mscdecl');
const load = new NativeCallback((_object, path) => {
  trace += 'load=' + path.readUtf8String() + ';';
  return 1;
}, 'bool', ['pointer', 'pointer'], 'mscdecl');
const lookup = new NativeCallback((container, offset, first, count) => {
  const pause = va(container) === 0x004AAB68;
  trace += 'lookup=' + hex32(container) + ':' +
      hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return ptr(pause ? '0x12340000' : '0x56780000');
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const decode = new NativeCallback((_object, index, output) => {
  trace += 'decode=' + hex32(index) + ':' + hex32(output) + ';';
  return 0x100;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'draw=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(bitmap) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const captureBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'capture=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
      ':' + hex32(height) + ':' + hex32(bitmap) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');

keepAlive.push(construct, destroy, close, retain, release, background,
               configure, line, audio, deadline, wait, record, panel, label,
               load, lookup, decode, drawBitmap, captureBitmap);
Interceptor.replace(address(0x4032B0),
                    makeThiscallCallbackWrapper(construct, 0));
Interceptor.replace(address(0x4032D0),
                    makeThiscallCallbackWrapper(destroy, 0));
Interceptor.replace(address(0x4192C5),
                    makeThiscallCallbackWrapper(close, 0));
Interceptor.replace(address(0x41E5DB), makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x41E5F6), makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x473202),
                    makeThiscallCallbackWrapper(background, 6));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x47D4BE), makeCdeclCallbackWrapper(line, 5));
Interceptor.replace(address(0x4745FE),
                    makeThiscallCallbackWrapper(audio, 1));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(deadline, 1));
Interceptor.replace(address(0x42C4E0), makeCdeclCallbackWrapper(wait, 0));
Interceptor.replace(address(0x443A0D),
                    makeThiscallCallbackWrapper(record, 2));
Interceptor.replace(address(0x443773),
                    makeThiscallCallbackWrapper(panel, 2));
Interceptor.replace(address(0x443534),
                    makeThiscallCallbackWrapper(label, 0));
Interceptor.replace(address(0x41FB35),
                    makeThiscallCallbackWrapper(load, 1));
Interceptor.replace(address(0x47FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x41FC89),
                    makeThiscallCallbackWrapper(decode, 2));
Interceptor.replace(address(0x47E09B),
                    makeCdeclCallbackWrapper(drawBitmap, 5));
Interceptor.replace(address(0x47E251),
                    makeCdeclCallbackWrapper(captureBitmap, 5));
Interceptor.flush();

const transition = new NativeFunction(
    address(0x4486F4), 'void', ['pointer'], 'thiscall');
keepAlive.push(transition);

function snapshot(vector) {
  current = vector;
  trace = '';
  address(0x4B0770).add(4).writeU8(vector.state & 0xff);

  const object = Memory.alloc(0x88);
  object.writeByteArray(new Array(0x88).fill(0xa5));
  object.add(0x68).writeU32(vector.left);
  object.add(0x6c).writeU32(vector.right);
  object.add(0x70).writeU32(vector.top);
  object.add(0x74).writeU32(vector.bottom);
  object.add(0x78).writeU32(vector.secondary_left);
  object.add(0x80).writeU32(vector.secondary_top);
  transition(object);

  return 'case=' + vector.name + ' trace=' + trace +
      'field64=' + hex32(object.add(0x64).readU8()) +
      ' field68=' + hex32(object.add(0x68).readU32()) +
      ' field6c=' + hex32(object.add(0x6c).readU32()) +
      ' field70=' + hex32(object.add(0x70).readU32()) +
      ' field74=' + hex32(object.add(0x74).readU32()) +
      ' field78=' + hex32(object.add(0x78).readU32()) +
      ' field80=' + hex32(object.add(0x80).readU32());
}

try {
  const rows = [];
  for (const vector of vectors) rows.push(snapshot(vector));
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
