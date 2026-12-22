const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}

function makeRegisterCaptureWrapper(targetAddress) {
  const trampoline = Memory.alloc(64);
  const code = [
    0x55,                         // push ebp
    0x53,                         // push ebx
    0x57,                         // push edi
    0x8B, 0x7C, 0x24, 0x10,       // mov edi, [esp + capture]
    0x8B, 0x44, 0x24, 0x14,       // mov eax, [esp + accumulator]
    0x8B, 0x5C, 0x24, 0x18,       // mov ebx, [esp + preservation seed]
    0x8B, 0x4C, 0x24, 0x1C,       // mov ecx, [esp + selected register]
    0x8B, 0x6C, 0x24, 0x20,       // mov ebp, [esp + caller frame]
    0x8B, 0x54, 0x24, 0x24,       // mov edx, [esp + consumed stack arg]
    0x52,                         // push edx
    0xE8, 0x00, 0x00, 0x00, 0x00, // call target
    0x89, 0x07,                   // mov [edi], eax
    0x89, 0x5F, 0x04,             // mov [edi + 4], ebx
    0x89, 0x4F, 0x08,             // mov [edi + 8], ecx
    0x89, 0x57, 0x0C,             // mov [edi + 12], edx
    0x89, 0x6F, 0x10,             // mov [edi + 16], ebp
    0x5F,                         // pop edi
    0x5B,                         // pop ebx
    0x5D,                         // pop ebp
    0xC3,                         // ret
  ];
  const callOffset = 28;
  const nextOffset = callOffset + 5;
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  trampoline.add(callOffset + 1).writeS32(
      targetAddress.sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32', 'pointer', 'uint32'],
      'mscdecl');
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const selectedWrapper =
    makeRegisterCaptureWrapper(address(0x480fbd));
const callerFrameWrapper =
    makeRegisterCaptureWrapper(address(0x480fc6));

function snapshot(vector) {
  const capture = Memory.alloc(20);
  capture.writeByteArray(new Uint8Array(20));
  const frame = Memory.alloc(16);
  frame.writeByteArray(new Uint8Array(16).fill(vector.preservation_seed));
  frame.add(8).writeU32(vector.frame_value);

  const selected = vector.variant === 'selected'
      ? vector.selected_value : vector.preservation_seed;
  address(0x48f304).writeU32(0x11111111);
  address(0x48f308).writeU32(0x22222222);
  address(0x48f30c).writeU32(0x33333333);
  const wrapper = vector.variant === 'selected'
      ? selectedWrapper : callerFrameWrapper;
  wrapper(capture, vector.accumulator, vector.preservation_seed,
          selected, frame, 0xDECAFBAD);

  const returned = capture.readU32();
  const preservedEbx = capture.add(4).readU32();
  const preservedEcx = capture.add(8).readU32();
  const untouchedEdx = capture.add(12).readU32();
  const capturedEbp = capture.add(16).readU32();
  if (returned !== vector.accumulator ||
      preservedEbx !== vector.preservation_seed ||
      preservedEcx !== selected ||
      untouchedEdx !== 0xDECAFBAD ||
      capturedEbp !== frame.toUInt32()) {
    throw new Error('register contract mismatch for ' + vector.name);
  }

  const capturedAccumulator = address(0x48f304).readU32();
  const capturedSelected = address(0x48f308).readU32();
  const capturedFrame = address(0x48f30c).readU32();
  const expectedSelected = vector.variant === 'selected'
      ? vector.selected_value : vector.frame_value;
  if (capturedAccumulator !== vector.accumulator ||
      capturedSelected !== expectedSelected ||
      capturedFrame !== frame.toUInt32()) {
    throw new Error('exception context mismatch for ' + vector.name);
  }

  return 'name=' + vector.name + ' selected=' + hex32(capturedSelected) +
      ' accumulator=' + hex32(capturedAccumulator) + ' frame_match=1';
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
