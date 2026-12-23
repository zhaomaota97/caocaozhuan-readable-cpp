const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let sourceText = null;

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, '0'); }
function event(text) { events += text + ';'; }

function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanupWords === 0) code.push(0xc3);
  else code.push(0xc2, cleanupWords * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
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

function textHex(pointer, limit = 0x1000) {
  let output = '';
  for (let index = 0; index < limit; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    output += hex8(value);
  }
  return output;
}

function recordLabel(record) {
  for (let index = 0; index < 3; index += 1) {
    if (record.equals(address(0x4b2c50 + index * 0x24)))
      return { label: 'record' + index, index };
  }
  return { label: 'other', index: -1 };
}

function fixedLabel(receiver) {
  return receiver.equals(address(0x4b5df0)) ? 'fixed' : 'other';
}

const selectValue = new NativeCallback((_receiver, selector) => {
  const selected = u32(selector);
  event('select:' + hex32(selected) + ':' +
        (current.source === 0x80000000 ? hex32(current.source) : 'source'));
  return selected === 5 ? current.source | 0 : 0x7fffffff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const modeIsThree = new NativeCallback(() => {
  event('mode:' + hex32(current.mode));
  return current.mode | 0;
}, 'uint', [], 'mscdecl');

const validateIdentity = new NativeCallback(holder => {
  event('validate:' + fixedLabel(holder) + ':' +
        hex32(current.validate));
  return current.validate | 0;
}, 'uint', ['pointer'], 'mscdecl');

const parseNumber = new NativeCallback(text => {
  event('parse:' + text.readUtf8String() + ':' + hex32(current.parse));
  return current.parse | 0;
}, 'uint', ['pointer'], 'mscdecl');

const recordClass = new NativeCallback(record => {
  const found = recordLabel(record);
  const value = found.index >= 0 ? current.classes[found.index] :
      current.classes[0];
  event('class:' + found.label + ':' + hex32(value));
  return value >>> 0;
}, 'uint8', ['pointer'], 'mscdecl');

const recordIdentity = new NativeCallback(record => {
  const found = recordLabel(record);
  const value = found.index >= 0 ? current.identities[found.index] :
      current.identities[0];
  event('identity:' + found.label + ':' + hex32(value));
  return value | 0;
}, 'uint', ['pointer'], 'mscdecl');

const findActionName = new NativeCallback(text => {
  event('name:' + textHex(text) + ':' + hex32(current.name_index));
  return current.name_index | 0;
}, 'uint', ['pointer'], 'mscdecl');

const copyText = new NativeCallback((_receiver, output, source) => {
  let inputIndex = 0;
  let outputIndex = 0;
  let copied = '';
  while (source.add(inputIndex).readU8() !== 0) {
    const value = source.add(inputIndex).readU8();
    if (value < 0x20) {
      if (value === 0x0a && source.add(inputIndex + 1).readU8() === 0x26)
        break;
      output.add(outputIndex++).writeU8(value);
      copied += hex8(value);
      inputIndex += 1;
    } else {
      const high = source.add(inputIndex + 1).readU8();
      output.add(outputIndex++).writeU8(value);
      output.add(outputIndex++).writeU8(high);
      copied += hex8(value) + hex8(high);
      inputIndex += 2;
    }
  }
  output.add(outputIndex).writeU8(0);
  event('copy:' + copied);
  return output;
}, 'pointer', ['pointer', 'pointer', 'pointer'], 'mscdecl');

const displayText = new NativeCallback((text, identity, flags) => {
  event('display:' + textHex(text) + ':' + hex32(identity) + ':' +
        hex32(flags));
  return 0x12345678;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');

const applyAction = new NativeCallback((receiver, text, identity) => {
  event('apply:' + fixedLabel(receiver) + ':' + textHex(text) + ':' +
        hex32(identity));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(selectValue, modeIsThree, validateIdentity, parseNumber,
               recordClass, recordIdentity, findActionName, copyText,
               displayText, applyAction);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(modeIsThree, 0));
Interceptor.replace(address(0x45602b),
                    makeThiscallWrapper(validateIdentity, 0, 0));
Interceptor.replace(address(0x47fb4c),
                    makeCdeclWrapper(parseNumber, 1));
Interceptor.replace(address(0x418c90),
                    makeThiscallWrapper(recordClass, 0, 0));
Interceptor.replace(address(0x45f670),
                    makeThiscallWrapper(recordIdentity, 0, 0));
Interceptor.replace(address(0x41eec0),
                    makeCdeclWrapper(findActionName, 1));
Interceptor.replace(address(0x4179a5),
                    makeThiscallWrapper(copyText, 2, 2));
Interceptor.replace(address(0x42d5f1),
                    makeCdeclWrapper(displayText, 3));
Interceptor.replace(address(0x45965d),
                    makeThiscallWrapper(applyAction, 2, 2));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x413661), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(dispatch);
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = '';
  sourceText = Memory.alloc(vector.text.length);
  sourceText.writeByteArray(new Uint8Array(vector.text));
  current.source = vector.source === 0x80000000 ? 0x80000000 :
      sourceText.toUInt32();
  const result = dispatch(ptr(0x12345678));
  rows.push('name=' + vector.name + ' result=' + hex32(result) +
            ' events=' + events);
}
send({done: true, rows});
