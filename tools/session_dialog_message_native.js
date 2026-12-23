const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let dialogRecord = null;
let events = '';
let indexReads = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeStdcallWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9,
            0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanupWords === 0) code.push(0xc3);
  else code.push(0xc2, cleanupWords * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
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
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function dialogName(pointer) {
  return pointer.equals(dialogRecord) ? 'dialog' : 'other';
}

const callDefWindowProc = new NativeCallback(
    (window, message, wparam, lparam) => {
      event('defproc:' + hex32(message) + ':' + hex32(wparam) + ':' +
            hex32(lparam));
      return u32(current.def_result);
    }, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const callDefaultWindowProc = new NativeCallback(
    (window, message, wparam, lparam) => {
      event('default:' + hex32(message) + ':' + hex32(wparam) + ':' +
            hex32(lparam));
      return u32(current.default_result);
    }, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const hitTest = new NativeCallback((dialog, x, y) => {
  event('hit:' + dialogName(dialog) + ':' + hex32(x) + ':' + hex32(y));
  return u32(current.hit_result) & 0xff;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');

const applySelection = new NativeCallback((dialog, selection) => {
  event('apply:' + dialogName(dialog) + ':' +
        hex32(u32(selection) & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const prepareSelection = new NativeCallback(dialog => {
  event('prepare:' + dialogName(dialog));
}, 'void', ['pointer'], 'mscdecl');

const readSelectedIndex = new NativeCallback(dialog => {
  event('read:' + dialogName(dialog));
  const result = indexReads++ === 0 ? current.first_index : current.second_index;
  return u32(result) & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const toggleSelection = new NativeCallback((dialog, selection) => {
  event('toggle:' + dialogName(dialog) + ':' +
        hex32(u32(selection) & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const finalizeSelection = new NativeCallback(dialog => {
  event('finalize:' + dialogName(dialog));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(callDefWindowProc, callDefaultWindowProc, hitTest,
               applySelection, prepareSelection, readSelectedIndex,
               toggleSelection, finalizeSelection);
muteAudio();
address(0x486378).writePointer(makeStdcallWrapper(callDefWindowProc, 4));
Interceptor.replace(address(0x47ef5f),
                    makeCdeclWrapper(callDefaultWindowProc, 4));
Interceptor.replace(address(0x45c614),
                    makeThiscallWrapper(hitTest, 2, 2));
Interceptor.replace(address(0x45cae9),
                    makeThiscallWrapper(applySelection, 1, 1));
Interceptor.replace(address(0x45c052),
                    makeThiscallWrapper(prepareSelection, 0, 0));
Interceptor.replace(address(0x45f7b0),
                    makeThiscallWrapper(readSelectedIndex, 0, 0));
Interceptor.replace(address(0x45d85d),
                    makeThiscallWrapper(toggleSelection, 1, 1));
Interceptor.replace(address(0x45d7af),
                    makeThiscallWrapper(finalizeSelection, 0, 0));
Interceptor.flush();

const dispatchMessage = new NativeFunction(
    address(0x45f427), 'uint',
    ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
keepAlive.push(dispatchMessage);

const rows = [];
for (const vector of vectors) {
  dialogRecord = Memory.alloc(0x120);
  dialogRecord.writeByteArray(
      new Array(0x120).fill(u32(vector.dialog_seed) & 0xff));
  current = vector;
  indexReads = 0;
  events = '';
  address(0x4b5e84).writePointer(
      u32(vector.dialog_present) === 0 ? ptr(0) : dialogRecord);
  const result = dispatchMessage(address(0x12345678),
                                 u32(vector.message), u32(vector.wparam),
                                 u32(vector.lparam));
  const dialog = u32(vector.dialog_present) === 0 ? 'none' :
      Array.from(new Uint8Array(dialogRecord.readByteArray(0x120)), byte =>
        byte.toString(16).padStart(2, '0')).join('');
  rows.push('name=' + vector.name + ' dialog=' + dialog + ' result=' +
            hex32(result) + ' events=' + events);
}

send({done: true, rows});
