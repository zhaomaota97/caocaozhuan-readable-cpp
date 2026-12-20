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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'mci_audio.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';
let current = null;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

const mciReplacement = new NativeCallback((device, message, flags, parameters) => {
  events += 'mci:' + hex8(device) + ':' + hex8(message) + ':' + hex8(flags);
  if ((current.operation === 14 ||
       (current.operation >= 15 && current.operation <= 17)) &&
      message === 0x803 && !parameters.isNull()) {
    const attempt = parameters.add(0x1c).readU32();
    const target = current.operation >= 15
        ? current.open_success_attempt : current.clear_after_play;
    const opened = target === attempt + 1;
    if (opened) parameters.add(4).writeU32(current.device);
    events += 'O|' + parameters.add(0x0c).readPointer().readUtf8String();
    return opened ? 0 : (current.mci_result || 1);
  }
  if (!parameters.isNull()) {
    if (message === 0x806) {
      events += ':' + hex8(parameters.readU32());
    } else if (message === 0x803) {
      events += ':open=' + parameters.add(8).readPointer().readUtf8String();
    } else if (message === 0x814) {
      events += ':' + hex8(parameters.add(8).readU32());
      parameters.add(4).writeU32(current.status_result);
    } else if (message === 0x843) {
      const rectangle = parameters.add(4);
      rectangle.writeU32(current.video_left >>> 0);
      rectangle.add(4).writeU32(current.video_top >>> 0);
      rectangle.add(8).writeU32(current.video_right >>> 0);
      rectangle.add(12).writeU32(current.video_bottom >>> 0);
      events += ':rect=' + hex8(rectangle.readU32()) + ':' +
                hex8(rectangle.add(4).readU32()) + ':' +
                hex8(rectangle.add(8).readU32()) + ':' +
                hex8(rectangle.add(12).readU32());
    } else {
      events += ':ignored';
    }
  } else {
    events += ':null';
  }
  events += '/';
  if (message === 0x806 && current.clear_after_play) {
    address(0x497ae0).writeU16(0xffff);
  }
  return current.mci_result;
}, 'int', ['uint', 'uint', 'uint', 'pointer'], 'stdcall');
keepAlive.push(mciReplacement);

const unhookReplacement = new NativeCallback((hook) => {
  events += 'unhook:' + hex8(hook.toUInt32()) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const clientRectangleReplacement = new NativeCallback((window, output) => {
  output.writeU32(0);
  output.add(4).writeU32(0);
  output.add(8).writeU32(current.client_width >>> 0);
  output.add(12).writeU32(current.client_height >>> 0);
  events += 'client:' + hex8(window.toUInt32()) + ':' +
            hex8(current.client_width) + ':' + hex8(current.client_height) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const clientToScreenReplacement = new NativeCallback((window, output) => {
  const x = output.readU32();
  const y = output.add(4).readU32();
  events += 'screen:' + hex8(window.toUInt32()) + ':' + hex8(x) + ':' +
            hex8(y) + '/';
  output.writeU32((x + 100) >>> 0);
  output.add(4).writeU32((y + 200) >>> 0);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setWindowPositionReplacement = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
      events += 'setpos:' + hex8(window.toUInt32()) + ':' +
                hex8(insertAfter.toUInt32()) + ':' + hex8(x) + ':' + hex8(y) +
                ':' + hex8(width) + ':' + hex8(height) + ':' + hex8(flags) + '/';
      return 1;
    }, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
    'stdcall');
const invalidateReplacement = new NativeCallback((window, rectangle, erase) => {
  events += 'invalidate:' + hex8(window.toUInt32()) + ':' +
            hex8(rectangle.toUInt32()) + ':' + hex8(erase) + '/';
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const updateReplacement = new NativeCallback((window) => {
  events += 'update:' + hex8(window.toUInt32()) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');
let messageBoxCalls = 0;
let activeWindowCalls = 0;
let threadIdCalls = 0;
let hookInstallCalls = 0;
const messageBoxReplacement = new NativeCallback(
    (window, text, caption, type) => {
      messageBoxCalls += 1;
      return 1;
    }, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');
const setActiveWindowReplacement = new NativeCallback((window) => {
  activeWindowCalls += 1;
  return ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const getWindowThreadProcessIdReplacement = new NativeCallback(
    (window, processId) => {
      threadIdCalls += 1;
      return 0x5678;
    }, 'uint', ['pointer', 'pointer'], 'stdcall');
const setWindowsHookExReplacement = new NativeCallback(
    (hookType, hookProc, module, threadId) => {
      hookInstallCalls += 1;
      return ptr(0x7777);
    }, 'pointer', ['int', 'pointer', 'pointer', 'uint'], 'stdcall');
let menuLockCalls = 0;
let menuEnableCalls = 0;
let prepareCalls = 0;
let paletteZeroCalls = 0;
let paletteRestoreCalls = 0;
let retryPromptCalls = 0;
let pumpCalls = 0;
let inputCallbackCalls = 0;
let motionQueryCalls = 0;
let currentPlayer = null;
let tracking = false;
let trackingThread = 0;
function isTracking() {
  return tracking && current.operation >= 15 && current.operation <= 17 &&
      Process.getCurrentThreadId() === trackingThread;
}
const menuLockReplacement = new NativeCallback((state) => {
  if (isTracking()) menuLockCalls += 1;
}, 'void', ['int'], 'stdcall');
const menuEnableReplacement = new NativeCallback((disabled) => {
  if (isTracking()) menuEnableCalls += 1;
}, 'void', ['uint'], 'mscdecl');
const prepareReplacement = new NativeCallback(() => {
  if (isTracking()) prepareCalls += 1;
}, 'void', [], 'mscdecl');
const paletteReplacement = new NativeCallback((first, count) => {
  if (isTracking() && first === 0 && count === 0) paletteZeroCalls += 1;
  if (isTracking() && first === 0 && count === 0x100) paletteRestoreCalls += 1;
}, 'void', ['int', 'int'], 'mscdecl');
const retryPromptReplacement = new NativeCallback((path) => {
  if (isTracking()) retryPromptCalls += 1;
  return current.retry_result;
}, 'int', ['pointer'], 'mscdecl');
const messagePumpReplacement = new NativeCallback(() => {
  if (!isTracking()) return;
  pumpCalls += 1;
  if (!currentPlayer.isNull() && current.stop_after_pump === pumpCalls) {
    currentPlayer.add(0x14).writeU32(0);
  }
  if (current.completion_after_pump === pumpCalls) {
    address(0x497a90).writeU32(1);
  }
}, 'void', [], 'mscdecl');
const inputCallbackReplacement = new NativeCallback((count) => {
  if (isTracking()) inputCallbackCalls += 1;
}, 'void', ['uint'], 'mscdecl');
const motionQueryReplacement = new NativeCallback((window) => {
  if (isTracking()) motionQueryCalls += 1;
  return current.motion_result;
}, 'int', ['pointer'], 'stdcall');
keepAlive.push(unhookReplacement, clientRectangleReplacement,
               clientToScreenReplacement, setWindowPositionReplacement,
               invalidateReplacement, updateReplacement,
               messageBoxReplacement, setActiveWindowReplacement,
               getWindowThreadProcessIdReplacement,
               setWindowsHookExReplacement, menuLockReplacement,
               menuEnableReplacement, prepareReplacement,
               paletteReplacement, retryPromptReplacement,
               messagePumpReplacement, inputCallbackReplacement,
               motionQueryReplacement);

muteNativeAudioImports();
replaceIat('mciSendCommandA', mciReplacement);
replaceIat('UnhookWindowsHookEx', unhookReplacement);
replaceIat('GetClientRect', clientRectangleReplacement);
replaceIat('ClientToScreen', clientToScreenReplacement);
replaceIat('SetWindowPos', setWindowPositionReplacement);
replaceIat('InvalidateRect', invalidateReplacement);
replaceIat('UpdateWindow', updateReplacement);
replaceIat('MessageBoxA', messageBoxReplacement);
replaceIat('SetActiveWindow', setActiveWindowReplacement);
replaceIat('GetWindowThreadProcessId', getWindowThreadProcessIdReplacement);
replaceIat('SetWindowsHookExA', setWindowsHookExReplacement);
Interceptor.replace(address(0x475e67), menuLockReplacement);
Interceptor.replace(address(0x4759bc), menuEnableReplacement);
Interceptor.replace(address(0x42c557), prepareReplacement);
Interceptor.replace(address(0x47c754), paletteReplacement);
Interceptor.replace(address(0x474c11), retryPromptReplacement);
Interceptor.replace(address(0x47eac4), messagePumpReplacement);
Interceptor.replace(address(0x42c646), inputCallbackReplacement);
Interceptor.replace(address(0x4263c5), motionQueryReplacement);

const queryState = new NativeFunction(
    address(0x41f707), 'int', ['pointer'], 'thiscall');
const pause = new NativeFunction(
    address(0x41f76b), 'void', ['pointer'], 'thiscall');
const play = new NativeFunction(
    address(0x41f7a1), 'int', ['pointer', 'uint'], 'thiscall');
const initializeAvi = new NativeFunction(
    address(0x41f072), 'int', ['pointer'], 'thiscall');
const initializeAviWrapper = new NativeFunction(
    address(0x41f05f), 'int', ['pointer'], 'thiscall');
const initializeAviAltWrapper = new NativeFunction(
    address(0x41f7fe), 'int', ['pointer'], 'thiscall');
const initializeFixedAviWrapper = new NativeFunction(
    address(0x41ef70), 'void', [], 'mscdecl');
const queryPaused = new NativeFunction(
    address(0x41f6b3), 'int', ['pointer'], 'thiscall');
const seekAndPlay = new NativeFunction(
    address(0x41f3e4), 'int', ['pointer', 'uint'], 'thiscall');
const closeAvi = new NativeFunction(
    address(0x41f0cb), 'int', ['pointer', 'pointer'], 'thiscall');
const centerAvi = new NativeFunction(
    address(0x41f2da), 'void', ['pointer', 'pointer'], 'thiscall');
const closeFixedAvi = new NativeFunction(
    address(0x41f80d), 'int', ['pointer'], 'mscdecl');
const centerFixedAvi = new NativeFunction(
    address(0x41f84f), 'void', ['pointer'], 'mscdecl');
const pauseWrapper = new NativeFunction(
    address(0x41f8ba), 'void', [], 'mscdecl');
const resumeWrapper = new NativeFunction(
    address(0x41f8c9), 'int', [], 'mscdecl');
const initializeAviPlayer = new NativeFunction(
    address(0x41f13b), 'int', ['pointer', 'pointer', 'pointer'], 'thiscall');
const playAvi = new NativeFunction(
    address(0x41f4bd), 'uint', ['pointer', 'pointer', 'uint', 'int', 'int',
                               'int', 'uint', 'uint'], 'thiscall');
const playAviDefaultCallback = new NativeFunction(
    address(0x41f862), 'void', ['uint', 'int', 'int', 'int', 'uint'],
    'mscdecl');
const playAviFixedCallback = new NativeFunction(
    address(0x41f88f), 'void', ['uint', 'int', 'int', 'int'], 'mscdecl');
keepAlive.push(queryState, pause, play, pauseWrapper, resumeWrapper,
               initializeAvi, initializeAviWrapper, initializeAviAltWrapper,
               initializeFixedAviWrapper,
               queryPaused, seekAndPlay, closeAvi, centerAvi, closeFixedAvi,
               centerFixedAvi, initializeAviPlayer, playAvi,
               playAviDefaultCallback, playAviFixedCallback);

const rows = [];
const player = Memory.alloc(0x20);
const testAviPath = Memory.allocUtf8String('TEST.AVI');
for (const vector of vectors) {
  current = vector;
  events = '';
  messageBoxCalls = 0;
  activeWindowCalls = 0;
  threadIdCalls = 0;
  hookInstallCalls = 0;
  menuLockCalls = 0;
  menuEnableCalls = 0;
  prepareCalls = 0;
  paletteZeroCalls = 0;
  paletteRestoreCalls = 0;
  retryPromptCalls = 0;
  pumpCalls = 0;
  inputCallbackCalls = 0;
  motionQueryCalls = 0;
  currentPlayer = player;
  address(0x497ae0).writeU16(vector.device & 0xffff);
  address(0x497a90).writeU32(0);
  address(0x497a94).writeU32(0);
  setWord(0x4b6a68, vector.window);
  setWord(0x4b6a60, 0x4b6a60);
  setWord(0x497a98, vector.hook);
  setWord(0x497a9c, vector.overlay);
  player.writeByteArray(new Uint8Array(0x20));
  player.add(0x10).writeU32(vector.player_state_10);
  address(0x497a78).writeByteArray(new Uint8Array(0x18));
  address(0x497a78).add(0x10).writeU32(vector.player_state_10);
  tracking = true;
  trackingThread = Process.getCurrentThreadId();
  let result = 0;
  if (vector.operation === 0) result = queryState(address(0x497a78));
  else if (vector.operation === 1) pause(address(0x497a78));
  else if (vector.operation === 2) result = play(address(0x497a78), vector.window);
  else if (vector.operation === 3) pauseWrapper();
  else if (vector.operation === 4) result = resumeWrapper();
  else if (vector.operation === 5) result = initializeAvi(address(0x497a78));
  else if (vector.operation === 6) {
    result = initializeAviWrapper(address(0x497a78));
  } else if (vector.operation === 7) {
    result = initializeAviAltWrapper(address(0x497a78));
  } else if (vector.operation === 8) result = queryPaused(address(0x497a78));
  else if (vector.operation === 9) {
    result = seekAndPlay(player, vector.window);
  } else if (vector.operation === 10) {
    result = closeAvi(player, ptr(vector.window));
  } else if (vector.operation === 11) {
    result = closeFixedAvi(ptr(vector.window));
  } else if (vector.operation === 12) {
    centerAvi(player, ptr(vector.window));
  } else if (vector.operation === 13) {
    centerFixedAvi(ptr(vector.window));
  } else if (vector.operation === 14) {
    result = initializeAviPlayer(player, ptr(vector.window), testAviPath);
  } else if (vector.operation === 15) {
    result = playAvi(player, ptr(vector.window), vector.notify_result,
                     vector.play_loop, vector.play_continue,
                     vector.play_keep_open, vector.unused_argument,
                     vector.input_callback_count);
  } else if (vector.operation === 16) {
    currentPlayer = address(0x497a78);
    playAviDefaultCallback(vector.notify_result, vector.play_loop,
                           vector.play_continue, vector.play_keep_open,
                           vector.input_callback_count);
  } else if (vector.operation === 17) {
    currentPlayer = address(0x497a78);
    playAviFixedCallback(vector.notify_result, vector.play_loop,
                         vector.play_continue, vector.play_keep_open);
  } else if (vector.operation === 18) {
    initializeFixedAviWrapper();
  }
  else throw new Error('unsupported MCI operation');
  tracking = false;
  events += hex8(address(0x497ae0).readU16()) + ':' +
            hex8(address(0x497a98).readU32()) + ':' +
            hex8(address(0x497a9c).readU32()) + ':' +
            hex8(messageBoxCalls) + ':' + hex8(activeWindowCalls) + ':' +
            hex8(threadIdCalls) + ':' + hex8(hookInstallCalls) + ':' +
            hex8(menuLockCalls) + ':' + hex8(menuEnableCalls) + ':' +
            hex8(prepareCalls) + ':' + hex8(paletteZeroCalls) + ':' +
            hex8(paletteRestoreCalls) + ':' + hex8(retryPromptCalls) + ':' +
            hex8(pumpCalls) + ':' + hex8(inputCallbackCalls) + ':' +
            hex8(motionQueryCalls);
  const observed = vector.operation === 11 || vector.operation === 13 ||
          vector.operation === 16 || vector.operation === 17 ||
          vector.operation === 18
      ? address(0x497a78) : player;
  rows.push('name=' + vector.name + ' result=' + hex8(result) +
            ' device=' + hex8(vector.device) +
            ' object0=' + hex8(observed.readU32()) +
            ' object1=' + hex8(observed.add(4).readU32()) +
            ' object2=' + hex8(observed.add(8).readU32()) +
            ' object3=' + hex8(observed.add(12).readU32()) +
            ' object10=' + hex8(observed.add(0x10).readU32()) +
            ' object14=' + hex8(observed.add(0x14).readU32()) +
            ' events=' + events);
}
send({done: true, rows: rows});
'''


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if not rows:
        raise ValueError('MCI vector file is empty')
    loaded = []
    for row in rows:
        vector = {'name': row['case']}
        for field, value in row.items():
            if field != 'case':
                value = (value or '').strip()
                vector[field] = int(value, 16) if value else 0
        loaded.append(vector)
    return loaded


def load_reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY[
            'IMAGE_DIRECTORY_ENTRY_IMPORT']])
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

    import_names = ['mciSendCommandA', 'UnhookWindowsHookEx', 'GetClientRect',
                    'ClientToScreen', 'SetWindowPos', 'InvalidateRect',
                    'UpdateWindow', 'MessageBoxA', 'SetActiveWindow',
                    'GetWindowThreadProcessId', 'SetWindowsHookExA']
    iat = {name: find_import_iat(executable, name) for name in import_names}
    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('MCI worker produced no snapshot')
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


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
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
            'suite': 'mci-audio',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0041EF70', '0x0041F05F', '0x0041F072', '0x0041F0CB',
                          '0x0041F13B', '0x0041F2DA', '0x0041F3E4',
                          '0x0041F4BD', '0x0041F6B3',
                          '0x0041F707', '0x0041F76B', '0x0041F7A1',
                          '0x0041F7FE', '0x0041F80D', '0x0041F84F',
                          '0x0041F862', '0x0041F88F',
                          '0x0041F8BA', '0x0041F8C9'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} MCI-audio snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
