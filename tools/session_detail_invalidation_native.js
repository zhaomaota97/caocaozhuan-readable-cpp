const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) >>> 0).toString(16).padStart(8, '0');
}
function event(text) {
  if (events.length !== 0) events += '|';
  events += text;
}

function replaceImport(dllName, procedure, replacement) {
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    if (moduleBase.add(nameRva).readUtf8String().toLowerCase() !==
        dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(
        lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String();
      if (importedName === procedure) {
        iat.add(index * 4).writePointer(replacement);
        return;
      }
    }
  }
  throw new Error('missing import ' + dllName + '!' + procedure);
}

function controlPointer(control) {
  return ptr(0x20000000 + (control & 0xffff));
}

function redirectCall(callAddress, target) {
  const site = address(callAddress);
  const displacement = target.sub(site.add(5)).toInt32();
  Memory.patchCode(site.add(1), 4, cursor => cursor.writeS32(displacement));
}

function redirectFunction(functionAddress, target) {
  const site = address(functionAddress);
  const displacement = target.sub(site.add(5)).toInt32();
  Memory.patchCode(site, 5, cursor => {
    cursor.writeByteArray([0xe9, 0, 0, 0, 0]);
    cursor.add(1).writeS32(displacement);
  });
}

const getItem = new NativeCallback((_window, control) => {
  event('g' + hex8(control));
  return controlPointer(control);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const getRectangle = new NativeCallback((control, output) => {
  const value = u32(control) - 0x20000000;
  event('r' + hex8(value));
  output.writeS32(value * 0x10);
  output.add(4).writeS32(value * 0x20);
  output.add(8).writeS32(value * 0x10 + 0x11);
  output.add(12).writeS32(value * 0x20 + 0x12);
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const invalidate = new NativeCallback((window, rectangle, erase) => {
  event('i' + hex8(window) + ',' + hex8(rectangle.readS32()) + ',' +
        hex8(rectangle.add(4).readS32()) + ',' +
        hex8(rectangle.add(8).readS32()) + ',' +
        hex8(rectangle.add(12).readS32()) + ',' + String(erase >>> 0));
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const update = new NativeCallback(window => {
  event('u' + hex8(window));
  return 1;
}, 'int', ['pointer'], 'stdcall');

keepAlive.push(getItem, getRectangle, invalidate, update);
replaceImport('USER32.dll', 'GetDlgItem', getItem);
replaceImport('USER32.dll', 'InvalidateRect', invalidate);
replaceImport('USER32.dll', 'UpdateWindow', update);
for (const callAddress of [
  0x45d5cb, 0x45d609, 0x45d647, 0x45d685,
  0x45d6c3, 0x45d701, 0x45d73f, 0x45d77d,
]) {
  redirectCall(callAddress, getRectangle);
}
redirectFunction(0x461b6a, getRectangle);
Interceptor.flush();

const invalidateDetails = new NativeFunction(
    address(0x45d5a2), 'void', ['pointer', 'pointer'], 'fastcall');
keepAlive.push(invalidateDetails);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x90);
  object.writeByteArray(Array(0x90).fill(0x5a));
  object.add(0x88).writeU32(vector.window >>> 0);
  invalidateDetails(object, ptr(0));
  return current.name + '|' + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name)});
}
