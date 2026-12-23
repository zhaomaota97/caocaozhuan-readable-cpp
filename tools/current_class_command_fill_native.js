const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let receiver = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex32(value) {
  return u32(value).toString(16).padStart(8, '0').toUpperCase();
}

function event(text) {
  events += text + ';';
}

function offset(pointer) {
  return (u32(pointer) - u32(receiver)) >>> 0;
}

function makeThiscallWrapper(callback, stackArguments, cleanupArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArguments - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (stackArguments + 1) * 4, 0xC9);
  if (cleanupArguments === 0) {
    code.push(0xC3);
  } else {
    code.push(0xC2, cleanupArguments * 4, 0);
  }
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArguments * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

function fnv1a(pointer, count) {
  let hash = 0x811C9DC5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function actionName(index) {
  if (current.actionMode === 0) {
    return (current.actionSeed + index) & 0xff;
  }
  if (current.actionMode === 1) return 0xff;
  if (current.actionMode === 2) {
    return (index & 1) !== 0 ? (current.actionSeed + index) & 0xff : 0xff;
  }
  if (current.actionMode === 3) {
    return index === 0 || index === 7 || index === 15
        ? (current.actionSeed + index) & 0xff : 0xff;
  }
  return 0xff;
}

const readClass = new NativeCallback(gameRecord => {
  event('class=' + hex32(gameRecord) + ':' + hex32(current.classIndex));
  return current.classIndex >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

const readActionName = new NativeCallback((row, index) => {
  const relative = (u32(row) - 0x004aeb68) >>> 0;
  const lowIndex = index & 0xff;
  const value = actionName(lowIndex);
  event('row=' + hex32(relative) + ':' + hex32(lowIndex) + ':' +
        hex32(value));
  return value;
}, 'uint8', ['pointer', 'uint'], 'mscdecl');

const notifyWindow = new NativeCallback(() => {
  event('notify=00000000');
  return (0x80 + (current.actionSeed & 0xff)) >>> 0;
}, 'uint', [], 'mscdecl');

const insertRecord = new NativeCallback((target, action, record) => {
  event('insert=' + hex32(offset(target)) + ':' + hex32(action) + ':' +
        hex32(offset(record)) + ':' + hex32(record.readU8()) + ':' +
        hex32(record.add(1).readU8()) + ':' +
        hex32(record.add(2).readU8()) + ':' +
        hex32(record.add(3).readU8()) + ':' +
        hex32(record.add(4).readU32()));
  return 1;
}, 'bool', ['pointer', 'uint', 'pointer'], 'mscdecl');

keepAlive.push(readClass, readActionName, notifyWindow, insertRecord);
Interceptor.replace(address(0x40d28f), makeThiscallWrapper(readClass, 0, 0));
Interceptor.replace(address(0x472c50),
                    makeThiscallWrapper(readActionName, 1, 1));
Interceptor.replace(address(0x41c3c0),
                    makeThiscallWrapper(notifyWindow, 1, 0));
Interceptor.replace(address(0x463d83),
                    makeThiscallWrapper(insertRecord, 2, 2));
Interceptor.flush();

const populate = new NativeFunction(
    address(0x466c87), 'int', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(populate);

function snapshot(vector) {
  current = vector;
  events = '';
  receiver = Memory.alloc(0x100);
  receiver.writeByteArray(new Array(0x100).fill(0xa5));
  const inserted = populate(receiver, receiver.add(0x50));
  return 'name=' + vector.name + ' inserted=' + hex32(inserted) +
         ' events=' + events + 'state=' +
         hex32(fnv1a(receiver.add(0x50), 0x80));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
