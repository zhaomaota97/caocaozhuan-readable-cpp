const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

const createWindow = new NativeCallback((instance, showCommand) => {
  event('window:instance=' + hex32(instance) + ':show=' +
        hex32(showCommand) + ':result=' + hex32(current.window_result));
  return current.window_result;
}, 'uint', ['pointer', 'uint'], 'stdcall');

const installExit = new NativeCallback(handler => {
  const fixed = handler.equals(address(0x00474ba7)) ? 'fixed' : 'other';
  event('install-exit:handler=' + fixed + ':result=' + fixed);
  return handler;
}, 'pointer', ['pointer'], 'mscdecl');

const startupScene = new NativeCallback(() => {
  event('startup-scene');
}, 'void', [], 'mscdecl');

const cleanupCursors = new NativeCallback(receiver => {
  event('cursor-cleanup:receiver=' + hex32(receiver));
  return 24;
}, 'uint', ['pointer'], 'thiscall');

keepAlive.push(createWindow, installExit, startupScene, cleanupCursors);
Interceptor.replace(address(0x00475264), createWindow);
Interceptor.replace(address(0x0047eaba), installExit);
Interceptor.replace(address(0x0042b941), startupScene);
Interceptor.replace(address(0x00425fa8), cleanupCursors);

const runApplication = new NativeFunction(
    address(0x004755b4), 'uint',
    ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
keepAlive.push(runApplication);

const rows = [];
for (const vector of vectors) {
  current = vector;
  events = '';
  const result = runApplication(
      ptr(vector.instance), u32(vector.show_command),
      u32(vector.command_line), u32(vector.startup_information));
  rows.push('name=' + vector.name + ' ret=' +
      (vector.window_result === 0 ? '0' : 'uninitialized') +
      ' events=' + events);
}

send({done: true, rows: rows});
