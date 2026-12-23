const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function bitmapHex(pointer, count) {
  let output = '';
  for (let index = 0; index < count; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
}

function append(event) {
  if (events.length !== 0) events += '|';
  events += event;
}

function muteAudio() {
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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallInvoker(target) {
  const code = [
    0x55, 0x89, 0xe5, 0xb9, 0x78, 0x56, 0x34, 0x12,
    0xff, 0x75, 0x10, 0xff, 0x75, 0x0c, 0xff, 0x75, 0x08,
    0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x0c, 0x00
  ];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(18).writeS32(target.sub(stub.add(22)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteAudio();

const dispatchDouble = new NativeCallback((character, output) => {
  append('D2:' + hex32(character));
  for (let index = 0; index < 0x20; index += 1) {
    output.add(index).writeU8(
        ((character & 0xff) + index * 0x13 + 0xa5) & 0xff);
  }
}, 'void', ['uint', 'pointer'], 'mscdecl');

const configure = new NativeCallback((state, color, tail) => {
  append('C:' + hex32(state) + ':' + hex32(color) + ':' + hex32(tail));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');

const draw = new NativeCallback((x, y, width, height, bitmap) => {
  if (width > 0x10) {
    append('U:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
           hex32(height));
    return;
  }
  const count = (width / 8) * height;
  append('M:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
         hex32(height) + ':' + bitmapHex(bitmap, count));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'stdcall');

keepAlive.push(dispatchDouble, configure, draw);
Interceptor.replace(address(0x47e698), dispatchDouble);
Interceptor.replace(address(0x47d239), configure);
Interceptor.replace(address(0x4806bd), draw);
Interceptor.flush();

const drawCharacter = new NativeFunction(
    makeThiscallInvoker(address(0x4806e4)), 'void',
    ['int', 'int', 'uint'], 'stdcall');
keepAlive.push(drawCharacter);

function snapshot(vector) {
  try {
    events = '';
    address(0x48ece8).writeU32(vector.color);
    address(0x48ecec).writeU32(vector.tail);
    address(0x48ecf0).writeU32(vector.surfaceState);
    address(0x4bcc3c).writeU8(vector.stretch & 0xff);
    drawCharacter(vector.x | 0, vector.y | 0, vector.character);
    return 'name=' + vector.name + ' events=' + events;
  } catch (error) {
    throw new Error(vector.name + ': ' + (error.stack || String(error)) +
                    ' events=' + events);
  }
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error)});
}
