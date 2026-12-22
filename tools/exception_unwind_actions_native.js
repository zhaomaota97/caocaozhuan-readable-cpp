const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return u32(value).toString(16).padStart(8, '0').toUpperCase();
}
function event(text) { trace += text + ';'; }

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
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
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

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeFrameCallWrapper(entryAddress) {
  const code = [
    0x53,                         // push ebx
    0x56,                         // push esi
    0x57,                         // push edi
    0x55,                         // push ebp
    0x8B, 0x7C, 0x24, 0x14,       // mov edi, [esp + 20]
    0x8B, 0xEF,                   // mov ebp, edi
    0xB8, 0, 0, 0, 0,             // mov eax, entry
    0xFF, 0xD0,                   // call eax
    0x5D,                         // pop ebp
    0x5F,                         // pop edi
    0x5E,                         // pop esi
    0x5B,                         // pop ebx
    0xC3,                         // ret
  ];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  trampoline.add(11).writePointer(entryAddress);
  const wrapper = new NativeFunction(
      trampoline, 'uint32', ['pointer'], 'mscdecl');
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

muteNativeAudioImports();

const objectTargets = [...new Set(vectors
    .filter(vector => vector.mode !== 'stored_value')
    .map(vector => vector.target))];
const valueTargets = [...new Set(vectors
    .filter(vector => vector.mode === 'stored_value')
    .map(vector => vector.target))];

for (const target of objectTargets) {
  const callback = new NativeCallback(receiver => {
    if (current !== null) {
      event('target=' + current.target + ';receiver=' + hex32(receiver));
      current.observedReceiver = u32(receiver);
      current.calls += 1;
    }
    return current === null ? 0 : current.result;
  }, 'uint32', ['pointer'], 'mscdecl');
  keepAlive.push(callback);
  Interceptor.replace(
      address(target), makeThiscallCallbackWrapper(callback, 0));
}

for (const target of valueTargets) {
  const callback = new NativeCallback(value => {
    if (current !== null) {
      event('target=' + current.target + ';value=' + hex32(value));
      current.observedValue = u32(value);
      current.calls += 1;
    }
    return current === null ? 0 : current.result;
  }, 'uint32', ['uint32'], 'mscdecl');
  keepAlive.push(callback);
  Interceptor.replace(
      address(target), makeCdeclCallbackWrapper(callback, 1));
}

const entryWrappers = new Map();
for (const vector of vectors) {
  if (!entryWrappers.has(vector.entry))
    entryWrappers.set(vector.entry, makeFrameCallWrapper(address(vector.entry)));
}

const storage = Memory.alloc(0x5000);
const frame = storage.add(0x2000);
const frameValue = frame.toUInt32();

function snapshot(vector) {
  current = {
    target: vector.target,
    result: vector.result,
    observedReceiver: 0,
    observedValue: 0,
    calls: 0,
  };
  trace = '';
  let stored = vector.stored_value >>> 0;
  if (vector.variant === 'relative') stored = frameValue + stored;
  frame.sub(vector.frame_offset).writeU32(stored);
  const returned = u32(entryWrappers.get(vector.entry)(frame));
  if (current.calls !== 1) {
    throw new Error('target call count mismatch for ' + vector.name +
        ' entry=' + hex32(vector.entry) + ' returned=' + hex32(returned) +
        ' trace=' + trace);
  }
  let observed = current.observedValue;
  if (vector.mode !== 'stored_value') {
    observed = (vector.mode === 'slot_address' || vector.variant === 'relative')
        ? u32(current.observedReceiver - frameValue)
        : current.observedReceiver;
  }
  if (returned !== current.result) {
    throw new Error('return mismatch for ' + vector.name);
  }
  current = null;
  return 'name=' + vector.name + ' return=' + hex32(returned) +
      ' target=' + hex32(vector.target) + ' operand=' + hex32(observed);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
