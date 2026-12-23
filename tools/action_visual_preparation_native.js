const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let state = null;
let record = null;
let trace = '';

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex(value, width = 8) {
  return u32(value).toString(16).padStart(width, '0');
}
function event(value) { trace += value + ';'; }
function same(pointer, expected) {
  return pointer !== null && !pointer.isNull() && u32(pointer) === expected;
}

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

muteAudio();
send({stage: 'audio-muted'});

const prepareCallback = new NativeCallback(receiver => {
  event('prepare-attack=' + (same(receiver, u32(state)) ? '1' : '0'));
}, 'void', ['pointer'], 'mscdecl');
const recordCallback = new NativeCallback(receiver => {
  event('record=' + hex(receiver));
  return record.add(6);
}, 'pointer', ['pointer'], 'mscdecl');
const copyCallback = new NativeCallback((destination, source) => {
  event('copy=' + (same(destination, u32(state) + 0x2cb) ? '1' : '0') + ':' +
        (same(source, u32(record) + 6) ? '1' : '0'));
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const widthCallback = new NativeCallback(receiver => {
  event('width');
  return current.width | 0;
}, 'int', ['pointer'], 'mscdecl');
const heightCallback = new NativeCallback(receiver => {
  event('height');
  return current.height | 0;
}, 'int', ['pointer'], 'mscdecl');
const originCallback = new NativeCallback((receiver, x, y) => {
  event('origin=' + (same(receiver, 0x004b4250) ? '1' : '0') + ':' +
        hex(x & 0xff, 2) + ':' + hex(y & 0xff, 2));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const tileCallback = new NativeCallback(packed => {
  event('tile=' + hex(packed & 0xffff, 4));
  return (BigInt(current.originHigh >>> 0) << 32n) |
      BigInt(current.originLow >>> 0);
}, 'uint64', ['uint'], 'mscdecl');
const eventCallback = new NativeCallback((x, y) => {
  event('event=' + hex(x) + ':' + hex(y));
}, 'void', ['int', 'int'], 'mscdecl');
const sequenceCallback = new NativeCallback(receiver => {
  event('sequence=' + (same(receiver, u32(state)) ? '1' : '0'));
}, 'void', ['pointer'], 'mscdecl');
const lookupCallback = new NativeCallback((receiver, offset, first, count) => {
  event('lookup=' + (same(receiver, 0x004ae4c8) ? '1' : '0') + ':' +
        hex(offset) + ':' + hex(first) + ':' + hex(count));
  return current.lookupOutput >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const loadCallback = new NativeCallback(
    (receiver, path, index, output, limit) => {
      event('load=' + (same(receiver, 0x004917b0) ? '1' : '0') + ':' +
            (path.readUtf8String() === 'MEFF.E5' ? 'MEFF' : 'bad') + ':' +
            hex(index & 0xff, 2) + ':' + hex(output) + ':' + hex(limit));
      return 1;
    }, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const appendCallback = new NativeCallback((receiver, count, ids) => {
  const list = [];
  for (let index = 0; index < count; index += 1) {
    const id = ids.add(index).readU8();
    if (id === 0xff) break;
    list.push(hex(id, 2));
  }
  event('append=' + (same(receiver, 0x004917b0) ? '1' : '0') + ':' +
        hex(count, 2) + ':' + list.join(','));
  return current.appendResult & 0xff;
}, 'uint8', ['pointer', 'uint', 'pointer'], 'mscdecl');
const presentSceneCallback = new NativeCallback(
    (receiver, target, finalize) => {
      event('present=' + (same(receiver, 0x004917b0) ? '1' : '0') + ':' +
            (same(target, u32(state)) ? '1' : '0') + ':' + hex(finalize));
    }, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const destroySceneCallback = new NativeCallback(receiver => {
  event('destroy=' + (same(receiver, 0x004917b0) ? '1' : '0'));
}, 'void', ['pointer'], 'mscdecl');
const retainCallback = new NativeCallback(() => { event('retain'); },
                                          'void', [], 'mscdecl');
const refreshCallback = new NativeCallback(receiver => {
  event('refresh=' + hex(u32(receiver) - 0x004b2c50));
}, 'void', ['pointer'], 'mscdecl');
const deadlineCallback = new NativeCallback((receiver, amount) => {
  event('deadline=' + (same(receiver, 0x004b1b18) ? '1' : '0') + ':' +
        hex(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitCallback = new NativeCallback(() => { event('wait'); },
                                        'void', [], 'mscdecl');
const releaseCallback = new NativeCallback(() => { event('release'); },
                                           'void', [], 'mscdecl');
keepAlive.push(prepareCallback, recordCallback, copyCallback, widthCallback,
               heightCallback, originCallback, tileCallback, eventCallback,
               sequenceCallback, lookupCallback, loadCallback, appendCallback,
               presentSceneCallback, destroySceneCallback, retainCallback,
               refreshCallback, deadlineCallback, waitCallback, releaseCallback);

installThiscall(0x4218d6, prepareCallback, 0, 0);
installThiscall(0x403360, recordCallback, 0, 0);
installThiscall(0x4065a0, copyCallback, 1, 1);
installThiscall(0x455e44, widthCallback, 0, 0);
installThiscall(0x455e6b, heightCallback, 0, 0);
installThiscall(0x45503f, originCallback, 2, 2);
installCdecl(0x44fa7e, tileCallback, 1, 1);
installCdecl(0x421879, eventCallback, 2, 0);
installThiscall(0x421ce5, sequenceCallback, 0, 0);
installThiscall(0x47fa40, lookupCallback, 3, 3);
installThiscall(0x4014f8, loadCallback, 4, 4);
installThiscall(0x401c88, appendCallback, 2, 2);
installThiscall(0x401e5c, presentSceneCallback, 2, 2);
installThiscall(0x4016ab, destroySceneCallback, 0, 0);
installCdecl(0x41e5db, retainCallback, 0, 0);
installThiscall(0x43fcc9, refreshCallback, 0, 0);
installThiscall(0x403340, deadlineCallback, 1, 1);
installCdecl(0x42c4e0, waitCallback, 0, 0);
installCdecl(0x41e5f6, releaseCallback, 0, 0);
Interceptor.flush();
send({stage: 'hooks-installed'});

function makeThiscallInvoker(target) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7).writePointer(target);
  keepAlive.push(stub);
  return stub;
}

const invoke = new NativeFunction(
    makeThiscallInvoker(address(0x4214bf)), 'void', ['pointer'], 'mscdecl');
keepAlive.push(invoke);

function run(vector) {
  current = vector;
  trace = '';
  state = Memory.alloc(0x4b4);
  state.writeByteArray(new Uint8Array(0x4b4));
  record = Memory.alloc(0x24);
  record.writeByteArray(new Uint8Array(0x24));
  record.add(6).writeU8(vector.recordX & 0xff);
  record.add(7).writeU8(vector.recordY & 0xff);

  state.writeU8(vector.action & 0xff);
  state.add(1).writeU8(vector.sourceRecord & 0xff);
  for (let index = 0; index < 0x74; index += 1)
    state.add(0xd + index).writeU8(0xff);
  for (let index = 0; index < vector.relatedCount; index += 1)
    state.add(0xd + index).writeU8((index + 1) & 0xff);
  state.add(0x84).writeU32(0x11223344);
  state.add(0x254).writeU8(0xa5);
  state.add(0x2cb).writeU8(vector.coordinateX & 0xff);
  state.add(0x2cc).writeU8(vector.coordinateY & 0xff);
  state.add(0x4b0).writeU32(vector.presentationPosition);
  send({progress: vector.name});
  invoke(state);
  trace += 'state=' + hex(state.add(0x2cb).readU8(), 2) + ':' +
      hex(state.add(0x2cc).readU8(), 2) + ':' +
      hex(state.add(0x4b0).readU32()) + ':' +
      hex(state.add(0x84).readU32()) + ':' +
      hex(state.add(0x254).readU8(), 2);
  return 'name=' + vector.name + ' trace=' + trace;
}

try { send({done: true, rows: vectors.map(run)}); }
catch (error) { send({error: String(error) + '\n' + error.stack + '\n' + trace}); }
