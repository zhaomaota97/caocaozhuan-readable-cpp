const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function hexBytes(source, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += source.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}
function hexText(source) {
  let result = '';
  for (let index = 0; source.add(index).readU8() !== 0; index += 1) {
    result += source.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}
function readText(source) {
  let result = '';
  for (let index = 0; source.add(index).readU8() !== 0; index += 1) {
    result += String.fromCharCode(source.add(index).readU8());
  }
  return result;
}
function copyText(destination, source) {
  let index = 0;
  do {
    const value = source.add(index).readU8();
    destination.add(index).writeU8(value);
    index += 1;
    if (value === 0) return destination;
  } while (true);
}
function compareText(left, right) {
  for (let index = 0; ; index += 1) {
    const first = left.add(index).readU8();
    const second = right.add(index).readU8();
    if (first !== second) return first - second;
    if (first === 0) return 0;
  }
}
function crc32(source, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= source.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function patchIat(rva, callback) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

const gameClientRectangle = new NativeCallback((window, rectangle) => {
  const vector = current;
  trace += 'client=' + hex32(window) + ':' + hex32(vector.client_left) +
      ':' + hex32(vector.client_top) + ':' + hex32(vector.client_right) +
      ':' + hex32(vector.client_bottom) + ';';
  rectangle.writeS32(vector.client_left | 0);
  rectangle.add(4).writeS32(vector.client_top | 0);
  rectangle.add(8).writeS32(vector.client_right | 0);
  rectangle.add(12).writeS32(vector.client_bottom | 0);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const textLength = new NativeCallback((_text) => {
  trace += 'strlen=' + hex32(current.text.length) + ';';
  return current.text.length | 0;
}, 'int', ['pointer'], 'stdcall');
const moveWindow = new NativeCallback(
    (window, x, y, width, height, repaint) => {
      trace += 'move=' + hex32(window) + ':' + hex32(x) + ':' + hex32(y) +
          ':' + hex32(width) + ':' + hex32(height) + ':' +
          hex32(repaint) + ';';
      return 1;
    }, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  trace += 'show=' + hex32(window) + ':' + hex32(command) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const updateWindow = new NativeCallback((window) => {
  trace += 'update=' + hex32(window) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
keepAlive.push(gameClientRectangle, textLength, moveWindow, showWindow,
               updateWindow);
patchIat(__GET_CLIENT_RECT_IAT__, gameClientRectangle);
patchIat(__LSTRLEN_IAT__, textLength);
patchIat(__MOVE_WINDOW_IAT__, moveWindow);
patchIat(__SHOW_WINDOW_IAT__, showWindow);
patchIat(__UPDATE_WINDOW_IAT__, updateWindow);

const lookUpRecord = new NativeCallback((index) => {
  const vector = current;
  trace += 'record=' + hex32(index) + ':' + hex32(vector.record_04) + ':' +
      hex32(vector.record_06) + ':' + hex32(vector.record_08) + ';';
  return current.record;
}, 'pointer', ['uint'], 'mscdecl');
const transform = new NativeCallback((x, y, layer) => {
  trace += 'transform=' + hex32(x.readU16()) + ':' + hex32(y.readU16()) +
      ':' + hex32(layer & 0xffff) + ';';
  x.writeU16(current.transformed_x & 0xffff);
  y.writeU16(current.transformed_y & 0xffff);
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const actionPhase = new NativeCallback((object) => {
  trace += 'action=' + hex32(object) + ':' + hex32(current.action_phase) + ';';
  return current.action_phase & 0xffff;
}, 'uint', ['pointer'], 'thiscall');
const hidePopup = new NativeCallback((object) => {
  trace += 'hide;show=' + hex32(current.popup_window) + ':00000000;';
  if (object.add(0x08).readU32() === 0) object.add(0x08).writeU32(1);
}, 'void', ['pointer'], 'thiscall');
const drawFrame = new NativeCallback(() => {
  trace += 'frame;';
}, 'void', [], 'mscdecl');
const drawBody = new NativeCallback((_object, text, length) => {
  trace += 'body=' + hexText(text) + ':' + hex32(length) + ';';
  return current.body_width | 0;
}, 'int', ['pointer', 'pointer', 'int'], 'mscdecl');
const interaction = new NativeCallback((object) => {
  trace += 'interaction=' + hex32(object) + ':' +
      hex32(current.interaction) + ';';
  return current.interaction >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const compare = new NativeCallback((left, right) => {
  const result = compareText(left, right);
  trace += 'compare=' + (result === 0 ? 'eq' : 'ne') + ';';
  return result;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const mapWidth = new NativeCallback((object) => {
  trace += 'map=' + hex32(object) + ':' + hex32(current.map_width) + ';';
  return current.map_width >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const copy = new NativeCallback((destination, source) => {
  trace += 'copy=' + hexText(source) + ';';
  return copyText(destination, source);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

Interceptor.replace(address(0x426aa8),
                    makeCdeclCallbackWrapper(lookUpRecord, 1));
Interceptor.replace(address(0x4272c5),
                    makeCdeclCallbackWrapper(transform, 3));
Interceptor.replace(address(0x40d261), actionPhase);
Interceptor.replace(address(0x460b9e), hidePopup);
Interceptor.replace(address(0x460c6c), drawFrame);
Interceptor.replace(address(0x460bcb),
                    makeThiscallCallbackWrapper(drawBody, 2));
Interceptor.replace(address(0x425c0d), interaction);
Interceptor.replace(address(0x47fcc3),
                    makeCdeclCallbackWrapper(compare, 2));
Interceptor.replace(address(0x455e44), mapWidth);
Interceptor.replace(address(0x47fc7d),
                    makeCdeclCallbackWrapper(copy, 2));

const target = new NativeFunction(
    address(0x460936), 'void', ['pointer', 'pointer', 'uint16'], 'thiscall');
keepAlive.push(target);

function writeBytes(pointer, size, source) {
  const bytes = new Array(size).fill(0);
  for (let index = 0; index < source.length; index += 1) {
    bytes[index] = source[index];
  }
  pointer.writeByteArray(bytes);
}

function snapshot(vector) {
  current = vector;
  trace = '';
  const object = Memory.alloc(0x180);
  const record = Memory.alloc(0x40);
  const map = Memory.alloc(0x40);
  const input = Memory.alloc(0x100);
  const initial = Memory.alloc(0x100);
  writeBytes(object, 0x180, []);
  writeBytes(record, 0x40, []);
  writeBytes(map, 0x40, []);
  writeBytes(input, 0x100, vector.text);
  writeBytes(initial, 0x100, vector.initial_text);
  for (let index = 0; index < 0x180; index += 1) {
    object.add(index).writeU8((index * 17 + 3) & 0xff);
  }
  for (let index = 0; index < 0x40; index += 1) {
    record.add(index).writeU8((index * 7 + 0x11) & 0xff);
    map.add(index).writeU8((index * 5 + 0x21) & 0xff);
  }
  record.add(0x04).writeU32(vector.record_04 >>> 0);
  record.add(0x06).writeU32(vector.record_06 >>> 0);
  record.add(0x08).writeU32(vector.record_08 >>> 0);
  map.add(0x14).writeU32(vector.map_width >>> 0);
  address(0x4b6a68).writePointer(ptr(vector.game_window >>> 0));
  address(0x4b5ff0).writePointer(ptr(vector.popup_window >>> 0));
  address(0x48687c).writeU32(vector.popup_height >>> 0);
  object.add(0x00).writeU32(vector.anchor_x >>> 0);
  object.add(0x04).writeU32(vector.anchor_y >>> 0);
  object.add(0x08).writeU32(vector.marker >>> 0);
  for (let index = 0; index < 0x100; index += 1) {
    object.add(0x0c + index).writeU8(initial.add(index).readU8());
  }
  current.record = record;
  current.input = input;
  target(object, input, vector.record_index & 0xffff);
  const popupText = object.add(0x0c);
  return 'name=' + vector.case + ' trace=' + trace +
      ' object=' + hex32(crc32(object, 0x180)) +
      ' head=' + hexBytes(object, 0x10) + ' text=' + hexText(popupText);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
