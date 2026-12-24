const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}

const exceptionListCode = [0x64, 0xa1, 0, 0, 0, 0, 0xc3];
const exceptionListStub = Memory.alloc(exceptionListCode.length);
Memory.patchCode(exceptionListStub, exceptionListCode.length,
                 cursor => cursor.writeByteArray(exceptionListCode));
const getExceptionList = new NativeFunction(
    exceptionListStub, 'pointer', [], 'mscdecl');
keepAlive.push(exceptionListStub, getExceptionList);

const invoke = new NativeFunction(
    address(0x00482670), 'uint32', ['pointer'], 'mscdecl');
keepAlive.push(invoke);

function makeDestructor(vector) {
  const capture = Memory.alloc(4);
  const callFlag = Memory.alloc(1);
  const result = Memory.alloc(4);
  const stub = Memory.alloc(24);
  const code = [
    0xa1, 0, 0, 0, 0,
    0x89, 0x0d, 0, 0, 0, 0,
    0xc6, 0x05, 0, 0, 0, 0, 0x01,
    0xc3,
  ];
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(1).writeU32(result.toUInt32());
  stub.add(7).writeU32(capture.toUInt32());
  stub.add(13).writeU32(callFlag.toUInt32());
  capture.writeU32(0);
  callFlag.writeU8(0);
  result.writeU32(vector.result >>> 0);
  keepAlive.push(capture, callFlag, result, stub);
  return { stub, capture, callFlag };
}

function run(vector) {
  const destructor = makeDestructor(vector);
  const descriptor = Memory.alloc(8);
  descriptor.writeU32(0xa5a5a5a5);
  descriptor.add(4).writePointer(
      vector.targetPresent ? destructor.stub : ptr(0));

  const record = Memory.alloc(32);
  record.writeU32(0xe06d7363);
  record.add(4).writeU32(0);
  record.add(8).writePointer(ptr(0));
  record.add(12).writePointer(ptr(0));
  record.add(16).writeU32(3);
  record.add(20).writeU32(0x19930520);
  record.add(24).writeU32(vector.object >>> 0);
  record.add(28).writePointer(descriptor);
  keepAlive.push(descriptor, record);

  const previous = getExceptionList();
  const result = invoke(vector.recordPresent ? record : ptr(0)) >>> 0;
  const resultLabel = result === previous.toUInt32() ? 'PREVIOUS'
                                                     : hex8(result);
  return 'name=' + vector.name + ' status=' +
      (destructor.callFlag.readU8() === 0 ? 'SKIPPED' : 'INVOKED') +
      ' object=' +
      hex8(destructor.capture.readU32()) + ' result=' + resultLabel +
      ' restored=' + (getExceptionList().equals(previous) ? 'YES' : 'NO');
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
