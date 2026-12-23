const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text; }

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

muteNativeAudioImports();

const lookupCharacterType = new NativeCallback(
    (characterType, input, inputLength, output, codePage, locale,
     conversionFlags) => {
  const bytes = [];
  for (let index = 0; index < inputLength; ++index) {
    bytes.push(input.add(index).readU8().toString(16).padStart(2, '0'));
  }
  event('type=' + hex32(characterType) + ':bytes=' + bytes.join('') +
        ':length=' + hex32(inputLength) + ':code-page=' + hex32(codePage) +
        ':locale=' + hex32(locale) + ':conversion=' +
        hex32(conversionFlags) + ':result=' + hex32(current.type_result) +
        ';');
  if (current.type_result !== 0) {
    output.writeU16(current.type_output & 0xffff);
  }
  return current.type_result | 0;
}, 'int', ['uint', 'pointer', 'int', 'pointer', 'uint', 'pointer', 'uint'],
    'mscdecl');

keepAlive.push(lookupCharacterType);
Interceptor.replace(address(0x00484990), lookupCharacterType);

const lookupAnsiCharacterFlags = new NativeFunction(
    address(0x004848F0), 'uint', ['uint', 'uint'], 'mscdecl');
keepAlive.push(lookupAnsiCharacterFlags);

const flagsPointer = address(0x00491590);
const flagStorage = Memory.alloc(0x200);
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = '';
  flagStorage.writeByteArray(new Uint8Array(0x200));
  flagStorage.add((vector.character & 0xff) * 2)
      .writeU16(vector.table_word & 0xffff);
  flagStorage.add(((vector.character >>> 8) & 0xff) * 2)
      .writeU16(vector.table_word & 0xffff);
  flagsPointer.writePointer(flagStorage);
  const result = lookupAnsiCharacterFlags(
      vector.character >>> 0, vector.flags >>> 0);
  rows.push('name=' + vector.name + ' ret=' + hex32(result) +
            ' events=' + events);
}

send({done: true, rows: rows});
