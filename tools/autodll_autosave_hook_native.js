'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
const first = Memory.alloc(0x100);
const second = Memory.alloc(0x100);
keepAlive.push(first, second);
let current = null;
let trace = '';
let activeThreadId = 0;

function patchU32(address, value) {
  Memory.protect(address, 4, 'rwx');
  Memory.patchCode(address, 4, code => code.writeU32(value >>> 0));
}

function patchReturn(address) {
  Memory.protect(address, 1, 'rwx');
  Memory.patchCode(address, 1, code => code.writeU8(0xc3));
}

function hexText(pointer, size) {
  return Array.from(new Uint8Array(pointer.readByteArray(size)), value =>
    value.toString(16).padStart(2, '0')).join('');
}

function append(text) {
  if (Process.getCurrentThreadId() === activeThreadId) trace += text;
}

const callback = new NativeCallback(slot => {
  append('callback:' + (slot >>> 0) + ':' + hexText(first, 0x10) + ':' +
         hexText(second, 5) + ';');
}, 'void', ['uint32'], 'stdcall');
keepAlive.push(callback);

patchU32(base.add(0x12c9), first.toUInt32());
patchU32(base.add(0x12e5), first.add(0x0a).toUInt32());
patchU32(base.add(0x12ea), second.toUInt32());
patchU32(base.add(0x130c), first.toUInt32());
patchU32(base.add(0x1327), first.add(0x0a).toUInt32());
patchU32(base.add(0x132c), second.toUInt32());
patchReturn(base.add(0x12b2));
patchReturn(base.add(0x1344));
base.add(0x9040).writePointer(callback);
Interceptor.flush();

try {
  const zeroTarget = new NativeFunction(base.add(0x12b2), 'void', [], 'mscdecl');
  const patchedTarget = new NativeFunction(base.add(0x12b9), 'void', [], 'mscdecl');
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    first.writeByteArray(new Uint8Array(0x100).fill(0xee));
    second.writeByteArray(new Uint8Array(0x100).fill(0xee));
    base.add(0x9038).writeU8(vector.enabled & 0xff);
    base.add(0x903c).writeS32(vector.slot | 0);
    base.add(0x9044).writeU32(vector.originalFirst >>> 0);
    base.add(0x9048).writeU8(vector.originalFirstByte & 0xff);
    base.add(0x904c).writeU32(vector.temporaryFirst >>> 0);
    base.add(0x9050).writeU8(vector.temporaryFirstByte & 0xff);
    base.add(0x9051).writeU8(vector.originalAuxiliary & 0xff);
    base.add(0x9052).writeU8(vector.temporaryAuxiliary & 0xff);
    base.add(0x9054).writeU32(vector.originalSecond >>> 0);
    base.add(0x9058).writeU8(vector.originalSecondByte & 0xff);
    base.add(0x905c).writeU32(vector.temporarySecond >>> 0);
    base.add(0x9060).writeU8(vector.temporarySecondByte & 0xff);
    activeThreadId = Process.getCurrentThreadId();
    if (vector.zeroPath !== 0) {
      zeroTarget();
    } else {
      patchedTarget();
    }
    return 'name=' + vector.name + ' continuation=' +
        (vector.zeroPath !== 0 ? 0 : 1) + ' trace=' + trace +
        ' first=' + hexText(first, 0x10) +
        ' second=' + hexText(second, 5);
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
}
