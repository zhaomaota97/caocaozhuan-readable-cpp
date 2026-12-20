#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'sequence_storage.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];

const cmodule = new CModule(`
#include <stdint.h>
uint32_t invoke(void* self, uint32_t first, const uint32_t* second,
                void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "pushl %[second]\n\t"
      "pushl %[first]\n\t"
      "movl %[self], %%ecx\n\t"
      "call *%[target]\n\t"
      : "=a"(result)
      : [self] "r"(self), [first] "r"(first), [second] "r"(second),
        [target] "r"(target)
      : "ecx", "edx", "memory");
  return result;
}
`);
keepAlive.push(cmodule);

const invokeNative = new NativeFunction(
    cmodule.invoke, 'uint32',
    ['pointer', 'uint32', 'pointer', 'pointer']);
keepAlive.push(invokeNative);

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function emitRows(rows) {
  for (let index = 0; index < rows.length; index += 64) {
    send({rows: rows.slice(index, index + 64)});
  }
  send({done: true});
}

setImmediate(() => {
  const rows = [];
  try {
    for (const vector of vectors) {
      const arena = Memory.alloc(0x2000);
      for (let index = 0; index < 0x2000; index++)
        arena.add(index).writeU8((index * 7 + 3) & 0xFF);
      const state = {
        next: 0x1000,
        allocationIndex: 0,
        allocationSizes: [],
        freedOffsets: [],
        retry: 0x11223344,
      };
      const arenaBase = arena.toUInt32();
      const swapAddress = moduleBase.add(0x80FF0);
      const allocateAddress = moduleBase.add(0x80FE0);
      const freeAddress = moduleBase.add(0x81020);
      const swapCallback = new NativeCallback(value => {
        const previous = state.retry;
        state.retry = value >>> 0;
        return previous;
      }, 'uint32', ['uint32'], 'mscdecl');
      const allocateCallback = new NativeCallback(size => {
        state.allocationIndex++;
        state.allocationSizes.push(size >>> 0);
        if (state.allocationIndex === vector.failAllocation) return 0;
        const block = arena.add(state.next);
        state.next += ((size >>> 0) + 0x3F) & ~0x3F;
        return block.toUInt32();
      }, 'uint32', ['uint32'], 'mscdecl');
      const freeCallback = new NativeCallback(block => {
        const value = block >>> 0;
        state.freedOffsets.push(
            value >= arenaBase && value < arenaBase + 0x2000 ?
                value - arenaBase : 0xFFFFFFFF);
      }, 'void', ['uint32'], 'mscdecl');
      keepAlive.push(swapCallback, allocateCallback, freeCallback);
      Interceptor.replace(swapAddress, swapCallback);
      Interceptor.replace(allocateAddress, allocateCallback);
      Interceptor.replace(freeAddress, freeCallback);
      try {
        const object = Memory.alloc(0x4000);
        object.writeByteArray(new Uint8Array(0x4000));
        if (vector.address === 0x40FE1F) {
          if (vector.setup !== 0) {
            object.add(0x18).writeU32(vector.objectCount);
            object.add(0x1C).writeU32(arenaBase + 0x400);
            ptr(arenaBase + 0x400).writeU32(arenaBase + 0x500);
            ptr(arenaBase + 0x404).writeU32(arenaBase + 0x600);
          }
        } else {
          object.add(0x18).writeU32(vector.objectCount);
          object.add(0x1C).writeU32(arenaBase + 0x400);
          for (let index = 0; index < 3; index++) {
            ptr(arenaBase + 0x400 + index * 4).writeU32(
                vector.setup === index + 1 ? 0 :
                    arenaBase + 0x600 + index * 0x80);
          }
        }

        const values = Memory.alloc(16);
        values.writeU32(vector.values[0]);
        values.add(4).writeU32(vector.values[1]);
        values.add(8).writeU32(vector.values[2]);
        values.add(12).writeU32(0);
        const returned = invokeNative(
            object, vector.values[0], values.add(4),
            moduleBase.add(vector.address - 0x400000)) >>> 0;

        const offsetOf = pointer => {
          const value = pointer >>> 0;
          if (value === 0) return 'null';
          if (value >= arenaBase && value < arenaBase + 0x2000)
            return hex8(value - arenaBase);
          return 'other';
        };
        const count = object.add(0x18).readU32();
        const array = object.add(0x1C).readU32();
        const allocationCount = state.allocationSizes.length;
        let allocationText = '';
        for (let index = 0; index < allocationCount; index++) {
          if (index !== 0) allocationText += ',';
          allocationText += hex8(state.allocationSizes[index]);
        }
        const freedCount = state.freedOffsets.length;
        let freedText = '';
        for (let index = 0; index < freedCount; index++) {
          if (index !== 0) freedText += ',';
          freedText += hex8(state.freedOffsets[index]);
        }
        let memory = 'return=' + hex8(returned) +
            ';retry=' + hex8(state.retry) +
            ';count=' + hex8(count) +
            ';array=' + offsetOf(array) +
            ';allocs=[' + allocationText +
            '];frees=[' + freedText +
            '];entries=[';
        for (let index = 0; index < count && index < 3; index++) {
          if (index !== 0) memory += ',';
          memory += array === 0 ? 'null' :
              offsetOf(ptr(array).add(index * 4).readU32());
        }
        memory += '];blocks=';
        if (vector.address === 0x40FF90) {
          memory += '[';
          for (let index = 0; index < vector.objectCount && index < 3;
               index++) {
            if (index !== 0) memory += ',';
            const block = ptr(arenaBase + 0x400 + index * 4).readU32();
            if (block === 0) {
              memory += 'null';
              continue;
            }
            memory += '[';
            for (let byte = 0; byte < 8; byte++) {
              if (byte !== 0) memory += ',';
              memory += ptr(block).add(byte).readU8()
                  .toString(16).padStart(2, '0');
            }
            memory += ']';
          }
          memory += ']';
        } else {
          memory += 'n/a';
        }
        rows.push(vector.caseName + '\t' + hex8(vector.address) + '\t' +
                  hex8(returned) + '\t' + memory);
      } finally {
        Interceptor.revert(swapAddress);
        Interceptor.revert(allocateAddress);
        Interceptor.revert(freeAddress);
      }
    }
  } catch (error) {
    send({error: String(error && error.stack || error)});
    return;
  }
  emitRows(rows);
});
'''


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    return next(module['sha256'] for module in data['modules']
                if module['file'] == 'Ekd5.exe')


def load_vectors(path):
    vectors = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vectors.append({
                'caseName': row['case'],
                'address': int(row['address'], 0),
                'values': [int(row['argument0'], 0),
                           int(row['value1'], 0),
                           int(row['value2'], 0)],
                'objectCount': int(row['object_count'], 0),
                'setup': int(row['setup'], 0),
                'failAllocation': int(row['fail_allocation'], 0),
            })
    return vectors


def run_cxx(probe, vectors_path):
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    return completed.stdout.splitlines()


def run_native(vectors, executable, working_directory):
    import frida

    rows = []
    errors = []
    finished = threading.Event()

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('stack') or message.get('description'))
            finished.set()
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            errors.append(payload['error'])
            finished.set()
        elif 'rows' in payload:
            rows.extend(payload['rows'])
        elif 'debug' in payload:
            print(payload['debug'])
        elif payload.get('done'):
            finished.set()

    source = FRIDA_SOURCE.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(120):
            raise RuntimeError('native differential worker timed out')
        if errors:
            raise RuntimeError(errors[0])
        return rows
    finally:
        if session is not None:
            session.detach()
        device.kill(pid)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--suite', default='sequence-storage')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    actual_digest = sha256(executable)
    if actual_digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    cxx_rows = run_cxx(probe, args.vectors.resolve())
    native_rows = []
    for vector in vectors:
        native_rows.extend(
            run_native([vector], executable, working_directory))
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print('mismatch at vector ' + str(index))
                print('C++:    ' + expected)
                print('native: ' + actual)
                break
        if len(cxx_rows) != len(native_rows):
            print('row count mismatch: C++=' + str(len(cxx_rows)) +
                  ' native=' + str(len(native_rows)))
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': args.suite,
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': actual_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x0040FE1F', '0x0040FF90'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' native/C++ snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
