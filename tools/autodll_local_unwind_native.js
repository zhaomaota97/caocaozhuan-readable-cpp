'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;

function hex8(value) {
  return ptr(value).toUInt32().toString(16).padStart(8, '0').toUpperCase();
}

function makeNativeThunk(code) {
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

const getExceptionList = new NativeFunction(
    makeNativeThunk([0x64, 0xa1, 0, 0, 0, 0, 0xc3]),
    'pointer', [], 'mscdecl');
keepAlive.push(getExceptionList);

function cleanupId(cleanupEntry) {
  for (let id = 0; id < cleanups.length; id += 1) {
    if (cleanups[id].equals(cleanupEntry)) return id;
  }
  return -1;
}

const cleanups = [];
for (let id = 0; id < 6; id += 1) {
  cleanups.push(new NativeCallback(() => {
    current.cleanupCount += 1;
    current.cleanupMask = (current.cleanupMask | (1 << id)) >>> 0;
    if (current.pendingCleanupId !== id) current.bad = true;
    current.pendingCleanupId = -1;
  }, 'void', [], 'mscdecl'));
}
keepAlive.push(...cleanups);

Interceptor.attach(base.add(0x4416), {
  onEnter(args) {
    current.captureCount += 1;
    current.pendingCleanupId = cleanupId(this.context.eax);
    if (current.pendingCleanupId < 0 || args[0].toUInt32() !== 0x101) {
      current.bad = true;
    }
    const node = getExceptionList();
    if (node.isNull() || !node.add(4).readPointer().equals(base.add(0x4360)) ||
        !node.add(12).readPointer().equals(current.registration)) {
      current.bad = true;
    }
    const expectedScope = current.pendingCleanupId === 5
      ? 0xffffffff : current.pendingCleanupId + 1;
    if (node.add(8).readU32() !== expectedScope) current.bad = true;
  },
});
Interceptor.flush();

const localUnwind = new NativeFunction(
    base.add(0x4382), 'void', ['pointer', 'int32'], 'mscdecl');
keepAlive.push(localUnwind);

function setEntry(table, index, next, skip, cleanup) {
  const entry = table.add(index * 0x0c);
  entry.add(0).writeS32(next);
  entry.add(4).writeU32(skip);
  entry.add(8).writePointer(cleanup);
}

function run(vector) {
  const table = Memory.alloc(6 * 0x0c);
  for (let index = 0; index < 6; index += 1) {
    setEntry(table, index, index === 5 ? -1 : index + 1,
             index === 1 ? 1 : 0, cleanups[index]);
  }
  const registration = Memory.alloc(0x10);
  registration.add(0).writeU32(0);
  registration.add(4).writeU32(1);
  registration.add(8).writePointer(table);
  registration.add(12).writeS32(vector.currentIndex | 0);
  const previous = getExceptionList();
  current = {
    registration,
    cleanupMask: 0,
    captureCount: 0,
    cleanupCount: 0,
    pendingCleanupId: -1,
    bad: false,
  };
  localUnwind(registration, vector.stopIndex | 0);
  if (current.pendingCleanupId !== -1) current.bad = true;
  const restored = getExceptionList().equals(previous);
  return vector.name + ' ' + hex8(current.cleanupMask) + ' ' +
      current.captureCount + ' ' + current.cleanupCount + ' ' +
      hex8(registration.add(12).readU32()) + ' ' +
      (restored ? '1' : '0') + ' ' + (current.bad ? '1' : '0');
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
