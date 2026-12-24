const vectors = __VECTORS__;
const targetMode = __TARGET_MODE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }
function zero(pointer, size) {
  pointer.writeByteArray(new Array(size).fill(0));
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

let trace = '';
let translationResult = 0;
let translationCalls = 0;
const terminate = new NativeCallback(() => {
  trace += 'terminate;';
  return 0;
}, 'uint', [], 'mscdecl');
const abortUnexpected = new NativeCallback(() => {
  trace += 'abort;';
}, 'void', [], 'mscdecl');
const destructException = new NativeCallback(() => {
  trace += 'destruct;';
}, 'void', ['pointer'], 'mscdecl');
const readable = new NativeCallback(() => {
  trace += 'read;';
  return 1;
}, 'int', ['pointer', 'uint'], 'mscdecl');
const dispatchCatch = new NativeCallback(
    (record, frame, catchType, unwindData, table, handler, object, entry,
     state, unwindFrame) => {
      trace += 'catch:' + handler.add(0xC).readU32() + ':' +
          (object.isNull() ? '0' : 'T') + ';';
    }, 'void',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer',
     'pointer', 'pointer', 'uint', 'pointer'], 'mscdecl');
const dispatchSecondary = new NativeCallback(() => {
  trace += 'secondary;';
}, 'void',
['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'int', 'pointer',
 'pointer'], 'mscdecl');
const translation = new NativeCallback(() => {
  translationCalls += 1;
  trace += 'translate:' + translationResult + ';';
  return translationResult;
}, 'uint',
['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'pointer',
 'pointer'], 'mscdecl');
const translationMarker = new NativeCallback(() => 0, 'uint', [], 'mscdecl');

keepAlive.push(terminate, abortUnexpected, destructException, readable,
               dispatchCatch, dispatchSecondary, translation,
               translationMarker);
Interceptor.replace(address(0x482800), terminate);
Interceptor.replace(address(0x482770), abortUnexpected);
Interceptor.replace(address(0x482670), destructException);
Interceptor.replace(address(0x483e20), readable);
Interceptor.replace(address(0x482250), dispatchCatch);
Interceptor.replace(address(0x480d10), translation);
if (targetMode === 'search') {
  Interceptor.replace(address(0x4820a0), dispatchSecondary);
}

const search = new NativeFunction(
    address(0x481df0), 'void',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'uchar',
     'pointer', 'pointer'], 'mscdecl');
const secondary = new NativeFunction(
    address(0x4820a0), 'void',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer', 'int',
     'pointer', 'pointer'], 'mscdecl');
const globalsRecord = address(0x4bcca4);
const globalsType = address(0x4bcca8);
const translatorSlot = address(0x4bccac);

muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const record = Memory.alloc(0x80);
    const globalRecord = Memory.alloc(0x80);
    const frame = Memory.alloc(0x80);
    const metadata = Memory.alloc(0x80);
    const catchList = Memory.alloc(0x10);
    const thrownType = Memory.alloc(0x40);
    const otherType = Memory.alloc(0x40);
    const catchType = Memory.alloc(8);
    const descriptor = Memory.alloc(0x10);
    const chain = Memory.alloc(0x28);
    const table = Memory.alloc(0x20);
    const callState = Memory.alloc(0x10);
    zero(record, 0x80);
    zero(globalRecord, 0x80);
    zero(frame, 0x80);
    zero(metadata, 0x80);
    zero(catchList, 0x10);
    zero(thrownType, 0x40);
    zero(otherType, 0x40);
    zero(catchType, 8);
    zero(descriptor, 0x10);
    zero(chain, 0x28);
    zero(table, 0x20);

    table.add(4).writeU32(4);
    table.add(0xC).writeU32(2);
    table.add(0x10).writePointer(chain);
    chain.writeS32(-1);
    chain.add(4).writeS32(0);
    chain.add(8).writeS32(1);
    chain.add(0xC).writeS32(0);
    chain.add(0x10).writePointer(ptr(0));
    chain.add(0x14).writeS32(-1);
    chain.add(0x18).writeS32(1);
    chain.add(0x1C).writeS32(0);
    chain.add(0x20).writeS32(1);
    chain.add(0x24).writePointer(descriptor);
    frame.add(8).writeS32(1);

    thrownType.add(8).writeUtf8String('CTestType');
    otherType.add(8).writeUtf8String('COtherType');
    catchType.writeU32(vector.catchTypeFlags);
    catchType.add(4).writePointer(thrownType);
    metadata.writeU32(vector.metadataFlags);
    catchList.writeS32(1);
    catchList.add(4).writePointer(catchType);
    metadata.add(0xC).writePointer(catchList);

    descriptor.writeU32(vector.handlerFlags);
    descriptor.add(4).writePointer(
        vector.handlerKind === 'catch_all' ? ptr(0) :
        vector.handlerKind === 'mismatch' ? otherType : thrownType);
    descriptor.add(8).writeU32(0x20);
    descriptor.add(0xC).writeU32(0x12345678);

    function initializeRecord(target, primary) {
      target.writeU32(primary ? 0xE06D7363 : 0x1234);
      target.add(0x10).writeU32(primary ? 3 : 0);
      target.add(0x14).writeU32(0x19930520);
      target.add(0x1C).writePointer(metadata);
    }
    initializeRecord(record, vector.recordKind === 'primary');
    initializeRecord(globalRecord, true);
    if (vector.globalKind === 'primary') record.add(0x1C).writePointer(ptr(0));
    globalsRecord.writePointer(
        vector.globalKind === 'primary' ? globalRecord : ptr(0));
    globalsType.writePointer(
        vector.globalKind === 'primary' ? callState : ptr(0));

    trace = '';
    translationResult = vector.translationResult >>> 0;
    translationCalls = 0;
    translatorSlot.writePointer(
        vector.translationKind === 'present' ? translationMarker : ptr(0));
    try {
      if (vector.function === 'search') {
        search(record, frame, ptr(0x11111111), ptr(0x22222222), table,
               vector.exceptional, ptr(0), frame);
      } else {
        secondary(record, frame, ptr(0x11111111), ptr(0x22222222), table, 1,
                  ptr(0), frame);
      }
    } catch (error) {
      throw new Error(vector.name + ': ' + (error.stack || String(error)));
    }
    return 'name=' + vector.name + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
