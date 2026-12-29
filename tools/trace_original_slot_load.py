#!/usr/bin/env python3
"""Load a save slot after the original has initialized its game buffer."""

from __future__ import annotations

import argparse
import json
import os
import subprocess
import tempfile
import threading
import time
from pathlib import Path

import frida


TOOLS = Path(__file__).resolve().parent
STARTUP_SCRIPT = TOOLS / 'trace_original_startup_buffer.js'
AUTOMATION_SCRIPT = TOOLS / 'automate_original_load.js'
SEQUENCE_SCRIPT = TOOLS / 'trace_original_slot_sequence_passive.js'
CREATE_NO_WINDOW = 0x08000000


def start_powershell(arguments: list[str]) -> subprocess.Popen[bytes]:
    return subprocess.Popen(
        [
            'powershell.exe',
            '-NoProfile',
            '-ExecutionPolicy',
            'Bypass',
            *arguments,
        ],
        stdin=subprocess.DEVNULL,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        creationflags=CREATE_NO_WINDOW,
    )


def stop_process(process: subprocess.Popen[bytes] | None) -> None:
    if process is None or process.poll() is not None:
        return
    process.terminate()
    try:
        process.wait(timeout=2)
    except subprocess.TimeoutExpired:
        process.kill()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--native-directory', type=Path, required=True)
    parser.add_argument('--slot', type=int, choices=range(1, 11), required=True)
    parser.add_argument('--startup-timeout', type=float, default=120.0)
    parser.add_argument('--post-load-duration', type=float, default=20.0)
    parser.add_argument(
        '--post-load-input-interval',
        type=float,
        default=0.0,
        help='post Enter to the game window at this interval after loading',
    )
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()

    native_directory = args.native_directory.resolve()
    executable = native_directory / 'Ekd5.exe'
    if not executable.is_file():
        raise FileNotFoundError(executable)

    output = args.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    output_handle = output.open('w', encoding='utf-8', newline='\n')
    device = frida.get_local_device()
    pid = device.spawn(
        [str(executable)],
        cwd=str(native_directory),
        stdio='pipe',
    )
    ready_fd, ready_name = tempfile.mkstemp(prefix='caocao-mute-', suffix='.txt')
    os.close(ready_fd)
    ready_path = Path(ready_name)
    dialog_ready = threading.Event()
    muter = None
    hider = None
    session = None
    activation_session = None

    def emit(message, data=None):
        payload = {
            'message': message,
            'dataLength': len(data) if data is not None else 0,
        }
        # Frida can return lone surrogate code points for legacy ANSI window
        # text. ASCII-escaping keeps every JSONL row machine-readable while
        # the raw GBK bytes remain available in textBytes.
        encoded = json.dumps(payload, ensure_ascii=True)
        print(encoded, flush=True)
        output_handle.write(encoded + '\n')
        output_handle.flush()

    def observe(message, data):
        emit(message, data)
        if message.get('type') != 'send':
            return
        body = message.get('payload', {})
        if body.get('type') == 'enter' and body.get('name') == 'game-dialog-loop':
            dialog_ready.set()

    try:
        muter = start_powershell([
            '-File',
            str(TOOLS / 'mute-process-audio.ps1'),
            '-ProcessId',
            str(pid),
            '-Continuous',
            '-AllowNoSession',
            '-PollMilliseconds',
            '25',
            '-ReadyFile',
            str(ready_path),
        ])
        deadline = time.monotonic() + 10
        while not ready_path.is_file():
            if muter.poll() is not None:
                raise RuntimeError('audio watcher exited before resume')
            if time.monotonic() >= deadline:
                raise RuntimeError('audio watcher did not become ready')
            time.sleep(0.025)

        hider = start_powershell([
            '-File',
            str(TOOLS / 'hide-process-windows.ps1'),
            '-ProcessId',
            str(pid),
            '-Offscreen',
            '-PollMilliseconds',
            '25',
        ])

        session = device.attach(pid)
        startup = session.create_script(
            STARTUP_SCRIPT.read_text(encoding='utf-8'),
            name=STARTUP_SCRIPT.name,
        )
        startup.on('message', observe)
        startup.load()
        sequence_trace = session.create_script(
            SEQUENCE_SCRIPT.read_text(encoding='utf-8'),
            name=SEQUENCE_SCRIPT.name,
        )
        sequence_trace.on('message', observe)
        sequence_trace.load()
        automation = session.create_script(
            AUTOMATION_SCRIPT.read_text(encoding='utf-8'),
            name=AUTOMATION_SCRIPT.name,
        )
        automation.on('message', emit)
        automation.load()
        device.resume(pid)
        emit({'type': 'send', 'payload': {'type': 'resumed', 'pid': pid}})

        startup_deadline = time.monotonic() + args.startup_timeout
        while not dialog_ready.wait(0.25):
            if time.monotonic() >= startup_deadline:
                raise RuntimeError('original game dialog did not start in time')
            for window in automation.exports_sync.windows():
                if not window.get('visible'):
                    continue
                handle = window.get('handle')
                if not handle:
                    continue
                automation.exports_sync.post(handle, 0x0201, 1, 0x00010001)
                automation.exports_sync.post(handle, 0x0202, 0, 0x00010001)
        time.sleep(1.5)
        emit({
            'type': 'automation',
            'action': 'open-load-menu',
            'result': automation.exports_sync.menu(102),
        })

        popup = '0x0'
        popup_deadline = time.monotonic() + 5
        while popup == '0x0' and time.monotonic() < popup_deadline:
            time.sleep(0.1)
            popup = automation.exports_sync.find_load_popup()
        if popup == '0x0':
            raise RuntimeError('original load dialog was not created')
        emit({'type': 'automation', 'action': 'load-popup', 'result': popup})

        item = args.slot - 1
        emit({
            'type': 'automation',
            'action': 'list-items',
            'result': automation.exports_sync.items(),
        })
        emit({
            'type': 'automation',
            'action': 'select-slot',
            'result': automation.exports_sync.select_slot(item),
        })
        time.sleep(0.25)
        emit({
            'type': 'automation',
            'action': 'schedule-native-load',
            'result': automation.exports_sync.schedule_native_load(item),
        })

        confirmation = None
        confirmation_deadline = time.monotonic() + 5
        while confirmation is None and time.monotonic() < confirmation_deadline:
            time.sleep(0.1)
            for window in automation.exports_sync.windows():
                for child in window.get('children', []):
                    # The hidden-desktop watcher calls ShowWindow(SW_HIDE), so
                    # filtering on visibility would miss the still-live native
                    # confirmation controls.
                    if child.get('id') == 6:
                        confirmation = window
                        break
                if confirmation is not None:
                    break
        emit({
            'type': 'automation',
            'action': 'confirmation',
            'result': confirmation,
        })
        if confirmation is None:
            emit({
                'type': 'automation',
                'action': 'windows-at-confirmation-timeout',
                'result': automation.exports_sync.windows(),
            })
            raise RuntimeError('original load confirmation was not created')
        emit({
            'type': 'automation',
            'action': 'accept-confirmation',
            'result': automation.exports_sync.command(
                confirmation['handle'], 6),
        })

        main_window = None
        if args.post_load_input_interval > 0:
            time.sleep(1.0)
            post_load_windows = automation.exports_sync.windows()
            emit({
                'type': 'automation',
                'action': 'post-load-windows',
                'result': post_load_windows,
            })
            for window in post_load_windows:
                if any(
                    child.get('className') == 'ToolbarWindow32'
                    for child in window.get('children', [])
                ):
                    main_window = window['handle']
                    break
            emit({
                'type': 'automation',
                'action': 'post-load-main-window',
                'result': main_window,
            })
            if main_window is None:
                raise RuntimeError('post-load game window was not found')
            start_menu = next((
                window for window in post_load_windows
                if window.get('className') == '#32770'
                and any(
                    child.get('id') == 1027
                    for child in window.get('children', [])
                )
            ), None)
            if start_menu is not None:
                emit({
                    'type': 'automation',
                    'action': 'close-loaded-start-menu',
                    'result': automation.exports_sync.enddialog(
                        start_menu['handle'], 0),
                })
                time.sleep(0.5)

        end = time.monotonic() + args.post_load_duration
        reported_post_load = False
        next_input = time.monotonic()
        while time.monotonic() < end:
            time.sleep(0.05)
            if (
                main_window is not None
                and time.monotonic() >= next_input
            ):
                automation.exports_sync.post(
                    main_window, 0x0100, 13, 0x001C0001,
                )
                automation.exports_sync.post(
                    main_window, 0x0101, 13, 0xC01C0001,
                )
                automation.exports_sync.post(
                    main_window, 0x0201, 1, 0x00F00140,
                )
                automation.exports_sync.post(
                    main_window, 0x0202, 0, 0x00F00140,
                )
                next_input = time.monotonic() + args.post_load_input_interval
            if not reported_post_load and end - time.monotonic() <= args.post_load_duration - 2:
                emit({
                    'type': 'automation',
                    'action': 'post-load-state',
                    'result': automation.exports_sync.state(),
                })
                reported_post_load = True
        emit({
            'type': 'automation',
            'action': 'post-load-final-state',
            'result': automation.exports_sync.state(),
        })
    finally:
        detach_complete = threading.Event()

        def detach() -> None:
            try:
                if session is not None:
                    session.detach()
                if activation_session is not None:
                    activation_session.detach()
            finally:
                detach_complete.set()

        threading.Thread(target=detach, daemon=True).start()
        detach_complete.wait(2)
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass
        stop_process(hider)
        stop_process(muter)
        output_handle.close()
        ready_path.unlink(missing_ok=True)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
