#!/usr/bin/env python3
import argparse, csv, hashlib, json, subprocess, threading
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
VECTORS = ROOT / 'tests/vectors/action_search_leaf.tsv'
MANIFEST = ROOT / 'reference/manifests/reference-modules.json'
FRIDA = r'''
const vectors = __VECTORS__;
const keep = [];
const base = Process.getModuleByName('Ekd5.exe').base;
let current, events = '';
function address(rva) { return base.add(rva - 0x400000); }
function hex8(v) { return (v >>> 0).toString(16).padStart(8, '0'); }
function event(v) { events += v + '/'; }
function unit(p) { return ((p.toUInt32() - 0x4b2c50) / 0x24) >>> 0; }
function wrap(callback, args) {
  const code = [0x55, 0x89, 0xe5];
  for (let i = args - 1; i >= 0; i--) code.push(0xff, 0x75, 8 + i * 4);
  code.push(0x51);
  const call = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const next = code.length;
  code.push(0x83, 0xc4, (args + 1) * 4, 0xc9);
  if (args) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, c => c.writeByteArray(code));
  if (args) stub.add(code.length - 2).writeU16(args * 4);
  stub.add(call + 1).writeS32(callback.sub(stub.add(next)).toInt32());
  keep.push(stub);
  return stub;
}
const position = new NativeCallback(record => {
  const u = unit(record);
  current.position.writeU8((u + 5) & 0xff);
  current.position.add(1).writeU8((u + 6) & 0xff);
  event('position:' + hex8(u) + ':' + hex8(current.position.readU8()) +
        ':' + hex8(current.position.add(1).readU8()));
  return current.position;
}, 'pointer', ['pointer'], 'mscdecl');
const variant = new NativeCallback(record => {
  event('variant:' + hex8(unit(record)) + ':' + hex8(current.variant));
  return current.variant & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const actionClass = new NativeCallback(record => {
  event('action-class:' + hex8(unit(record)) + ':' +
        hex8(current.actionClass));
  return current.actionClass >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const expand = new NativeCallback((record, coords, marker, first, second) => {
  event('expand:' + hex8(unit(record)) + ':' + hex8(coords.readU8()) +
        ':' + hex8(coords.add(1).readU8()) + ':' + hex8(marker) + ':' +
        hex8(first) + ':' + hex8(second));
  return 0;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const global = new NativeCallback(() => {
  event('global:' + hex8(current.global));
  return current.global & 0xff;
}, 'int', [], 'mscdecl');
const occupant = new NativeCallback(coords => {
  event('occupant:' + hex8(coords.readU8()) + ':' +
        hex8(coords.add(1).readU8()) + ':' + hex8(current.occupant));
  return current.occupant & 0xff;
}, 'int', ['pointer'], 'mscdecl');
const configuration = new NativeCallback(record => {
  event('config:' + hex8(unit(record)) + ':' + hex8(current.configuration));
  return current.configuration & 0xff;
}, 'int', ['pointer'], 'thiscall');
const value = new NativeCallback(record => {
  event('value:' + hex8(unit(record)) + ':' + hex8(current.value));
  return current.value >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const identity = new NativeCallback(record => {
  event('identity:' + hex8(unit(record)) + ':' + hex8(current.identity));
  return current.identity >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const classBelow = new NativeCallback(record => {
  event('class:' + hex8(unit(record)) + ':' + hex8(current.classBelow));
  return current.classBelow & 0xff;
}, 'int', ['pointer'], 'thiscall');
const replacements = [
  [0x403360, wrap(position, 0)], [0x43f8be, wrap(variant, 0)],
  [0x43b470, wrap(actionClass, 0)], [0x436586, wrap(expand, 4)],
  [0x40b922, global], [0x435884, occupant], [0x418c90, configuration],
  [0x472c90, value], [0x45f670, identity], [0x406710, classBelow]
];
for (const [rva, replacement] of replacements) {
  keep.push(replacement);
  Interceptor.replace(address(rva), replacement);
}
const reach = new NativeFunction(address(0x45b2a8), 'uint',
                                 ['uint', 'uint'], 'mscdecl');
const target = new NativeFunction(address(0x45b371), 'uint',
                                  ['uint', 'uint', 'uint'], 'mscdecl');
keep.push(reach, target);
function snapshot(v) {
  current = Object.assign({}, v, {position: Memory.alloc(2)});
  events = '';
  let result;
  if (current.function === 'reach') {
    const list = address(0x4ac748);
    list.writeByteArray(new Array(256).fill(0xff));
    if (current.candidates.length) list.writeByteArray(current.candidates);
    result = reach(current.sourceUnit & 0xff, current.candidateUnit & 0xff);
  } else {
    address(0x4b422c).writeU8(current.dimensions[0] & 0xff);
    address(0x4b422d).writeU8(current.dimensions[1] & 0xff);
    result = target(current.selector, current.sourceUnit & 0xff,
                    current.candidateUnit & 0xff);
  }
  return 'name=' + current.name + ' result=' + hex8(result >>> 0) +
         ' events=' + events;
}
send({rows: vectors.map(snapshot), done: true});
'''
def digest(path):
  h = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1 << 20), b''):
      h.update(block)
  return h.hexdigest()
def seq(text):
  return [] if not text else [int(v, 16) for v in text.split(',')]
def vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'], 'function': row['function'],
          'expected': int(row['expected'], 16),
          'global': int(row['global'], 16),
          'selector': int(row['selector'], 16),
          'sourceUnit': int(row['source_unit'], 16),
          'candidateUnit': int(row['candidate_unit'], 16),
          'dimensions': [int(row['dim_x'], 16), int(row['dim_y'], 16)],
          'occupant': int(row['occupant'], 16),
          'configuration': int(row['configuration'], 16),
          'value': int(row['value'], 16),
          'identity': int(row['identity'], 16),
          'classBelow': int(row['class_below'], 16),
          'variant': int(row['variant'], 16),
          'actionClass': int(row['action_class'], 16),
          'candidates': seq(row['candidates'])})
  if not rows: raise ValueError('empty action-search leaf vectors')
  return rows
def native(rows, executable, working_directory):
  import frida
  done = threading.Event(); payloads = []; errors = []
  def message(item, _data):
    if item.get('type') == 'error':
      errors.append(item.get('stack') or item.get('description')); done.set()
    elif item.get('type') == 'send':
      payload = item.get('payload', {})
      if payload.get('done'): payloads.append(payload); done.set()
  source = FRIDA.replace('__VECTORS__', json.dumps(rows, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = device.attach(pid)
  try:
    script = session.create_script(source)
    script.on('message', message)
    script.load()
    if not done.wait(30): raise RuntimeError('no leaf snapshot')
    if errors: raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    try: device.kill(pid)
    except frida.ProcessNotFoundError: pass
    session.detach()
def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()
  executable = args.exe.resolve()
  working = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve(); vector_path = args.vectors.resolve()
  rows = vectors(vector_path); image = digest(executable)
  manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))
  expected = next(m['sha256'] for m in manifest['modules']
                  if m['file'] == 'Ekd5.exe')
  if image != expected: raise ValueError('native image digest mismatch')
  native_rows = native(rows, executable, working)
  result = subprocess.run([str(probe), str(vector_path)], check=True,
                          capture_output=True, text=True, encoding='utf-8')
  cxx_rows = result.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (cxx, original) in enumerate(zip(cxx_rows, native_rows)):
      if cxx != original:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + cxx); print('native: ' + original); break
    return 1
  output = hashlib.sha256(('\n'.join(cxx_rows) + '\n').encode()).hexdigest()
  report = {'schemaVersion': 1, 'suite': 'action-search-leaf',
            'nativeImage': 'Ekd5.exe', 'nativeImageSha256': image,
            'cxxProbeSha256': digest(probe), 'vectorCount': len(rows),
            'outputSha256': output,
            'functions': ['0x0045B2A8', '0x0045B371']}
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(rows)) + ' action-search leaf snapshots match')
  print('output sha256: ' + output)
if __name__ == '__main__':
  main()
