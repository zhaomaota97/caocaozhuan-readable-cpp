'use strict';

const vectors = __VECTORS__;
const moduleBase = Process.enumerateModules()[0].base;
const keepAlive = [];
let current = null;
let hostWindow = null;
let events = '';

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function pointerValue(value) {
  if (value === null || value === undefined) return 0;
  return u32(value);
}
function hex8(value) {
  return u32(value).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }
function sameWindow(value) { return u32(value) === u32(hostWindow) ? '1' : '0'; }
function fixedPointer(value, expected) {
  return pointerValue(value) === expected ? '1' : '0';
}

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let callback = noAudio;
      if (name === 'winmm.dll') {
        callback = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(callback);
    }
  }
}

function thiscall(callback, stackCount, cleanup) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3);
  else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, codeWriter => codeWriter.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteAudio();

const defaultProc = new NativeCallback((window, message, wparam, lparam) => {
  event('default=' + sameWindow(window) + ':' + hex8(message) + ':' +
        hex8(wparam) + ':' + hex8(lparam));
  return current.default_result >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const handleSize = new NativeCallback((window, wparam, lparam) => {
  event('size=' + sameWindow(window) + ':' + hex8(wparam) + ':' + hex8(lparam));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const configurationByte = new NativeCallback(() => {
  event('config');
  return current.configuration_three >>> 0;
}, 'int', [], 'mscdecl');
const configurationHeight = new NativeCallback(record => {
  event('height=' + fixedPointer(record, 0x00497fb0));
  return current.configuration_height >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const center = new NativeCallback(window => {
  event('center=' + sameWindow(window));
}, 'void', ['pointer'], 'mscdecl');
const placement = new NativeCallback((window, value) => {
  event('placement=' + sameWindow(window) + ':' + hex8(value));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const suspend = new NativeCallback(window => {
  event('suspend=' + sameWindow(window));
}, 'void', ['pointer'], 'mscdecl');
const preserve = new NativeCallback(window => {
  event('preserve=' + sameWindow(window));
}, 'void', ['pointer'], 'mscdecl');
const resume = new NativeCallback(window => {
  event('resume=' + sameWindow(window));
}, 'void', ['pointer'], 'mscdecl');
const destroy = new NativeCallback(() => { event('destroy'); }, 'void', [], 'mscdecl');
const repaint = new NativeCallback((window, wparam) => {
  event('repaint=' + sameWindow(window) + ':' + hex8(wparam));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const updateMouse = new NativeCallback((object, window, message, coordinates) => {
  event('mouse=' + fixedPointer(object, 0x00497fb0) + ':' +
        sameWindow(window) + ':' + hex8(message) + ':' + hex8(coordinates));
}, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const dispatch = new NativeCallback((window, unused, message) => {
  event('dispatch=' + sameWindow(window) + ':' + hex8(unused) + ':' +
        hex8(message));
  return current.dispatch_result >>> 0;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
const matchFixedString = new NativeCallback((first, second) => {
  event('match=' + hex8(first) + ':' + hex8(second));
}, 'void', ['uint', 'uint'], 'mscdecl');
const getWindowLong = new NativeCallback((window, index) => {
  event('style=' + sameWindow(window) + ':' + hex8(index));
  return current.window_style | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const isVisible = new NativeCallback(window => {
  event('visible=' + fixedPointer(window, 0x12345678));
  return current.hidden_visible | 0;
}, 'int', ['pointer'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('show=' + fixedPointer(window, 0x12345678) + ':' + hex8(command));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const sendMessage = new NativeCallback((child, message, wparam, lparam) => {
  event('send=' + fixedPointer(child, 0x87654321) + ':' + hex8(message) + ':' +
        hex8(wparam) + ':' + hex8(lparam));
  return 1;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const gameProc = new NativeCallback((window, message, wparam, lparam) => {
  const lparamText = message === 0x4e ? 'notif' : hex8(lparam);
  event('game=' + sameWindow(window) + ':' + hex8(message) + ':' +
        hex8(wparam) + ':' + lparamText);
  return current.game_result >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'mscdecl');

keepAlive.push(defaultProc, handleSize, configurationByte, configurationHeight,
               center, placement, suspend, preserve, resume, destroy, repaint,
               updateMouse, dispatch, matchFixedString, getWindowLong,
               isVisible, showWindow, sendMessage, gameProc);

Interceptor.replace(address(0x47bf83), handleSize);
Interceptor.replace(address(0x47bd26), suspend);
Interceptor.replace(address(0x47bd6e), preserve);
Interceptor.replace(address(0x47bd9d), resume);
Interceptor.replace(address(0x47bde5), placement);
Interceptor.replace(address(0x41f84f), center);
Interceptor.replace(address(0x41f838), matchFixedString);
Interceptor.replace(address(0x449c9f), destroy);
Interceptor.replace(address(0x47257e), repaint);
Interceptor.replace(address(0x474c59), dispatch);
Interceptor.replace(address(0x4260b2), thiscall(updateMouse, 3, 3));
Interceptor.replace(address(0x40b922), configurationByte);
Interceptor.replace(address(0x425c37), thiscall(configurationHeight, 0, 0));
Interceptor.replace(address(0x47ef5f), gameProc);
address(0x486378).writePointer(defaultProc);
address(0x4863a0).writePointer(getWindowLong);
address(0x4862c8).writePointer(isVisible);
address(0x4862e0).writePointer(showWindow);
address(0x4862f4).writePointer(sendMessage);
address(0x4b5fd8).writePointer(ptr(0x12345678));
Interceptor.flush();

const target = new NativeFunction(
    address(0x474e57), 'uint', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  events = '';
  hostWindow = Memory.alloc(4);
  hostWindow.writeU32(0x11111110);
  address(0x4b6a74).writeU32(vector.hidden_flag);
  address(0x4b6a8c).writePointer(ptr(0x87654321));
  let lparam = vector.lparam;
  let notification = 'none';
  let notificationStorage = null;
  if (vector.message === 0x4e) {
    notificationStorage = Memory.alloc(16);
    notificationStorage.writeU32(0xaaaabbbb);
    notificationStorage.add(4).writeU32(vector.notification_identifier);
    notificationStorage.add(8).writeU32(vector.notification_code);
    notificationStorage.add(12).writeU32(vector.notification_value);
    lparam = pointerValue(notificationStorage);
  }
  const result = target(hostWindow, vector.message, vector.wparam, lparam);
  if (notificationStorage !== null) {
    notification = hex8(notificationStorage.add(12).readU32());
  }
  return 'name=' + vector.name + ' result=' + hex8(result) +
         ' events=' + events + ' hidden=' + hex8(address(0x4b6a74).readU32()) +
         ' notification=' + notification;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
