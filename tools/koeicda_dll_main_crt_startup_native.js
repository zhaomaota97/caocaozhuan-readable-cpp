'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let initialCalls = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function argumentTrace(kind, instance, reason, reserved) {
  trace += kind + ':' + hex32(instance) + ':' + (reason >>> 0) + ':' +
      hex32(reserved) + ';';
}

const callbackHook = new NativeCallback((instance, reason, reserved) => {
  argumentTrace('callback', instance, reason, reserved);
  return current.callbackResult;
}, 'int', ['pointer', 'uint', 'pointer'], 'stdcall');

const crtHook = new NativeCallback((instance, reason, reserved) => {
  argumentTrace('crt', instance, reason, reserved);
  if (reason === 1 || reason === 2) {
    const index = initialCalls++;
    return index === 0 ? current.initialCrtResult : current.rollbackCrtResult;
  }
  return current.teardownCrtResult;
}, 'int', ['pointer', 'uint', 'pointer'], 'stdcall');

const fixedHook = new NativeCallback((instance, reason, reserved) => {
  argumentTrace('fixed', instance, reason, reserved);
  return current.fixedResult;
}, 'int', ['pointer', 'uint', 'pointer'], 'stdcall');

keepAlive.push(callbackHook, crtHook, fixedHook);
Interceptor.replace(base.add(0x1000), fixedHook);
Interceptor.replace(base.add(0x1186), crtHook);
Interceptor.flush();

const runStartup = new NativeFunction(base.add(0x1307), 'int',
    ['pointer', 'uint', 'pointer'], 'stdcall');
keepAlive.push(runStartup);
const callbackSlot = base.add(0x9138);
const referenceSlot = base.add(0x8908);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    initialCalls = 0;
    callbackSlot.writePointer(vector.callbackPresent !== 0 ?
        callbackHook : ptr(0));
    referenceSlot.writeS32(vector.referenceCount);
    const result = runStartup(ptr(0x11111111), vector.reason, ptr(0x33333333));
    return 'name=' + vector.name + ' trace=' + trace + ' result=' + result +
        ' ref=' + referenceSlot.readS32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
