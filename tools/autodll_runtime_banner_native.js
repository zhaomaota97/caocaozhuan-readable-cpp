'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
let messages = [];
let callbackCount = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

const messageCallback = new NativeCallback(
    identifier => { messages.push(identifier >>> 0); },
    'void', ['uint32'], 'stdcall');
Interceptor.replace(base.add(0x2691), messageCallback);

const diagnosticCallback = new NativeCallback(
    () => { callbackCount += 1; }, 'void', [], 'mscdecl');
const display = new NativeFunction(base.add(0x2808), 'void', [], 'stdcall');

try {
  const rows = vectors.map(vector => {
    base.add(0xa12c).writeU32(vector.shutdown);
    base.add(0xa130).writeU32(vector.diagnostic);
    base.add(0xa29c).writePointer(
        vector.callback ? diagnosticCallback : ptr(0));
    messages = [];
    callbackCount = 0;
    display();
    const messageText = messages.map(hex32).join(',');
    return 'name=' + vector.name + ' messages=' + messageText +
        ' callback=' + callbackCount;
  });
  send({rows, done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
