const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let selectorIndex = 0;
let events = '';

function address(value) { return moduleBase.add(value - 0x400000); }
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

function fixedLabel(receiver) {
  return receiver.equals(address(0x4b5df0)) ? 'fixed' : 'other';
}

const selectValue = new NativeCallback((_receiver, selector) => {
  const index = selectorIndex++;
  const value = index < current.selectors.length
      ? current.selectors[index] : 0;
  event('select:' + hex32(selector) + ':' + hex32(value));
  return value | 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const modeIsThree = new NativeCallback(() => {
  event('mode:' + hex32(current.mode));
  return current.mode | 0;
}, 'uint', [], 'mscdecl');

const commitSingle = new NativeCallback(
    (receiver, identity, selector, configuration, x, y) => {
  event('single:' + fixedLabel(receiver) + ':' + hex32(identity) + ':' +
        hex32(selector) + ':' + hex32(configuration) + ':' +
        hex32(x & 0xff) + ':' + hex32(y & 0xff));
  return 0x12345678;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const commitRegion = new NativeCallback(
    (receiver, xStart, yStart, xEnd, yEnd, state, selector,
     configuration, x, y) => {
  event('region:' + fixedLabel(receiver) + ':' + hex32(xStart & 0xff) + ':' +
        hex32(yStart & 0xff) + ':' + hex32(xEnd & 0xff) + ':' +
        hex32(yEnd & 0xff) + ':' +
        hex32(state) + ':' + hex32(selector) + ':' +
        hex32(configuration) + ':' + hex32(x & 0xff) + ':' +
        hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint',
            'uint', 'uint', 'uint'], 'mscdecl');

keepAlive.push(selectValue, modeIsThree, commitSingle, commitRegion);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(modeIsThree, 0));
Interceptor.replace(address(0x459d8b),
                    makeThiscallWrapper(commitSingle, 5, 5));
Interceptor.replace(address(0x459e79),
                    makeThiscallWrapper(commitRegion, 9, 9));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x4146d4), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(dispatch);
const rows = [];
for (const vector of vectors) {
  current = vector;
  selectorIndex = 0;
  events = '';
  const result = dispatch(ptr(0x12345678));
  rows.push('name=' + vector.case_name + ' result=' + hex32(result) +
            ' events=' + events);
}
send({done: true, rows});
