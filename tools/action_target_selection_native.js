const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, '0'); }
function hex16(value) { return (u32(value) & 0xffff).toString(16).padStart(4, '0'); }
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) {
  events += text + ';';
}
function pair(pointer) {
  return hex8(pointer.readU8()) + hex8(pointer.add(1).readU8());
}
function record(pointer) {
  if (pointer.equals(current.source)) return 'source';
  return 'unit';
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
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, 'rw-');
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const variantCallback = new NativeCallback(_ecx => {
  event('variant:source');
  return current.variant & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const lowClassCallback = new NativeCallback(_ecx => {
  const value = (current.source.add(4).readU8() < 0x23) ? 1 : 0;
  event('low:source:' + value);
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const maskCallback = new NativeCallback((_ecx, mask) => {
  const wanted = mask & 0xff;
  const value = ((current.source.add(0x0d).readU8() & wanted) === wanted) ? 1 : 0;
  event('mask:source:' + hex8(wanted) + ':' + value);
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const statusCallback = new NativeCallback(_ecx => {
  const value = current.source.add(0x0e).readU8();
  event('status:source:' + hex8(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const recordMaskCallback = new NativeCallback((_ecx, mask) => {
  const wanted = mask & 0xff;
  const value = (current.source.add(0x1e).readU8() & wanted) !== 0 ? 1 : 0;
  event('mask1e:source:' + hex8(wanted) + ':' + value);
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const adjustedCallback = new NativeCallback(_ecx => {
  event('adjusted:source');
  return current.adjusted & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const rangeCallback = new NativeCallback(
    (_ecx, start, budget, flags, x, y, adjacency) => {
  event('range:' + pair(start) + ':' + hex8(budget) + ':' + hex8(flags) + ':' +
        hex8(x) + ':' + hex8(y) + ':' + hex32(adjacency));
  return 0;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint', 'uint', 'int'],
   'mscdecl');
const neutralCallback = new NativeCallback(_ecx => {
  const value = current.source.add(5).readU8() === 0 ? 1 : 0;
  event('neutral:source:' + value);
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const modeCallback = new NativeCallback((_ecx, value) => {
  event('mode:map:' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const flagCallback = new NativeCallback((_ecx, value) => {
  event('flag:map:' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const selectedCallback = new NativeCallback(_ecx => {
  const value = current.selected[current.selectionIndex] || [0xff, 0];
  current.selectionIndex += 1;
  current.selection.writeByteArray(value);
  event('selected:' + pair(current.selection));
  return current.selection;
}, 'pointer', ['pointer'], 'mscdecl');
const copyCallback = new NativeCallback((destination, source) => {
  destination.writeByteArray(source.readByteArray(2));
  event('copy:' + pair(source));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const availableCallback = new NativeCallback((_ecx, coordinates) => {
  const key = coordinates.readU8() | (coordinates.add(1).readU8() << 8);
  const value = current.targets.has(key) ? current.targets.get(key) : 0;
  event('available:' + pair(coordinates) + ':' + hex8(value));
  return value;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const containerCallback = new NativeCallback((_ecx, offset, first, count) => {
  event('container:004aeb38:' + hex32(offset) + ':' + hex32(first) + ':' +
        hex32(count));
  return current.map;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const occupantCallback = new NativeCallback(coordinates => {
  const key = coordinates.readU8() | (coordinates.add(1).readU8() << 8);
  const value = current.occupants.has(key) ? current.occupants.get(key) : 0xff;
  event('occupant:' + pair(coordinates) + ':' + hex8(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const soundCallback = new NativeCallback((_ecx, sound, restart) => {
  event('sound:' + hex8(sound) + ':' + hex8(restart));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const messageCallback = new NativeCallback((mode, text) => {
  event('message:' + hex8(mode) + ':' + hex32(text.toUInt32()).toUpperCase());
  return 1;
}, 'uint', ['uint', 'pointer'], 'mscdecl');
const dispatchCallback = new NativeCallback((_ecx, coordinates, first, second) => {
  event('dispatch:' + pair(coordinates) + ':' + hex32(first) + ':' +
        hex32(second));
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const outlineCallback = new NativeCallback(
    (_ecx, coordinates, pattern, include) => {
  event('outline:map:' + hex16(coordinates) + ':' + hex8(pattern) + ':' +
        hex8(include));
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const refreshCallback = new NativeCallback(_ecx => { event('refresh:map'); },
                                           'void', ['pointer'], 'mscdecl');
const searchCallback = new NativeCallback(
    (_ecx, target, start, budget, finalize) => {
  event('path:' + pair(target) + ':' + pair(start) + ':' + hex8(budget) + ':' +
        hex8(finalize));
  return current.path;
}, 'pointer', ['pointer', 'pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const clearMarkerCallback = new NativeCallback(_ecx => { event('clear:source'); },
                                               'void', ['pointer'], 'mscdecl');
const neighborCallback = new NativeCallback((coordinates, direction) => {
  const offsets = [[0, -1], [1, 0], [0, 1], [-1, 0],
                   [1, -1], [1, 1], [-1, 1], [-1, -1]];
  let x = 0xff;
  let y = 0;
  if (direction < 8) {
    const nextX = coordinates.readU8() + offsets[direction][0];
    const nextY = coordinates.add(1).readU8() + offsets[direction][1];
    if (nextX >= 0 && nextX < 16 && nextY >= 0 && nextY < 16) {
      x = nextX;
      y = nextY;
    }
  }
  current.neighbor.writeU8(x);
  current.neighbor.add(1).writeU8(y);
  event('neighbor:' + hex8(x) + hex8(y) + ':' + hex8(direction));
  return current.neighbor;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const advanceCallback = new NativeCallback((_ecx, direction) => {
  event('advance:source:' + hex8(direction));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const equalCallback = new NativeCallback((left, right) => {
  const value = left.readU8() === right.readU8() &&
      left.add(1).readU8() === right.add(1).readU8() ? 1 : 0;
  event('equal:' + pair(left) + ':' + pair(right) + ':' + value);
  return value;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const refreshMarkerCallback = new NativeCallback(_ecx => {
  event('marker:source');
}, 'void', ['pointer'], 'mscdecl');
const bitsCallback = new NativeCallback((_ecx, value) => {
  current.source.add(0x0d).writeU8(
      current.source.add(0x0d).readU8() | (value & 0xff));
  event('bits:source:' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

Interceptor.replace(address(0x43f8be),
                    makeThiscallCallbackWrapper(variantCallback, 0));
Interceptor.replace(address(0x406710),
                    makeThiscallCallbackWrapper(lowClassCallback, 0));
Interceptor.replace(address(0x425af0),
                    makeThiscallCallbackWrapper(maskCallback, 1));
Interceptor.replace(address(0x425ad0),
                    makeThiscallCallbackWrapper(statusCallback, 0));
Interceptor.replace(address(0x4066e0),
                    makeThiscallCallbackWrapper(recordMaskCallback, 1));
Interceptor.replace(address(0x43f74f),
                    makeThiscallCallbackWrapper(adjustedCallback, 0));
Interceptor.replace(address(0x438308),
                    makeThiscallCallbackWrapper(rangeCallback, 6));
Interceptor.replace(address(0x43ff54),
                    makeThiscallCallbackWrapper(neutralCallback, 0));
Interceptor.replace(address(0x451c03),
                    makeThiscallCallbackWrapper(modeCallback, 1));
Interceptor.replace(address(0x4350f0),
                    makeThiscallCallbackWrapper(flagCallback, 1));
Interceptor.replace(address(0x4539dc),
                    makeThiscallCallbackWrapper(outlineCallback, 3));
Interceptor.replace(address(0x453b13),
                    makeThiscallCallbackWrapper(refreshCallback, 0));
Interceptor.replace(address(0x45418f),
                    makeThiscallCallbackWrapper(selectedCallback, 0));
Interceptor.replace(address(0x4065a0),
                    makeThiscallCallbackWrapper(copyCallback, 1));
Interceptor.replace(address(0x4401a8),
                    makeThiscallCallbackWrapper(availableCallback, 1));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(containerCallback, 3));
Interceptor.replace(address(0x435884),
                    makeCdeclCallbackWrapper(occupantCallback, 1));
Interceptor.replace(address(0x47467a),
                    makeThiscallCallbackWrapper(soundCallback, 2));
Interceptor.replace(address(0x42f699),
                    makeCdeclCallbackWrapper(messageCallback, 2));
Interceptor.replace(address(0x4350c0),
                    makeThiscallCallbackWrapper(dispatchCallback, 3));
Interceptor.replace(address(0x437e2e),
                    makeThiscallCallbackWrapper(searchCallback, 4));
Interceptor.replace(address(0x442ae4),
                    makeThiscallCallbackWrapper(clearMarkerCallback, 0));
Interceptor.replace(address(0x4359f5),
                    makeCdeclCallbackWrapper(neighborCallback, 2));
Interceptor.replace(address(0x44201b),
                    makeThiscallCallbackWrapper(advanceCallback, 1));
Interceptor.replace(address(0x43b420),
                    makeCdeclCallbackWrapper(equalCallback, 2));
Interceptor.replace(address(0x442abb),
                    makeThiscallCallbackWrapper(refreshMarkerCallback, 0));
Interceptor.replace(address(0x442718),
                    makeThiscallCallbackWrapper(bitsCallback, 1));

const callSelect = new NativeFunction(
    address(0x43d538), 'uint', ['pointer'], 'thiscall');
keepAlive.push(callSelect);
Interceptor.flush();

function snapshot(vector) {
  const source = Memory.alloc(0x24);
  source.writeByteArray(new Array(0x24).fill(0));
  source.add(4).writeU8(vector.sourceClass & 0xff);
  source.add(6).writeByteArray([vector.sourceX & 0xff, vector.sourceY & 0xff]);
  source.add(0x0d).writeU8(vector.sourceFlags & 0xff);
  source.add(0x0e).writeU8(vector.sourceStatus & 0xff);
  source.add(0x1e).writeU8(vector.sourceMask1e & 0xff);
  const map = Memory.alloc(0x4000);
  map.writeByteArray(new Array(0x4000).fill(0xff));
  vector.cells.forEach(([x, y, value]) => {
    map.add(0x12c0 + x + y * 16).writeU8(value & 0xff);
  });
  const path = Memory.alloc(Math.max(0x100, vector.path.length + 1));
  path.writeByteArray(new Array(Math.max(0x100, vector.path.length + 1)).fill(0));
  path.writeByteArray(vector.path);
  current = {
    variant: vector.variant,
    adjusted: vector.adjusted,
    source: source,
    selection: Memory.alloc(2),
    neighbor: Memory.alloc(2),
    map: map,
    path: path,
    selected: vector.selected,
    selectionIndex: 0,
    targets: new Map(vector.targets.map(([x, y, value]) =>
        [x | (y << 8), value])),
    occupants: new Map(vector.occupants.map(([x, y, value]) =>
        [x | (y << 8), value])),
  };
  current.selection.writeByteArray([0xff, 0]);
  events = '';
  moduleBase.add(0x4b4230 - 0x400000).writeU8(vector.global & 0xff);
  moduleBase.add(0x4b422c - 0x400000).writeU8(16);
  try {
    const result = callSelect(source);
    return 'name=' + vector.name + ' result=' + hex32(result) +
        ' source=' + pair(source.add(6)) + ' bits=' +
        hex8(source.add(0x0d).readU8()) + ' events=' + events;
  } catch (error) {
    throw new Error(String(error) + ' events=' + events);
  }
}

try {
  const rows = [];
  for (const vector of vectors) {
    send({progress: vector.name});
    rows.push(snapshot(vector));
  }
  send({done: true, rows: rows});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
