const vectors = __VECTORS__;
const iat = __IAT__;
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
function pointerValue(value) { return ptr(u32(value)); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const findWindow = new NativeCallback((className, windowName) => {
  event('find-window:class=' + hex32(className) + ':name=' +
        hex32(windowName) + ':result=' + hex32(current.existing));
  return pointerValue(current.existing);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const isIconic = new NativeCallback(window => {
  event('is-iconic:window=' + hex32(window) + ':result=' +
        hex32(current.iconic));
  return current.iconic | 0;
}, 'int', ['pointer'], 'stdcall');

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send-message:window=' + hex32(window) + ':message=' +
        hex32(message) + ':wparam=' + hex32(wparam) + ':lparam=' +
        hex32(lparam));
  return ptr(0);
}, 'pointer', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');

const getLastActivePopup = new NativeCallback(window => {
  event('last-popup:result=' + hex32(current.popup));
  return pointerValue(current.popup);
}, 'pointer', ['pointer'], 'stdcall');

const bringWindowToTop = new NativeCallback(window => {
  event('bring-window:window=' + hex32(window));
  return 1;
}, 'int', ['pointer'], 'stdcall');

const getDeviceContext = new NativeCallback(window => {
  const result = current.dc_valid === 0 ? 0 : 0x66660000;
  event('get-dc:result=' + hex32(result));
  return pointerValue(result);
}, 'pointer', ['pointer'], 'stdcall');

const getDeviceCaps = new NativeCallback((context, index) => {
  event('get-caps:context=' + hex32(context) + ':index=' + hex32(index) +
        ':result=' + hex32(current.bits));
  return current.bits | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const releaseDeviceContext = new NativeCallback((window, context) => {
  event('release-dc:window=' + hex32(window) + ':context=' +
        hex32(context));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const showError = new NativeCallback(message => {
  event('show-error:message=' + hex32(message));
}, 'void', ['pointer'], 'mscdecl');

const loadIcon = new NativeCallback((instance, icon) => {
  event('load-icon:instance=' + hex32(instance) + ':icon=' + hex32(icon) +
        ':result=55550000');
  return pointerValue(0x55550000);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const registerClass = new NativeCallback(windowClass => {
  const fixedProcedure = windowClass.add(4).readU32() === 0x00474e57;
  event('register-class:style=' + hex32(windowClass.readU32()) +
        ':procedure=' + (fixedProcedure ? 'fixed' : 'other') +
        ':class-extra=' + hex32(windowClass.add(8).readU32()) +
        ':window-extra=' + hex32(windowClass.add(12).readU32()) +
        ':instance=' + hex32(windowClass.add(16).readU32()) +
        ':icon=' + hex32(windowClass.add(20).readU32()) +
        ':cursor=' + hex32(windowClass.add(24).readU32()) +
        ':background=' + hex32(windowClass.add(28).readU32()) +
        ':menu=' + hex32(windowClass.add(32).readU32()) +
        ':class=' + hex32(windowClass.add(36).readU32()));
  return current.register_result >>> 0;
}, 'uint', ['pointer'], 'stdcall');

const queryWorkArea = new NativeCallback((widthOutput, heightOutput) => {
  widthOutput.writeS32(current.query_width | 0);
  heightOutput.writeS32(current.query_height | 0);
  event('query-work-area:width=' + hex32(current.query_width) +
        ':height=' + hex32(current.query_height));
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const constrainLayout = new NativeCallback((width, height) => {
  event('constrain-layout:width=' + hex32(width) + ':height=' +
        hex32(height));
}, 'void', ['int', 'int'], 'mscdecl');

const createWindow = new NativeCallback(
    (extendedStyle, className, windowName, style, x, y, width, height,
     parent, menu, instance, parameter) => {
  event('create-window:exstyle=' + hex32(extendedStyle) + ':class=' +
        hex32(className) + ':name=' + hex32(windowName) + ':style=' +
        hex32(style) + ':x=' + hex32(x) + ':y=' + hex32(y) + ':width=' +
        hex32(width) + ':height=' + hex32(height) + ':parent=' +
        hex32(parent) + ':menu=' + hex32(menu) + ':instance=' +
        hex32(instance) + ':parameter=' + hex32(parameter) + ':result=' +
        hex32(current.create_result));
  return pointerValue(current.create_result);
}, 'pointer',
    ['uint', 'pointer', 'pointer', 'uint', 'int', 'int', 'int', 'int',
     'pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');

const systemParameters = new NativeCallback(
    (action, parameter, output, winIni) => {
  output.writeS32(0);
  output.add(4).writeS32(0);
  output.add(8).writeS32(current.work_width | 0);
  output.add(12).writeS32(current.work_height | 0);
  event('system-parameters:action=' + hex32(action) + ':parameter=' +
        hex32(parameter) + ':win-ini=' + hex32(winIni) + ':width=' +
        hex32(current.work_width) + ':height=' +
        hex32(current.work_height) + ':result=00000001');
  return 1;
}, 'int', ['uint', 'uint', 'pointer', 'uint'], 'stdcall');

const registerSurface = new NativeCallback((window, width, height, flags) => {
  event('register-surface:window=' + hex32(window) + ':width=' +
        hex32(width) + ':height=' + hex32(height) + ':flags=' +
        hex32(flags));
  return 0;
}, 'uint', ['pointer', 'int', 'int', 'uint'], 'mscdecl');

const setLayoutOrigin = new NativeCallback((width, height) => {
  event('layout-origin:width=' + hex32(width) + ':height=' +
        hex32(height));
}, 'void', ['int', 'int'], 'mscdecl');

const selectSurface = new NativeCallback(index => {
  event('select-surface:index=' + hex32(index));
}, 'void', ['int'], 'mscdecl');

const resizeWindow = new NativeCallback((width, height, flags) => {
  event('resize-window:width=' + hex32(width) + ':height=' +
        hex32(height) + ':flags=' + hex32(flags));
}, 'void', ['int', 'int', 'uint'], 'mscdecl');

const loadCursors = new NativeCallback(receiver => {
  event('load-cursors:receiver=' + hex32(receiver) + ':result=' +
        hex32(current.cursor_result));
  return current.cursor_result >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const setupResources = new NativeCallback(instance => {
  event('setup-resources:instance=' + hex32(instance) + ':result=' +
        hex32(current.setup_result));
  return current.setup_result >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

const initializeSession = new NativeCallback(window => {
  event('initialize-session:window=' + hex32(window) + ':result=' +
        hex32(current.init_result));
  return current.init_result | 0;
}, 'int', ['pointer'], 'mscdecl');

const setTimer = new NativeCallback((window, identifier, timeout, procedure) => {
  event('set-timer:window=' + hex32(window) + ':identifier=' +
        hex32(identifier) + ':timeout=' + hex32(timeout) + ':procedure=' +
        hex32(procedure));
  return 1;
}, 'uint', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');

keepAlive.push(findWindow, isIconic, sendMessage, getLastActivePopup,
    bringWindowToTop, getDeviceContext, getDeviceCaps, releaseDeviceContext,
    showError, loadIcon, registerClass, queryWorkArea, constrainLayout,
    createWindow, systemParameters, registerSurface, setLayoutOrigin,
    selectSurface, resizeWindow, loadCursors, setupResources,
    initializeSession, setTimer);

for (const [name, replacement] of Object.entries({
  FindWindowA: findWindow,
  IsIconic: isIconic,
  SendMessageA: sendMessage,
  GetLastActivePopup: getLastActivePopup,
  BringWindowToTop: bringWindowToTop,
  GetDC: getDeviceContext,
  GetDeviceCaps: getDeviceCaps,
  ReleaseDC: releaseDeviceContext,
  LoadIconA: loadIcon,
  RegisterClassA: registerClass,
  CreateWindowExA: createWindow,
  SystemParametersInfoA: systemParameters,
  SetTimer: setTimer,
})) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

Interceptor.replace(address(0x00474bd7), showError);
Interceptor.replace(address(0x0047ec2b), queryWorkArea);
Interceptor.replace(address(0x0047b410), constrainLayout);
Interceptor.replace(address(0x0047ca88), registerSurface);
Interceptor.replace(address(0x0047b739), setLayoutOrigin);
Interceptor.replace(address(0x0047cae3), selectSurface);
Interceptor.replace(address(0x0047ec82), resizeWindow);
Interceptor.replace(address(0x00425c60), loadCursors);
Interceptor.replace(address(0x0045f8ce), setupResources);
Interceptor.replace(address(0x00476894), initializeSession);

const createMainWindow = new NativeFunction(
    address(0x00475264), 'uint', ['pointer', 'uint'], 'stdcall');
keepAlive.push(createMainWindow);

const globalInstance = address(0x004b6a60);
const globalWindow = address(0x004b6a68);
const maximumWidth = address(0x0048e858);
const maximumHeight = address(0x0048e85c);
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = '';
  globalInstance.writePointer(ptr(0));
  globalWindow.writePointer(ptr(0));
  maximumWidth.writeU32(vector.maximum_width >>> 0);
  maximumHeight.writeU32(vector.maximum_height >>> 0);
  const result = createMainWindow(
      ptr(0x44440000), vector.register_class_argument >>> 0);
  rows.push('name=' + vector.name + ' ret=' + hex32(result) +
      ' instance=' + hex32(globalInstance.readPointer()) +
      ' window=' + hex32(globalWindow.readPointer()) + ' events=' + events);
}

send({done: true, rows: rows});
