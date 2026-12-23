const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let wideCalls = 0;
let ansiCalls = 0;
let mbCalls = 0;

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

const wideBuffer = Memory.alloc(0x40);

function wideText(input, length) {
  const result = [];
  for (let index = 0; index < length; ++index) {
    result.push(input.add(index * 2).readU16().toString(16).padStart(4, '0'));
  }
  return result.join('');
}

function narrowBytes(input, length) {
  const result = [];
  for (let index = 0; index < length; ++index) {
    result.push(input.add(index).readU8().toString(16).padStart(2, '0'));
  }
  return result.join('');
}

const lookupWide = new NativeCallback(
    (characterType, input, inputLength, output) => {
  const probe = current.initial_api_mode === 0 && wideCalls === 0;
  const result = probe ? current.wide_probe_result : current.wide_lookup_result;
  event('wide:probe=' + (probe ? '1' : '0') + ':type=' +
        hex32(characterType) + ':text=' + wideText(input, inputLength) +
        ':length=' + hex32(inputLength) + ':result=' + hex32(result) + ';');
  wideCalls += 1;
  if (!probe && result !== 0) output.writeU16(current.wide_output & 0xffff);
  return result | 0;
}, 'int', ['uint', 'pointer', 'int', 'pointer'], 'stdcall');

const lookupAnsi = new NativeCallback(
    (locale, characterType, input, inputLength, output) => {
  const probe = current.initial_api_mode === 0 && ansiCalls === 0;
  const result = probe ? current.ansi_probe_result : current.ansi_lookup_result;
  event('ansi:probe=' + (probe ? '1' : '0') + ':locale=' + hex32(locale) +
        ':type=' + hex32(characterType) + ':bytes=' +
        narrowBytes(input, inputLength) + ':length=' + hex32(inputLength) +
        ':result=' + hex32(result) + ';');
  ansiCalls += 1;
  if (!probe && result !== 0) output.writeU16(current.wide_output & 0xffff);
  return result | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer'], 'stdcall');

const multiByteToWide = new NativeCallback(
    (codePage, flags, input, inputLength, output, outputLength) => {
  const first = mbCalls === 0;
  const result = first ? current.wide_count_first : current.wide_count_second;
  event('mb:first=' + (first ? '1' : '0') + ':code-page=' + hex32(codePage) +
        ':flags=' + hex32(flags) + ':bytes=' +
        narrowBytes(input, inputLength) + ':length=' + hex32(inputLength) +
        ':capacity=' + hex32(outputLength) + ':result=' + hex32(result) + ';');
  mbCalls += 1;
  if (!first && result !== 0 && !output.isNull()) {
    for (let index = 0; index < result; ++index) {
      output.add(index * 2).writeU16(0x41 + index);
    }
  }
  return result | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const allocateBuffer = new NativeCallback((size, count) => {
  event('alloc:size=' + hex32(size) + ':count=' + hex32(count) +
        ':result=' + hex32(current.allocation_result) + ';');
  return current.allocation_result !== 0 ? wideBuffer : ptr(0);
}, 'pointer', ['int', 'int'], 'mscdecl');

const releaseBuffer = new NativeCallback(buffer => {
  const kind = buffer.isNull() ? 'null' :
      buffer.equals(wideBuffer) ? 'buffer' : 'foreign';
  event('release:' + kind + ';');
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(lookupWide, lookupAnsi, multiByteToWide,
               allocateBuffer, releaseBuffer);
address(0x004861F8).writePointer(lookupWide);
address(0x004861F4).writePointer(lookupAnsi);
address(0x0048617C).writePointer(multiByteToWide);
Interceptor.replace(address(0x00484E30), allocateBuffer);
Interceptor.replace(address(0x00482940), releaseBuffer);

const mapAnsiCharacterType = new NativeFunction(
    address(0x00484990), 'int',
    ['uint', 'pointer', 'int', 'pointer', 'uint', 'pointer', 'uint'],
    'mscdecl');
keepAlive.push(mapAnsiCharacterType);

const apiMode = address(0x004BD020);
const localeGlobal = address(0x004BCCC0);
const codePageGlobal = address(0x004BCCD0);
const inputBuffer = Memory.alloc(0x10);
const outputBuffer = Memory.alloc(2);
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = '';
  wideCalls = 0;
  ansiCalls = 0;
  mbCalls = 0;
  wideBuffer.writeByteArray(new Uint8Array(0x40));
  inputBuffer.writeByteArray(new Uint8Array(0x10));
  for (let index = 0; index < vector.input_length; ++index) {
    inputBuffer.add(index).writeU8((vector.input >>> (index * 8)) & 0xff);
  }
  outputBuffer.writeU16(0x7777);
  apiMode.writeU32(vector.initial_api_mode >>> 0);
  localeGlobal.writeU32(vector.locale >>> 0);
  codePageGlobal.writeU32(vector.default_code_page >>> 0);
  const result = mapAnsiCharacterType(
      vector.character_type >>> 0, inputBuffer,
      vector.input_length | 0, outputBuffer, vector.code_page >>> 0,
      ptr(0), vector.conversion_flags >>> 0);
  rows.push('name=' + vector.name + ' ret=' + hex32(result) + ' out=' +
            hex32(outputBuffer.readU16()) + ' events=' + events);
}

send({done: true, rows: rows});
