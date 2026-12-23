const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hex16(value) {
  return (value & 0xffff).toString(16).padStart(4, '0');
}

function event(text) {
  trace += text + ';';
}

function recordIndex(record) {
  return ((record.toInt32() >>> 0) - 0x00200000) >>> 6;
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
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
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
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

const readTime = new NativeCallback(() => {
  event('time');
  return current.time >>> 0;
}, 'uint', [], 'mscdecl');

const storeTime = new NativeCallback(value => {
  address(0x48ECD4).writeU32(value >>> 0);
}, 'void', ['uint'], 'mscdecl');

const readCursorX = new NativeCallback(() => {
  event('cursor-x');
  return current.cursor_x & 0xffff;
}, 'uint16', ['pointer'], 'thiscall');

const readCursorY = new NativeCallback(() => {
  event('cursor-y');
  return current.cursor_y & 0xffff;
}, 'uint16', ['pointer'], 'thiscall');

const sceneGate = new NativeCallback(() => {
  event('gate');
  return current.gate >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const resolveRecord = new NativeCallback(index => {
  const record = 0x00200000 + (index & 0xffff) * 0x40;
  event('record=' + hex16(index) + ':' + hex32(record));
  return ptr(record);
}, 'pointer', ['uint16'], 'mscdecl');

const readFlag = new NativeCallback(record => {
  const index = recordIndex(record);
  event('flag=' + hex16(index) + ':' + hex16(0x8000 | index));
  return 0x8000 | index;
}, 'uint16', ['pointer'], 'thiscall');

const readStatus = new NativeCallback(record => {
  const index = recordIndex(record);
  const status = current['r' + index + '_status'] & 0xffff;
  event('status=' + hex16(index) + ':' + hex16(status));
  return status;
}, 'uint16', ['pointer'], 'thiscall');

const classify = new NativeCallback(value => {
  const result = value & 0xf000;
  event('classify=' + hex16(value) + ':' + hex16(result));
  return result;
}, 'uint', ['uint16'], 'mscdecl');

const readCoordinates = new NativeCallback((record, outX, outY) => {
  const index = recordIndex(record);
  const x = current['r' + index + '_x'] & 0xffff;
  const y = current['r' + index + '_y'] & 0xffff;
  outX.writeU16(x);
  outY.writeU16(y);
  event('coordinates=' + hex16(index) + ':' + hex16(x) + ':' + hex16(y));
}, 'void', ['pointer', 'pointer', 'pointer'], 'thiscall');

const lookup = new NativeCallback(identifier => {
  const result = current.lookup & 0xffff;
  event('lookup=' + hex16(identifier) + ':' + hex16(result));
  return result;
}, 'uint16', ['int16'], 'mscdecl');

const release = new NativeCallback(identifier => {
  event('release=' + hex16(identifier) + ':' + hex32(current.source));
  return current.source >>> 0;
}, 'uint', ['uint16'], 'mscdecl');

keepAlive.push(readTime, storeTime, readCursorX, readCursorY, sceneGate,
               resolveRecord, readFlag, readStatus, classify, readCoordinates,
               lookup, release);
muteAudio();
Interceptor.replace(address(0x47EB97), readTime);
Interceptor.replace(address(0x47FB05), storeTime);
Interceptor.replace(address(0x425C26), readCursorX);
Interceptor.replace(address(0x425C37), readCursorY);
Interceptor.replace(address(0x41A0A4), sceneGate);
Interceptor.replace(address(0x426AA8), resolveRecord);
Interceptor.replace(address(0x418E50), readFlag);
Interceptor.replace(address(0x42AC90), readStatus);
Interceptor.replace(address(0x4268AA), classify);
Interceptor.replace(address(0x42AE90), readCoordinates);
Interceptor.replace(address(0x42896A), lookup);
Interceptor.replace(address(0x426923), release);
Interceptor.flush();

// The record-count and output writes are direct memory operands in the native
// function, so only the function's external calls are replaced. The final fixed
// words are included in every snapshot to verify those direct writes.
const refreshCursorSelection = new NativeFunction(
    address(0x429D71), 'void', [], 'mscdecl');
keepAlive.push(refreshCursorSelection);

function run(vector) {
  current = vector;
  trace = '';
  address(0x498074).writeU16(vector.count & 0xffff);
  address(0x498078).writeU16(0xabcd);
  address(0x4A1108).writeU32(0x12345678);
  for (let index = 1; index <= 3; index += 1) {
    address(0x49EFBC + index * 4).writePointer(
        ptr(0x00200000 + index * 0x40));
  }
  refreshCursorSelection();
  return vector.name + '|' + trace + 'state=' +
      hex32(address(0x48ECD4).readU32()) + ':' +
      hex32(address(0x4A1108).readU32()) + ':' +
      hex16(address(0x498078).readU16()) + ';';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
