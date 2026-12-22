const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiver = null;
let sourceRecord = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function loadU32(pointer, offset) { return pointer.add(offset).readU32() >>> 0; }
function storeU32(pointer, offset, value) { pointer.add(offset).writeU32(u32(value)); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function install(va, callback, argumentCount) {
  Interceptor.replace(
      address(va), makeThiscallCallbackWrapper(callback, argumentCount));
}

function unitIndex(pointer) {
  return Number(pointer.sub(address(0x4b2c50))) / 0x24;
}

function actionIndex(pointer) {
  return Number(pointer.sub(address(0x4a1b68))) / 0x48 & 0xff;
}

muteNativeAudioImports();

const fill = new NativeCallback((destination, count, value) => {
  event("fill:" + hex32(Number(destination.sub(receiver))) + ":" +
        hex32(count) + ":" + hex32(value));
  for (let index = 0; index < count; index += 1)
    destination.add(index).writeU8(value);
  return destination;
}, "pointer", ["pointer", "uint", "int"], "mscdecl");

const classId = new NativeCallback(record => {
  const index = unitIndex(record) % 3;
  const value = current.classes[index];
  event("class:" + hex8(index) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const marker = new NativeCallback((record, markerId) => {
  let bit = 0;
  if (markerId === 0x39) bit = 0;
  else if (markerId === 0x3a) bit = 1;
  else if (markerId === 0x3c) bit = 2;
  const result = (current.marker_mask >> bit) & 1;
  event("marker:" + hex8(actionIndex(record)) + ":" + hex8(markerId) +
        ":" + hex8(result));
  return result >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const combatScore = new NativeCallback((source, target, probability, reduce) => {
  const role = source.equals(sourceRecord) ? 1 : 0;
  const action = actionIndex(target);
  let index = action % 3;
  for (let candidate = 0; candidate < 3; candidate += 1) {
    if (current.classes[candidate] === action) {
      index = candidate;
      break;
    }
  }
  const value = current.combat[index];
  event("combat:" + hex8(role) + ":" + hex8(action) + ":" +
        hex32(probability) + ":" + hex32(reduce) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer", "pointer", "int", "int"], "mscdecl");

const attackValue = new NativeCallback(record => {
  const index = unitIndex(record) % 3;
  const value = current.attacks[index];
  event("attack:" + hex8(index) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const movementValue = new NativeCallback(record => {
  const index = unitIndex(record) % 3;
  const value = current.movements[index];
  event("move:" + hex8(index) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");

const ratio = new NativeCallback(argument => {
  const role = argument.equals(receiver) ? 1 : 0;
  event("ratio:" + hex8(role) + ":" + hex32(current.ratio));
  return current.ratio >>> 0;
}, "uint", ["pointer"], "mscdecl");

const random = new NativeCallback(threshold => {
  const result = current.random & 0xff;
  event("random:" + hex32(threshold) + ":" + hex8(result));
  return result;
}, "uint8", ["uint"], "mscdecl");

function scoreBarCallback(number) {
  return new NativeCallback((argument, index) => {
    const role = argument.equals(receiver) ? 1 : 0;
    const value = number === 1 ? current.bar1 :
        (number === 2 ? current.bar2 : current.bar3);
    event("bar" + hex8(number) + ":" + hex8(role) + ":" +
          hex8(index) + ":" + hex32(value));
    return value >>> 0;
  }, "uint", ["pointer", "uint"], "mscdecl");
}

const bar1 = scoreBarCallback(1);
const bar2 = scoreBarCallback(2);
const bar3 = scoreBarCallback(3);

keepAlive.push(fill, classId, marker, combatScore, attackValue,
               movementValue, ratio, random, bar1, bar2, bar3);
Interceptor.replace(address(0x47fd13), fill);
install(0x45f670, classId, 0);
install(0x407a09, marker, 1);
install(0x43bc4b, combatScore, 4);
install(0x472c90, attackValue, 0);
install(0x472840, movementValue, 0);
install(0x405d69, ratio, 0);
Interceptor.replace(address(0x47fb32), random);
install(0x40379b, bar1, 1);
install(0x40397d, bar2, 1);
install(0x403a85, bar3, 1);
Interceptor.flush();

const run = new NativeFunction(
    address(0x405e03), "void", ["pointer"], "thiscall");
keepAlive.push(run);

function snapshot(vector) {
  current = vector;
  events = "";
  receiver = Memory.alloc(0x620);
  sourceRecord = Memory.alloc(0x20);
  receiver.writeByteArray(new Array(0x620).fill(0xa5));
  sourceRecord.writeByteArray(new Array(0x20).fill(0x5a));
  receiver.writeU8(vector.mode);
  receiver.add(1).writeU8(0x5a);
  receiver.add(0x608).writeU8(vector.gate);
  for (let index = 0; index < 3; index += 1) {
    receiver.add(0x10 + index).writeU8(vector.selectors[index]);
    storeU32(receiver, 0x84 + index * 4, vector.initial_attacks[index]);
    storeU32(receiver, 0x254 + index * 4, vector.initial_movements[index]);
    storeU32(receiver, 0x430 + index * 4, vector.initial_scores[index]);
  }
  receiver.add(0x13).writeU8(0xff);
  receiver.add(0x0c).writePointer(sourceRecord);
  storeU32(receiver, 0x428, vector.max_attack);
  storeU32(receiver, 0x42c, vector.max_move);
  Memory.protect(address(0x492e04), 4, "rw-");
  address(0x492e04).writeU32(vector.gate & 0xff);

  run(receiver);

  let output = `name=${vector.name} mode=${hex8(receiver.readU8())} ` +
      `byte1=${hex8(receiver.add(1).readU8())} ` +
      `field604=${hex32(loadU32(receiver, 0x604))} ` +
      `gate=${hex8(receiver.add(0x608).readU8())}`;
  for (let index = 0; index < 3; index += 1) {
    output += ` a${index}=${hex32(loadU32(receiver, 0x84 + index * 4))}` +
        ` m${index}=${hex32(loadU32(receiver, 0x254 + index * 4))}` +
        ` s${index}=${hex32(loadU32(receiver, 0x430 + index * 4))}`;
  }
  output += ` maxa=${hex32(loadU32(receiver, 0x428))}` +
      ` maxm=${hex32(loadU32(receiver, 0x42c))}` +
      ` attackTail=${hex32(loadU32(receiver, 0x84 + 0x74))}` +
      ` moveTail=${hex32(loadU32(receiver, 0x254 + 0x74))}` +
      ` events=${events}`;
  return output;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
