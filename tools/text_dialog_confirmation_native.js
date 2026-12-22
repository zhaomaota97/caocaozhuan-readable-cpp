const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let currentObject = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }
function label(object) {
  return currentObject !== null && object.equals(currentObject)
      ? hex32(0x53000000) : hex32(object.toUInt32());
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

const gate = new NativeCallback((object, value) => {
  event('gate:object=' + label(object) + ':value=' +
        hex32(value));
  return current.gate_result >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const sound = new NativeCallback(object => {
  event('sound:object=' + label(object));
}, 'void', ['pointer'], 'mscdecl');

const confirmZero = new NativeCallback((object, value) => {
  event('confirm-zero:object=' + label(object) + ':value=' +
        hex32(value));
  return current.zero_result >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const confirmNonzero = new NativeCallback((object, value) => {
  event('confirm-nonzero:object=' + label(object) + ':value=' +
        hex32(value));
  return current.nonzero_result >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const endDialog = new NativeCallback((window, result) => {
  event('end:window=' + hex32(window.toUInt32()) + ':result=' +
        hex32(result.toUInt32()));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

keepAlive.push(gate, sound, confirmZero, confirmNonzero, endDialog);
muteNativeAudioImports();
Interceptor.replace(address(0x41ad06),
                    makeThiscallCallbackWrapper(confirmZero, 1, 1));
Interceptor.replace(address(0x41b16a),
                    makeThiscallCallbackWrapper(confirmNonzero, 1, 1));
Interceptor.replace(address(0x465392),
                    makeThiscallCallbackWrapper(sound, 0, 0));
const endSlot = moduleBase.add(iat.EndDialog);
Memory.protect(endSlot, Process.pointerSize, 'rw-');
endSlot.writePointer(endDialog);
Interceptor.flush();

const confirmDialog = new NativeFunction(
    address(0x41ac86), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(confirmDialog);

function snapshot(vector) {
  current = vector;
  currentObject = null;
  events = '';
  const object = Memory.alloc(0x280);
  currentObject = object;
  object.writeByteArray(new Array(0x280).fill(0));
  const vtable = Memory.alloc(0x24);
  vtable.writeByteArray(new Array(0x24).fill(0));
  vtable.add(0x20).writePointer(
      makeThiscallCallbackWrapper(gate, 1, 1));
  object.writePointer(vtable);
  object.add(0x0c).writePointer(ptr(vector.window >>> 0));
  object.add(0x26c).writeS32(vector.mode | 0);
  confirmDialog(object, vector.value >>> 0);
  keepAlive.push(object, vtable);
  return events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
