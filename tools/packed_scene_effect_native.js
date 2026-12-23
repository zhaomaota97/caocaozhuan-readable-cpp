const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let command = null;
let selectorIndex = 0;
let events = '';

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex(value, width = 8) {
  return u32(value).toString(16).padStart(width, '0');
}
function event(value) { events += value + ';'; }

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function wrapper(callback, stackCount, cleanup, includeEcx) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  if (includeEcx) code.push(0x51);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + (includeEcx ? 1 : 0)) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3);
  else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + (includeEcx ? 2 : 1)).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function installThiscall(value, callback, stackCount, cleanup) {
  Interceptor.replace(address(value), wrapper(callback, stackCount, cleanup, true));
}

function installCdecl(value, callback, stackCount, cleanup) {
  Interceptor.replace(address(value), wrapper(callback, stackCount, cleanup, false));
}

function same(pointer, expected) {
  return pointer !== null && !pointer.isNull() && u32(pointer) === expected;
}

muteAudio();
send({stage: 'audio-muted'});

const selectCallback = new NativeCallback((object, selector) => {
  const value = current.selectors[selectorIndex++];
  event('select=' + (same(object, u32(command)) ? '1' : '0') + ':' +
        hex(selector) + ':' + hex(value));
  return value >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const originCallback = new NativeCallback((camera, x, y) => {
  event('origin=' + (same(camera, 0x004b4250) ? '1' : '0') + ':' +
        hex(x & 0xff, 2) + ':' + hex(y & 0xff, 2));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const tileCallback = new NativeCallback(packed => {
  event('tile=' + hex(packed, 4));
  return (BigInt(current.originHigh >>> 0) << 32n) |
      BigInt(current.originLow >>> 0);
}, 'uint64', ['uint'], 'mscdecl');
const presentCallback = new NativeCallback((x, y) => {
  event('present=1:' + hex(x) + ':' + hex(y));
}, 'void', ['int', 'int'], 'mscdecl');
const eventCallback = new NativeCallback((receiver, request) => {
  event('event=' + (same(receiver, 0x00497af8) ? '1' : '0') + ':' +
        hex(request));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const widthCallback = new NativeCallback(camera => {
  event('width=' + (same(camera, 0x004b4250) ? '1' : '0') + ':' +
        hex(current.mapWidth));
  return current.mapWidth >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const heightCallback = new NativeCallback(camera => {
  event('height=' + (same(camera, 0x004b4250) ? '1' : '0') + ':' +
        hex(current.mapHeight));
  return current.mapHeight >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const lookupCallback = new NativeCallback((container, offset, first, count) => {
  event('lookup');
  return 0x12345678;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const loadCallback = new NativeCallback((scene, path, index, output, limit) => {
  event('load=' + (same(scene, 0x004917b0) ? '1' : '0') + ':' +
        (path.readUtf8String() === 'MEFF.E5' ? 'MEFF' : 'bad') + ':' +
        hex(index & 0xff) + ':' + hex(output) + ':' + hex(limit));
  return 0x345;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const appendCallback = new NativeCallback((scene, count, positions) => {
  const x = positions.readS32();
  const y = positions.add(4).readS32();
  event('append=' + (same(scene, 0x004917b0) ? '1' : '0') + ':' +
        hex(x) + ':' + hex(y));
  return current.appendResult & 0xff;
}, 'uint8', ['pointer', 'uint8', 'pointer'], 'mscdecl');
const renderCallback = new NativeCallback((scene, context) => {
  event('render=' + (same(scene, 0x004917b0) ? '1' : '0'));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const resetCallback = new NativeCallback(scene => {
  event('reset=' + (same(scene, 0x004917b0) ? '1' : '0'));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(selectCallback, originCallback, tileCallback,
               widthCallback, heightCallback, presentCallback, eventCallback, lookupCallback,
               loadCallback, appendCallback, renderCallback, resetCallback);
send({stage: 'callbacks-created'});
installThiscall(0x4183f7, selectCallback, 1, 1);
send({stage: 'select-installed'});
installThiscall(0x45503f, originCallback, 2, 2);
send({stage: 'origin-installed'});
installCdecl(0x44fa7e, tileCallback, 1, 0);
send({stage: 'tile-installed'});
installThiscall(0x455e44, widthCallback, 0, 0);
send({stage: 'width-installed'});
installThiscall(0x455e6b, heightCallback, 0, 0);
send({stage: 'height-installed'});
installCdecl(0x421879, presentCallback, 2, 0);
send({stage: 'present-installed'});
installThiscall(0x4217ff, eventCallback, 1, 1);
send({stage: 'event-installed'});
installThiscall(0x47fa40, lookupCallback, 3, 3);
send({stage: 'lookup-installed'});
installThiscall(0x4014f8, loadCallback, 4, 4);
send({stage: 'load-installed'});
installThiscall(0x4019a4, appendCallback, 2, 2);
send({stage: 'append-installed'});
installThiscall(0x401e5c, renderCallback, 1, 1);
send({stage: 'render-installed'});
installThiscall(0x4016ab, resetCallback, 0, 0);
send({stage: 'hooks-created'});
Interceptor.flush();
send({stage: 'hooks-installed'});

const target = new NativeFunction(address(0x41405b), 'uint', ['pointer']);
keepAlive.push(target);
function snapshot(vector) {
  current = vector;
  selectorIndex = 0;
  events = '';
  command = Memory.alloc(4);
  command.writeU32(0xa5a5a5a5);
  send({progress: vector.name});
  const result = target(command);
  return 'name=' + vector.name + ' result=' + hex(result) + ' events=' + events;
}
try { send({done: true, rows: vectors.map(snapshot)}); }
catch (error) { send({error: String(error) + '\n' + error.stack}); }
