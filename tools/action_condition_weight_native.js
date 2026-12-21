const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let object = null;
let actionRecord = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function installStub(va, calleeStackBytes) {
  const target = address(va);
  const code = [0xb8, 0, 0, 0, 0];
  if (calleeStackBytes === 0) code.push(0xc3);
  else code.push(0xc2, calleeStackBytes & 0xff,
                 (calleeStackBytes >>> 8) & 0xff);
  Memory.patchCode(target, code.length, cursor => cursor.writeByteArray(code));
  Memory.protect(target, code.length, "rwx");
  return {
    setValue(value) {
      target.add(1).writeU32(value >>> 0);
    },
  };
}

function bytes32(value) {
  return [value & 0xff, (value >>> 8) & 0xff,
          (value >>> 16) & 0xff, value >>> 24];
}

function installRecordStub(va) {
  const target = address(va);
  const actionSlot = Memory.alloc(4);
  const actingSlot = Memory.alloc(4);
  const selectedSlot = Memory.alloc(4);
  const actionAddress = actionSlot.toUInt32();
  const actingAddress = actingSlot.toUInt32();
  const selectedAddress = selectedSlot.toUInt32();
  const code = [0x39, 0x0d, ...bytes32(actionAddress), 0x74, 0x06,
                0xa1, ...bytes32(selectedAddress), 0xc3,
                0xa1, ...bytes32(actingAddress), 0xc3];
  Memory.patchCode(target, code.length, cursor => cursor.writeByteArray(code));
  Memory.protect(target, code.length, "rwx");
  keepAlive.push(actionSlot, actingSlot, selectedSlot);
  return {actionSlot, actingSlot, selectedSlot};
}

const classValue = installStub(0x425ab0, 0);

const actionValue = installStub(0x4065f0, 4);

const conditionValue = installStub(0x40681a, 0);

const recordValue = installRecordStub(0x4065d0);

const identityValue = installStub(0x45f670, 0);

const scoreValue = installStub(0x4072bd, 0);

const conditionWeight = new NativeFunction(
    address(0x42128b), "uint", ["pointer", "pointer"], "fastcall");
keepAlive.push(conditionWeight);

function snapshot(vector) {
  current = vector;
  object = Memory.alloc(0x4b0);
  actionRecord = Memory.alloc(0x48);
  object.writeByteArray(Array(0x4b0).fill(0));
  actionRecord.writeByteArray(Array(0x48).fill(0));
  object.writeU8(vector.actionType & 0xff);
  object.add(0x0c).writeU8(vector.selectedIndex & 0xff);
  object.add(4).writePointer(actionRecord);
  object.add(0x4a8).writeU32(vector.gate >>> 0);
  classValue.setValue(vector.classByte & 0xff);
  actionValue.setValue(vector.actionByte & 0xff);
  conditionValue.setValue(vector.conditionClass >>> 0);
  recordValue.actionSlot.writePointer(actionRecord);
  recordValue.actingSlot.writeU32(vector.actingByte & 0xff);
  recordValue.selectedSlot.writeU32(vector.selectedByte & 0xff);
  identityValue.setValue(vector.unitIndex >>> 0);
  scoreValue.setValue(vector.score & 0xff);
  const result = conditionWeight(object, ptr(0));
  return "name=" + vector.name + " result=" + hex32(result);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
