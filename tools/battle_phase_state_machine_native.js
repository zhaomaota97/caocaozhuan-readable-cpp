const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const recordBase = 0x4b2c50;
const recordCount = 0x23;
const recordStride = 0x24;
let current = null;
let trace = '';
let scanned = 0;

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex32(value) {
  return u32(value).toString(16).padStart(8, '0');
}

function pointerHex(pointer) {
  return hex32(pointer.toUInt32());
}

function event(text) {
  trace += text + ';';
}

function preferredVa(pointer) {
  return (pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0;
}

function recordOffset(pointer) {
  return '+' + hex32(pointer.sub(address(recordBase)).toUInt32());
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

const updateWeather = new NativeCallback((state, requested) => {
  event('weather=self:' + hex32(requested));
}, 'void', ['pointer', 'uint'], 'thiscall');

const executePhase = new NativeCallback((state, callerArgument) => {
  event('phase=self:' + hex32(callerArgument));
  current.phaseCalls += 1;
  if (current.phaseCalls === current.phase_set_call)
    state.add(1).writeU8(current.phase_state & 0xff);
}, 'void', ['pointer', 'uint'], 'thiscall');

const clearState = new NativeCallback(state => {
  event('clear=self');
  state.add(0x14).writeU32(0);
}, 'void', ['pointer'], 'thiscall');

const hideActionDialog = new NativeCallback(() => {
  event('hide');
}, 'void', [], 'mscdecl');

const updateTitleContent = new NativeCallback((receiver, selector) => {
  event('title=' + pointerHex(receiver) + ':' + hex32(selector));
}, 'void', ['pointer', 'uint'], 'thiscall');

const releasePalette = new NativeCallback(() => {
  event('palette');
}, 'void', [], 'mscdecl');

const resetWindowLayout = new NativeCallback(() => {
  event('layout');
}, 'void', [], 'mscdecl');

const resetSessionWindow = new NativeCallback(() => {
  event('session');
}, 'void', [], 'mscdecl');

const executeTitleAction = new NativeCallback((mode, titleArguments) => {
  event('menu=' + hex32(mode) + ':' + pointerHex(titleArguments));
  return 1;
}, 'uint', ['uint', 'pointer'], 'mscdecl');

const readRecordValue = new NativeCallback(record => {
  scanned += 1;
  return record.readU32();
}, 'uint', ['pointer'], 'thiscall');

const resetAction = new NativeCallback((record, first, second) => {
  event('reset=' + recordOffset(record) + ':' + hex32(first) + ':' +
        hex32(second));
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');

const readRecordConfiguration = new NativeCallback(record => {
  event('config=' + recordOffset(record));
  return current.configuration_byte & 0xff;
}, 'uchar', ['pointer'], 'thiscall');

const processBattlePhase = new NativeCallback(state => {
  event('process=self');
  state.add(1).writeU8(current.tail_state & 0xff);
}, 'void', ['pointer'], 'thiscall');

keepAlive.push(updateWeather, executePhase, clearState, hideActionDialog,
               updateTitleContent, releasePalette, resetWindowLayout,
               resetSessionWindow, executeTitleAction, readRecordValue,
               resetAction, readRecordConfiguration, processBattlePhase);

muteAudio();
Interceptor.replace(address(0x449f91), updateWeather);
Interceptor.replace(address(0x44ed93), executePhase);
Interceptor.replace(address(0x44a421), clearState);
Interceptor.replace(address(0x479bf1), hideActionDialog);
Interceptor.replace(address(0x476176), updateTitleContent);
Interceptor.replace(address(0x41e5c2), releasePalette);
Interceptor.replace(address(0x47b4f7), resetWindowLayout);
Interceptor.replace(address(0x4764b8), resetSessionWindow);
Interceptor.replace(address(0x42f699), executeTitleAction);
Interceptor.replace(address(0x45f670), readRecordValue);
Interceptor.replace(address(0x441744), resetAction);
Interceptor.replace(address(0x418c90), readRecordConfiguration);
Interceptor.replace(address(0x44ebfd), processBattlePhase);
Interceptor.flush();

const runStateMachine = new NativeFunction(
    address(0x44eec5), 'uchar', ['pointer', 'uint'], 'thiscall');
keepAlive.push(runStateMachine);

function stateMemory(state) {
  const head = Array.from(new Uint8Array(state.readByteArray(4)), byte =>
      byte.toString(16).padStart(2, '0')).join('');
  const field = Array.from(new Uint8Array(state.add(0x14).readByteArray(4)),
      byte => byte.toString(16).padStart(2, '0')).join('');
  const trigger = address(0x4b4238).readU8().toString(16).padStart(2, '0');
  return head + ':14=' + field + ':trigger=' + trigger;
}

function snapshot(vector) {
  current = vector;
  trace = '';
  scanned = 0;
  current.phaseCalls = 0;
  current.state = Memory.alloc(0x20);
  const state = new Uint8Array(0x20);
  state[0] = vector.state_seed & 0xff;
  state[1] = vector.state_byte & 0xff;
  state[2] = vector.state_index & 0xff;
  state[3] = vector.state_limit & 0xff;
  current.state.writeByteArray(state);
  current.state.add(0x14).writeU32(0x55667788);

  const records = new Uint8Array(recordCount * recordStride);
  for (let index = vector.zero_record_count; index < recordCount; ++index) {
    const offset = index * recordStride;
    const value = vector.record_value >>> 0;
    records[offset] = value & 0xff;
    records[offset + 1] = (value >>> 8) & 0xff;
    records[offset + 2] = (value >>> 16) & 0xff;
    records[offset + 3] = (value >>> 24) & 0xff;
  }
  address(recordBase).writeByteArray(records);
  address(0x4b4238).writeU8(vector.trigger_initial & 0xff);

  const result = runStateMachine(current.state, vector.caller_argument) & 0xff;
  return vector.name + '|result=' + hex32(result) + ';scanned=' +
      hex32(scanned) + ';memory=' + stateMemory(current.state) +
      ';trace=' + trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + trace});
}
