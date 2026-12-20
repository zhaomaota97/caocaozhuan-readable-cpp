#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_list.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
EXPECTED_NATIVE_FAULTS = {
    'select-absent': 'access violation accessing 0x4f6cec',
}

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + '/'; }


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
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const panelVisible = new NativeCallback(() => current.visible, 'int',
                                        ['pointer'], 'stdcall');
const showWindow = new NativeCallback((panel, command) => {
  event('s=' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const sendMessage = new NativeCallback((panel, message, wparam, lparam) => {
  event('m=' + hex8(panel.toUInt32()) + ':' + hex8(message) +
        ':' + hex8(wparam.toUInt32()) + ':' + hex8(lparam.toUInt32()));
  return 1;
}, 'int', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(panelVisible, showWindow, sendMessage);
replaceIat('IsWindowVisible', panelVisible);
replaceIat('ShowWindow', showWindow);
replaceIat('SendMessageA', sendMessage);

const playSound = new NativeCallback(() => { event('p'); return 0; },
                                     'int', ['pointer', 'int'], 'thiscall');
const refreshPanel = new NativeCallback((record, panel) => {
  const index = (record.toUInt32() - 0x4A1B68) / 0x48;
  event('f=' + index);
  return 0;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const redrawPanel = new NativeCallback(panel => { event('d'); return 0; },
                                       'int', ['pointer'], 'mscdecl');
const selectSurface = new NativeCallback(surface => {
  event('u=' + surface);
  return 0;
}, 'int', ['uint'], 'mscdecl');
keepAlive.push(playSound, refreshPanel, redrawPanel, selectSurface);
Interceptor.replace(address(0x47467A), makeThiscallCallbackWrapper(playSound, 2));
Interceptor.replace(address(0x478688), makeThiscallCallbackWrapper(refreshPanel, 1));
Interceptor.replace(address(0x47963C), makeCdeclCallbackWrapper(redrawPanel, 1));
Interceptor.replace(address(0x47CAE3), makeCdeclCallbackWrapper(selectSurface, 1));

function writeTable(first, second) {
  const table = address(0x4B6CF0);
  for (let index = 0; index < 0x200; index++) {
    table.add(index * 4).writeU32(0xFFFFFFFF);
  }
  table.writeU32(first >>> 0);
  table.add(4).writeU32(second >>> 0);
}

const rebuild = new NativeCallback(selector => {
  selector >>>= 0;
  event('b=' + selector);
  const values = selector === 0 ? current.rebuild0 : current.rebuild1;
  writeTable(values[0], values[1]);
  return 2;
}, 'uint', ['uint'], 'mscdecl');
const findUnit = new NativeCallback(identifier => {
  event('g=' + (current.unit_index & 0xFF));
  return current.unit_index & 0xFF;
}, 'int', ['pointer'], 'mscdecl');
const configuration = new NativeCallback(record => {
  event('c=' + (current.configuration & 0xFF));
  return current.configuration & 0xFF;
}, 'int', ['pointer'], 'mscdecl');
const belowLimit = new NativeCallback(record => {
  event('l=' + (current.below_limit & 0xFF));
  return current.below_limit >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const modeThree = new NativeCallback(() => current.mode === 3 ? 1 : 0,
                                     'int', [], 'mscdecl');
keepAlive.push(rebuild, findUnit, configuration, belowLimit, modeThree);
Interceptor.replace(address(0x47980D), makeCdeclCallbackWrapper(rebuild, 1));
Interceptor.replace(address(0x477ADC), makeThiscallCallbackWrapper(findUnit, 0));
Interceptor.replace(address(0x418C90), makeThiscallCallbackWrapper(configuration, 0));
Interceptor.replace(address(0x406710), makeThiscallCallbackWrapper(belowLimit, 0));
Interceptor.replace(address(0x40B922), makeCdeclCallbackWrapper(modeThree, 0));

const selectionWord = Memory.alloc(2);
const selectionQuery = new NativeCallback((object, actionIndex) => {
  selectionWord.writeU16(current.selection_word & 0xFFFF);
  event('q=' + hex8(actionIndex >>> 0) + ':' +
        hex8(current.selection_word & 0x0FFF));
  return selectionWord;
}, 'pointer', ['pointer', 'int'], 'mscdecl');
const beginSelectionStatus = new NativeCallback(object => {
  event('b=' + hex8(object.toUInt32()));
}, 'void', ['pointer'], 'mscdecl');
const loadSelectionStatus = new NativeCallback((object, unitIndex) => {
  event('l=' + hex8(object.toUInt32()) + ':' + (unitIndex & 0xFF));
}, 'void', ['pointer', 'int'], 'mscdecl');
const selectionActiveWindow = new NativeCallback(window => {
  event('a=' + hex8(window.toUInt32()));
  return window;
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(selectionQuery, beginSelectionStatus, loadSelectionStatus,
               selectionActiveWindow);
Interceptor.replace(address(0x463F9C),
                    makeThiscallCallbackWrapper(selectionQuery, 1));
Interceptor.replace(address(0x453E32),
                    makeThiscallCallbackWrapper(beginSelectionStatus, 0));
Interceptor.replace(address(0x455298),
                    makeThiscallCallbackWrapper(loadSelectionStatus, 1));
replaceIat('SetActiveWindow', selectionActiveWindow);
Interceptor.attach(address(0x479795), {
  onEnter(args) {
    if (current.address === 0x0047ADE4) {
      event('s=' + hex8(args[0].toUInt32()));
    }
  }
});

const callCommand = new NativeFunction(address(0x47993A), 'void', [],
                                      'mscdecl');
const callRefresh = new NativeFunction(address(0x479728), 'void', ['uint'],
                                      'mscdecl');
const callSelect = new NativeFunction(address(0x479795), 'void', ['uint'],
                                     'mscdecl');
const callToggle = new NativeFunction(address(0x479A01), 'void', ['uint'],
                                     'mscdecl');
const callReplace = new NativeFunction(address(0x479954), 'void', ['uint'],
                                      'mscdecl');
const callEnsure = new NativeFunction(address(0x4799B0), 'void', ['uint'],
                                     'mscdecl');
const callSelectAtIndex = new NativeFunction(
    address(0x47ADE4), 'void', ['pointer', 'int'], 'thiscall');
keepAlive.push(callCommand, callRefresh, callSelect, callToggle,
               callReplace, callEnsure, callSelectAtIndex);

function setInitialTable(values) {
  const table = address(0x4B6CF0);
  for (let index = 0; index < 0x200; index++) {
    table.add(index * 4).writeU32(index < values.length
        ? values[index] >>> 0 : 0xFFFFFFFF);
  }
}

function readTable() {
  let output = '';
  for (let index = 0; index < 4; index++) {
    output += hex8(address(0x4B6CF0).add(index * 4).readU32());
  }
  return output;
}

function snapshot(vector) {
  current = vector;
  events = '';
  address(0x4B7508).writeU32(0x00610000);
  address(0x4B7504).writeU32(vector.selected);
  setInitialTable(vector.table);
  switch (vector.address) {
    case 0x0047993A: callCommand(); break;
    case 0x00479728: callRefresh(vector.argument0); break;
    case 0x00479795: callSelect(vector.argument0); break;
    case 0x00479A01: callToggle(vector.argument0); break;
    case 0x00479954: callReplace(vector.argument0); break;
    case 0x004799B0: callEnsure(vector.argument0); break;
    case 0x0047ADE4: {
      const selectionObject = Memory.alloc(0x60);
      selectionObject.writeByteArray(new Array(0x60).fill(0));
      selectionObject.add(0x54).writeU32(vector.selection_mode);
      callSelectAtIndex(selectionObject, vector.argument0 | 0);
      break;
    }
    default: throw new Error('unknown action-list address');
  }
  return 'name=' + vector.case + ' result=00000000 selected=' +
      hex8(address(0x4B7504).readU32()) + ' table=' + readTable() +
      ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('action-list vector file is empty')
  vectors = []
  for row in source:
    vector = {'case': row['case']}
    vector['address'] = int(row['address'], 16)
    for name in ('argument0', 'selected', 'visible', 'mode', 'configuration',
                 'below_limit', 'rebuild1_0', 'rebuild1_1', 'rebuild0_0',
                 'rebuild0_1', 'unit_index', 'table0', 'table1', 'table2',
                 'table3'):
      vector[name] = int(row[name], 16)
    vector['rebuild1'] = [vector['rebuild1_0'], vector['rebuild1_1']]
    vector['rebuild0'] = [vector['rebuild0_0'], vector['rebuild0_1']]
    vector['table'] = [vector['table0'], vector['table1'],
                       vector['table2'], vector['table3']]
    vector['selection_mode'] = int(row.get('selection_mode', '0'), 16)
    vector['selection_word'] = int(row.get('selection_word', '0'), 16)
    vector['selection_unit'] = int(row.get('selection_unit', '0'), 16)
    vectors.append(vector)
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  iat = {name: find_import_iat(executable, name)
         for name in ('IsWindowVisible', 'ShowWindow', 'SendMessageA',
                      'SetActiveWindow')}
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__IAT__', json.dumps(iat, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('action-list worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


def verify_native_fault(vector, executable, working_directory):
  expected = EXPECTED_NATIVE_FAULTS[vector['case']]
  try:
    run_native([vector], executable, working_directory)
  except RuntimeError as error:
    message = str(error)
    if expected in message:
      return message
    raise RuntimeError('unexpected native fault for ' + vector['case'] +
                       ': ' + message) from error
  raise RuntimeError('expected native fault did not occur: ' + vector['case'])


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--case')
  parser.add_argument('--suite', default='action-list')
  parser.add_argument('--function', action='append')
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['case'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  total_vector_count = len(vectors)
  native_faults = []
  reachable_vectors = []
  for vector in vectors:
    if vector['case'] in EXPECTED_NATIVE_FAULTS:
      native_faults.append({
          'case': vector['case'],
          'detail': verify_native_fault(
              vector, executable, working_directory),
      })
    else:
      reachable_vectors.append(vector)
  vectors = reachable_vectors
  native_rows = (run_native(vectors, executable, working_directory)
                 if vectors else [])
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  vector_names = {vector['case'] for vector in vectors}
  cxx_rows = [line for line in cxx_rows
              if line.startswith('name=') and
              line[5:].split(' ', 1)[0] in vector_names]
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
  functions = args.function or [
      '0x0047993A', '0x00479728', '0x00479795', '0x00479A01',
      '0x00479954', '0x004799B0']
  report = {
      'schemaVersion': 1,
      'suite': args.suite,
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'totalVectorCount': total_vector_count,
      'comparableVectorCount': len(vectors),
      'expectedNativeFaults': native_faults,
      'outputSha256': output_digest,
      'functions': functions,
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' ' + args.suite + ' snapshots match' +
        (', ' + str(len(native_faults)) + ' expected native fault' if
         native_faults else ''))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
