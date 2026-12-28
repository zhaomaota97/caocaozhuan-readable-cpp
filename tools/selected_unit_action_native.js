const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const markerRecordBase = moduleBase.add(0x4af4c0 - 0x400000);
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function hex2(value) { return (u32(value) & 0xff).toString(16).padStart(2, '0'); }
function hex8(value) { return u32(value).toString(16).padStart(8, '0'); }
function hexPointer(pointer) {
  return pointer.toString().replace(/^0x/, '').padStart(8, '0').slice(-8);
}
function event(text) { events += text + ';'; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, 'rw-');
      table.add(index * 4).writePointer(replacement);
    }
  }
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

muteNativeAudioImports();

const refreshMapStateCallback = new NativeCallback(_ecx => {
  event('refresh-map-state');
}, 'void', ['pointer'], 'mscdecl');
const visibleCallback = new NativeCallback(_window => {
  event('visible:' + hex2(current.visible));
  return current.visible & 0xff;
}, 'int', ['pointer'], 'stdcall');
const actionIndexCallback = new NativeCallback(_ecx => {
  event('action-index:' + hex8(current.actionIndex));
  return current.actionIndex;
}, 'uint', ['pointer'], 'mscdecl');
const selectIdentityCallback = new NativeCallback(identity => {
  event('select-identity:' + hex8(identity));
}, 'void', ['uint'], 'mscdecl');
const targetCallback = new NativeCallback(_ecx => {
  event('target:' + hex8(current.targetResult));
  return current.targetResult;
}, 'uint', ['pointer'], 'mscdecl');
const storeIdentityCallback = new NativeCallback((_ecx, value) => {
  event('store-identity:' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const initializeMapCallback = new NativeCallback(_ecx => {
  event('initialize-map');
}, 'void', ['pointer'], 'mscdecl');
const initializeUiCallback = new NativeCallback((_ecx, x, y) => {
  event('initialize-ui:' + hex2(x) + hex2(y));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const classCallback = new NativeCallback(record => {
  const source = record.equals(current.source);
  const value = source ? current.actionClass : 0x21;
  event('class:' + (source ? 'source' : 'occupant') + ':' + hex2(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const variantCallback = new NativeCallback(_ecx => {
  event('variant:' + hex2(current.variant));
  return current.variant & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const rangeCallback = new NativeCallback((unitIndex, mode, flags) => {
  event('range:' + hex2(unitIndex) + ':' + hex2(mode) + ':' + hex2(flags) +
        ':' + hex2(current.rangeCheck));
  return current.rangeCheck & 0xff;
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');
const setValueCallback = new NativeCallback((object, value) => {
  event('set:' + hexPointer(object) + ':' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const actionAvailableCallback = new NativeCallback((object, value) => {
  event('action-available:' + hexPointer(object) + ':' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const loyaltyReadyCallback = new NativeCallback((object, value) => {
  event('loyalty-ready:' + hexPointer(object) + ':' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const commandReadyCallback = new NativeCallback((object, value) => {
  event('command-ready:' + hexPointer(object) + ':' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const markerPresentCallback = new NativeCallback((_ecx, marker) => {
  event('marker-present:' + hex2(marker) + ':' + hex2(current.markerPresent));
  return current.markerPresent & 0xff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const copyCallback = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy:' + hex2(destination.readU8()) + hex2(destination.add(1).readU8()));
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const neighborCallback = new NativeCallback((_coordinates, direction) => {
  current.neighbor = Memory.alloc(2);
  current.neighbor.writeU8(current.neighborX);
  current.neighbor.add(1).writeU8(current.neighborY);
  event('neighbor:' + hex2(current.neighborX) + hex2(current.neighborY) + ':' +
        hex2(direction));
  return current.neighbor;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const occupantCallback = new NativeCallback(coordinates => {
  event('occupant:' + hex2(coordinates.readU8()) +
        hex2(coordinates.add(1).readU8()) + ':' + hex2(current.occupant));
  return current.occupant & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const markerValueCallback = new NativeCallback((record, classIndex) => {
  const markerIndex = u32(record.sub(markerRecordBase).toInt32() / 0x46);
  const value = markerIndex === current.markerIndex ? current.markerValue : 0;
  event('marker:' + hex8(markerIndex) + ':' + hex2(classIndex) + ':' + hex2(value));
  return value & 0xff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const actionLimitCallback = new NativeCallback(_ecx => {
  event('limit:' + hex8(current.actionIndex) + ':' + hex2(current.actionLimit));
  return current.actionLimit & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const loyaltyCallback = new NativeCallback(_ecx => {
  event('loyalty:' + hex2(current.loyalty));
  return current.loyalty & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const maskCallback = new NativeCallback((source, mask) => {
  const byte = source.add(0x0d).readU8();
  const value = ((byte & (mask & 0xff)) === (mask & 0xff)) ? 1 : 0;
  event('mask:' + hex2(mask) + ':' + hex2(byte) + ':' + hex8(value));
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const inputCallback = new NativeCallback(() => {
  const value = current.inputIndex < current.inputs.length
      ? current.inputs[current.inputIndex++] : 0xff;
  event('input:' + hex2(value));
  return value & 0xff;
}, 'uint', [], 'mscdecl');
const postCallback = new NativeCallback((_window, message, _wparam, _lparam) => {
  event('post:' + hex8(message));
  return 0;
}, 'int', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');
const specialCallback = new NativeCallback(_ecx => { event('special'); },
                                            'void', ['pointer'], 'mscdecl');
const fieldCallback = new NativeCallback(_ecx => { event('field'); },
                                          'void', ['pointer'], 'mscdecl');
const textCallback = new NativeCallback(_ecx => { event('text'); },
                                         'void', ['pointer'], 'mscdecl');
const completeCallback = new NativeCallback((unit, bits) => {
  unit.add(0x0d).writeU8(unit.add(0x0d).readU8() | (bits & 0xff));
  event('complete:' + hex2(bits));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const clearCallback = new NativeCallback((unit, bits) => {
  unit.add(0x0d).writeU8(unit.add(0x0d).readU8() & ~(bits & 0xff));
  event('clear:' + hex2(bits));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const dispatchCallback = new NativeCallback((_ecx, coordinates, first, second) => {
  event('dispatch:' + hex2(coordinates.readU8()) +
        hex2(coordinates.add(1).readU8()) + ':' + hex8(first) + ':' + hex8(second));
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const imageCallback = new NativeCallback((_ecx, value) => {
  event('image:' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const actionMapCallback = new NativeCallback(_ecx => { event('action-map'); },
                                              'void', ['pointer'], 'mscdecl');

Interceptor.replace(address(0x453e32),
                    makeThiscallCallbackWrapper(refreshMapStateCallback, 0));
address(0x4862c8).writePointer(visibleCallback);
Interceptor.replace(address(0x45f670),
                    makeThiscallCallbackWrapper(actionIndexCallback, 0));
Interceptor.replace(address(0x479795),
                    makeCdeclCallbackWrapper(selectIdentityCallback, 1));
Interceptor.replace(address(0x43d538),
                    makeThiscallCallbackWrapper(targetCallback, 0));
Interceptor.replace(address(0x45f650),
                    makeThiscallCallbackWrapper(storeIdentityCallback, 1));
Interceptor.replace(address(0x44a88a),
                    makeThiscallCallbackWrapper(initializeMapCallback, 0));
Interceptor.replace(address(0x45bba0),
                    makeThiscallCallbackWrapper(initializeUiCallback, 2));
Interceptor.replace(address(0x41df70),
                    makeThiscallCallbackWrapper(classCallback, 0));
Interceptor.replace(address(0x43f8be),
                    makeThiscallCallbackWrapper(variantCallback, 0));
Interceptor.replace(address(0x43e273),
                    makeCdeclCallbackWrapper(rangeCallback, 3));
Interceptor.replace(address(0x43e440),
                    makeThiscallCallbackWrapper(setValueCallback, 1));
Interceptor.replace(address(0x407a09),
                    makeThiscallCallbackWrapper(markerPresentCallback, 1));
Interceptor.replace(address(0x4065a0),
                    makeThiscallCallbackWrapper(copyCallback, 1));
Interceptor.replace(address(0x4359f5),
                    makeCdeclCallbackWrapper(neighborCallback, 2));
Interceptor.replace(address(0x435884),
                    makeCdeclCallbackWrapper(occupantCallback, 1));
Interceptor.replace(address(0x409580),
                    makeThiscallCallbackWrapper(markerValueCallback, 1));
Interceptor.replace(address(0x4065d0),
                    makeThiscallCallbackWrapper(actionLimitCallback, 0));
Interceptor.replace(address(0x435110),
                    makeThiscallCallbackWrapper(actionAvailableCallback, 1));
Interceptor.replace(address(0x40d9ee),
                    makeThiscallCallbackWrapper(loyaltyCallback, 0));
Interceptor.replace(address(0x43e460),
                    makeThiscallCallbackWrapper(loyaltyReadyCallback, 1));
Interceptor.replace(address(0x435130),
                    makeThiscallCallbackWrapper(commandReadyCallback, 1));
Interceptor.replace(address(0x425af0),
                    makeThiscallCallbackWrapper(maskCallback, 1));
Interceptor.replace(address(0x45e69a),
                    makeCdeclCallbackWrapper(inputCallback, 0));
address(0x4862f4).writePointer(postCallback);
Interceptor.replace(address(0x43dada),
                    makeThiscallCallbackWrapper(specialCallback, 0));
Interceptor.replace(address(0x43dc21),
                    makeThiscallCallbackWrapper(fieldCallback, 0));
Interceptor.replace(address(0x43dcdc),
                    makeThiscallCallbackWrapper(textCallback, 0));
Interceptor.replace(address(0x442718),
                    makeThiscallCallbackWrapper(completeCallback, 1));
Interceptor.replace(address(0x406690),
                    makeThiscallCallbackWrapper(clearCallback, 1));
Interceptor.replace(address(0x4350c0),
                    makeThiscallCallbackWrapper(dispatchCallback, 3));
Interceptor.replace(address(0x43fd34),
                    makeThiscallCallbackWrapper(imageCallback, 1));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallCallbackWrapper(actionMapCallback, 0));

const callAction = new NativeFunction(
    address(0x43dde3), 'uint', ['pointer'], 'thiscall');
keepAlive.push(callAction);
Interceptor.flush();

function snapshot(vector) {
  const source = Memory.alloc(0x24);
  source.writeByteArray(new Array(0x24).fill(0));
  source.writeU32(vector.actionIndex);
  source.add(4).writeU8(3);
  source.add(6).writeByteArray([vector.sourceX & 0xff, vector.sourceY & 0xff]);
  source.add(0x0d).writeU8(vector.sourceFlags & 0xff);
  source.add(0x0f).writeU8(vector.sourceFacing & 0xff);
  current = Object.assign({}, vector, {
    source: source,
    neighbor: Memory.alloc(2),
    inputIndex: 0,
  });
  events = '';
  try {
    const result = callAction(source);
    return 'name=' + vector.name + ' result=' + hex8(result) + ' coords=' +
        hex2(source.add(6).readU8()) + hex2(source.add(7).readU8()) +
        ' facing=' + hex2(source.add(0x0f).readU8()) + ' flags=' +
        hex2(source.add(0x0d).readU8()) + ' events=' + events;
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
