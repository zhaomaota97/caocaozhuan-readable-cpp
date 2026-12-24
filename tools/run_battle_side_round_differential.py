#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'battle_side_round.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'battle_side_round_native.js'
REFERENCE = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x0044E851
FIELDS = [
    'state_flag', 'state_stage', 'map_flags', 'game_window',
    'interrupt_after_pumps', 'reset_after_cleanup', 'phase0_index',
    'phase0_action_state', 'phase0_status', 'phase0_mask4', 'phase0_mask2',
    'phase1_index', 'phase1_action_state', 'phase1_status', 'phase1_mask4',
    'phase1_mask2', 'complete_sets_candidate',
]


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
    data = json.loads(REFERENCE.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
    lines = Path(path).read_text(encoding='utf-8').splitlines()
    vectors = []
    for line in lines[1:]:
        if not line.strip():
            continue
        values = line.split(None, len(FIELDS) + 1)
        if len(values) < len(FIELDS) + 1:
            raise ValueError('malformed battle side round vector: ' + line)
        vector = {'name': values[0]}
        for name, text in zip(FIELDS, values[1:]):
            vector[name] = int(text, 16)
        vector['expected'] = values[-1].strip() if len(values) > len(FIELDS) + 1 else ''
        vectors.append(vector)
    return vectors


def run_native(vectors, executable, working_directory, timeout):
    finished = threading.Event()
    payloads = []
    errors = []
    progress = ['<script startup>']
    traces = []
    case_events = {}

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('stack') or message.get(
                'description', 'native worker failed'))
            finished.set()
            return
        if message.get('type') != 'send':
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            errors.append(payload['error'])
            finished.set()
        elif 'trace' in payload:
            progress[0] = payload['trace']
            traces.append(payload['trace'])
            del traces[:-20]
            if payload['trace'].startswith('case-events:'):
                name, trace = payload['trace'][12:].split('=', 1)
                case_events[name] = trace
        elif 'progress' in payload:
            progress[0] = payload['progress']
        elif payload.get('done'):
            payloads.append(payload)
            finished.set()

    source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(timeout):
            raise TimeoutError(
                'battle side round worker produced no snapshot; last vector: ' +
                progress[0] + '; traces: ' + ' | '.join(traces))
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError('battle side round worker returned no rows')
        return payloads[0]['rows'], case_events, traces
    finally:
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass
        if session is not None:
            try:
                session.detach()
            except frida.InvalidOperationError:
                pass


def run_cxx(probe, vectors_path, case=None):
    command = [str(probe), str(vectors_path)]
    if case:
        command.append(case)
    process = subprocess.run(
        command, check=False, text=True,
        stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if process.returncode != 0:
        raise RuntimeError(process.stderr or process.stdout or 'C++ probe failed')
    return process.stdout.splitlines(), process.stderr.strip()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--timeout', type=int, default=90)
    parser.add_argument('--case')
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('unknown vector: ' + args.case)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows, native_events, native_traces = run_native(
        vectors, executable, working_directory, args.timeout)
    cxx_rows, cxx_events = run_cxx(probe, vectors_path, args.case)
    if len(native_rows) != len(cxx_rows):
        raise RuntimeError('row count mismatch: native=' +
                           str(len(native_rows)) + ' cxx=' + str(len(cxx_rows)))
    for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
        if native != cxx:
            name = vectors[index - 1]['name']
            trace = native_events.get(name, '')
            raise RuntimeError(
                'snapshot ' + str(index) + ' differs\nnative: ' + native +
                '\ncxx:    ' + cxx + '\n' + name + ' trace: ' + trace +
                '\nlast callbacks: ' + ' | '.join(native_traces) +
                '\ncxx trace: ' + cxx_events)

    for vector, row in zip(vectors, cxx_rows):
        if vector['expected'] and row != vector['expected']:
            raise RuntimeError(
                'vector expectation mismatch: ' + vector['name'] +
                '\nactual:   ' + row + '\nexpected: ' + vector['expected'])

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': 'battle-side-round',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'snapshotCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': [f'0x{PROCEDURE:08X}'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' battle side round snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
