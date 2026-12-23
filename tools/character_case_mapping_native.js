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
function pointerValue(value) { return ptr(u32(value)); }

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

const classifyCharacter = new NativeCallback((character, flags) => {
  event('classify:character=' + hex32(character) + ':flags=' +
        hex32(flags) + ':result=' + hex32(current.classify_result) + ';');
  return current.classify_result >>> 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');

const mapCase = new NativeCallback(
    (locale, mapFlags, input, inputLength, output, outputLength, codePage,
     conversionFlags) => {
  const bytes = [];
  for (let index = 0; index < u32(inputLength); ++index) {
    bytes.push(input.add(index).readU8().toString(16).padStart(2, '0'));
  }
  event('map:locale=' + hex32(locale) + ':flags=' + hex32(mapFlags) +
        ':bytes=' + bytes.join('') + ':length=' + hex32(inputLength) +
        ':capacity=' + hex32(outputLength) + ':code-page=' +
        hex32(codePage) + ':conversion=' + hex32(conversionFlags) +
        ':result=' + hex32(current.map_result) + ';');
  if (current.map_result !== 0) output.writeU32(current.mapped_value >>> 0);
  return current.map_result | 0;
}, 'int', ['pointer', 'uint', 'pointer', 'uint', 'pointer', 'uint', 'uint',
    'uint'], 'mscdecl');

keepAlive.push(classifyCharacter, mapCase);
Interceptor.replace(address(0x004848F0), classifyCharacter);
Interceptor.replace(address(0x00484690), mapCase);

const lowercaseNarrowCharacter = new NativeFunction(
    address(0x00482CE0), 'uint', ['uint'], 'mscdecl');
keepAlive.push(lowercaseNarrowCharacter);

const localeGlobal = address(0x004BCCC0);
const codePageVersion = address(0x0049179C);
const flagsPointer = address(0x00491590);
const flagStorage = Memory.alloc(0x200);
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = '';
  localeGlobal.writeU32(vector.locale >>> 0);
  codePageVersion.writeU32(vector.code_page_version >>> 0);
  flagStorage.writeByteArray(new Uint8Array(0x200));
  flagStorage.add((vector.character & 0xff) * 2)
      .writeU16(vector.low_flags & 0xffff);
  flagStorage.add(((vector.character >>> 8) & 0xff) * 2)
      .writeU16(vector.high_flags & 0xffff);
  flagsPointer.writePointer(flagStorage);
  const result = lowercaseNarrowCharacter(vector.character >>> 0);
  rows.push('name=' + vector.name + ' ret=' + hex32(result) +
      ' events=' + events);
}

send({done: true, rows: rows});
