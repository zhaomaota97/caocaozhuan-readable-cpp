const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let renderIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function pointerOffset(pointer, base) {
  return pointer.toUInt32() - base.toUInt32();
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

muteNativeAudioImports();

Interceptor.replace(address(0x47d1f1), new NativeCallback(
    (state, color, tail) => {
      trace += 'configure=' + hex32(state) + ':' + hex32(color) + ':' +
          hex32(tail) + ';';
    }, 'void', ['uint', 'uint', 'uint'], 'mscdecl'));

const lookupValue = new NativeCallback((_receiver, offset, first, count) => {
  trace += 'lookup=' + hex32(offset) + ':' + hex32(first) + ':' +
      hex32(count) + ':' + hex32(offset) + ';';
  return current.imageBase.add(offset);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookupValue, 3));

Interceptor.replace(address(0x47e251), new NativeCallback(
    (x, y, width, height, bitmap) => {
      trace += 'capture=' + hex32(x) + ':' + hex32(y) + ':' +
          hex32(width) + ':' + hex32(height) + ':' +
          hex32(pointerOffset(bitmap, current.imageBase)) + ';';
    }, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl'));

Interceptor.replace(address(0x47fcfd), new NativeCallback(
    (destination, source, size) => {
      trace += 'copy=dest:' +
          hex32(pointerOffset(destination, current.imageBase)) + ':source:' +
          hex32(pointerOffset(source, current.imageBase)) + ':' +
          hex32(size) + ';';
    }, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl'));

Interceptor.replace(address(0x430480), new NativeCallback(
    (pixels, width, height, shade) => {
      trace += 'tint=' +
          hex32(pointerOffset(pixels, current.imageBase)) + ':' +
          hex32(width) + ':' + hex32(height) + ':' + hex32(shade) + ';';
    }, 'void', ['pointer', 'int', 'int', 'uchar'], 'mscdecl'));

Interceptor.replace(address(0x47e09b), new NativeCallback(
    (x, y, width, height, bitmap) => {
      trace += 'draw=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
          ':' + hex32(height) + ':' +
          hex32(pointerOffset(bitmap, current.imageBase)) + ';';
    }, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl'));

const setDeadline = new NativeCallback((_receiver, amount) => {
  trace += 'deadline=' + hex32(amount) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));

Interceptor.replace(address(0x42c4e0), new NativeCallback(() => {
  trace += 'wait;';
}, 'void', [], 'mscdecl'));

const showCursor = new NativeCallback(_receiver => { trace += 'cursor;'; },
                                      'void', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x426066),
                    makeThiscallCallbackWrapper(showCursor, 0));

function installTextByteHook(rva, name) {
  const callback = new NativeCallback((_receiver, value) => {
    trace += name + '=' + hex32(value) + ';';
  }, 'void', ['pointer', 'uint'], 'mscdecl');
  Interceptor.replace(address(rva), makeThiscallCallbackWrapper(callback, 1));
}
installTextByteHook(0x40ed36, 'text-state');
installTextByteHook(0x40ed0a, 'text-shadow');
installTextByteHook(0x40ec84, 'text-color');
installTextByteHook(0x40ecbc, 'text-tail');

const readWord = new NativeCallback(_receiver => {
  trace += 'word;';
  return current.unitWord;
}, 'uint16', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x42a910),
                    makeThiscallCallbackWrapper(readWord, 0));

const readMode = new NativeCallback(_receiver => {
  trace += 'mode;';
  return current.actionMode;
}, 'uchar', ['pointer'], 'mscdecl');
Interceptor.replace(address(0x41c330),
                    makeThiscallCallbackWrapper(readMode, 0));

Interceptor.replace(address(0x42c8b0), new NativeCallback(
    (x, y, text, interactive) => {
      const index = renderIndex++;
      const consumed = index < current.renderSizes.length
          ? current.renderSizes[index] : 1;
      const offset = text.toUInt32() - current.textPointer.toUInt32();
      trace += 'render=' + hex32(x) + ':' + hex32(y) + ':' +
          hex32(offset) + ':' + hex32(text.readU8()) + ':' +
          hex32(interactive) + ':' + hex32(consumed) + ';';
      return consumed;
    }, 'int', ['uint', 'int', 'pointer', 'int'], 'mscdecl'));

Interceptor.replace(address(0x42c646), new NativeCallback(iterations => {
  trace += 'hold=' + hex32(iterations) + ';';
}, 'void', ['int'], 'mscdecl'));

Interceptor.replace(address(0x42c733), new NativeCallback(() => {
  trace += 'hover;';
}, 'void', [], 'mscdecl'));

const drawPositionedText = new NativeFunction(
    address(0x4327ef), 'void',
    ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(drawPositionedText);

function snapshot(vector) {
  current = vector;
  trace = '';
  renderIndex = 0;
  current.imageBase = Memory.alloc(0x21000);
  current.textPointer = Memory.alloc(vector.text.length);
  current.textPointer.writeByteArray(new Uint8Array(vector.text));
  const receiver = Memory.alloc(0x6c);
  receiver.writeByteArray(new Uint8Array(0x6c));
  receiver.add(0x60).writeU32(vector.x);
  receiver.add(0x64).writeU32(vector.y);
  receiver.add(0x68).writeU32(vector.transition);
  drawPositionedText(receiver, current.textPointer, vector.first,
                     vector.second, vector.third);
  return 'name=' + vector.name + ' state=' +
      hex32(receiver.add(0x60).readU32()) + ':' +
      hex32(receiver.add(0x64).readU32()) + ':' +
      hex32(receiver.add(0x68).readU32()) + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
