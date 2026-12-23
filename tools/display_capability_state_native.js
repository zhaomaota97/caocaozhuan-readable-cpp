const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function redirectCall(callVa, callback, argumentCount) {
  const stub = makeCdeclReplacement(callback, argumentCount);
  const site = address(callVa);
  Memory.protect(site, 5, 'rwx');
  Memory.patchCode(site, 5, cursor => {
    cursor.writeU8(0xe8);
    cursor.add(1).writeS32(stub.sub(site.add(5)).toInt32());
  });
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

const rebuildSurfaces = new NativeCallback(() => {
  const value = current.rebuild_calls++ === 0
      ? current.rebuild_first : current.rebuild_second;
  event('rebuild=' + hex32(value));
  return value >>> 0;
}, 'uint', [], 'mscdecl');

const initializeFormatState = new NativeCallback(() => {
  event('initialize-format');
}, 'void', [], 'mscdecl');

const querySecondarySupport = new NativeCallback(() => {
  event('secondary=' + hex32(current.secondary));
  return current.secondary >>> 0;
}, 'uint', [], 'mscdecl');

const queryTertiarySupport = new NativeCallback(() => {
  event('tertiary=' + hex32(current.tertiary));
  return current.tertiary >>> 0;
}, 'uint', [], 'mscdecl');

const queryFormat = new NativeCallback(index => {
  const value = current.formats[index - 1];
  event('format=' + hex32(index) + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['uint'], 'mscdecl');

const selectDefaultFormat = new NativeCallback(() => {
  event('source=' + hex32(current.selected_source));
  return current.selected_source >>> 0;
}, 'uint', [], 'mscdecl');

const installCallback = new NativeCallback(callbackAddress => {
  event('install=' + hex32(callbackAddress) + ':' +
        hex32(current.previous_callback));
  return current.previous_callback >>> 0;
}, 'uint', ['uint'], 'mscdecl');

const finalizeCallback = new NativeCallback(callbackAddress => {
  event('finalize=' + hex32(callbackAddress) + ':' +
        hex32(current.finalize));
  return current.finalize >>> 0;
}, 'uint', ['uint'], 'mscdecl');

keepAlive.push(rebuildSurfaces, initializeFormatState, querySecondarySupport,
               queryTertiarySupport, queryFormat, selectDefaultFormat,
               installCallback, finalizeCallback);
muteAudio();
redirectCall(0x480459, rebuildSurfaces, 0);
redirectCall(0x480467, initializeFormatState, 0);
redirectCall(0x480473, querySecondarySupport, 0);
redirectCall(0x480483, rebuildSurfaces, 0);
redirectCall(0x480493, queryTertiarySupport, 0);
redirectCall(0x4804b6, queryFormat, 1);
redirectCall(0x4804da, selectDefaultFormat, 0);
redirectCall(0x4804f5, installCallback, 1);
redirectCall(0x480511, finalizeCallback, 1);

const initializeCapabilities = new NativeFunction(
    address(0x48044d), 'int', [], 'mscdecl');
keepAlive.push(initializeCapabilities);

function snapshot(vector) {
  current = vector;
  current.rebuild_calls = 0;
  trace = '';
  address(0x4bcbd0).writeU8(0);
  const result = initializeCapabilities();
  let results = '';
  for (let index = 0; index <= 26; index += 1) {
    results += address(0x4bcbd0 + index).readU8().toString(16)
        .padStart(2, '0');
  }
  return vector.name + '|' + trace + 'return=' + hex32(result) +
      ';state=caps=' + hex32(address(0x4bcbf8).readU32()) +
      ';selected=' + hex32(address(0x4bcbc0).readU32()) +
      ';results=' + results +
      ';callback_result=' + hex32(address(0x4bcbc8).readU32()) +
      ';callback_slot=' + hex32(address(0x4bcbf0).readU32()) +
      ';clear1=' + hex32(address(0x4bcbec).readU32()) +
      ';clear2=' + hex32(address(0x4bcbf4).readU32()) + ';';
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + trace});
}
