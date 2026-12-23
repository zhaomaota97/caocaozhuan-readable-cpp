const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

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

function append(value) {
  if (trace.length !== 0) trace += ',';
  trace += value;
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

function readWord(field, value) {
  append(field + '=' + hex8(current.lookupPointer) + '/' + hex8(value));
  return value >>> 0;
}

const findIdentifier = new NativeCallback(identifier => {
  append('i=' + hex4(identifier) + '/' + hex8(current.findResult));
  return current.findResult >>> 0;
}, 'uint', ['int'], 'mscdecl');
const lookUpRecord = new NativeCallback(index => {
  append('l=' + hex8(index));
  return ptr(current.lookupPointer);
}, 'pointer', ['uint'], 'mscdecl');
const readState = new NativeCallback(thisPointer => {
  return readWord('s', current.recordState);
}, 'uint', ['pointer'], 'mscdecl');
const readFieldC = new NativeCallback(thisPointer => {
  return readWord('C', current.fieldC);
}, 'uint', ['pointer'], 'mscdecl');
const readFieldA = new NativeCallback(thisPointer => {
  return readWord('A', current.fieldA);
}, 'uint', ['pointer'], 'mscdecl');
const readField6 = new NativeCallback(thisPointer => {
  return readWord('6', current.field6);
}, 'uint', ['pointer'], 'mscdecl');
const readField4 = new NativeCallback(thisPointer => {
  return readWord('4', current.field4);
}, 'uint', ['pointer'], 'mscdecl');
const placePath = new NativeCallback(
    (field4, field6, fieldA, fieldC, destinationX, destinationY, flag,
     index) => {
  append('p=' + hex8(field4) + '/' + hex8(field6) + '/' +
         hex4(fieldA) + '/' + hex4(fieldC) + '/' +
         hex4(destinationX) + '/' + hex4(destinationY) + '/' +
         hex8(flag) + '/' + hex8(index) + '/' +
         hex8(current.pathResult));
  return current.pathResult >>> 0;
}, 'uint', ['uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'],
   'mscdecl');
const initializePayload = new NativeCallback((record, selector, value) => {
  append('h=' + hex8(record) + '/' + hex4(selector) + '/' + hex8(value) +
         '/' + hex8(current.payloadResult));
  return current.payloadResult >>> 0;
}, 'uint', ['pointer', 'int', 'uint'], 'mscdecl');
const writeState = new NativeCallback((thisPointer, value) => {
  append('S=' + hex4(value));
}, 'void', ['int', 'pointer'], 'mscdecl');
const writeField2c = new NativeCallback((thisPointer, value) => {
  append('U=' + hex4(value));
}, 'void', ['int', 'pointer'], 'mscdecl');
const updatePayloadMarker = new NativeCallback((thisPointer, value) => {
  append('M=' + hex4(value));
}, 'void', ['int', 'pointer'], 'mscdecl');
const writeFirstWord = new NativeCallback((thisPointer, value) => {
  append('F=' + hex4(value));
}, 'void', ['int', 'pointer'], 'mscdecl');
keepAlive.push(findIdentifier, lookUpRecord, readState, readField4, readField6,
               readFieldA, readFieldC, placePath, initializePayload, writeState,
               writeField2c, updatePayloadMarker, writeFirstWord);

Interceptor.replace(address(0x0042896A), findIdentifier);
Interceptor.replace(address(0x00426AA8), lookUpRecord);
Interceptor.replace(address(0x00418E70),
                    makeThiscallCallbackWrapper(readState, 0));
Interceptor.replace(address(0x0042AD10),
                    makeThiscallCallbackWrapper(readField4, 0));
Interceptor.replace(address(0x0042ACF0),
                    makeThiscallCallbackWrapper(readField6, 0));
Interceptor.replace(address(0x0042ADD0),
                    makeThiscallCallbackWrapper(readFieldA, 0));
Interceptor.replace(address(0x0042AA20),
                    makeThiscallCallbackWrapper(readFieldC, 0));
Interceptor.replace(address(0x00429266), placePath);
Interceptor.replace(address(0x0042869C), initializePayload);
Interceptor.replace(address(0x0042AF90),
                    makeThiscallCallbackWrapper(writeState, 1));
Interceptor.replace(address(0x0042AF30),
                    makeThiscallCallbackWrapper(writeField2c, 1));
Interceptor.replace(address(0x0042A4B0),
                    makeThiscallCallbackWrapper(updatePayloadMarker, 1));
Interceptor.replace(address(0x0040E180),
                    makeThiscallCallbackWrapper(writeFirstWord, 1));
Interceptor.flush();

const placeStatusRecord = new NativeFunction(
    address(0x00429159), 'uint', ['int', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(placeStatusRecord);

function run(vector) {
  current = vector;
  trace = '';
  const result = placeStatusRecord(
      vector.identifier, vector.destinationX, vector.destinationY,
      vector.payloadSelector);
  return vector.name + ' result=' + hex8(result) + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
