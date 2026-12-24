const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const object = Memory.alloc(0x4b0);
let current = null;
let visualIndex = 0;
let delayIndex = 0;
let selectionIndex = 0;
let scoreIndex = 0;
let trace = '';

function address(value) {
  return moduleBase.add((value - 0x400000) >>> 0);
}
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function hex2(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
}
function next(values, cursor) {
  return cursor.i < values.length ? (values[cursor.i++] >>> 0) : 0;
}
function event(text) {
  trace += text + ';';
}

const selectAction = new NativeCallback(
    (receiver, source, sourceClass, mode, action) => {
  event('select:' + hex32(u32(receiver)) + ':' + hex2(source) + ':' +
        hex2(sourceClass) + ':' + hex2(mode) + ':' + hex2(action) + ':' +
        hex32(current.activation));
  return current.activation;
}, 'uint', ['pointer', 'uint8', 'uint8', 'uint8', 'uint8'], 'thiscall');

const validateAction = new NativeCallback(
    (action, source, destination, resource) => {
  event('validate:' + hex2(action) + ':' + hex2(source) + ':' +
        hex2(destination) + ':' + hex32(resource) + ':' +
        hex32(current.validation));
  return current.validation;
}, 'uint', ['uint8', 'uint8', 'uint8', 'uint'], 'mscdecl');

const refreshCandidates = new NativeCallback((_receiver, mode) => {
  event('refresh:' + hex32(mode));
}, 'void', ['pointer', 'uint'], 'thiscall');

const initializeVisual = new NativeCallback(
    (receiver, visualRecord, mode, action) => {
  const result = next(current.visuals, globalThis.visualCursor);
  event('visual:' + hex32(u32(receiver)) + ':' + hex32(u32(visualRecord)) +
        ':' + hex32(mode) + ':' + hex2(action) + ':' + hex32(result));
  return result;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint8'], 'thiscall');

const delayScore = new NativeCallback((_receiver, index) => {
  const result = next(current.delays, globalThis.delayCursor);
  event('delay:' + (_receiver.toString() === object.toString() ? 'object' :
        'bad') + ':' + hex2(index) + ':' +
        hex32(result));
  return result;
}, 'uint', ['pointer', 'uint8'], 'thiscall');

const selectionScore = new NativeCallback(receiver => {
  const result = next(current.selections, globalThis.selectionCursor);
  event('selection:' + (receiver.toString() === object.toString() ? 'object' :
        'bad') + ':' + hex32(result));
  return result;
}, 'uint', ['pointer'], 'thiscall');

const candidateScore = new NativeCallback((receiver, index) => {
  const result = next(current.scores, globalThis.scoreCursor);
  event('candidate:' + (receiver.toString() === object.toString() ? 'object' :
        'bad') + ':' + hex2(index) + ':' +
        hex32(result));
  return result;
}, 'uint', ['pointer', 'uint8'], 'thiscall');

const prepareVisual = new NativeCallback(() => {
  event('prepare-visual');
}, 'void', ['pointer'], 'thiscall');
const prepareSequence = new NativeCallback(() => {
  event('prepare-sequence');
}, 'void', ['pointer'], 'thiscall');

for (const [target, callback] of [
  [0x45533d, selectAction],
  [0x420422, validateAction],
  [0x425349, refreshCandidates],
  [0x43b4b0, initializeVisual],
  [0x420efb, delayScore],
  [0x42128b, selectionScore],
  [0x4213a3, candidateScore],
  [0x4214bf, prepareVisual],
  [0x4224a8, prepareSequence],
]) {
  Interceptor.replace(address(target), callback);
  keepAlive.push(callback);
}

const initialize = new NativeFunction(
    address(0x423960), 'void', ['pointer'], 'thiscall');
keepAlive.push(initialize);

function hexBytes(offset, count) {
  let result = '';
  for (let index = 0; index < count; index++) {
    result += hex2(object.add(offset + index).readU8());
  }
  return result;
}

function hexWords(offset, count) {
  let result = '';
  for (let index = 0; index < count; index++) {
    result += hex32(object.add(offset + index * 4).readU32());
  }
  return result;
}

function state() {
  return 'state:c=' + hex2(object.add(0x0c).readU8()) +
      ';slots=' + hexBytes(0x0d, 0x74) +
      ';visuals=' + hexBytes(0x255, 0x74) +
      ';delay=' + hex32(object.add(0x2d0).readU32()) +
      ';selection=' + hex32(object.add(0x2d4).readU32()) +
      ';scores=' + hexWords(0x2d8, 0x1d) +
      ';completion=' + hex32(object.add(0x4ac).readU32());
}

function run(vector) {
  current = vector;
  globalThis.visualCursor = {i: 0};
  globalThis.delayCursor = {i: 0};
  globalThis.selectionCursor = {i: 0};
  globalThis.scoreCursor = {i: 0};
  trace = '';

  object.writeByteArray(new Array(0x4b0).fill(0xa5));
  object.add(0x00).writeU8(vector.action);
  object.add(0x01).writeU8(vector.source);
  object.add(0x0c).writeU8(vector.initialC);
  object.add(0x08).writeU32(vector.object8);
  object.add(0x2c9).writeU32(vector.sourceClass);
  object.add(0x4a8).writeU32(vector.actionResource);
  object.add(0x4ac).writeU32(vector.completion);
  object.add(0x2d0).writeU32(vector.oldDelay);
  object.add(0x2d4).writeU32(vector.oldSelection);
  for (let index = 0; index < 0x74; index++) {
    object.add(0x0d + index).writeU8(0xff);
    object.add(0x255 + index).writeU8(0xa5);
  }
  object.add(0x0d).writeU8(vector.initialD);
  vector.slots.forEach((value, index) => {
    if (index < 0x74) object.add(0x0d + index).writeU8(value);
  });
  vector.initialVisuals.forEach((value, index) => {
    if (index < 0x74) object.add(0x255 + index).writeU8(value);
  });
  for (let index = 0; index < 0x1d; index++) {
    object.add(0x2d8 + index * 4).writeU32(0xa5a5a5a5);
  }

  initialize(object);
  return 'name=' + vector.name + ' trace=' + trace + state();
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
