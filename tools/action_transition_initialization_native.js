const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function install(rva, callback, externalArguments, thiscall) {
  Interceptor.replace(address(rva), thiscall
      ? makeThiscallCallbackWrapper(callback, externalArguments)
      : makeCdeclCallbackWrapper(callback, externalArguments));
}

function makeThiscallInvoker(target) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7).writePointer(target);
  keepAlive.push(stub);
  return stub;
}

const refreshSource = new NativeCallback(() => {
  trace += 'refresh-source;';
}, 'void', [], 'mscdecl');
const validateAction = new NativeCallback(
    (action, sourceRecord, destinationRecord, actionResource) => {
      trace += 'validate:' + hex32(action & 0xff) + ':' +
          hex32(sourceRecord & 0xff) + ':' +
          hex32(destinationRecord & 0xff) + ':' +
          hex32(actionResource | 0) + ';';
      return current.valid !== 0 ? 1 : 0;
    }, 'int', ['uint', 'uint', 'uint', 'int'], 'mscdecl');
const prepareVisual = new NativeCallback(() => {
  trace += 'prepare-visual;';
}, 'void', [], 'mscdecl');
const prepareSequence = new NativeCallback(() => {
  trace += 'prepare-sequence;';
}, 'void', [], 'mscdecl');
const computeDelay = new NativeCallback((_receiver, argument) => {
  trace += 'delay:' + hex32(argument) + ';';
  return current.delay_score >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const computeSelection = new NativeCallback(() => {
  trace += 'selection;';
  return current.selection_score >>> 0;
}, 'uint', [], 'mscdecl');

install(0x0045461c, refreshSource, 0, true);
install(0x00420422, validateAction, 4, false);
install(0x004214bf, prepareVisual, 0, true);
install(0x004224a8, prepareSequence, 0, true);
install(0x00420efb, computeDelay, 1, true);
install(0x0042128b, computeSelection, 0, true);
Interceptor.flush();

const initializeTransition = new NativeFunction(
    makeThiscallInvoker(address(0x00423cc0)),
    'void', ['pointer'], 'mscdecl');
keepAlive.push(initializeTransition);

function run(vector) {
  current = vector;
  trace = '';
  const state = Memory.alloc(0x4b0);
  state.writeByteArray(new Uint8Array(0x4b0));
  state.writeU8(vector.action & 0xff);
  state.add(1).writeU8(vector.source_record & 0xff);
  state.add(0xc).writeU8(vector.destination_record & 0xff);
  state.add(0xd).writeU8(0xa5);
  state.add(0x254).writeU8(vector.display_duration & 0xff);
  state.add(0x255).writeU8(0x5a);
  state.add(0x2d0).writeU32(0x11111111);
  state.add(0x2d4).writeU32(0x22222222);
  state.add(0x4a8).writeS32(vector.action_resource | 0);
  state.add(0x4ac).writeU32(0xffffffff);
  initializeTransition(state);
  trace += 'state:' + hex32(state.add(0xc).readU8()) + ':' +
      hex32(state.add(0xd).readU8()) + ':' +
      hex32(state.add(0x255).readU8()) + ':' +
      hex32(state.add(0x2d0).readU32()) + ':' +
      hex32(state.add(0x2d4).readU32()) + ':' +
      hex32(state.add(0x4ac).readU32()) + ';';
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n' + trace});
}
