#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = (ROOT / 'tests' / 'vectors' /
                   'dialog_session_constructor.tsv')
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const fakeObject = Memory.alloc(0x300);
const renderBlock = Memory.alloc(0x40);
const comparatorLeft = Memory.alloc(0x48);
const comparatorRight = Memory.alloc(0x48);
const comparatorContext = Memory.alloc(0x100 * 4);
const handleBlock = Memory.alloc(8);
const actionIconCases = [
  [0x000, 0x00], [0x001, 0x00], [0x002, 0x00],
  [0x003, 0x00], [0x003, 0x01], [0x004, 0x02],
  [0x00F, 0x00], [0x010, 0x01], [0x011, 0x02],
  [0x013, 0x00], [0x013, 0x01], [0x020, 0x00],
  [0x020, 0x02], [0x021, 0x00], [0x021, 0x01],
  [0x022, 0x00], [0x023, 0x00], [0x0AA, 0x00],
  [0x0AB, 0x00], [0x0AC, 0x00], [0x0AD, 0x00],
  [0x048, 0x00], [0x04C, 0x00], [0x04D, 0x00],
  [0x051, 0x00], [0x063, 0x00], [0x064, 0x00],
  [0x065, 0x00], [0x077, 0x00], [0x095, 0x00],
  [0x0A2, 0x00], [0x0A3, 0x00], [0x0A4, 0x00],
  [0x0A5, 0x00], [0x0A6, 0x00], [0x0A7, 0x00],
  [0x0A8, 0x00], [0x0A9, 0x00], [0x1FF, 0x00],
  [0x200, 0x00], [0xFFFFFFFF, 0x00],
];
const initSites = [0x5BE7A, 0x5BE85, 0x5BE90, 0x5BE9B];
const renderSites = [0x5BEB1, 0x5BEC7, 0x5BEDD, 0x5BEF3,
                     0x5BF09, 0x5BF1F, 0x5BF35, 0x5BF4B];
const allocateSites = [0x5BF95, 0x5BFB8, 0x5BFDB, 0x5BFFE];
const errorSites = [0x5BFA3, 0x5BFC6, 0x5BFE9, 0x5C00C];
const releaseSites = [0x5C028, 0x5C033, 0x5C03E, 0x5C049];
let currentVector = null;
let running = false;
let order = '';
let initializers = 0;
let renderBlocks = 0;
let allocations = 0;
let errors = 0;
let renderArgumentsMatch = true;
let holderOffsets = [0, 0, 0, 0];
let allocationSizes = [0, 0, 0, 0];
let allocationFlags = [0, 0, 0, 0];
let errorTexts = [0, 0, 0, 0];
let errorCounts = [0, 0, 0, 0];
let lifecycleOrder = '';
let orderCalled = false;
let orderComparator = 0;
let orderCount = 0;
let orderDirection = 0;
let orderContext = 0;
let orderBytesOffset = 0xFFFFFFFF;
let closeResult = 1;
let closeEvents = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointerValue(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function append(value) { if (running) order += value; }
function fill(pattern, size) {
  Memory.protect(pattern, size, 'rw-');
  pattern.writeByteArray(Array(size).fill(0xA5));
}
function objectOffset(pointer) {
  const value = pointerValue(pointer);
  const base = fakeObject.toUInt32();
  if (value < base || value >= base + 0x300) return 0xFFFFFFFF;
  return (value - base) >>> 0;
}
function fnv1a(block, size) {
  let hash = 2166136261;
  for (let index = 0; index < size; index += 1) {
    hash = Math.imul((hash ^ block.add(index).readU8()) >>> 0,
                     16777619) >>> 0;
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
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const optionalHeader = ntHeaders.add(20);
  const importDirectory = optionalHeader.add(0x60 + 8);
  const importRva = importDirectory.readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function installCall(rva, callback) {
  const callSite = moduleBase.add(rva);
  Memory.protect(callSite, 5, 'rwx');
  callSite.writeByteArray([0xE8]);
  callSite.add(1).writeS32(callback.sub(callSite.add(5)).toInt32());
}
function installSixByteCall(rva, callback) {
  const callSite = moduleBase.add(rva);
  Memory.protect(callSite, 6, 'rwx');
  callSite.writeByteArray([0xE8]);
  callSite.add(1).writeS32(callback.sub(callSite.add(5)).toInt32());
  callSite.add(5).writeU8(0x90);
}

muteNativeAudioImports();
for (let index = 0; index < initSites.length; index += 1) {
  const siteIndex = index;
  const callback = new NativeCallback(holder => {
    append('o' + siteIndex + ';');
    initializers += 1;
    return holder;
  }, 'pointer', ['pointer'], 'thiscall');
  keepAlive.push(callback);
  installCall(initSites[siteIndex], callback);
}
for (let index = 0; index < renderSites.length; index += 1) {
  const siteIndex = index;
  const callback = new NativeCallback(
      (block, first, second, third, count) => {
        append('r' + siteIndex + ';');
        renderArgumentsMatch = renderArgumentsMatch &&
            first === 0 && second === 0 && third === 0 && count === 0x26 &&
            objectOffset(block) === 0x114 + siteIndex * 0x20;
        renderBlocks += 1;
        return block;
      }, 'pointer', ['pointer', 'uint', 'uint', 'uint', 'uint'],
      'thiscall');
  keepAlive.push(callback);
  installCall(renderSites[siteIndex], callback);
}
for (let index = 0; index < allocateSites.length; index += 1) {
  const siteIndex = index;
  const callback = new NativeCallback((holder, size, flags) => {
    append('a' + siteIndex + ';');
    holderOffsets[siteIndex] = objectOffset(holder);
    allocationSizes[siteIndex] = size >>> 0;
    allocationFlags[siteIndex] = flags & 0xFF;
    allocations += 1;
    return ((currentVector.failure_mask >>> siteIndex) & 1) === 0 ? 1 : 0;
  }, 'uint', ['pointer', 'uint', 'uint'], 'thiscall');
  keepAlive.push(callback);
  installCall(allocateSites[siteIndex], callback);
}
for (let index = 0; index < errorSites.length; index += 1) {
  const callback = new NativeCallback(message => {
    append('e' + errors + ';');
    if (errors < 4) {
      errorTexts[errors] = pointerValue(message);
      errorCounts[errors] = 1;
    }
    errors += 1;
  }, 'void', ['pointer'], 'mscdecl');
  keepAlive.push(callback);
  installCall(errorSites[index], callback);
}
for (let index = 0; index < releaseSites.length; index += 1) {
  const callback = new NativeCallback(holder => {
    lifecycleOrder += 'h' + hex8(objectOffset(holder)) + ';';
  }, 'void', ['pointer'], 'thiscall');
  keepAlive.push(callback);
  installCall(releaseSites[index], callback);
}
const destroyClearCallback = new NativeCallback(object => {
  lifecycleOrder += 'c' + (objectOffset(object) === 0 ? '1' : '0') + ';';
}, 'void', ['pointer'], 'thiscall');
const destroyFreeCallback = new NativeCallback(block => {
  lifecycleOrder += 'f' + (pointerValue(block) === fakeObject.toUInt32()
                               ? '1' : '0') + ';';
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(destroyClearCallback, destroyFreeCallback);
installCall(0x5F68A, destroyClearCallback);
installCall(0x5F69D, destroyFreeCallback);
const orderSortCallback = new NativeCallback(
    (bytes, count, compare, direction, context) => {
      orderCalled = true;
      orderComparator = pointerValue(compare);
      orderCount = count >>> 0;
      orderDirection = direction >>> 0;
      orderContext = context >>> 0;
      orderBytesOffset = objectOffset(bytes);
    }, 'void', ['pointer', 'uint', 'pointer', 'uint', 'uint'], 'mscdecl');
keepAlive.push(orderSortCallback);
installCall(0x5DF16, orderSortCallback);
const comparatorStatCallback = new NativeCallback(
    record => record.add(0x2C).readU8(), 'uint', ['pointer'], 'thiscall');
keepAlive.push(comparatorStatCallback);
for (const site of [0x5DDFC, 0x5DE06, 0x5DE40, 0x5DE4A,
                    0x5DE84, 0x5DE8E]) {
  installCall(site, comparatorStatCallback);
}
const closeHandleCallback = new NativeCallback(handle => {
  closeEvents += hex8(pointerValue(handle)) + ';';
  return closeResult;
}, 'int', ['pointer'], 'stdcall');
keepAlive.push(closeHandleCallback);
installSixByteCall(0x192DA, closeHandleCallback);

const construct = new NativeFunction(
    address(0x45BE6D), 'pointer', ['pointer'], 'thiscall');
const initializeRender = new NativeFunction(
    address(0x4613F3), 'pointer',
    ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
const clearImages = new NativeFunction(
    address(0x45C01B), 'void', ['pointer'], 'thiscall');
const destroySession = new NativeFunction(
    address(0x45F680), 'pointer', ['pointer', 'uint'], 'thiscall');
const sortSessionBytes = new NativeFunction(
    address(0x45BDC3), 'uint',
    ['pointer', 'uint', 'pointer', 'uint', 'uint'], 'mscdecl');
const orderSession = new NativeFunction(
    address(0x45DE9C), 'void', ['pointer', 'uint'], 'thiscall');
const refreshSession = new NativeFunction(
    address(0x45F7D0), 'void', ['pointer'], 'thiscall');
const actionIconCode = new NativeFunction(
    address(0x406A75), 'int', ['uint'], 'mscdecl');
const destroyHandle = new NativeFunction(
    address(0x4032D0), 'uint', ['pointer'], 'thiscall');
const releaseHandle = new NativeFunction(
    address(0x418F49), 'uint', ['pointer'], 'thiscall');
const closeHandle = new NativeFunction(
    address(0x4192C5), 'uint', ['pointer'], 'thiscall');
const comparatorFunctions = [
  new NativeFunction(address(0x45DCEE), 'int',
                     ['uint', 'uint', 'pointer'], 'mscdecl'),
  new NativeFunction(address(0x45DD32), 'int',
                     ['uint', 'uint', 'pointer'], 'mscdecl'),
  new NativeFunction(address(0x45DD81), 'int',
                     ['uint', 'uint', 'pointer'], 'mscdecl'),
  new NativeFunction(address(0x45DDD0), 'int',
                     ['uint', 'uint', 'pointer'], 'mscdecl'),
  new NativeFunction(address(0x45DE14), 'int',
                     ['uint', 'uint', 'pointer'], 'mscdecl'),
  new NativeFunction(address(0x45DE58), 'int',
                     ['uint', 'uint', 'pointer'], 'mscdecl'),
];
keepAlive.push(construct, initializeRender, clearImages, destroySession,
               sortSessionBytes, orderSession, refreshSession,
               actionIconCode, destroyHandle, releaseHandle, closeHandle,
               ...comparatorFunctions);

function renderSnapshot() {
  fill(renderBlock, 0x40);
  const result = initializeRender(renderBlock, 0x11223344, 0x55667788,
                                  0x99AABBCC, 0x26);
  return 'name=render-block result=' +
      (pointerValue(result) === renderBlock.toUInt32() ? '1' : '0') +
      ' hash=' + hex8(fnv1a(renderBlock, 0x40));
}

function lifecycleSnapshot(name, flags) {
  fill(fakeObject, 0x300);
  lifecycleOrder = '';
  let result = true;
  if (flags === null) {
    clearImages(fakeObject);
  } else {
    result = pointerValue(destroySession(fakeObject, flags >>> 0)) ===
             fakeObject.toUInt32();
  }
  return 'name=' + name + ' result=' + (result ? '1' : '0') +
      ' order=' + lifecycleOrder +
      ' hash=' + hex8(fnv1a(fakeObject, 0x300));
}

let sortComparisons = 0;
let sortContext = 0;
let sortEvents = '';
const compareCallback = new NativeCallback((left, right, context) => {
  if (sortComparisons < 8) {
    sortEvents += (left & 0xFF) + ':' + (right & 0xFF) + ';';
  }
  sortComparisons += 1;
  sortContext = context >>> 0;
  return ((left & 0xFF) - (right & 0xFF)) | 0;
}, 'int', ['uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(compareCallback);

function sortSnapshot(name, initial, direction, context) {
  const bytes = Memory.alloc(8);
  bytes.writeByteArray(initial);
  sortComparisons = 0;
  sortContext = 0;
  sortEvents = '';
  const before = Array.from(
      {length: 8}, (_, index) => bytes.add(index).readU8()).join(',');
  try {
    sortSessionBytes(bytes, 8, compareCallback, direction, context);
  } catch (error) {
    throw new Error(String(error) + ' compare=' +
                    hex8(compareCallback.toUInt32()));
  }
  return 'name=' + name + ' bytes=' +
      Array.from({length: 8}, (_, index) => bytes.add(index).readU8()).join(',') +
      ' before=' + before +
      ' calls=' + sortComparisons + ' context=' + hex8(sortContext) +
      ' events=' + sortEvents;
}

function orderSnapshot(name, mode) {
  fill(fakeObject, 0x300);
  fakeObject.add(0x00).writeU32(0x11223344);
  fakeObject.add(0x04).writeU32(9);
  orderCalled = false;
  orderComparator = 0;
  orderCount = 0;
  orderDirection = 0;
  orderContext = 0;
  orderBytesOffset = 0xFFFFFFFF;
  orderSession(fakeObject, mode);
  return 'name=' + name + ' called=' + (orderCalled ? '1' : '0') +
      ' compare=' + hex8(orderComparator) +
      ' count=' + hex8(orderCount) +
      ' direction=' + hex8(orderDirection) +
      ' context=' + hex8(orderContext) +
      ' bytes=' + hex8(orderBytesOffset) +
      ' hash=' + hex8(fnv1a(fakeObject, 0x300));
}

function refreshSnapshot(name, mode) {
  fill(fakeObject, 0x300);
  fakeObject.add(0x00).writeU32(0x11223344);
  fakeObject.add(0x04).writeU32(9);
  address(0x48E3A8).writeU32(mode);
  orderCalled = false;
  orderComparator = 0;
  orderCount = 0;
  orderDirection = 0;
  orderContext = 0;
  orderBytesOffset = 0xFFFFFFFF;
  refreshSession(fakeObject);
  address(0x48E3A8).writeU32(1);
  return 'name=' + name + ' called=' + (orderCalled ? '1' : '0') +
      ' compare=' + hex8(orderComparator) +
      ' count=' + hex8(orderCount) +
      ' direction=' + hex8(orderDirection) +
      ' context=' + hex8(orderContext) +
      ' bytes=' + hex8(orderBytesOffset) +
      ' hash=' + hex8(fnv1a(fakeObject, 0x300));
}

function actionIconSnapshot(actionCase) {
  const index = actionCase[0] >>> 0;
  const byte = actionCase[1] & 0xFF;
  if (index < 0x200) {
    address(0x4A1B68 + index * 0x48).add(0x2B).writeU8(byte);
  }
  const result = actionIconCode(index) & 0xFF;
  return 'name=action-icon-' + hex8(index) + '-' + hex8(byte) +
      ' code=' + hex8(result);
}

function handleSnapshot(name, entry, handleValue, resultValue) {
  handleBlock.writeU32(handleValue >>> 0);
  closeResult = resultValue;
  closeEvents = '';
  const result = entry(handleBlock) >>> 0;
  return 'name=' + name + ' result=' + hex8(result) +
      ' handle=' + hex8(handleBlock.readU32()) +
      ' calls=' + closeEvents;
}

function prepareComparatorRecords() {
  comparatorLeft.writeByteArray(Array(0x48).fill(0));
  comparatorRight.writeByteArray(Array(0x48).fill(0));
  comparatorLeft.writeU16(0x1234);
  comparatorRight.writeU16(0x4321);
  comparatorLeft.add(0x2B).writeU8(0x2A);
  comparatorRight.add(0x2B).writeU8(0x0A);
  comparatorLeft.add(0x2C).writeU8(0x20);
  comparatorRight.add(0x2C).writeU8(0x10);
  comparatorLeft.add(0x15).writeU8(0x10);
  comparatorRight.add(0x15).writeU8(0x20);
  comparatorLeft.add(0x16).writeU8(0x30);
  comparatorRight.add(0x16).writeU8(0x40);
  comparatorLeft.add(0x17).writeU8(0x50);
  comparatorRight.add(0x17).writeU8(0x60);
  for (let index = 0; index < 0x100; index += 1) {
    comparatorContext.add(index * 4).writePointer(comparatorLeft);
  }
  comparatorContext.add(18 * 4).writePointer(comparatorRight);
}

function comparatorSnapshot(mode) {
  prepareComparatorRecords();
  const result = comparatorFunctions[mode](
      0xAABBCC02, 0x11223312, comparatorContext);
  return 'name=compare-mode-' + mode +
      ' result=' + hex8(result >>> 0) +
      ' hash=' + hex8(fnv1a(comparatorLeft, 0x48)) + ',' +
      hex8(fnv1a(comparatorRight, 0x48));
}

function snapshot(vector) {
  currentVector = vector;
  order = '';
  initializers = 0;
  renderBlocks = 0;
  allocations = 0;
  errors = 0;
  renderArgumentsMatch = true;
  holderOffsets = [0, 0, 0, 0];
  allocationSizes = [0, 0, 0, 0];
  allocationFlags = [0, 0, 0, 0];
  errorTexts = [0, 0, 0, 0];
  errorCounts = [0, 0, 0, 0];
  fill(fakeObject, 0x300);
  running = true;
  const result = construct(fakeObject);
  running = false;
  return 'name=' + vector.name +
      ' result=' + (pointerValue(result) === fakeObject.toUInt32() ? '1' : '0') +
      ' render=' + (renderArgumentsMatch ? '1' : '0') +
      ' order=' + order +
      ' hash=' + hex8(fnv1a(fakeObject, 0x300)) +
      ' holders=' + holderOffsets.map(hex8).join(',') +
      ' sizes=' + allocationSizes.map(hex8).join(',') +
      ' flags=' + allocationFlags.join(',') +
      ' errors=' + errorTexts.map(
          (text, index) => hex8(text) + ':' + errorCounts[index]).join(',');
}

Interceptor.attach(address(0x483BC0), {
  onLeave() {
    try {
      send({rows: [
        renderSnapshot(),
        lifecycleSnapshot('clear-images', null),
        lifecycleSnapshot('destroy-keep', 0),
        lifecycleSnapshot('destroy-free', 1),
        sortSnapshot('sort-ascending', [7, 2, 9, 1, 5, 3, 8, 4],
                     0, 0x12345678),
        sortSnapshot('sort-descending', [7, 2, 9, 1, 5, 3, 8, 4],
                     1, 0x87654321),
        comparatorSnapshot(0),
        comparatorSnapshot(1),
        comparatorSnapshot(2),
        comparatorSnapshot(3),
        comparatorSnapshot(4),
        comparatorSnapshot(5),
        orderSnapshot('order-mode-0', 0),
        orderSnapshot('order-mode-1', 1),
        orderSnapshot('order-mode-2', 2),
        orderSnapshot('order-mode-3', 3),
        orderSnapshot('order-mode-4', 4),
        orderSnapshot('order-mode-5', 5),
        orderSnapshot('order-invalid', 6),
        refreshSnapshot('refresh-mode-0', 0),
        refreshSnapshot('refresh-mode-1', 1),
        refreshSnapshot('refresh-mode-2', 2),
        refreshSnapshot('refresh-mode-3', 3),
        refreshSnapshot('refresh-mode-4', 4),
        refreshSnapshot('refresh-mode-5', 5),
        refreshSnapshot('refresh-invalid', 6),
      ].concat(actionIconCases.map(actionIconSnapshot)).concat([
        handleSnapshot('destroy-zero', destroyHandle, 0, 0),
        handleSnapshot('destroy-fail', destroyHandle, 0x12345678, 0),
        handleSnapshot('destroy-success', destroyHandle, 0x12345678, 1),
        handleSnapshot('release-success-high', releaseHandle, 0xFFFFFFFF, 1),
        handleSnapshot('close-success', closeHandle, 0x01020304, 1),
      ]).concat(vectors.map(snapshot)), done: true});
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(4);
  }
});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_vectors(path):
  rows = []
  with path.open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'failure_mask': int(row['failure_mask'], 0),
      })
  if not rows:
    raise ValueError('differential vector file is empty')
  return rows


def load_reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in modules['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, cwd):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('description', 'native worker failed') +
                    '\n' + message.get('stack', ''))
      finished.set()
      return
    if message.get('type') != 'send':
      return
    payload = message.get('payload', {})
    if 'error' in payload:
      errors.append(payload['error'])
      finished.set()
    elif payload.get('done'):
      payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(30):
      raise RuntimeError('dialog session constructor worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  cwd = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'dialog-session-constructor',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': [
            '0x0045BE6D', '0x004613F3', '0x0045C01B', '0x0045F680',
            '0x0045BDC3', '0x0045DE9C', '0x0045DCEE', '0x0045DD32',
            '0x0045DD81', '0x0045DDD0', '0x0045DE14', '0x0045DE58',
            '0x00407872', '0x0045F7D0', '0x00406A75', '0x004032D0',
            '0x00418F49', '0x004192C5',
        ],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(cxx_rows)} dialog constructor snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
