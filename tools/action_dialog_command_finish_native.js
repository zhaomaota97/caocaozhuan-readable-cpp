const vectors = __VECTORS__;
const imports = __IMPORTS__;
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

function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

function fnv1a(pointer, count) {
  let hash = 0x811C9DC5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send=' + hex32(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam));
  return 0x76543210;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');

const initialize = new NativeCallback((target, count, values) => {
  const byteCount = count & 0xff;
  let text = 'init=' + hex32(byteCount) + ':';
  for (let index = 0; index < byteCount * 4; index += 1) {
    text += values.add(index).readU8().toString(16).padStart(2, '0')
        .toUpperCase();
  }
  text += 'receiver=' + hex32(offset(target));
  event(text);
}, 'void', ['pointer', 'uint', 'pointer'], 'mscdecl');

const resetMenu = new NativeCallback(() => {
  event('reset=1');
}, 'void', [], 'mscdecl');

const fillCommands = new NativeCallback((target, records) => {
  event('commands=' + hex32(offset(records)) + ':receiver=' +
        hex32(offset(target)));
  return 0x1234;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const fillClassCommands = new NativeCallback((target, records) => {
  event('class-commands=' + hex32(offset(records)) + ':receiver=' +
        hex32(offset(target)));
  return 0x5678;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const setCurrent = new NativeCallback((_target, value, condition) => {
  event('current=' + hex32(value) + ':' + hex32(condition));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');

const layout = new NativeCallback(target => {
  event('layout=1:receiver=' + hex32(offset(target)));
}, 'void', ['pointer'], 'mscdecl');

const lineLayout = new NativeCallback((image, ownerWindow, actionWindow) => {
  event('line=' + hex32(image) + ':' + hex32(ownerWindow) + ':' +
        hex32(actionWindow));
}, 'void', ['uint', 'pointer', 'pointer'], 'mscdecl');

const visible = new NativeCallback(window => {
  event('visible=' + hex32(window) + ':' + hex32(current.visible));
  return current.visible | 0;
}, 'int', ['pointer'], 'stdcall');

const lookupWindow = new NativeCallback(object => {
  const relative = object.isNull() ? 0 : offset(object);
  event('lookup=' + hex32(relative));
  return receiver.add(relative);
}, 'pointer', ['pointer'], 'mscdecl');

const showWindow = new NativeCallback((window, command) => {
  event('show=' + hex32(offset(window)) + ':' + hex32(command));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const playSound = new NativeCallback((_state, sound) => {
  event('sound=fixed:' + hex32(sound));
}, 'void', ['pointer', 'int'], 'mscdecl');

keepAlive.push(sendMessage, initialize, resetMenu, fillCommands,
               fillClassCommands, setCurrent, layout, lineLayout, visible,
               lookupWindow, showWindow, playSound);

replaceImport('SendMessageA', sendMessage);
replaceImport('IsWindowVisible', visible);
replaceImport('ShowWindow', showWindow);

Interceptor.replace(address(0x463cfb), makeThiscallWrapper(initialize, 2, 2));
Interceptor.replace(address(0x4676ef), makeThiscallWrapper(resetMenu, 0, 0));
Interceptor.replace(address(0x466a73), makeThiscallWrapper(fillCommands, 1, 1));
Interceptor.replace(address(0x466c87),
                    makeThiscallWrapper(fillClassCommands, 1, 1));
Interceptor.replace(address(0x464d2b), makeThiscallWrapper(setCurrent, 2, 2));
Interceptor.replace(address(0x4640cd), makeThiscallWrapper(layout, 0, 0));
Interceptor.replace(address(0x465ff9), lineLayout);
Interceptor.replace(address(0x472c90),
                    makeThiscallWrapper(lookupWindow, 0, 0));
Interceptor.replace(address(0x4746ad), makeThiscallWrapper(playSound, 1, 1));
Interceptor.flush();

const procedures = {
  0x00467E57: new NativeFunction(address(0x467e57), 'void', ['pointer'],
                                  'thiscall'),
  0x00468028: new NativeFunction(address(0x468028), 'void', ['pointer'],
                                  'thiscall'),
  0x004682D6: new NativeFunction(address(0x4682d6), 'void',
                                  ['pointer', 'uint'], 'thiscall'),
  0x00468B3E: new NativeFunction(address(0x468b3e), 'void', ['pointer'],
                                  'thiscall'),
};
keepAlive.push(...Object.values(procedures));

function snapshot(vector) {
  current = vector;
  events = '';
  receiver = Memory.alloc(0x1000);
  receiver.writeByteArray(new Array(0x1000).fill(0xa5));
  receiver.add(0x0c).writeU32((vector.window + 0x0c) >>> 0);
  receiver.add(0x10).writeU32(vector.window >>> 0);
  receiver.add(0x14).writeU32(vector.high >>> 0);
  receiver.add(0x14).writeU8(vector.mode & 0xff);
  receiver.add(0x50).writeU32((vector.window + 0x50) >>> 0);
  receiver.add(0x54).writeU32(vector.visible >>> 0);
  receiver.add(0x58).writeU8((vector.mode >>> 8) & 0xff);

  if (vector.operation === 0x004682D6) {
    procedures[vector.operation](receiver, vector.argument);
  } else {
    procedures[vector.operation](receiver);
  }
  return 'name=' + vector.name + ' events=' + events +
         'state=' + hex32(fnv1a(receiver.add(0x10), 0x100));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
