'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let allocatedSize = 0;
const modulePathText = [0x43, 0x3a, 0x2f, 0x43, 0x61, 0x6f, 0x63, 0x61,
                        0x6f, 0x2f, 0x45, 0x6b, 0x64, 0x35, 0x2e, 0x65,
                        0x78, 0x65];

const allocation = Memory.alloc(0x1000);
const modulePath = base.add(0xa190);
const compatibility = base.add(0xa294);
const initialized = base.add(0xa94c);
const processCommandLine = base.add(0xa954);
const modulePathPointer = base.add(0xa168);
const argumentVector = base.add(0xa150);
const argumentCount = base.add(0xa14c);

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexByte(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
}

function replaceEntry(target, replacement) {
  Memory.protect(target, Process.pageSize, 'rwx');
  const original = target.readByteArray(6);
  const address = replacement.toUInt32() >>> 0;
  target.writeByteArray([
    0x68,
    address & 0xff,
    (address >>> 8) & 0xff,
    (address >>> 16) & 0xff,
    (address >>> 24) & 0xff,
    0xc3,
  ]);
  return original;
}

const initialize = new NativeCallback(() => {
  trace += 'initialize=yes;';
  return 0;
}, 'uint32', [], 'mscdecl');

const getModuleFileName = new NativeCallback((_module, path, capacity) => {
  if (modulePathText.length >= (capacity >>> 0)) return 0;
  path.writeByteArray(modulePathText);
  path.add(modulePathText.length).writeU8(0);
  current.module_length = modulePathText.length;
  return current.module_length;
}, 'uint32', ['pointer', 'pointer', 'uint32'], 'stdcall');

const allocate = new NativeCallback(size => {
  allocatedSize = size >>> 0;
  const succeeds = current.allocation_succeeds;
  trace += 'allocate=' + hex32(size) + ':' + (succeeds ? 'yes;' : 'no;');
  return succeeds ? allocation : ptr(0);
}, 'pointer', ['uint32'], 'mscdecl');

keepAlive.push(initialize, getModuleFileName, allocate);
const targets = [base.add(0x3147), base.add(0x3e52)];
const originals = [
  replaceEntry(targets[0], initialize),
  replaceEntry(targets[1], allocate),
];
const modulePathImport = base.add(0x7004);
const originalModulePathImport = modulePathImport.readPointer();
Memory.protect(modulePathImport, Process.pageSize, 'rwx');
modulePathImport.writePointer(getModuleFileName);

const isLeadByte = new NativeFunction(
    Process.getModuleByName('kernel32.dll').getExportByName('IsDBCSLeadByte'),
    'int', ['uint8'], 'stdcall');
keepAlive.push(isLeadByte);
for (let value = 0; value < 256; value += 1) {
  if (isLeadByte(value) !== 0) {
    const slot = base.add(0xa601 + value);
    slot.writeU8(slot.readU8() | 4);
  }
}

const initializeArguments = new NativeFunction(
    base.add(0x2042), 'int', [], 'mscdecl');
keepAlive.push(initializeArguments);

function label(pointer) {
  if (pointer.isNull()) return 'null';
  const value = pointer.toUInt32() >>> 0;
  if (value === modulePath.toUInt32()) return 'module-path';
  if (value === allocation.toUInt32()) return 'allocation';
  const allocationStart = allocation.toUInt32() >>> 0;
  if (value >= allocationStart && value < allocationStart + 0x1000) {
    return 'allocation+' + hex32(value - allocationStart);
  }
  if (current.command_buffer !== null &&
      value === current.command_buffer.toUInt32()) return 'command';
  return hex32(value);
}

function snapshot(vector) {
  current = vector;
  trace = '';
  allocatedSize = 0;
  current.module_length = 0;
  const length = vector.command === null ? 0 : vector.command.length;
  current.command_buffer = Memory.alloc(length + 1);
  if (vector.command !== null) current.command_buffer.writeByteArray(vector.command);
  current.command_buffer.add(length).writeU8(0);

  initialized.writeU32(vector.initialized >>> 0);
  compatibility.writeU8(0x5a);
  modulePath.writeByteArray(new Array(0x104).fill(0x5a));
  processCommandLine.writePointer(vector.command === null
      ? ptr(0) : current.command_buffer);
  modulePathPointer.writePointer(ptr(0));
  argumentVector.writePointer(ptr(0xcdcdcdcd));
  argumentCount.writeS32(0x12345678);
  allocation.writeByteArray(new Array(0x1000).fill(0xa5));

  const result = initializeArguments();
  const selectedModule = modulePathPointer.readPointer();
  const selectedCommand = processCommandLine.readPointer();
  const table = argumentVector.readPointer();
  const argc = argumentCount.readS32();
  let memory = 'null';
  if (!table.isNull() && table.toUInt32() === allocation.toUInt32()) {
    const tableBytes = (argc >>> 0) * 4;
    memory = '';
    for (let index = 0; index < argc; index += 1) {
      if (index !== 0) memory += ',';
      memory += label(allocation.add(index * 4).readPointer());
    }
    memory += ':';
    for (let offset = tableBytes; offset < allocatedSize; offset += 1) {
      memory += hexByte(allocation.add(offset).readU8());
    }
  }
  return vector.name + '|init=' + trace +
      'compat=' + hexByte(compatibility.readU8()) +
      ';module=' + label(selectedModule) +
      ';module-data=' + (() => {
        let bytes = '';
        for (let index = 0; index <= current.module_length; index += 1) {
          bytes += hexByte(modulePath.add(index).readU8());
        }
        return bytes;
      })() +
      ';command=' + label(selectedCommand) +
      ';arguments=' + label(table) +
      ';argc=' + argc +
      ';memory=' + memory +
      ';result=' + hex32(result) + ';';
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
} finally {
  Memory.protect(modulePathImport, Process.pageSize, 'rwx');
  modulePathImport.writePointer(originalModulePathImport);
  for (let index = 0; index < targets.length; index += 1) {
    Memory.protect(targets[index], Process.pageSize, 'rwx');
    targets[index].writeByteArray(originals[index]);
  }
}
