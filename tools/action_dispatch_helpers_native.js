const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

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
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const tileCode = new NativeCallback(coordinates => {
  events += "tile:" + hex32(coordinates) + ":" +
      hex32(current.tile_code) + ";";
  return current.tile_code & 0xff;
}, "uint8", ["pointer"], "mscdecl");
Interceptor.replace(address(0x435991), tileCode);
keepAlive.push(tileCode);

function installPredicate(slot, group, field) {
  const callback = new NativeCallback(value => {
    events += "predicate:" + group + ":" + hex32(value) + ":" +
        hex32(current[field]) + ";";
    return current[field];
  }, "uint", ["uint"], "mscdecl");
  Interceptor.replace(address(slot), callback);
  keepAlive.push(callback);
}

installPredicate(0x420ab6, 1, "first_result");
installPredicate(0x420b17, 2, "editable_result");
installPredicate(0x420b42, 3, "second_result");
installPredicate(0x420b98, 4, "selection_result");

function installMaskUpdate(slot, label) {
  const callback = new NativeCallback((record, mask) => {
    events += label + ":" + hex32(record) + ":" + hex32(mask) + ";";
  }, "void", ["pointer", "uint"], "thiscall");
  Interceptor.replace(address(slot), callback);
  keepAlive.push(callback);
}

installMaskUpdate(0x4066c0, "set");
installMaskUpdate(0x418da0, "clear");

const recordActionIndex = new NativeCallback(record => {
  events += "value:" + hex32(record) + ":" + hex32(current.action_index) +
      ";";
  return current.action_index;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x45f670), recordActionIndex);
keepAlive.push(recordActionIndex);

const refreshAction = new NativeCallback(value => {
  events += "refresh:" + hex32(value) + ";";
}, "void", ["uint"], "mscdecl");
Interceptor.replace(address(0x479a01), refreshAction);
keepAlive.push(refreshAction);

const targetRange = new NativeCallback((action, target) => {
  events += "target:" + hex32(action) + ":" + hex32(target) + ":" +
      hex32(current.target_range) + ";";
  return current.target_range & 0xff;
}, "uint8", ["uint8", "uint8"], "mscdecl");
Interceptor.replace(address(0x420bbd), targetRange);
keepAlive.push(targetRange);

const rangeBranch = new NativeCallback(record => {
  events += "branch:" + hex32(record) + ":" + hex32(current.range_branch) +
      ";";
  return current.range_branch;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x43ffed), rangeBranch);
keepAlive.push(rangeBranch);

const directionState = new NativeCallback((record, index, enabled) => {
  events += "direction:" + hex32(record) + ":" + hex32(index) + ":" +
      hex32(enabled) + ";";
}, "void", ["pointer", "uint8", "int"], "thiscall");
Interceptor.replace(address(0x43f98e), directionState);
keepAlive.push(directionState);

const conditionMatches = new NativeFunction(
    address(0x42097a), "uint", ["uint", "uint"], "mscdecl");
const applyProperties = new NativeFunction(
    address(0x420e25), "void", ["uint", "uint"], "mscdecl");
const applyDirection = new NativeFunction(
    address(0x420cb2), "void", ["uint", "uint"], "mscdecl");

function snapshot(vector) {
  current = vector;
  events = "";
  let result = 0;
  if (vector.function === 0x0042097a) {
    result = conditionMatches(vector.action, vector.unit_index);
  } else if (vector.function === 0x00420e25) {
    applyProperties(vector.action, vector.unit_index);
  } else if (vector.function === 0x00420cb2) {
    applyDirection(vector.action, vector.unit_index);
  } else {
    events += "invalid;";
  }
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
      events;
}

send({rows: vectors.map(snapshot), done: true});
