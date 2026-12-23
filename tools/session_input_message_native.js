const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let session = null;
let events = '';
let indexReads = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function sessionName(pointer) {
  return session !== null && pointer.equals(session) ? 'dialog' : 'other';
}
function pointText(pointer) {
  return hex32(pointer.readS32()) + ':' + hex32(pointer.add(4).readS32());
}

function muteAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteAudioImports();

const callDefWindowProc = new NativeCallback(
    (window, message, wparam, lparam) => {
      event('defproc:' + hex32(message) + ':' + hex32(wparam) + ':' +
            hex32(lparam));
      return current.def_result;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
const callDefaultWindowProc = new NativeCallback(
    (window, message, wparam, lparam) => {
      event('default:' + hex32(message) + ':' + hex32(wparam) + ':' +
            hex32(lparam));
      return current.default_result;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const getCapture = new NativeCallback(() => {
  return u32(current.capture_current) !== 0 ? ptr(0x12345678) : ptr(0);
}, 'pointer', [], 'stdcall');
const trackHover = new NativeCallback((value, point) => {
  event('track:' + sessionName(value) + ':' + pointText(point));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const enterHover = new NativeCallback((value, point) => {
  event('enter:' + sessionName(value) + ':' + pointText(point));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const releaseHover = new NativeCallback((value, point) => {
  event('release:' + sessionName(value) + ':' + pointText(point));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const hitTest = new NativeCallback((value, x, y) => {
  event('hit:' + sessionName(value) + ':' + hex32(x) + ':' + hex32(y));
  return current.hit_result & 0xff;
}, 'uchar', ['pointer', 'uint', 'uint'], 'thiscall');
const applySelection = new NativeCallback((value, selection) => {
  event('apply:' + sessionName(value) + ':' + hex32(u32(selection) & 0xff));
}, 'void', ['pointer', 'uint'], 'thiscall');
const prepareSelection = new NativeCallback(value => {
  event('prepare:' + sessionName(value));
}, 'void', ['pointer'], 'thiscall');
const readSelectedIndex = new NativeCallback(value => {
  event('read:' + sessionName(value));
  return (indexReads++ === 0 ? current.first_index : current.second_index) &
      0xff;
}, 'uchar', ['pointer'], 'thiscall');
const toggleSelection = new NativeCallback((value, selection) => {
  event('toggle:' + sessionName(value) + ':' + hex32(selection));
}, 'void', ['pointer', 'uint'], 'thiscall');
const finalizeSelection = new NativeCallback(value => {
  event('finalize:' + sessionName(value));
}, 'void', ['pointer'], 'thiscall');

keepAlive.push(callDefWindowProc, callDefaultWindowProc, getCapture,
               trackHover, enterHover, releaseHover, hitTest, applySelection,
               prepareSelection, readSelectedIndex, toggleSelection,
               finalizeSelection);

address(0x486378).writePointer(callDefWindowProc);
address(0x486384).writePointer(getCapture);
for (const [rva, callback] of [
  [0x47ef5f, callDefaultWindowProc], [0x45e002, trackHover],
  [0x45dfa6, enterHover], [0x45e063, releaseHover],
  [0x45c57a, hitTest], [0x45cae9, applySelection],
  [0x45c052, prepareSelection], [0x45f7b0, readSelectedIndex],
  [0x45d85d, toggleSelection], [0x45d7af, finalizeSelection],
]) {
  Interceptor.replace(address(rva), callback);
}
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x45f201), 'uint', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
keepAlive.push(dispatch);

function snapshot(vector) {
  current = vector;
  events = '';
  indexReads = 0;
  session = u32(vector.session_present) === 0 ? null : Memory.alloc(0x120);
  if (session !== null) {
    session.writeByteArray(new Array(0x120).fill(u32(vector.session_seed) & 0xff));
  }
  address(0x4b5e84).writePointer(session === null ? ptr(0) : session);
  const result = dispatch(ptr(0x12345678), u32(vector.message),
                          u32(vector.wparam), u32(vector.lparam));
  const bytes = session === null ? 'none' : Array.from(
      new Uint8Array(session.readByteArray(0x120)),
      byte => byte.toString(16).padStart(2, '0')).join('');
  return 'name=' + vector.name + ' session=' + bytes + ' result=' +
      hex32(result) + ' events=' + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
