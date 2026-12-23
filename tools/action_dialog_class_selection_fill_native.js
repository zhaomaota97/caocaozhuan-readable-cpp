const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let receiver = null;
let records = null;
let events = '';
let availabilityCalls = 0;
let availableCount = 0;
let reads = 0;
let evaluations = 0;
let notifications = 0;
let inserts = 0;
let contractFailures = 0;
let stage = 'load';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex32(value) {
  return u32(value).toString(16).padStart(8, '0');
}

function trace(event) {
  events += event + ';';
}

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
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

function makeThiscallWrapper(callback, stackArguments, cleanupArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArguments + 1) * 4, 0xc9);
  if (cleanupArguments === 0) {
    code.push(0xc3);
  } else {
    code.push(0xc2, cleanupArguments * 4, 0);
  }
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArguments * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

function indexesInclude(mode, index) {
  switch (mode) {
    case 0: return false;
    case 1: return true;
    case 2: return index === 0 || index === 173;
    case 3:
      return index === 1 || index === 2 || index === 5 || index === 80 ||
             index === 172 || index === 173;
    case 4: return index === 0 || index === 4 || index === 9;
    case 5: return index === 86;
    default: return false;
  }
}

function sourceFromRecord(record) {
  if (record.isNull()) {
    contractFailures += 1;
    return 0xae;
  }
  const relative = (u32(record) - u32(address(0x4a1b68))) >>> 0;
  if (relative % 0x48 !== 0) contractFailures += 1;
  const source = Math.floor(relative / 0x48);
  if (source >= 0xae) contractFailures += 1;
  return source;
}

function actionForSource(source) {
  switch (current.action_mode) {
    case 0:
      return source % 7 === 3 ? 0xff : (source + 1) & 0x7f;
    case 1:
      return 0xff;
    case 2:
      if (source === 0) return 0x11;
      if (source === 173) return 0xee;
      return 0xff;
    case 3:
      return source === 7 ? 0xff : (source * 5 + 13) & 0xff;
    case 4:
      return (source * 3 + 1) & 0xfe;
    default:
      return 0xff;
  }
}

const availabilityHook = new NativeCallback(index => {
  availabilityCalls += 1;
  trace('a:' + hex32(index));
  if (index >>> 0 >= 0xae) contractFailures += 1;
  const available = indexesInclude(
      current.availability_mode, index >>> 0);
  if (available) availableCount += 1;
  return available ? 1 : 0;
}, 'uint8', ['int'], 'mscdecl');

const nameHook = new NativeCallback((record, filter) => {
  reads += 1;
  const source = sourceFromRecord(record);
  if ((filter & 0xff) !== (current.filter & 0xff)) contractFailures += 1;
  filter &= 0xff;
  const value = actionForSource(source);
  trace('n:' + hex32(source) + ':' + hex32(filter) + ':' + hex32(value));
  return value;
}, 'uint8', ['pointer', 'uint'], 'mscdecl');

const kindHook = new NativeCallback((record, filter) => {
  reads += 1;
  const source = sourceFromRecord(record);
  if ((filter & 0xff) !== (current.filter & 0xff)) contractFailures += 1;
  filter &= 0xff;
  const value = (source * 3 + filter + 7) & 0xff;
  trace('k:' + hex32(source) + ':' + hex32(filter) + ':' + hex32(value));
  return value;
}, 'uint8', ['pointer', 'uint'], 'mscdecl');

const extraHook = new NativeCallback((record, filter) => {
  reads += 1;
  const source = sourceFromRecord(record);
  if ((filter & 0xff) !== (current.filter & 0xff)) contractFailures += 1;
  filter &= 0xff;
  const value = (source * 5 + filter + 11) & 0xff;
  trace('x:' + hex32(source) + ':' + hex32(filter) + ':' + hex32(value));
  return value;
}, 'uint8', ['pointer', 'uint'], 'mscdecl');

const evaluateHook = new NativeCallback((owner, action) => {
  evaluations += 1;
  if (!owner.equals(current.predicate_ptr)) contractFailures += 1;
  let value = 0;
  switch (current.predicate_mode) {
    case 0: value = 1; break;
    case 1: value = (Math.imul(action, 3) + 0x12345678) >>> 0; break;
    case 2: value = 0; break;
    case 3: value = 0xffffffff; break;
    default: value = action === 0 ? 0xffffffff : action; break;
  }
  trace('e:' + hex32(action) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer', 'uint8'], 'mscdecl');

const notifyHook = new NativeCallback(windowReceiver => {
  if (windowReceiver.isNull()) contractFailures += 1;
  const value = (current.notify_start +
                 notifications * current.notify_delta) >>> 0;
  trace('t:' + hex32(value));
  notifications += 1;
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const insertHook = new NativeCallback((windowReceiver, action, record) => {
  if (windowReceiver.isNull()) contractFailures += 1;
  const relative = (u32(record) - u32(records)) >>> 0;
  if (relative !== inserts * 12) contractFailures += 1;
  trace('i:' + hex32(relative) + ':' + hex32(action) + ':' +
        hex32(record.readU8()) + ':' + hex32(record.add(1).readU8()) + ':' +
        hex32(record.add(2).readU8()) + ':' + hex32(record.add(3).readU8()) +
        ':' + hex32(record.add(4).readU32()) + ':' +
        hex32(record.add(8).readU32()));
  inserts += 1;
  return current.insert_result !== 0 ? 1 : 0;
}, 'bool', ['pointer', 'uint', 'pointer'], 'mscdecl');

keepAlive.push(availabilityHook, nameHook, kindHook, extraHook, evaluateHook,
               notifyHook, insertHook);
muteNativeAudioImports();
Interceptor.replace(address(0x41a190), availabilityHook);
Interceptor.replace(address(0x4065f0),
                    makeThiscallWrapper(nameHook, 1, 1));
Interceptor.replace(address(0x4095e0),
                    makeThiscallWrapper(kindHook, 1, 1));
Interceptor.replace(address(0x409680),
                    makeThiscallWrapper(extraHook, 1, 1));
Interceptor.replace(address(0x407907),
                    makeThiscallWrapper(evaluateHook, 1, 1));
Interceptor.replace(address(0x41c3c0),
                    makeThiscallWrapper(notifyHook, 0, 0));
Interceptor.replace(address(0x463d83),
                    makeThiscallWrapper(insertHook, 2, 2));
Interceptor.flush();

const fill = new NativeFunction(
    address(0x466d5d), 'int', ['pointer', 'pointer', 'uint', 'pointer'],
    'thiscall');
keepAlive.push(fill);

function snapshot(vector) {
  stage = 'initialize:' + vector.name;
  current = vector;
  events = '';
  availabilityCalls = 0;
  availableCount = 0;
  reads = 0;
  evaluations = 0;
  notifications = 0;
  inserts = 0;
  contractFailures = 0;
  receiver = Memory.alloc(0x40);
  receiver.writeByteArray(new Array(0x40).fill(0xcd));
  records = Memory.alloc(0x1000);
  records.writeByteArray(new Array(0x1000).fill(0xcc));
  const predicate = vector.predicate_present
      ? Memory.alloc(4) : ptr(0);
  current.predicate_ptr = predicate;
  stage = 'call:' + vector.name;
  const result = fill(receiver, records, vector.filter, predicate);
  stage = 'snapshot:' + vector.name;
  return 'name=' + vector.name + ' result=' + hex32(result) +
         ' records=' + hex32(fnv1a(records, 0x1000)) +
         ' availability=' + hex32(availabilityCalls) +
         ' available=' + hex32(availableCount) +
         ' reads=' + hex32(reads) +
         ' evaluations=' + hex32(evaluations) +
         ' notifications=' + hex32(notifications) +
         ' inserts=' + hex32(inserts) +
         ' failures=' + hex32(contractFailures) +
         ' events=' + hex32(fnv1aText(events));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: stage + ': ' + (error.stack || String(error))});
}
