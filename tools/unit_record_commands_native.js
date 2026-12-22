const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex(value, width) {
  return u32(value).toString(16).padStart(width, '0');
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub, callback);
  return stub;
}

function replaceThiscall(rva, callback) {
  Interceptor.replace(address(rva),
      makeThiscallCallbackWrapper(callback, 1));
}

function replaceCdecl(rva, callback) {
  Interceptor.replace(address(rva), callback);
}

const readSelector = new NativeCallback((stream, selector) => {
  if (!stream.equals(current.stream) || current.index >= 3) {
    current.trace += 'stream-error;';
    return 0x8000;
  }
  const value = u32(current.selectors[current.index++]);
  current.trace += 'select-' + hex(selector, 8) + '=' + hex(value, 8) + ';';
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const modeIsCurrent = new NativeCallback(() => {
  current.trace += current.mode ? 'mode=1;' : 'mode=0;';
  return current.mode ? 1 : 0;
}, 'uchar', [], 'mscdecl');

const applyEffect = new NativeCallback((first, second, third) => {
  current.trace += 'effect:' + hex(first, 8) + ':' + hex(second, 8) +
      ':' + hex(third, 8) + ';';
}, 'void', ['uint', 'int', 'uint'], 'mscdecl');

function recordCallback(label) {
  return new NativeCallback((record, value) => {
    current.trace += label + '=' + hex(record, 8) + ':' + hex(value, 8) + ';';
  }, 'void', ['pointer', 'uint'], 'mscdecl');
}

const storeValue = recordCallback('store');
const addValue = recordCallback('add');
const subtractValue = recordCallback('subtract');
const setByte06 = recordCallback('byte06');
const setByte12 = recordCallback('byte12');
const addLoyalty = recordCallback('loyalty-add');
const subtractLoyalty = recordCallback('loyalty-subtract');

replaceThiscall(0x004183F7, readSelector);
replaceCdecl(0x0040B922, modeIsCurrent);
replaceCdecl(0x0040C28C, applyEffect);
replaceThiscall(0x0040E1A0, storeValue);
replaceThiscall(0x0040DBED, addValue);
replaceThiscall(0x0040DC23, subtractValue);
replaceThiscall(0x00418C70, setByte06);
replaceThiscall(0x00418D00, setByte12);
replaceThiscall(0x0040D2A9, addLoyalty);
replaceThiscall(0x0040D3AE, subtractLoyalty);

const applyUnitEffect = new NativeFunction(
    address(0x004148FE), 'uint', ['pointer'], 'mscdecl');
const applyUnitValue = new NativeFunction(
    address(0x004149F7), 'uint', ['pointer'], 'mscdecl');

const stream = Memory.alloc(4);
const rows = vectors.map(vector => {
  current = {
    mode: Boolean(vector.mode),
    selectors: vector.selectors,
    index: 0,
    stream,
    trace: '',
  };
  let result = 0;
  if (vector.entry === 'effect') result = applyUnitEffect(stream);
  else if (vector.entry === 'value') result = applyUnitValue(stream);
  else current.trace += 'unknown-entry;';
  return 'name=' + vector.name + '|result:' + hex(result, 8) +
      '|trace:' + current.trace;
});

send({rows});
