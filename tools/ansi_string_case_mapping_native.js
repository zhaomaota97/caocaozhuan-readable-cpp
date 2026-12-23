const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let wideCalls = 0;
let ansiCalls = 0;
let multiByteCalls = 0;
let allocationCalls = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text; }
function hexBytes(input, length) {
  let result = '';
  for (let index = 0; index < length; ++index) {
    result += input.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}
function hexWide(input, length) {
  let result = '';
  for (let index = 0; index < length; ++index) {
    result += input.add(index * 2).readU16().toString(16).padStart(4, '0');
  }
  return result;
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

muteNativeAudioImports();

const firstBuffer = Memory.alloc(0x40);
const secondBuffer = Memory.alloc(0x40);
const outputBuffer = Memory.alloc(0x10);
const inputBuffer = Memory.alloc(0x10);

function outputKind(output) {
  if (output.isNull()) return 'query';
  if (output.equals(firstBuffer)) return 'first';
  if (output.equals(secondBuffer)) return 'second';
  if (output.equals(outputBuffer)) return 'output';
  return 'foreign';
}

const mapAnsi = new NativeCallback(
    (locale, flags, input, inputLength, output, outputLength) => {
  const probe = current.initial_mode === 0 && ansiCalls === 0;
  const result = probe ? current.ansi_probe_result : current.ansi_result;
  event('ansi:probe=' + (probe ? '1' : '0') + ':locale=' + hex32(locale) +
        ':flags=' + hex32(flags) + ':bytes=' + hexBytes(input, inputLength) +
        ':length=' + hex32(inputLength) + ':capacity=' + hex32(outputLength) +
        ':out=' + outputKind(output) + ':result=' + hex32(result) + ';');
  ansiCalls += 1;
  if (!output.isNull() && result !== 0) output.writeByteArray([0x61, 0x62, 0x63, 0x64]);
  return result | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const mapWide = new NativeCallback(
    (locale, flags, input, inputLength, output, outputLength) => {
  const probe = current.initial_mode === 0 && wideCalls === 0;
  const nonprobeIndex = wideCalls - (probe ? 0 : 1);
  const result = probe ? current.wide_probe_result :
      nonprobeIndex === 0 ? current.wide_length_result :
      current.wide_map_result;
  event('wide:probe=' + (probe ? '1' : '0') + ':locale=' + hex32(locale) +
        ':flags=' + hex32(flags) + ':text=' + hexWide(input, inputLength) +
        ':length=' + hex32(inputLength) + ':capacity=' + hex32(outputLength) +
        ':out=' + outputKind(output) + ':result=' + hex32(result) + ';');
  wideCalls += 1;
  if (!probe && nonprobeIndex !== 0 && !output.isNull() && result !== 0) {
    for (let index = 0; index < inputLength; ++index) {
      output.add(index * 2).writeU16(0x51 + index);
    }
  }
  return result | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const multiByteToWide = new NativeCallback(
    (codePage, flags, input, inputLength, output, outputLength) => {
  const first = multiByteCalls === 0;
  const result = first ? current.wide_count_first : current.wide_count_second;
  event('mb:first=' + (first ? '1' : '0') + ':code-page=' + hex32(codePage) +
        ':flags=' + hex32(flags) + ':bytes=' + hexBytes(input, inputLength) +
        ':length=' + hex32(inputLength) + ':capacity=' + hex32(outputLength) +
        ':out=' + outputKind(output) + ':result=' + hex32(result) + ';');
  multiByteCalls += 1;
  if (!first && !output.isNull() && result !== 0) {
    for (let index = 0; index < result; ++index) {
      output.add(index * 2).writeU16(0x41 + index);
    }
  }
  return result | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const wideToMultiByte = new NativeCallback(
    (codePage, flags, input, inputLength, output, outputLength) => {
  const result = current.wide_to_narrow_result;
  event('narrow:code-page=' + hex32(codePage) + ':flags=' + hex32(flags) +
        ':text=' + hexWide(input, inputLength) + ':length=' +
        hex32(inputLength) + ':capacity=' + hex32(outputLength) + ':out=' +
        outputKind(output) + ':result=' + hex32(result) + ';');
  const signedResult = result | 0;
  if (!output.isNull() && signedResult > 0) {
    for (let index = 0; index < signedResult; ++index) {
      output.add(index).writeU8(0x31 + index);
    }
  }
  return signedResult;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'pointer', 'pointer'], 'stdcall');

const allocateBuffer = new NativeCallback(bytes => {
  allocationCalls += 1;
  const first = allocationCalls === 1;
  const result = first ? current.allocation_first_result :
      current.allocation_second_result;
  event('alloc:call=' + (first ? '1' : '2') + ':bytes=' + hex32(bytes) +
        ':result=' + hex32(result) + ';');
  return result !== 0 ? (first ? firstBuffer : secondBuffer) : ptr(0);
}, 'pointer', ['int'], 'mscdecl');

const releaseBuffer = new NativeCallback(buffer => {
  const kind = buffer.isNull() ? 'null' : buffer.equals(firstBuffer) ? 'first' :
      buffer.equals(secondBuffer) ? 'second' : 'foreign';
  event('release:' + kind + ';');
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(mapAnsi, mapWide, multiByteToWide, wideToMultiByte,
               allocateBuffer, releaseBuffer);
address(0x004861EC).writePointer(mapAnsi);
address(0x004861F0).writePointer(mapWide);
address(0x0048617C).writePointer(multiByteToWide);
address(0x0048616C).writePointer(wideToMultiByte);
Interceptor.replace(address(0x00482890), allocateBuffer);
Interceptor.replace(address(0x00482940), releaseBuffer);

const mapAnsiStringCase = new NativeFunction(
    address(0x00484690), 'int',
    ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'uint', 'uint'],
    'mscdecl');
keepAlive.push(mapAnsiStringCase);

const modeGlobal = address(0x004BD018);
const codePageGlobal = address(0x004BCCD0);
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = '';
  wideCalls = 0;
  ansiCalls = 0;
  multiByteCalls = 0;
  allocationCalls = 0;
  firstBuffer.writeByteArray(new Uint8Array(0x40));
  secondBuffer.writeByteArray(new Uint8Array(0x40));
  outputBuffer.writeByteArray(new Uint8Array(0x10).fill(0x77));
  inputBuffer.writeByteArray(new Uint8Array(0x10));
  for (let index = 0; index < 8; ++index) {
    inputBuffer.add(index).writeU8((vector.input_lo >>> (index * 8)) & 0xff);
  }
  for (let index = 0; index < 8; ++index) {
    inputBuffer.add(index + 8).writeU8((vector.input_hi >>> (index * 8)) & 0xff);
  }
  modeGlobal.writeU32(vector.initial_mode >>> 0);
  codePageGlobal.writeU32(vector.default_code_page >>> 0);
  const result = mapAnsiStringCase(
      vector.locale >>> 0, vector.flags >>> 0, inputBuffer,
      vector.input_length | 0, outputBuffer, vector.output_length | 0,
      vector.code_page >>> 0, vector.conversion_flags >>> 0);
  rows.push('name=' + vector.name + ' ret=' + hex32(result) + ' out=' +
            hexBytes(outputBuffer, 8) + ' events=' + events);
}

send({done: true, rows: rows});
