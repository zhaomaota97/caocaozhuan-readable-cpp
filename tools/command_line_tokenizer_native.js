const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(va) { return moduleBase.add(va - 0x400000); }
function hexByte(value) { return (value & 0xff).toString(16).padStart(2, "0"); }

const isLeadByte = new NativeFunction(
    Process.getModuleByName("kernel32.dll").getExportByName("IsDBCSLeadByte"),
    "int", ["uint8"], "stdcall");
keepAlive.push(isLeadByte);
for (let value = 0; value < 256; value += 1) {
  if (isLeadByte(value) !== 0) {
    const slot = address(0x4bcde9 + value);
    slot.writeU8(slot.readU8() | 4);
  }
}

const target = new NativeFunction(
    address(0x483160), "void",
    ["pointer", "pointer", "pointer", "pointer", "pointer"], "mscdecl");
keepAlive.push(target);

function snapshot(vector) {
  const command = Memory.alloc(vector.command.length + 1);
  command.writeByteArray(vector.command);
  command.add(vector.command.length).writeU8(0);

  const output = Memory.alloc(2048);
  output.writeByteArray(new Array(2048).fill(0xcd));
  const argv = Memory.alloc(64 * 4);
  argv.writeByteArray(new Array(64 * 4).fill(0xcd));
  const argumentCount = Memory.alloc(4);
  const characterCount = Memory.alloc(4);
  argumentCount.writeS32(-1);
  characterCount.writeS32(-1);

  target(command, vector.argv_enabled ? argv : ptr(0),
         vector.output_enabled ? output : ptr(0), argumentCount,
         characterCount);

  const argc = argumentCount.readS32();
  const chars = characterCount.readS32();
  let trace = "name=" + vector.name + " argc=" + argc + " chars=" + chars +
              " argv=";
  if (!vector.argv_enabled) {
    trace += "null";
  } else {
    for (let index = 0; index < argc; index += 1) {
      if (index !== 0) trace += ",";
      const entry = argv.add(index * 4).readPointer();
      trace += entry.isNull() ? "null" : entry.sub(output).toInt32();
    }
  }
  trace += " buffer=";
  if (!vector.output_enabled) {
    trace += "null";
  } else {
    if (chars < 0 || chars > 2048) {
      throw new Error("invalid character count " + chars);
    }
    for (let index = 0; index < chars; index += 1) {
      trace += hexByte(output.add(index).readU8());
    }
  }
  return trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
