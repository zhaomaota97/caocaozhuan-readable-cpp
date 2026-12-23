const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

function makeNativeThunk(code) {
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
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
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

const getExceptionList = new NativeFunction(
    makeNativeThunk([0x64, 0xa1, 0, 0, 0, 0, 0xc3]),
    'pointer', [], 'mscdecl');
keepAlive.push(getExceptionList);

function cleanupId(cleanupEntry) {
  for (let id = 0; id < cleanups.length; id += 1) {
    if (cleanups[id].equals(cleanupEntry)) return id;
  }
  return -1;
}

const cleanups = [];
for (let id = 0; id < 6; id += 1) {
  const cleanup = new NativeCallback(() => {
    current.cleanupCount += 1;
    current.cleanupMask = (current.cleanupMask | (1 << id)) >>> 0;
    if (current.pendingCleanupId !== id) {
      current.bad = true;
    }
    current.pendingCleanupId = -1;
  }, 'void', [], 'mscdecl');
  cleanups.push(cleanup);
}
keepAlive.push(...cleanups);

Interceptor.attach(address(0x00480FC6), {
  onEnter(args) {
    current.captureCount += 1;
    this.cleanupEntry = this.context.eax;
    this.pendingCleanupId = cleanupId(this.cleanupEntry);
    current.pendingCleanupId = this.pendingCleanupId;
    if (this.pendingCleanupId < 0 || args[0].toUInt32() !== 0x101) {
      current.bad = true;
    }
  },
});
Interceptor.flush();

const localUnwind = new NativeFunction(
    address(0x00480F32), 'void', ['pointer', 'int32'], 'mscdecl');
keepAlive.push(localUnwind);

muteNativeAudioImports();

function setEntry(table, index, next, skip, cleanup) {
  const entry = table.add(index * 0x0c);
  entry.add(0).writeS32(next);
  entry.add(4).writeU32(skip);
  entry.add(8).writePointer(cleanup);
}

function run(vector) {
  const table = Memory.alloc(6 * 0x0c);
  for (let index = 0; index < 6; index += 1) {
    setEntry(table, index, index === 5 ? -1 : index + 1,
             index === 1 ? 1 : 0, cleanups[index]);
  }
  const registration = Memory.alloc(0x10);
  registration.add(0).writeU32(0);
  registration.add(4).writeU32(1);
  registration.add(8).writePointer(table);
  registration.add(12).writeS32(vector.currentIndex | 0);
  const previous = getExceptionList();
  current = {
    registration,
    cleanupMask: 0,
    captureCount: 0,
    cleanupCount: 0,
    pendingCleanupId: -1,
    bad: false,
  };
  localUnwind(registration, vector.stopIndex | 0);
  if (current.pendingCleanupId !== -1) current.bad = true;
  const restored = getExceptionList().equals(previous);
  return vector.name + ' ' + hex8(current.cleanupMask) + ' ' +
      current.captureCount + ' ' + current.cleanupCount + ' ' +
      hex8(registration.add(12).readU32()) + ' ' +
      (restored ? '1' : '0') + ' ' + (current.bad ? '1' : '0');
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
