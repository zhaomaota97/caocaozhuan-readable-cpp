const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

function hex4(value) {
  const word = ptr(value).toUInt32() & 0xffff;
  return word.toString(16).padStart(4, '0').toUpperCase();
}

const readState = new NativeFunction(
    address(0x00418E70), 'uint', ['pointer'], 'thiscall');
const readField04 = new NativeFunction(
    address(0x0042AA20), 'uint', ['pointer'], 'thiscall');
const readField06 = new NativeFunction(
    address(0x0042ADD0), 'uint', ['pointer'], 'thiscall');
const readField0a = new NativeFunction(
    address(0x0042ACF0), 'uint', ['pointer'], 'thiscall');
const readField0c = new NativeFunction(
    address(0x0042AD10), 'uint', ['pointer'], 'thiscall');
const writeFirst = new NativeFunction(
    address(0x0040E180), 'void', ['pointer', 'uint'], 'thiscall');
const write2c = new NativeFunction(
    address(0x0042AF30), 'void', ['pointer', 'uint'], 'thiscall');
const writeState = new NativeFunction(
    address(0x0042AF90), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(readState, readField04, readField06, readField0a, readField0c,
               writeFirst, write2c, writeState);

function describeRead(result, record) {
  const highMatches =
      ((result >>> 16) === (record.toUInt32() >>> 16)) ? '1' : '0';
  return hex4(result) + '/' + highMatches;
}

function memoryDigest(record) {
  const bytes = new Uint8Array(record.readByteArray(0x40));
  let digest = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; index++) {
    digest = Math.imul(digest ^ bytes[index], 16777619) >>> 0;
  }
  return digest;
}

function run(vector) {
  const record = Memory.alloc(0x40);
  record.writeByteArray(new Uint8Array(0x40).fill(vector.pattern & 0xff));
  record.add(0x30).writeU16(vector.state);
  record.add(0x04).writeU16(vector.field04);
  record.add(0x06).writeU16(vector.field06);
  record.add(0x0a).writeU16(vector.field0a);
  record.add(0x0c).writeU16(vector.field0c);

  const state = readState(record);
  const field04 = readField04(record);
  const field06 = readField06(record);
  const field0a = readField0a(record);
  const field0c = readField0c(record);

  writeFirst(record, vector.writeFirst);
  write2c(record, vector.write2c);
  writeState(record, vector.writeState);

  return vector.name +
      ' ret30=' + describeRead(state, record) +
      ' ret04=' + describeRead(field04, record) +
      ' ret06=' + describeRead(field06, record) +
      ' ret0a=' + describeRead(field0a, record) +
      ' ret0c=' + describeRead(field0c, record) +
      ' digest=' + hex8(memoryDigest(record));
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
