const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(va) { return moduleBase.add(va - 0x400000); }

const isLeadByte = new NativeFunction(
    Process.getModuleByName('kernel32.dll').getExportByName('IsDBCSLeadByte'),
    'int', ['uint8'], 'stdcall');
keepAlive.push(isLeadByte);
for (let value = 0; value < 256; value += 1) {
  if (isLeadByte(value) !== 0) {
    const slot = address(0x4bcde9 + value);
    slot.writeU8(slot.readU8() | 4);
  }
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
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function writeString(pointer, text) {
  pointer.writeUtf8String(text);
  pointer.add(text.length).writeU8(0);
}

function hexText(pointer) {
  let result = '';
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

let trace = '';
let currentModulePath = '';
const modulePathCallback = new NativeCallback((_module, path, capacity) => {
  trace += 'module:' + (capacity >>> 0) + ';';
  const maximum = Math.max((capacity >>> 0) - 1, 0);
  const length = Math.min(currentModulePath.length, maximum);
  path.writeUtf8String(currentModulePath.substring(0, length));
  path.add(length).writeU8(0);
  return length;
}, 'uint', ['pointer', 'pointer', 'uint'], 'stdcall');
const allocator = new NativeCallback(size => {
  trace += 'alloc:' + (size >>> 0) + ';';
  const block = Memory.alloc(Math.max(size >>> 0, 1));
  keepAlive.push(block);
  return block;
}, 'pointer', ['uint'], 'mscdecl');
keepAlive.push(modulePathCallback, allocator);

const modulePathExport = Process.getModuleByName('kernel32.dll')
    .getExportByName('GetModuleFileNameA');
Interceptor.replace(modulePathExport, modulePathCallback);
Interceptor.replace(address(0x482890), allocator);
const initializeCommandLine = new NativeFunction(
    address(0x4830c0), 'void', [], 'mscdecl');
keepAlive.push(initializeCommandLine);
const commandLineSlot = address(0x4bd888);
const modulePathSlot = address(0x4bcc84);
const argumentVectorSlot = address(0x4bcc6c);
const argumentCountSlot = address(0x4bcc68);
const fixedModuleBuffer = address(0x4bccd8);
const fixedModuleBufferSize = 0x104;
muteNativeAudioImports();

try {
  const rows = vectors.map(vector => {
    const command = Memory.alloc(Math.max(vector.command.length + 1, 1));
    writeString(command, vector.command);
    keepAlive.push(command);
    commandLineSlot.writePointer(command);
    modulePathSlot.writePointer(ptr(0));
    argumentVectorSlot.writePointer(ptr(0));
    argumentCountSlot.writeS32(0);
    fixedModuleBuffer.writeByteArray(
        new Array(fixedModuleBufferSize).fill(0));
    currentModulePath = vector.modulePath;
    trace = '';

    initializeCommandLine();

    const joinedModulePath = modulePathSlot.readPointer()
        .equals(fixedModuleBuffer) ? 'fixed' : 'other';
    const argumentVector = argumentVectorSlot.readPointer();
    let argv = 'null';
    if (!argumentVector.isNull()) {
      const values = [];
      for (let index = 0; ; index += 1) {
        const value = argumentVector.add(index * 4).readPointer();
        if (value.isNull()) break;
        values.push(hexText(value));
      }
      argv = values.join(',');
    }
    return 'name=' + vector.name + ' trace=' + trace + ' module=' +
        joinedModulePath + ':' + hexText(fixedModuleBuffer) + ' argv=' +
        argv + ' argc=' + argumentCountSlot.readS32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
