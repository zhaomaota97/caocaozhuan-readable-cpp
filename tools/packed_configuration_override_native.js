const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let command = null;
let valueIndex = 0;
let record = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) { return typeof value === "number" ? value >>> 0 : value.toUInt32(); }
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function hex2(value) { return (value & 0xff).toString(16).padStart(2, "0"); }
function event(text) { events += text + ";"; }
function thiscall(callback, stackCount, cleanup) {
  const code = [0x55, 0x89, 0xe5];
  for (let i = stackCount - 1; i >= 0; i -= 1) code.push(0xff, 0x75, 8 + i * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3); else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, c => c.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const select = new NativeCallback((object, selector) => {
  const value = current.values[valueIndex++];
  event("select=" + (object.equals(command) ? "1" : "0") + ":" +
        hex8(selector) + ":" + hex8(value));
  return value >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const resolve = new NativeCallback((base, index) => {
  event("resolve=" + (u32(base) === 0x00492f90 ? "1" : "0") + ":" +
        hex8(index));
  return record;
}, "pointer", ["pointer", "uint"], "mscdecl");
keepAlive.push(select, resolve);
Interceptor.replace(address(0x4183f7), thiscall(select, 1, 1));
Interceptor.replace(address(0x418dd0), thiscall(resolve, 1, 1));
Interceptor.flush();

const target = new NativeFunction(address(0x412dd6), "uint", ["pointer"], "mscdecl");
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  valueIndex = 0;
  events = "";
  command = Memory.alloc(4);
  command.writeU32(0xa5a5a5a5);
  record = Memory.alloc(0x30);
  record.writeByteArray(new Array(0x30).fill(0xa5));
  for (let index = 0x0f; index < 0x73; index += 1) {
    address(0x494fd4 + index * 0x40).writeU32(
        index === vector.match_index ? (vector.values[0] & 0xffff) : 0xdeadbeef);
  }
  const result = target(command);
  let bytes = "";
  for (let offset = 0x14; offset <= 0x21; offset += 1) {
    bytes += hex2(record.add(offset).readU8());
  }
  return "name=" + vector.name + " result=" + hex8(result) +
         " events=" + events + " record=" + bytes;
}

try { send({done: true, rows: vectors.map(snapshot)}); }
catch (error) { send({error: String(error) + "\n" + error.stack}); }
