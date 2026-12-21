const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function textHex(pointer) {
  if (pointer.isNull()) return 'null';
  let result = '';
  for (let index = 0; index < 64; index++) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function hashBytes(bytes) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; index++) {
    hash = Math.imul((hash ^ bytes[index]) >>> 0, 16777619) >>> 0;
  }
  return hash;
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
function makeFastcallThree(rva) {
  const code = [0x55, 0x89, 0xE5,
                0xFF, 0x75, 0x14,
                0xFF, 0x75, 0x10,
                0xFF, 0x75, 0x0C,
                0x8B, 0x4D, 0x08,
                0xE8, 0, 0, 0, 0,
                0x5D, 0xC3];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(16).writeS32(target.sub(trampoline.add(20)).toInt32());
  keepAlive.push(trampoline);
  return new NativeFunction(trampoline, 'void',
                            ['pointer', 'uint32', 'pointer', 'int']);
}

function makeFastcall0(rva) {
  const code = [0x55, 0x89, 0xE5, 0x51, 0x8B, 0x4D, 0x08,
                0xE8, 0, 0, 0, 0, 0x59, 0xC9, 0xC3];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(8).writeS32(target.sub(trampoline.add(12)).toInt32());
  keepAlive.push(trampoline);
  return new NativeFunction(trampoline, 'void', ['pointer']);
}

function makeFastcallOne(rva) {
  const code = [0x55, 0x89, 0xE5, 0x8B, 0x4D, 0x08, 0xFF, 0x75, 0x0C,
                0xE8, 0, 0, 0, 0, 0x5D, 0xC3];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(10).writeS32(target.sub(trampoline.add(14)).toInt32());
  keepAlive.push(trampoline);
  return new NativeFunction(trampoline, 'void', ['pointer', 'pointer']);
}

const width = new NativeCallback(() => current.camera_width >>> 0,
                                 'uint', ['pointer'], 'mscdecl');
const height = new NativeCallback(() => current.camera_height >>> 0,
                                  'uint', ['pointer'], 'mscdecl');
const initializeCheckerboard = new NativeCallback((camera, value) => {
  camera.add(0x6D).writeU8(value & 0xFF);
  trace += 'checkerboard=' + hex32(value) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const pumpMessages = new NativeCallback(() => {
  trace += 'pump;';
}, 'void', [], 'mscdecl');
const refreshRegion = new NativeCallback((camera, x, y, widthValue, heightValue) => {
  trace += 'refresh=' + hex32(x & 0xFF) + ':' + hex32(y & 0xFF) + ':' +
      hex32(widthValue & 0xFF) + ':' + hex32(heightValue & 0xFF) + ';';
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const forwardTiming = new NativeCallback((object, value) => {
  trace += 'forward=' + hex32(object) + ':' + hex32(value) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const getClientRectangle = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(current.left);
  rectangle.add(4).writeS32(current.top);
  rectangle.add(8).writeS32(current.right);
  rectangle.add(12).writeS32(current.bottom);
  trace += 'client=' + hex32(window) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const retainFrame = new NativeCallback(() => {
  trace += 'retain;';
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  trace += 'release;';
}, 'void', [], 'mscdecl');
const offsetText = new NativeCallback(
    (left, top, right, bottom, widthValue, offset, mode, text, flag) => {
  trace += 'offset=' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
      ':' + hex32(bottom) + ':' + hex32(widthValue) + ':' + hex32(offset) +
      ':' + hex32(mode) + ':' + textHex(text) + ':' + hex32(flag) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint', 'uint', 'pointer',
            'uint'], 'mscdecl');
const configureSurface = new NativeCallback((state, color, tail) => {
  trace += 'configure=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawText = new NativeCallback(
    (rectangle, halfWidth, heightValue, text, center, topLeft, length) => {
  trace += 'draw=' + hex32(rectangle.readS32()) + ':' +
      hex32(rectangle.add(4).readS32()) + ':' +
      hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32()) + ':' + hex32(halfWidth) + ':' +
      hex32(heightValue) + ':' + textHex(text) + ':' + hex32(center) + ':' +
      hex32(topLeft) + ':' + hex32(length) + ';';
}, 'void', ['pointer', 'int', 'int', 'pointer', 'uint', 'uint', 'uint'],
   'mscdecl');
const setDeadline = new NativeCallback((object, amount) => {
  trace += 'deadline=' + hex32(amount) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitForDeadline = new NativeCallback(() => {
  trace += 'wait;';
}, 'void', [], 'mscdecl');
const formatReward = new NativeCallback((output, format, value) => {
  if (format.equals(address(0x48E1E0))) {
    const prefix = [0xCF, 0xDE, 0xD6, 0xC6, 0xBB, 0xD8, 0xBA, 0xCF,
                    0xCA, 0xFD];
    output.writeByteArray(prefix);
    const rendered = (value >>> 0).toString(10);
    let cursor = prefix.length;
    for (let index = 0; index < 3 - rendered.length; index++) {
      output.add(cursor++).writeU8(0x20);
    }
    output.add(cursor).writeUtf8String(rendered);
    output.add(cursor + rendered.length).writeU8(0);
    trace += 'format=' + textHex(format) + ':' + hex32(value) + ';';
    return cursor + rendered.length;
  }
  const bytes = [0xB3, 0xEA, 0xBD, 0xF0, 0x20, 0x20, 0x20];
  output.writeByteArray(bytes);
  let cursor = 7;
  const rendered = (value >>> 0).toString(10);
  for (let index = 0; index < 5 - rendered.length; index++) {
    output.add(cursor++).writeU8(0x20);
  }
  output.add(cursor).writeUtf8String(rendered);
  output.add(cursor + rendered.length).writeU8(0);
  trace += 'format=' + textHex(format) + ':' + hex32(value) + ';';
  return rendered.length;
}, 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const restoreCamera = new NativeCallback(camera => {
  camera.add(0x6D).writeU8(0xFF);
  trace += 'camera=ff;';
}, 'void', ['pointer'], 'mscdecl');
const refreshMap = new NativeCallback(() => {
  trace += 'refresh-map;';
}, 'void', [], 'mscdecl');
const renderItemCard = new NativeCallback(
    (receiver, rectangle, widthValue, slots) => {
  trace += 'item=' + hex32(receiver) + ':' +
      hex32(rectangle.readS32()) + ':' + hex32(rectangle.add(4).readS32()) +
      ':' + hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32()) + ':' + hex32(widthValue) + ':' +
      hex32(slots.readU8()) + ':' + hex32(slots.add(1).readU8()) + ':' +
      hex32(slots.add(2).readU8()) + ';';
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const delay = new NativeCallback(amount => {
  trace += 'delay=' + hex32(amount) + ';';
}, 'void', ['int'], 'mscdecl');

keepAlive.push(width, height, initializeCheckerboard, pumpMessages,
               refreshRegion, forwardTiming, getClientRectangle, retainFrame,
               releaseFrame, offsetText, configureSurface, drawText,
               setDeadline, waitForDeadline, formatReward, restoreCamera,
               refreshMap, renderItemCard, delay);
Interceptor.replace(address(0x455E44),
                    makeThiscallCallbackWrapper(width, 0));
Interceptor.replace(address(0x455E6B),
                    makeThiscallCallbackWrapper(height, 0));
Interceptor.replace(address(0x451CEA),
                    makeThiscallCallbackWrapper(initializeCheckerboard, 1));
Interceptor.replace(address(0x47EAC4),
                    makeCdeclCallbackWrapper(pumpMessages, 0));
Interceptor.replace(address(0x453B48),
                    makeThiscallCallbackWrapper(refreshRegion, 4));
Interceptor.replace(address(0x4745FE),
                    makeThiscallCallbackWrapper(forwardTiming, 1));
Interceptor.replace(address(0x41E5DB),
                    makeCdeclCallbackWrapper(retainFrame, 0));
Interceptor.replace(address(0x41ECF8),
                    makeCdeclCallbackWrapper(offsetText, 9));
Interceptor.replace(address(0x47D239),
                    makeCdeclCallbackWrapper(configureSurface, 3));
Interceptor.replace(address(0x41E9B4),
                    makeCdeclCallbackWrapper(drawText, 7));
Interceptor.replace(address(0x41E5F6),
                    makeCdeclCallbackWrapper(releaseFrame, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));
Interceptor.replace(address(0x42C4E0),
                    makeCdeclCallbackWrapper(waitForDeadline, 0));
Interceptor.replace(address(0x451DAB),
                    makeThiscallCallbackWrapper(restoreCamera, 0));
Interceptor.replace(address(0x453B13),
                    makeThiscallCallbackWrapper(refreshMap, 0));
Interceptor.replace(address(0x44B046),
                    makeThiscallCallbackWrapper(renderItemCard, 3));
Interceptor.replace(address(0x42C646),
                    makeCdeclCallbackWrapper(delay, 1));
const clientSlot = moduleBase.add(iat.GetClientRect);
const formatSlot = moduleBase.add(iat.wsprintfA);
Memory.protect(clientSlot, Process.pointerSize, 'rw-');
Memory.protect(formatSlot, Process.pointerSize, 'rw-');
clientSlot.writePointer(getClientRectangle);
formatSlot.writePointer(formatReward);

const renderCampaign = makeFastcallThree(0x44B5A8);
const renderBattleBegin = makeFastcall0(0x44BAC2);
const renderVictory = makeFastcallOne(0x44BD27);
const camera = address(0x4B4250);

function snapshot(vector) {
  current = vector;
  trace = '';
  camera.writeByteArray(new Uint8Array(0x1B90));
  camera.add(0x14).writeU32(vector.camera_width >>> 0);
  camera.add(0x18).writeU32(vector.camera_height >>> 0);
  address(0x4B6A68).writeU32(0x60000000);
  const slots = Memory.alloc(3);
  slots.writeByteArray(vector.slots);
  renderCampaign(ptr('0x71000000'), vector.reward >>> 0, slots,
                 vector.alternate_path);
  const cameraBytes = new Uint8Array(camera.readByteArray(0x54));
  const slotBytes = new Uint8Array(slots.readByteArray(3));
  return 'name=' + vector.name + ' trace=' + trace +
      ' camera=' + hex32(hashBytes(cameraBytes)) + ':' +
      hex32(camera.add(0x6D).readU8()) +
      ' slots=' + hex32(hashBytes(slotBytes));
}

function beginSnapshot(vector) {
  current = vector;
  trace = '';
  camera.writeByteArray(new Uint8Array(0x1B90));
  camera.add(0x14).writeU32(vector.camera_width >>> 0);
  camera.add(0x18).writeU32(vector.camera_height >>> 0);
  address(0x4B6A68).writeU32(0x60000000);
  renderBattleBegin(ptr('0x71000000'));
  const cameraBytes = new Uint8Array(camera.readByteArray(0x54));
  return 'name=' + vector.name + ' trace=' + trace +
      ' camera=' + hex32(hashBytes(cameraBytes)) + ':' +
      hex32(camera.add(0x6D).readU8());
}

function victorySnapshot(vector) {
  current = vector;
  trace = '';
  camera.writeByteArray(new Uint8Array(0x1B90));
  camera.add(0x14).writeU32(vector.camera_width >>> 0);
  camera.add(0x18).writeU32(vector.camera_height >>> 0);
  address(0x4B6A68).writeU32(0x60000000);
  const receiver = Memory.alloc(8);
  receiver.writeByteArray(new Uint8Array(8));
  receiver.add(3).writeU8(vector.turn_limit & 0xFF);
  const condition = Memory.alloc(vector.condition.length + 1);
  condition.writeByteArray(new Uint8Array(vector.condition));
  condition.add(vector.condition.length).writeU8(0);
  renderVictory(receiver, condition);
  const cameraBytes = new Uint8Array(camera.readByteArray(0x54));
  const receiverBytes = new Uint8Array(receiver.readByteArray(8));
  return 'name=' + vector.name + ' trace=' + trace +
      ' camera=' + hex32(hashBytes(cameraBytes)) + ':' +
      hex32(camera.add(0x6D).readU8()) +
      ' receiver=' + hex32(hashBytes(receiverBytes));
}

try {
  const rows = [];
  for (const vector of vectors) {
    rows.push(snapshot(vector));
    rows.push(beginSnapshot(vector));
    rows.push(victorySnapshot(vector));
  }
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
