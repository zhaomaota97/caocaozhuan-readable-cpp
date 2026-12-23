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

const queryStatus = new NativeCallback(() => {
  append('q=' + hex8(current.queryResult));
  return current.queryResult >>> 0;
}, 'uint', [], 'mscdecl');
const updateMenu = new NativeCallback(selected => {
  append('m=' + hex8(selected) + '/' + hex8(current.menuResult));
  return current.menuResult >>> 0;
}, 'uint', ['uint'], 'mscdecl');
const lookUpRecord = new NativeCallback(index => {
  append('l=' + hex8(index));
  return ptr(current.lookupPointer);
}, 'pointer', ['uint'], 'mscdecl');
const readRecordField = new NativeCallback(thisPointer => {
  append('r=' + hex8(current.lookupPointer) + '/' +
         hex8(current.recordResult));
  return current.recordResult >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const maskRecordField = new NativeCallback(value => {
  const result = (value & 0xffff0fff) >>> 0;
  append('k=' + hex8(value) + '/' + hex8(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');
const performSelection = new NativeCallback(field => {
  append('a=' + hex8(field) + '/' + hex8(current.actionResult));
  return current.actionResult >>> 0;
}, 'uint', ['uint'], 'mscdecl');
keepAlive.push(queryStatus, updateMenu, lookUpRecord, readRecordField,
               maskRecordField, performSelection);

Interceptor.replace(address(0x0042C88D), queryStatus);
Interceptor.replace(address(0x00426B35), updateMenu);
Interceptor.replace(address(0x00426AA8), lookUpRecord);
Interceptor.replace(address(0x0042AC90),
                    makeThiscallCallbackWrapper(readRecordField, 0));
Interceptor.replace(address(0x00406783), maskRecordField);
Interceptor.replace(address(0x004799B0), performSelection);
Interceptor.flush();

const updateSceneResourceSelection = new NativeFunction(
    address(0x00429B81), 'uint', [], 'mscdecl');
keepAlive.push(updateSceneResourceSelection);

function run(vector) {
  current = vector;
  trace = '';
  address(0x004AF4BC).writeU32(vector.sceneMode >>> 0);
  address(0x00498078).writeU16(vector.resourceWord);
  address(0x0049CEE4).writeU16(vector.selectedWord);
  address(0x0049CEE0).writeU16(vector.selectionFlag);
  const result = updateSceneResourceSelection();
  const sep = ' ';
  return vector.name + sep + 'result=' + hex8(result) + sep +
      'mode=' + hex8(address(0x004AF4BC).readU32()) + sep +
      'resource=' + hex4(address(0x00498078).readU16()) + sep +
      'selected=' + hex4(address(0x0049CEE4).readU16()) + sep +
      'flag=' + hex4(address(0x0049CEE0).readU16()) + sep +
      'trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
