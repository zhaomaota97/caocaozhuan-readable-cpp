#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const base = Process.getModuleByName('Ekd5.exe').base;
const staticMetadata = 0x48f568;
const keepAlive = [];
let firstMetadata = 0;

function address(value) {
  return base.add(value - 0x400000);
}

function u32(value) {
  return address(value).readU32();
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = base.add(base.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = base.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = base.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = base.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = base.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = base.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function classify(value, metadata) {
  if (value === staticMetadata) return 'static';
  if (value === metadata) return 'self';
  return 'dynamic';
}

function fnv(pointer, size) {
  const bytes = new Uint8Array(pointer.readByteArray(size));
  let hash = 2166136261;
  for (const value of bytes) {
    hash ^= value;
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash;
}

function normalizedPageHash(metadata) {
  const descriptor = address(metadata);
  const regionAddress = descriptor.add(0x10).readU32();
  const region = address(regionAddress);
  const bytes = new Uint8Array(region.readByteArray(0x10000));
  let hash = 2166136261;
  for (let offset = 0; offset < bytes.length; offset++) {
    let value = bytes[offset];
    if (offset % 0x1000 < 4) {
      const page = offset - (offset % 0x1000);
      const relative = address(regionAddress + page).readU32() - regionAddress;
      value = (relative >>> ((offset % 4) * 8)) & 0xff;
    }
    hash ^= value;
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash;
}

function pageDirectoryHash(metadata) {
  const descriptor = address(metadata);
  const regionAddress = descriptor.add(0x10).readU32();
  const region = address(regionAddress);
  let hash = 2166136261;
  for (let page = 0; page < 16; page++) {
    const bytes = new Uint8Array(region.add(page * 0x1000 + 8).readByteArray(0xf0));
    for (const value of bytes) {
      hash ^= value;
      hash = Math.imul(hash, 16777619) >>> 0;
    }
  }
  return hash;
}

function pageAvailableHash(metadata) {
  const descriptor = address(metadata);
  const region = address(descriptor.add(0x10).readU32());
  let hash = 2166136261;
  for (let page = 0; page < 16; page++) {
    const value = region.add(page * 0x1000 + 4).readU32();
    for (let shift = 0; shift < 32; shift += 8) {
      hash ^= (value >>> shift) & 0xff;
      hash = Math.imul(hash, 16777619) >>> 0;
    }
  }
  return hash;
}

function snapshot(metadata) {
  const descriptor = address(metadata);
  const cursor = descriptor.add(8).readU32();
  const candidate = descriptor.add(0xc).readU32();
  const region = address(descriptor.add(0x10).readU32());
  const pageAvailable = [];
  for (let page = 0; page < 16; page++) {
    pageAvailable.push(region.add(page * 0x1000 + 4).readU32());
  }
  return {
    metadata: metadata === staticMetadata ? 'static' : 'dynamic',
    next: classify(descriptor.readU32(), metadata),
    previous: classify(descriptor.add(4).readU32(), metadata),
    descriptorDelta: descriptor.add(8).readU32() - metadata,
    pageDelta: descriptor.add(0xc).readU32() - metadata,
    span: descriptor.add(0x14).readU32() - descriptor.add(0x10).readU32(),
    descriptorHash: fnv(descriptor.add(0x18), 0x2000),
    pageHash: normalizedPageHash(metadata),
    pageDirectoryHash: pageDirectoryHash(metadata),
    pageAvailableHash: pageAvailableHash(metadata),
    pageAvailable,
    current: classify(u32(0x491588), metadata),
    cursorIndex: cursor === 0 ? -1 : (cursor - metadata - 0x18) / 8,
    candidateIndex: candidate === 0 ? -1 : (candidate - metadata - 0x18) / 8,
    reclaimCount: u32(0x4bd010),
  };
}

function allocationProbe() {
  const allocate = new NativeFunction(
      address(0x482890), 'uint32', ['uint32'], 'mscdecl');
  const reallocate = new NativeFunction(
      address(0x482a20), 'uint32', ['uint32', 'uint32'], 'mscdecl');
  const blockSize = new NativeFunction(
      address(0x482bc0), 'uint32', ['uint32'], 'mscdecl');
  const freeBlock = new NativeFunction(
      address(0x482940), 'void', ['uint32'], 'mscdecl');
  const allocateRetryWrapper = new NativeFunction(
      address(0x480fe0), 'uint32', ['uint32'], 'mscdecl');
  const freeWrapper = new NativeFunction(
      address(0x481020), 'void', ['uint32'], 'mscdecl');
  const allocateZeroed = new NativeFunction(
      address(0x484e30), 'uint32', ['int', 'int'], 'mscdecl');
  const locateBlock = new NativeFunction(
      address(0x484140), 'uint32',
      ['uint32', 'pointer', 'pointer'], 'mscdecl');
  const descriptor = address(staticMetadata);
  const region = descriptor.add(0x10).readU32();
  const blocks = [];
  let retryCalls = 0;
  const result = {
    limitResult: allocate(0xffffffe1),
    offsets: {},
    allocationFailure: -1,
  };

  for (let index = 0; index < 256; index++) {
    const block = allocate(480);
    if (block === 0) {
      result.allocationFailure = index;
      break;
    }
    blocks.push(block);
  }
  for (const index of [0, 7, 8, 127, 128, 255]) {
    if (index < blocks.length) {
      result.offsets[index] = blocks[index] - region;
    }
  }
  for (let index = blocks.length - 1; index >= 0; index--) {
    freeBlock(blocks[index]);
  }
  result.reclaimCount = u32(0x4bd010);
  result.allocated = snapshot(staticMetadata);

  const zeroBlock = allocate(0);
  result.zeroBlock = zeroBlock === 0 ? 0 : zeroBlock - region;
  freeBlock(zeroBlock);
  result.zeroReclaimCount = u32(0x4bd010);

  const extraBlock = allocate(480);
  const extraMetadata = u32(0x491588);
  const extraRegion = address(extraMetadata).add(0x10).readU32();
  result.postReclaimBlock = extraBlock === 0 ? 0 : extraBlock - extraRegion;
  result.postReclaim = snapshot(extraMetadata);
  freeBlock(extraBlock);

  function fillBlock(block, size) {
    const pointer = address(block);
    for (let index = 0; index < size; index++) {
      pointer.add(index).writeU8((index * 37 + 11) & 0xff);
    }
  }

  const nullResized = reallocate(0, 37);
  fillBlock(nullResized, 37);
  result.reallocNullSize = blockSize(nullResized);
  result.reallocNullHash = fnv(address(nullResized), 37);
  result.reallocZeroResult = reallocate(nullResized, 0);

  const growOriginal = allocate(16);
  const growNeighbor = allocate(480);
  fillBlock(growOriginal, 16);
  freeBlock(growNeighbor);
  const grown = reallocate(growOriginal, 480);
  result.reallocGrowSame = grown === growOriginal ? 1 : 0;
  result.reallocGrowSize = blockSize(grown);
  result.reallocGrowHash = fnv(address(grown), 16);

  const shrunk = reallocate(grown, 100);
  result.reallocShrinkSame = shrunk === grown ? 1 : 0;
  result.reallocShrinkSize = blockSize(shrunk);
  result.reallocShrinkHash = fnv(address(shrunk), 16);

  const sameSize = allocate(480);
  fillBlock(sameSize, 16);
  const sameResized = reallocate(sameSize, 470);
  result.reallocSameMoved = sameResized !== sameSize ? 1 : 0;
  result.reallocSameSize = blockSize(sameResized);
  result.reallocSameHash = fnv(address(sameResized), 16);
  freeBlock(sameResized);

  const blocked = allocate(32);
  const blocker = allocate(32);
  fillBlock(blocked, 32);
  const moved = reallocate(blocked, 480);
  result.reallocMovedDifferent = moved !== blocked ? 1 : 0;
  result.reallocMovedSize = blockSize(moved);
  result.reallocMovedHash = fnv(address(moved), 32);
  freeBlock(blocker);
  freeBlock(moved);
  freeBlock(shrunk);

  const external = allocate(481);
  fillBlock(external, 481);
  const externalResized = reallocate(external, 700);
  result.reallocExternalSize = blockSize(externalResized);
  result.reallocExternalHash = fnv(address(externalResized), 481);
  freeBlock(externalResized);

  const wrapperBlock = allocateRetryWrapper(33);
  fillBlock(wrapperBlock, 33);
  result.wrapperBlockNonzero = wrapperBlock === 0 ? 0 : 1;
  result.wrapperSize = blockSize(wrapperBlock);
  result.wrapperHash = fnv(address(wrapperBlock), 33);
  freeWrapper(wrapperBlock);

  const zeroCases = [
    ['zero-product', 0, 0], ['unit', 1, 1], ['sixteen', 2, 8],
    ['odd', 3, 7], ['small-240', 15, 16], ['small-256', 16, 16],
    ['small-304', 17, 17], ['small-boundary', 30, 16],
    ['heap-496', 31, 16], ['heap-512', 32, 16],
    ['heap-10000', 100, 100], ['wrapped-zero', 0x10000, 0x10000],
    ['wrapped-nonzero', 0x10001, 0x10000],
    ['negative-product', -1, -1], ['oversized-ff0', -16, 1],
    ['oversized-ffffffff', -1, 1],
    ['oversized-fffffffe', 0x7fffffff, 2],
    ['oversized-ffffffe0', -32, 1],
  ];
  result.zeroed = [];
  const zeroBlocks = [];
  const metadataBuffer = Memory.alloc(4);
  const pageBuffer = Memory.alloc(4);
  for (const [name, elementSize, elementCount] of zeroCases) {
    const block = allocateZeroed(elementSize, elementCount);
    if (block === 0) {
      result.zeroed.push('zeroed-' + name + '=null');
      continue;
    }
    zeroBlocks.push(block);
    let bytes = Math.imul(elementSize, elementCount) >>> 0;
    if (bytes < 0xffffffe1) {
      bytes = bytes === 0 ? 0x10 : ((bytes + 0xf) & 0xfffffff0) >>> 0;
    }
    const header = locateBlock(block, metadataBuffer, pageBuffer);
    const location = header === 0 ? 'external' :
        'page:' + ((block - pageBuffer.readU32()) >>> 0);
    result.zeroed.push('zeroed-' + name + '=' + location + ',size=' +
        blockSize(block) + ',hash=' + fnv(address(block), bytes));
  }
  for (const block of zeroBlocks) freeBlock(block);
  result.zeroed.push('zeroed-reclaim-count=' + u32(0x4bd010));

  const previousCallback = u32(0x4bcc48);
  const previousFlag = u32(0x4bd00c);
  const callback = new NativeCallback(function () {
    retryCalls++;
    return retryCalls === 1 ? 1 : 0;
  }, 'int', ['uint32'], 'mscdecl');
  address(0x4bcc48).writeU32(callback.toUInt32());
  address(0x4bd00c).writeU32(1);
  retryCalls = 0;
  result.zeroRetryResult = allocateZeroed(-16, 1);
  result.zeroRetryCalls = retryCalls;
  retryCalls = 0;
  result.zeroRetryOnceResult = allocateZeroed(-31, 1);
  result.zeroRetryOnceCalls = retryCalls;
  retryCalls = 0;
  result.retryResult = allocate(0xffffffe0);
  result.retryCalls = retryCalls;
  address(0x4bcc48).writeU32(previousCallback);
  address(0x4bd00c).writeU32(previousFlag);

  const initializeVector = new NativeFunction(
      address(0x481120), 'uint32', [], 'mscdecl');
  const appendVector = new NativeFunction(
      address(0x481080), 'uint32', ['uint32'], 'mscdecl');
  const appendVectorBoolean = new NativeFunction(
      address(0x481100), 'int', ['uint32'], 'mscdecl');
  const initialVectorBlock = initializeVector();
  result.vectorInitialNonzero = initialVectorBlock !== 0 ? 1 : 0;
  result.vectorInitialEmpty = u32(0x4bd890) === u32(0x4bd88c) ? 1 : 0;
  result.vectorInitialCapacity = blockSize(u32(0x4bd890));
  const vectorValues = [
    0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555,
    0x66666666, 0x77777777, 0x88888888, 0x99999999, 0xaaaaaaaa,
    0x10000001, 0x10000002, 0x10000003, 0x10000004, 0x10000005,
    0x10000006, 0x10000007, 0x10000008, 0x10000009, 0x1000000a,
    0x1000000b, 0x1000000c, 0x1000000d, 0x1000000e, 0x1000000f,
    0x10000010, 0x10000011, 0x10000012, 0x10000013, 0x10000014,
    0x10000015, 0x10000016, 0x10000017, 0x10000018, 0x10000019,
    0x1000001a,
  ];
  result.vectorDirectResults = vectorValues.map(
      value => appendVector(value) >>> 0);
  result.vectorBooleanResults = [
    appendVectorBoolean(0xabcdef01),
    appendVectorBoolean(0),
  ];
  const vectorBegin = u32(0x4bd890);
  const vectorEnd = u32(0x4bd88c);
  result.vectorCount = Math.floor(((vectorEnd - vectorBegin) >>> 0) / 4);
  result.vectorCapacity = blockSize(vectorBegin);
  result.vectorValues = [];
  for (let index = 0; index < result.vectorCount; index++) {
    result.vectorValues.push(address(vectorBegin + index * 4).readU32());
  }
  return result;
}

Interceptor.attach(address(0x483ea0), {
  onLeave(retval) {
    firstMetadata = retval.toUInt32();
  }
});

Interceptor.attach(address(0x483bc0), {
  onLeave(retval) {
    try {
      const first = snapshot(firstMetadata);
      const initializePrivateHeap = new NativeFunction(
          address(0x483ea0), 'uint32', [], 'mscdecl');
      const secondMetadata = initializePrivateHeap();
      send({
        startupResult: retval.toUInt32(),
        handleNonzero: u32(0x4bd764) !== 0,
        first,
        secondResultNonzero: secondMetadata !== 0,
        second: snapshot(secondMetadata),
        list: snapshot(staticMetadata),
        allocation: allocationProbe(),
        done: true,
      });
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
  }
});
'''


def render_snapshot(name, snapshot):
    return [
        f'{name}.next={snapshot["next"]}',
        f'{name}.previous={snapshot["previous"]}',
        f'{name}.descriptor-delta={snapshot["descriptorDelta"]}',
        f'{name}.page-delta={snapshot["pageDelta"]}',
        f'{name}.span={snapshot["span"]}',
        f'{name}.descriptor-hash={snapshot["descriptorHash"]}',
        f'{name}.page-directory-hash={snapshot["pageDirectoryHash"]}',
        f'{name}.page-available={",".join(str(value) for value in snapshot["pageAvailable"])}',
        f'{name}.page-available-hash={snapshot["pageAvailableHash"]}',
        f'{name}.page-hash={snapshot["pageHash"]}',
        f'{name}.current={snapshot["current"]}',
        f'{name}.cursor-index={snapshot["cursorIndex"]}',
        f'{name}.candidate-index={snapshot["candidateIndex"]}',
        f'{name}.reclaim-count={snapshot["reclaimCount"]}',
    ]


def render_native(payload):
    lines = [
        f'startup-result={payload["startupResult"]}',
        f'handle-nonzero={int(payload["handleNonzero"])}',
        'first.metadata=static',
    ]
    lines.extend(render_snapshot('first', payload['first']))
    lines.append(f'second-result-nonzero={int(payload["secondResultNonzero"])}')
    lines.append('second.metadata=dynamic')
    lines.extend(render_snapshot('second', payload['second']))
    lines.extend(render_snapshot('list', payload['list']))
    allocation = payload['allocation']
    lines.append(f'limit-result={allocation["limitResult"]}')
    for index in (0, 7, 8, 127, 128, 255):
        lines.append(f'block-{index}={allocation["offsets"][str(index)]}')
    lines.append(f'reclaim-count={allocation["reclaimCount"]}')
    lines.extend(render_snapshot('allocated', allocation['allocated']))
    lines.append(f'zero-block={allocation["zeroBlock"]}')
    lines.append(f'zero-reclaim-count={allocation["zeroReclaimCount"]}')
    lines.append(f'post-reclaim-block={allocation["postReclaimBlock"]}')
    lines.extend(render_snapshot('post-reclaim', allocation['postReclaim']))
    lines.append(f'realloc-null-size={allocation["reallocNullSize"]}')
    lines.append(f'realloc-null-hash={allocation["reallocNullHash"]}')
    lines.append(f'realloc-zero-result={allocation["reallocZeroResult"]}')
    lines.append(f'realloc-grow-same={allocation["reallocGrowSame"]}')
    lines.append(f'realloc-grow-size={allocation["reallocGrowSize"]}')
    lines.append(f'realloc-grow-hash={allocation["reallocGrowHash"]}')
    lines.append(f'realloc-shrink-same={allocation["reallocShrinkSame"]}')
    lines.append(f'realloc-shrink-size={allocation["reallocShrinkSize"]}')
    lines.append(f'realloc-shrink-hash={allocation["reallocShrinkHash"]}')
    lines.append(f'realloc-same-moved={allocation["reallocSameMoved"]}')
    lines.append(f'realloc-same-size={allocation["reallocSameSize"]}')
    lines.append(f'realloc-same-hash={allocation["reallocSameHash"]}')
    lines.append(f'realloc-moved-different={allocation["reallocMovedDifferent"]}')
    lines.append(f'realloc-moved-size={allocation["reallocMovedSize"]}')
    lines.append(f'realloc-moved-hash={allocation["reallocMovedHash"]}')
    lines.append(f'realloc-external-size={allocation["reallocExternalSize"]}')
    lines.append(f'realloc-external-hash={allocation["reallocExternalHash"]}')
    lines.append(f'wrapper-block-nonzero={allocation["wrapperBlockNonzero"]}')
    lines.append(f'wrapper-size={allocation["wrapperSize"]}')
    lines.append(f'wrapper-hash={allocation["wrapperHash"]}')
    lines.extend(allocation['zeroed'])
    lines.append(f'zero-retry-result={allocation["zeroRetryResult"]}')
    lines.append(f'zero-retry-calls={allocation["zeroRetryCalls"]}')
    lines.append(
        f'zero-retry-once-result={allocation["zeroRetryOnceResult"]}')
    lines.append(
        f'zero-retry-once-calls={allocation["zeroRetryOnceCalls"]}')
    lines.append(f'retry-result={allocation["retryResult"]}')
    lines.append(f'retry-calls={allocation["retryCalls"]}')
    lines.append(
        f'vector-initial-nonzero={allocation["vectorInitialNonzero"]}')
    lines.append(
        f'vector-initial-empty={allocation["vectorInitialEmpty"]}')
    lines.append(
        f'vector-initial-capacity={allocation["vectorInitialCapacity"]}')
    lines.append('vector-direct-results=' + ','.join(
        str(value) for value in allocation['vectorDirectResults']))
    lines.append('vector-boolean-results=' + ','.join(
        str(value) for value in allocation['vectorBooleanResults']))
    lines.append(f'vector-count={allocation["vectorCount"]}')
    lines.append(f'vector-capacity={allocation["vectorCapacity"]}')
    lines.append('vector-values=' + ','.join(
        str(value) for value in allocation['vectorValues']))
    return lines


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(executable, cwd):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('description', 'native worker failed'))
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

    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = device.attach(pid)
    try:
        script = session.create_script(FRIDA_SOURCE)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('startup heap worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]
    finally:
        session.detach()
        device.kill(pid)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native = render_native(run_native(executable, cwd))
    completed = subprocess.run(
        [str(probe)], check=True, capture_output=True, text=True,
        encoding='utf-8')
    cxx = completed.stdout.splitlines()
    if cxx != native:
        for index, (expected, actual) in enumerate(zip(cxx, native)):
            if expected != actual:
                print(f'mismatch at line {index}: C++={expected!r} '
                      f'native={actual!r}')
                break
        if len(cxx) != len(native):
            print(f'row count mismatch: C++={len(cxx)} native={len(native)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'startup-heap',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'outputSha256': output_digest,
            'functions': [
                '0x00480FE0', '0x00481020',
                '0x00481080', '0x00481100',
                '0x00482890', '0x004828B0', '0x00482900',
                '0x00482940', '0x00482A20', '0x00482BC0',
                '0x00484010', '0x00484070', '0x00484140',
                '0x004841A0', '0x00484200', '0x00484440',
                '0x004845C0', '0x00483BC0', '0x00483EA0',
                '0x00484E30',
            ],
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: startup heap snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
