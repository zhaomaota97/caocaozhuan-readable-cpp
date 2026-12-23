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
function event(value) {
  if (events.length !== 0) events += '|';
  events += value;
}
function replace(va, callback) {
  Interceptor.replace(address(va), callback);
}
function replaceImport(rva, replacement) {
  moduleBase.add(rva).writePointer(replacement);
}

function writeGlobalPointer(va, value) {
  const target = address(va);
  const page = target.and(ptr(0xfff).not());
  Memory.protect(page, 0x1000, 'rw-');
  target.writePointer(pointer(value));
}

function initializeLayout(window) { event('I' + hex8(window)); }
function attachWindow(session, window) {
  event('A' + hex8(session) + ',' + hex8(window));
}
function initializeGraphics(session) { event('G' + hex8(session)); }
function renderItems(session) { event('R' + hex8(session)); }
function refreshUnits(session) { event('U' + hex8(session)); }
function paintStatus(session) { event('S' + hex8(session)); }
function refreshDetails(session) { event('D' + hex8(session)); }
function centerWindow(window, game) {
  event('C' + hex8(window) + ',' + hex8(game));
}
function drawListItem(item, mode, point) {
  event('L' + hex8(item) + ',' + (mode | 0) + ',' + hex8(point));
}
function drawOwnerItem(dc, window, mode, parameters, rectangle) {
  event('O' + hex8(dc) + ',' + hex8(window) + ',' + (mode | 0) + ',' +
        hex8(parameters) + ',' + hex8(rectangle));
}
function setDeadline(timing, amount) {
  event('B' + hex8(timing) + ',' + hex8(amount));
}
function waitForTiming() { event('T'); }
function playSound(state, sound, restart) {
  event('P' + hex8(state) + ',' + hex8(sound) + ',' + hex8(restart));
}
function restoreSurfaces() { event('X'); }
function endDialog(dialog, result) {
  event('E' + hex8(dialog) + ',' + hex8(result));
  return 1;
}
function setSelection(session, selection) {
  event('Z' + hex8(session) + ',' + hex8(selection));
}
function clearList(session) { event('K' + hex8(session)); }
function rebuildActionTable() {
  event('H76543210');
  return 0x76543210;
}
function reparentChild(window) { event('N' + hex8(window)); }
function drawBorder(dc, window, mode, rectangle) {
  event('F' + hex8(dc) + ',' + hex8(window) + ',' + (mode | 0) + ',' +
        hex8(rectangle));
}
function drawStyledBorder(dc, window, mode, rectangle) {
  event('Y' + hex8(dc) + ',' + hex8(window) + ',' + (mode | 0) + ',' +
        hex8(rectangle));
}
function paintDetailBackground(session, dc, control) {
  event('J' + hex8(session) + ',' + hex8(dc) + ',' + hex8(control));
}
function repaintWindow(window) { event('Q' + hex8(window)); }

const callbacks = [
  new NativeCallback(initializeLayout, 'void', ['pointer'], 'mscdecl'),
  new NativeCallback(attachWindow, 'void', ['pointer', 'pointer'], 'thiscall'),
  new NativeCallback(initializeGraphics, 'void', ['pointer'], 'thiscall'),
  new NativeCallback(renderItems, 'void', ['pointer'], 'thiscall'),
  new NativeCallback(refreshUnits, 'void', ['pointer'], 'thiscall'),
  new NativeCallback(paintStatus, 'void', ['pointer'], 'thiscall'),
  new NativeCallback(refreshDetails, 'void', ['pointer'], 'thiscall'),
  new NativeCallback(centerWindow, 'void', ['pointer', 'pointer'], 'mscdecl'),
  new NativeCallback(drawListItem, 'void', ['pointer', 'int', 'pointer'], 'mscdecl'),
  new NativeCallback(drawOwnerItem, 'void',
      ['pointer', 'pointer', 'int', 'pointer', 'pointer'], 'mscdecl'),
  new NativeCallback(setDeadline, 'void', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(waitForTiming, 'void', [], 'mscdecl'),
  new NativeCallback(playSound, 'void', ['pointer', 'uint', 'uint'], 'thiscall'),
  new NativeCallback(restoreSurfaces, 'void', [], 'mscdecl'),
  new NativeCallback(endDialog, 'int', ['pointer', 'int'], 'stdcall'),
  new NativeCallback(setSelection, 'void', ['pointer', 'uint'], 'thiscall'),
  new NativeCallback(clearList, 'void', ['pointer'], 'thiscall'),
  new NativeCallback(rebuildActionTable, 'uint', [], 'mscdecl'),
  new NativeCallback(reparentChild, 'void', ['pointer'], 'mscdecl'),
  new NativeCallback(drawBorder, 'void',
      ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl'),
  new NativeCallback(drawStyledBorder, 'void',
      ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl'),
  new NativeCallback(paintDetailBackground, 'void',
      ['pointer', 'pointer', 'pointer'], 'thiscall'),
  new NativeCallback(repaintWindow, 'void', ['pointer'], 'mscdecl')
];
keepAlive.push(...callbacks);

replace(0x45ea9f, callbacks[0]);
replace(0x45c528, callbacks[1]);
replace(0x45daf5, callbacks[2]);
replace(0x45d217, callbacks[3]);
replace(0x45ce20, callbacks[4]);
replace(0x45e3f9, callbacks[5]);
replace(0x45c697, callbacks[6]);
replace(0x4623a6, callbacks[7]);
replace(0x471fde, callbacks[8]);
replace(0x471981, callbacks[9]);
replace(0x403340, callbacks[10]);
replace(0x42c4e0, callbacks[11]);
replace(0x47467a, callbacks[12]);
replace(0x45f0e0, callbacks[13]);
replaceImport(__END_DIALOG_IAT__, callbacks[14]);
replace(0x45c085, callbacks[15]);
replace(0x45d7f4, callbacks[16]);
replace(0x4768c0, callbacks[17]);
replace(0x47252b, callbacks[18]);
replace(0x47128b, callbacks[19]);
replace(0x47158b, callbacks[20]);
replace(0x45d42e, callbacks[21]);
replace(0x47257e, callbacks[22]);
Interceptor.flush();

const procedure = new NativeFunction(
    address(0x45e87d), 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
keepAlive.push(procedure);

function pointer(value) { return ptr(value >>> 0); }

function snapshot(vector) {
  current = vector;
  events = '';
  writeGlobalPointer(0x4b5e84, vector.session);
  writeGlobalPointer(0x4b6a68, vector.game);
  procedure(pointer(vector.window), vector.message, vector.wparam,
            vector.lparam | 0);
  return current.name + '|' + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + events});
}
