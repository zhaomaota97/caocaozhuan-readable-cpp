'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

function hexByte(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
}

const isLeadByte = new NativeFunction(
    Process.getModuleByName('kernel32.dll').getExportByName('IsDBCSLeadByte'),
    'int', ['uint8'], 'stdcall');
keepAlive.push(isLeadByte);
Memory.protect(base.add(0x8000), Process.pageSize, 'rw-');
for (let value = 0; value < 256; value += 1) {
  if (isLeadByte(value) !== 0) {
    const slot = base.add(0x8de1 + value);
    slot.writeU8(slot.readU8() | 4);
  }
}

function makeParserStub(command, output, characterCount, argv,
                        argumentCount) {
  const stub = Memory.alloc(64);
  Memory.protect(stub, 64, 'rwx');
  stub.writeU8(0xb8);
  stub.add(1).writeU32(command.toInt32() >>> 0);
  stub.add(5).writeU8(0xb9);
  stub.add(6).writeU32(output.toInt32() >>> 0);
  stub.add(10).writeU8(0xbe);
  stub.add(11).writeU32(characterCount.toInt32() >>> 0);
  stub.add(15).writeU8(0x68);
  stub.add(16).writeU32(argumentCount.toInt32() >>> 0);
  stub.add(20).writeU8(0x68);
  stub.add(21).writeU32(argv.toInt32() >>> 0);
  stub.add(25).writeU8(0xe8);
  const relative = base.add(0x1d11).toInt32() - stub.add(30).toInt32();
  stub.add(26).writeS32(relative);
  stub.add(30).writeU8(0x83);
  stub.add(31).writeU8(0xc4);
  stub.add(32).writeU8(0x08);
  stub.add(33).writeU8(0xc3);
  return stub;
}

function snapshot(vector) {
  const command = Memory.alloc(vector.command.length + 1);
  command.writeByteArray(vector.command);
  command.add(vector.command.length).writeU8(0);
  const output = Memory.alloc(2048);
  output.writeByteArray(new Array(2048).fill(0xcd));
  const argv = Memory.alloc(64 * 4);
  argv.writeByteArray(new Array(64 * 4).fill(0xcd));
  const argumentCount = Memory.alloc(4);
  const characterCount = Memory.alloc(4);
  argumentCount.writeS32(-1);
  characterCount.writeS32(-1);

  const stub = makeParserStub(command,
      vector.outputEnabled ? output : ptr(0), characterCount,
      vector.argvEnabled ? argv : ptr(0), argumentCount);
  const parser = new NativeFunction(stub, 'void', [], 'mscdecl');
  keepAlive.push(stub, parser);
  parser();

  const argc = argumentCount.readS32();
  const chars = characterCount.readS32();
  let trace = 'name=' + vector.name + ' argc=' + argc + ' chars=' + chars +
      ' argv=';
  if (!vector.argvEnabled) {
    trace += 'null';
  } else {
    for (let index = 0; index < argc; index += 1) {
      if (index !== 0) trace += ',';
      const entry = argv.add(index * 4).readPointer();
      trace += entry.isNull() ? 'null' : entry.sub(output).toInt32();
    }
  }
  trace += ' buffer=';
  if (!vector.outputEnabled) {
    trace += 'null';
  } else {
    if (chars < 0 || chars > 2048) {
      throw new Error('invalid character count ' + chars);
    }
    for (let index = 0; index < chars; index += 1) {
      trace += hexByte(output.add(index).readU8());
    }
  }
  return trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
