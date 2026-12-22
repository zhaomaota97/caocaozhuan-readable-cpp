const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function label(pointer) {
  if (pointer === null) return hex32(0);
  if (typeof pointer === "number") return hex32(pointer);
  if (pointer.isNull()) return hex32(0);
  return hex32(pointer.toUInt32());
}

const initializeCallback = new NativeCallback(record => {
  event("initialize");
  record.writeU32(0);
  return record;
}, "pointer", ["pointer"], "mscdecl");
const openCallback = new NativeCallback((record, path, mode) => {
  event("open:" + path.readUtf8String() +
        ":mode=" + hex32(mode) + ":was=" + hex32(record.readU32()));
  record.writeU32(current.openResult === 0 ? 0 : 0x11223344);
  return current.openResult;
}, "uint", ["pointer", "pointer", "uint"], "mscdecl");
const probeCallback = new NativeCallback(container => {
  event("probe");
  return ptr(current.probeResult);
}, "pointer", ["pointer"], "mscdecl");
const readCallback = new NativeCallback(
    (record, offset, destination, byteCount) => {
  event("read:handle=" + hex32(record.readU32()) +
        ":offset=" + hex32(offset) + ":destination=" +
        label(destination) + ":bytes=" + hex32(byteCount));
  return current.readResult;
}, "uint", ["pointer", "uint", "pointer", "uint"], "mscdecl");
const closeCallback = new NativeCallback(record => {
  const result = current.closeResults[current.closeIndex++];
  event("close:handle=" +
        hex32(record.readU32()) + ":result=" + hex32(result));
  if (result !== 0) record.writeU32(0);
  return result;
}, "uint", ["pointer"], "mscdecl");

Interceptor.replace(address(0x403320),
                    makeThiscallCallbackWrapper(initializeCallback, 0, 0));
Interceptor.replace(address(0x418f5c),
                    makeThiscallCallbackWrapper(openCallback, 2, 2));
Interceptor.replace(address(0x40e090),
                    makeThiscallCallbackWrapper(probeCallback, 0, 0));
Interceptor.replace(address(0x419184),
                    makeThiscallCallbackWrapper(readCallback, 3, 3));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeCallback, 0, 0));

const invoke = new NativeFunction(address(0x42ba29), "uint", [], "mscdecl");
keepAlive.push(invoke);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector, {
    runtimeRecord: null,
    fileRecord: null,
    container: ptr(0x004AEB50),
    closeIndex: 0,
    closeResults: vector.closeResults.slice(),
  });
  events = "";

  let result = 0;
  try {
    result = invoke() >>> 0;
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  return "name=" + vector.name + ";events=" + events +
      "result=" + hex32(result) + ";close-count=" + current.closeIndex;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
