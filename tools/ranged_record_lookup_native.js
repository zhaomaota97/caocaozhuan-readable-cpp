const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let invalidCalls = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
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

const invalidParameter = new NativeCallback(
    () => { invalidCalls += 1; }, 'void', [], 'mscdecl');
keepAlive.push(invalidParameter);
Interceptor.replace(address(0x00482800), invalidParameter);
Interceptor.flush();

const lookup = new NativeFunction(
    address(0x00480E70), 'pointer',
    ['pointer', 'int32', 'int32', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(lookup);

function setRecord(record, value, lower, upper) {
  record.add(0).writeU32(value >>> 0);
  record.add(4).writeS32(lower);
  record.add(8).writeS32(upper);
  record.add(12).writeU32(0);
  record.add(16).writeU32(0);
}

muteNativeAudioImports();

function run(vector) {
  const storage = Memory.alloc(8 * 0x14);
  const records = storage.add(2 * 0x14);
  setRecord(records.add(-2 * 0x14), 0xA1A1A1A1, -0x100, 0x100);
  setRecord(records.add(-1 * 0x14), 0xB2B2B2B2, -0x200, 0x200);
  setRecord(records.add(0 * 0x14), 0xC3C3C3C3, 0, 10);
  setRecord(records.add(1 * 0x14), 0xD4D4D4D4, 10, 20);
  setRecord(records.add(2 * 0x14), 0xE5E5E5E5, 20, 30);
  setRecord(records.add(3 * 0x14), 0xF6F6F6F6, 30, 40);
  setRecord(records.add(4 * 0x14), 0x17171717, 40, 50);
  setRecord(records.add(5 * 0x14), 0x28282828, 50, 60);
  const table = Memory.alloc(0x14);
  table.add(0).writeU32(0);
  table.add(4).writeU32(1);
  table.add(8).writeU32(2);
  table.add(12).writeU32(vector.count >>> 0);
  table.add(16).writePointer(records);
  const first = Memory.alloc(4);
  const boundary = Memory.alloc(4);
  first.writeS32(0x5A5A5A5A);
  boundary.writeS32(0x6B6B6B6B);
  invalidCalls = 0;
  const result = lookup(
      table, vector.remaining | 0, vector.value | 0, first, boundary);
  const firstValue = first.readS32();
  const expected = records.add(firstValue * 0x14);
  return vector.name + ' ' + invalidCalls + ' ' +
      hex8(firstValue) + ' ' + hex8(boundary.readU32()) + ' ' +
      (result.equals(expected) ? '1' : '0');
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
