try {
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let receiver = null;
let events = '';
let notifications = 0;
let recording = false;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) {
  if (recording) events += text + ';';
}
function offset(pointer) { return (u32(pointer) - u32(receiver)) >>> 0; }
function bytesHex(pointer, limit) {
  let result = '';
  for (let index = 0; index < limit; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function fnv1aMasked(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    const value = index < 4 ? 0 : pointer.add(index).readU8();
    hash = Math.imul((hash ^ value) >>> 0, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}
function fnv1aText(text) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < text.length; index += 1) {
    hash = Math.imul((hash ^ (text.charCodeAt(index) & 0xff)) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(
        lookupRva !== 0 ? lookupRva : firstThunkRva);
    const imports = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

const invokeModule = new CModule(`
#include <stdint.h>
__declspec(dllexport) uint32_t invoke_thiscall0(void* self, void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "movl %[self], %%ecx\n\tcall *%[target]\n\t"
      : "=a"(result) : [self] "r"(self), [target] "r"(target)
      : "ecx", "edx", "memory");
  return result;
}
`);
keepAlive.push(invokeModule);
const invokeTarget = new NativeFunction(
    invokeModule.invoke_thiscall0, 'uint', ['pointer', 'pointer']);
keepAlive.push(invokeTarget);
const initializeClassList = new NativeFunction(
    address(0x46c53b), 'void', ['pointer'], 'thiscall');
keepAlive.push(initializeClassList);

const createBitmap = new NativeFunction(
    Process.getModuleByName('gdi32.dll').getExportByName('CreateBitmap'), 'pointer',
    ['int', 'int', 'uint', 'uint', 'pointer'], 'stdcall');
const dummyPixels = Memory.alloc(48 * 48 * 4);
dummyPixels.writeByteArray(new Uint8Array(48 * 48 * 4));
const dummyBitmap = createBitmap(48, 48, 1, 32, dummyPixels);
keepAlive.push(createBitmap, dummyPixels, dummyBitmap);

const assignLayout = new NativeCallback((object, count, values) => {
  let text = 'assign=' + hex32(offset(object)) + ':' + hex32(count & 0xff);
  for (let index = 0; index < (count & 0xff); index += 1)
    text += ':' + hex32(values.add(index * 4).readU32());
  event(text);
}, 'void', ['pointer', 'uint', 'pointer'], 'thiscall');
const queryWidth = new NativeCallback((object, index) => {
  const result = (current.width_base + Math.imul(index | 0,
      current.width_step | 0)) | 0;
  event('width=' + hex32(offset(object)) + ':' + hex32(index) + ':' +
        hex32(result));
  return result;
}, 'int', ['pointer', 'uint'], 'thiscall');
const modulePath = Memory.allocUtf8String('fake-module-path');
const buildModulePath = new NativeCallback(fileName => {
  const path = bytesHex(fileName, 32);
  if (!recording) return fileName;
  if (path === '4d61704174722e646c6c') event('path=' + path);
  return modulePath;
}, 'pointer', ['pointer'], 'mscdecl');
const initializeSurface = new NativeCallback((surface, _edx) => {
  event('surface-init');
  return surface;
}, 'pointer', ['pointer'], 'thiscall');
const loadBitmap = new NativeCallback((_surface, module, resourceId) => {
  event('bitmap=module:' + hex32(resourceId));
  return 1;
}, 'int', ['pointer', 'pointer', 'uint'], 'thiscall');
const refreshBitmap = new NativeCallback(_surface => {
  event('refresh');
  return dummyBitmap;
}, 'pointer', ['pointer'], 'mscdecl');
const destroySurface = new NativeCallback((_surface, _edx) => {
  event('surface-clean');
}, 'void', ['pointer'], 'thiscall');
const destroySurfaceHolder = new NativeCallback((_surface, _edx) => {
  event('surface-destroy');
}, 'void', ['pointer'], 'thiscall');
const showError = new NativeCallback(text => {
  event('error=' + bytesHex(text, 32));
}, 'void', ['pointer'], 'mscdecl');
const notifyItem = new NativeCallback((object, _edx) => {
  const result = (current.notify_base +
      Math.imul(notifications, current.notify_step | 0)) >>> 0;
  event('notify=' + hex32(offset(object)) + ':' + hex32(notifications) + ':' +
        hex32(result));
  notifications += 1;
  return result | 0;
}, 'int', ['pointer'], 'thiscall');
const insertItem = new NativeCallback((object, action, value) => {
  event('insert=' + hex32(offset(object)) + ':' + hex32(action) + ':' +
        hex32(value));
  return 1;
}, 'uint8', ['pointer', 'uint', 'uint'], 'thiscall');
const relayout = new NativeCallback((object, _edx) => {
  event('relayout=' + hex32(offset(object)));
}, 'void', ['pointer'], 'thiscall');
keepAlive.push(assignLayout, queryWidth, modulePath, buildModulePath,
               initializeSurface, loadBitmap, refreshBitmap, destroySurface,
               destroySurfaceHolder, showError, notifyItem, insertItem,
               relayout);
muteNativeAudioImports();
Interceptor.replace(address(0x463cfb), assignLayout);
Interceptor.replace(address(0x463d83), insertItem);
Interceptor.replace(address(0x4640cd), relayout);
Interceptor.replace(address(0x41c3c0), notifyItem);
Interceptor.replace(address(0x418ed4), buildModulePath);
Interceptor.replace(address(0x40b830), initializeSurface);
Interceptor.replace(address(0x40971d), loadBitmap);
Interceptor.replace(address(0x40a51c), refreshBitmap);
Interceptor.replace(address(0x409caa), destroySurface);
Interceptor.replace(address(0x40b890), destroySurfaceHolder);
Interceptor.replace(address(0x474bd7), showError);

Interceptor.attach(address(0x4862f4).readPointer(), {
  onEnter(args) {
    const message = args[1].toUInt32();
    if (message === 0x101b) {
      const record = args[3];
      event('send=' + hex32(args[0]) + ':' + hex32(message) + ':' +
            hex32(args[2]) + ':' + hex32(record.readU32()) + ':' +
            hex32(record.add(4).readU32()) + ':' +
            hex32(record.add(8).readU32()) + ':' +
            bytesHex(record.add(12).readPointer(), 8));
    } else if (message === 0x1003) {
      event('send=' + hex32(args[0]) + ':' + hex32(message) + ':' +
            hex32(args[2]) + ':image-list');
    } else {
      event('send=' + hex32(args[0]) + ':' + hex32(message) + ':' +
            hex32(args[2]) + ':' + hex32(args[3]));
    }
  },
});
Interceptor.attach(address(0x486000).readPointer(), {
  onEnter(args) {
    event('create-list=' + hex32(args[0]) + ':' + hex32(args[1]) + ':' +
          hex32(args[2]) + ':' + hex32(args[3]) + ':' + hex32(args[4]));
  },
  onLeave(retval) {
    if (recording && (current.created_image_list >>> 0) === 0)
      retval.replace(ptr(0));
  },
});
Interceptor.attach(address(0x486124).readPointer(), {
  onEnter(args) {
    const path = bytesHex(args[0], 32);
    if (path === '66616b652d6d6f64756c652d70617468')
      event('load=' + path + ':module');
  },
});
Interceptor.attach(address(0x486010).readPointer(), {
  onEnter(args) {
    event('add=image-list:color:' +
          (args[2].isNull() ? 'null' : 'mask'));
  },
});
Interceptor.attach(address(0x48611c).readPointer(), {
  onEnter(args) { event('free=module'); },
});

function snapshot(vector) {
  current = vector;
  events = '';
  notifications = 0;
  receiver = Memory.alloc(0x100);
  for (let index = 0; index < 0x100; index += 1)
    receiver.add(index).writeU8(0xa5);
  const vtable = Memory.alloc(0x20);
  vtable.writeByteArray(new Uint8Array(0x20));
  vtable.add(0x14).writePointer(queryWidth);
  receiver.writePointer(vtable);
  receiver.add(0x10).writeU32(vector.window >>> 0);
  receiver.add(0x14).writeU8(14);
  receiver.add(0x1c).writeU8(0x5a);
  address(0x4b68d0).writeU32(vector.existing_image_list >>> 0);
  address(0x4b68d4).writeU32(vector.users >>> 0);
  try {
    recording = true;
    initializeClassList(receiver);
  } catch (error) {
    throw new Error(String(error) + ' events=' + events);
  } finally {
    recording = false;
  }
  const image = address(0x4b68d0).readU32();
  const imageState = image === 0 ? 'none' : ((vector.existing_image_list >>> 0) !== 0 ? 'existing' : 'created');
  return 'name=' + vector.name + ' events=' + hex32(fnv1aText(events)) +
      ' state=' + hex32(fnv1aMasked(receiver, 0x100)) +
      ' image=' + imageState + ' users=' +
      hex32(address(0x4b68d4).readU32());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
} catch (error) {
  send({error: error.stack || String(error)});
}
