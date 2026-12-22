const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let selectIndex = 0;
let trace = '';
let stream = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9, 0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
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
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}
function textHex(pointer) {
  let output = '';
  for (let index = 0; index < 64; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    output += value.toString(16).padStart(2, '0');
  }
  return output;
}

muteNativeAudioImports();

const selectValue = new NativeCallback((object, selector) => {
  const index = selectIndex++;
  let value = 0;
  if (selector === 5 && current.source !== 0x80000000) {
    value = current.textPointer.toUInt32();
  } else if (index === 0) {
    value = current.selector;
  } else {
    value = current.source;
  }
  trace += 'select=' + hex32(selector) + ':' +
      (selector === 5 && value !== 0x80000000 ? 'source' : hex32(value)) +
      ';';
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(address(0x4183f7),
                    makeThiscallCallbackWrapper(selectValue, 1));

const copyText = new NativeCallback((output, source) => {
  let inputIndex = 0;
  let outputIndex = 0;
  let copied = '';
  while (source.add(inputIndex).readU8() !== 0) {
    const value = source.add(inputIndex).readU8();
    if (value < 0x20) {
      if (value === 0x0a && source.add(inputIndex + 1).readU8() === 0x26) {
        break;
      }
      output.add(outputIndex++).writeU8(value);
      copied += value.toString(16).padStart(2, '0');
      inputIndex += 1;
    } else {
      const high = source.add(inputIndex + 1).readU8();
      output.add(outputIndex++).writeU8(value);
      output.add(outputIndex++).writeU8(high);
      copied += value.toString(16).padStart(2, '0');
      copied += high.toString(16).padStart(2, '0');
      inputIndex += 2;
    }
  }
  output.add(outputIndex).writeU8(0);
  trace += 'copy=' + copied + ';';
  return output;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x4179a5), copyText);

const subtractByte = new NativeCallback((first, second) => {
  const result = (first & 0xff) > (second & 0xff) ?
      ((first & 0xff) - (second & 0xff)) : 0;
  trace += 'subtract=' + hex32(first & 0xff) + ':' +
      hex32(second & 0xff) + ':' + hex32(result) + ';';
  return result;
}, 'uint', ['uint', 'uint'], 'mscdecl');
Interceptor.replace(address(0x47fad0), subtractByte);

const storeByte = new NativeCallback((record, value) => {
  trace += 'store=receiver:fixed4b0770:value:' + hex32(value & 0xff) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(address(0x418c70),
                    makeThiscallCallbackWrapper(storeByte, 1));

const showSplash = new NativeCallback((selector, text) => {
  trace += 'show=selector:' + hex32(selector & 0xff) + ':text:' +
      textHex(text) + ';';
}, 'void', ['uint', 'pointer'], 'mscdecl');
Interceptor.replace(address(0x40b940), showSplash);

const showSelectedText = new NativeFunction(
    address(0x413b3d), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(showSelectedText);

function snapshot(vector) {
  current = vector;
  selectIndex = 0;
  trace = '';
  stream = Memory.alloc(8);
  current.textPointer = Memory.alloc(vector.text.length);
  current.textPointer.writeByteArray(new Uint8Array(vector.text));
  const result = showSelectedText(stream);
  return 'name=' + vector.name + ' ret=' + hex32(result) + ' trace=' +
      trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
