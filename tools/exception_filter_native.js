const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }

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

muteNativeAudioImports();

const oneHandler = new NativeCallback(signal => {
  trace += 'handler:' + hex32(signal) + ':active=' +
      hex32(address(0x4bccd4).readU32()) + ':fp=' +
      hex32(address(0x48f3cc).readU32()) + ';';
  return 0;
}, 'uint', ['uint'], 'mscdecl');
const contextHandler = new NativeCallback((signal, context) => {
  trace += 'handler:' + hex32(signal) + ':' + hex32(context) + ':active=' +
      hex32(address(0x4bccd4).readU32()) + ':fp=' +
      hex32(address(0x48f3cc).readU32()) + ';';
  return 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const unhandled = new NativeCallback(pointers => {
  trace += 'unhandled:' + hex32(pointers.toUInt32()) + ';';
  return current.unhandledResult;
}, 'int', ['pointer'], 'stdcall');
keepAlive.push(oneHandler, contextHandler, unhandled);
address(0x486188).writePointer(unhandled);

const filterException = new NativeFunction(
    address(0x482de0), 'int', ['uint', 'pointer'], 'mscdecl');
keepAlive.push(filterException);
const callbackOneValue = oneHandler.toUInt32();
const callbackContextValue = contextHandler.toUInt32();

function payloadState(value) {
  if (value === 0) return 'zero';
  if (value === callbackOneValue || value === callbackContextValue) {
    return 'callback';
  }
  return hex32(value);
}

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    for (let index = 0; index < 10; index += 1) {
      const base = address(0x48f348 + index * 12);
      base.writeU32(0);
      base.add(4).writeU32(0);
      base.add(8).writeU32(0);
    }
    if (vector.recordPresent) {
      address(0x48f348).writeU32(vector.recordPrimary >>> 0);
      address(0x48f34c).writeU32(vector.secondarySelector >>> 0);
      address(0x48f35c).writeU32(0x22222222);
      address(0x48f368).writeU32(0x33333333);
      let payload = 0;
      if (vector.payloadMode === 'callback') {
        payload = vector.secondarySelector === 8 ? callbackContextValue
                                                 : callbackOneValue;
      } else if (vector.payloadMode === 'sentinel-five') {
        payload = 5;
      } else if (vector.payloadMode === 'sentinel-one') {
        payload = 1;
      }
      address(0x48f350).writeU32(payload);
    }
    address(0x48f3c8).writeU32(10);
    address(0x4bccd4).writeU32(vector.activeInitial >>> 0);
    address(0x48f3c0).writeU32(vector.rangeFirst >>> 0);
    address(0x48f3c4).writeU32(vector.rangeCount >>> 0);
    address(0x48f3cc).writeU32(vector.floatingInitial >>> 0);

    const result = filterException(
        vector.exceptionCode >>> 0, ptr(0x00400000));
    let payloads = '';
    for (let index = 0; index < 3; index += 1) {
      if (index !== 0) payloads += ',';
      payloads += payloadState(
          address(0x48f348 + index * 12 + 8).readU32());
    }
    return 'name=' + vector.name + ' result=' + hex32(result) +
        ' trace=' + trace + ' active=' + hex32(address(0x4bccd4).readU32()) +
        ' fp=' + hex32(address(0x48f3cc).readU32()) +
        ' range=' + hex32(address(0x48f3c0).readU32()) + ':' +
        hex32(address(0x48f3c4).readU32()) + ' payloads=' + payloads;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
