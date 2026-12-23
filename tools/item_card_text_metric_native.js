const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }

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

const textLength = new NativeCallback((window, message, wparam, text) => {
  events = 'send=' + hex32(window) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(text) + ';';
  return current.text_length | 0;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
keepAlive.push(textLength);
replaceImport('USER32.dll', 'SendMessageA', textLength);
Interceptor.flush();

const measure = new NativeFunction(
    address(0x466eaf), 'int', ['pointer', 'uint'], 'thiscall');
keepAlive.push(measure);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x20);
  const types = Memory.alloc(0x40);
  object.writeByteArray(Array(0x20).fill(0));
  types.writeByteArray(Array(0x40).fill(0));
  types.add((vector.index & 0xff) * 4).writeU32(vector.card_type >>> 0);
  object.add(0x10).writePointer(ptr(0x2468ace0));
  object.add(0x18).writePointer(types);
  const result = measure(object, vector.index >>> 0) >>> 0;
  return vector.name + '|result=' + hex32(result) + '|events=' + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name)});
}
