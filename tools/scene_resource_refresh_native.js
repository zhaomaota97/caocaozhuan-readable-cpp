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

function applyMutation(value) {
  if (value !== null) address(0x00498078).writeU16(value);
}

const retainFrame = new NativeCallback(() => {
  append('r');
  applyMutation(current.retainWrite);
}, 'void', [], 'mscdecl');
const unloadResource = new NativeCallback(resource => {
  append('u');
  applyMutation(current.unloadWrite);
}, 'void', ['pointer'], 'thiscall');
const loadResource = new NativeCallback((resource, source, index) => {
  append('l=' + hex8(source) + '/' + hex4(index));
  applyMutation(current.loadWrite);
}, 'void', ['pointer', 'pointer', 'uint'], 'thiscall');
const queryStatus = new NativeCallback(() => {
  append('q');
  return current.queryResult >>> 0;
}, 'uint', [], 'mscdecl');
const selectMenu = new NativeCallback(selected => {
  append('m=' + selected);
}, 'void', ['int'], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  append('e');
}, 'void', [], 'mscdecl');
keepAlive.push(retainFrame, unloadResource, loadResource, queryStatus,
               selectMenu, releaseFrame);
Interceptor.replace(address(0x0041E5DB), retainFrame);
Interceptor.replace(address(0x00460B9E), unloadResource);
Interceptor.replace(address(0x00460936), loadResource);
Interceptor.replace(address(0x0042C88D), queryStatus);
Interceptor.replace(address(0x0042B81B), selectMenu);
Interceptor.replace(address(0x0041E5F6), releaseFrame);
Interceptor.flush();

const refreshSceneResource = new NativeFunction(
    address(0x00429F30), 'void', [], 'mscdecl');
keepAlive.push(refreshSceneResource);

function run(vector) {
  address(0x00498078).writeU16(vector.resourceWord);
  address(0x004A1108).writePointer(ptr(vector.sourcePointer));
  address(0x0049CEE4).writeU16(vector.comparedWord);
  current = vector;
  trace = '';
  refreshSceneResource();
  const sep = ' ';
  return vector.name + sep + 'word=' +
      hex4(address(0x00498078).readU16()) + sep + 'trace=' + trace +
      sep + 'resource=004B6028';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
