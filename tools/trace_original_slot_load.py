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


def invoke_control(
    process_id: int,
    handle: str | None,
    control_id: int,
    message: int,
    *,
    desktop_name: str = 'Default',
    activate: bool = False,
    lparam: int = 0,
    move_cursor: bool = False,
    left_click: bool = False,
    move_before_click: bool = False,
    post_move_before_click: bool = False,
    click_hold_milliseconds: int | None = None,
) -> str:
    command = [
        'powershell.exe', '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', str(TOOLS / 'invoke-hidden-desktop-control.ps1'),
        '-ProcessId', str(process_id),
        '-ControlId', str(control_id),
        '-DesktopName', desktop_name,
        '-Message', str(message),
        '-TimeoutMilliseconds', '5000',
        '-PrintResult',
    ]
    if handle is not None:
        command.extend(('-WindowHandle', str(int(handle, 0))))
    if lparam:
        command.extend(('-LParam', str(lparam)))
    if activate:
        command.append('-Activate')
    if move_cursor:
        command.append('-MoveCursor')
    if left_click:
        command.append('-LeftClick')
    if move_before_click:
        command.append('-MoveBeforeClick')
    if post_move_before_click:
        command.append('-PostMoveBeforeClick')
    if click_hold_milliseconds is not None:
        command.extend((
            '-ClickHoldMilliseconds',
            str(click_hold_milliseconds),
        ))
    completed = subprocess.run(
        command,
        stdin=subprocess.DEVNULL,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        encoding='utf-8',
        errors='replace',
        creationflags=CREATE_NO_WINDOW,
        timeout=15,
        check=False,
    )
    if completed.returncode != 0:
        raise RuntimeError(
            'control invocation failed: ' + completed.stderr.strip())
    return completed.stdout.strip()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--native-directory', type=Path, required=True)
    parser.add_argument('--slot', type=int, choices=range(1, 11), required=True)
    parser.add_argument('--startup-timeout', type=float, default=120.0)
    parser.add_argument(
        '--start-menu-timeout',
        type=float,
        default=20.0,
        help='wait this long for the original title dialog to close itself',
    )
    parser.add_argument('--post-load-duration', type=float, default=20.0)
    parser.add_argument(
        '--post-load-idle-timeout',
        type=float,
        default=3.0,
        help=(
            'stop after this many seconds without a sequence event; '
            'zero keeps running until post-load-duration'
        ),
    )
    parser.add_argument('--max-sequence-commands', type=int, default=4096)
    parser.add_argument(
        '--stable-cycle-repetitions',
        type=int,
        default=4,
        help='stop after this many exact repeated command cycles; 0 disables',
    )
    parser.add_argument(
        '--post-load-input-interval',
        type=float,
        default=0.0,
        help='post Enter to the game window at this interval after loading',
    )
    parser.add_argument(
        '--post-load-message-click',
        action='store_true',
        help=(
            'post left-button messages directly to the hidden game window '
            'instead of relying on a physical cursor click'
        ),
    )
    parser.add_argument(
        '--load-activation',
        choices=('schedule', 'notify-double'),
        default='schedule',
    )
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument(
        '--post-confirmation-trace-script',
        type=Path,
        help='load this trace script and call its arm() after save activation',
    )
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
    post_confirmation_trace = None
    activity_lock = threading.Lock()
    activity = {
        'tracking': False,
        'sequenceStarted': False,
        'sequenceCommands': 0,
        'eventCount': 0,
        'lastSequenceEvent': None,
        'sequenceStartedAt': None,
        'stableCycle': None,
    }

    def observe_activity(body: dict) -> None:
        event_type = body.get('type')
        if not isinstance(event_type, str):
            return
        is_sequence_event = event_type.startswith(
            ('sequence-', 'scene-load-', 'startup-interaction-')
        )
        if not is_sequence_event:
            return
        with activity_lock:
            if not activity['tracking']:
                return
            now = time.monotonic()
            if event_type == 'sequence-fields-reset-enter':
                activity['sequenceStarted'] = True
                activity['sequenceStartedAt'] = now
                activity['sequenceCommands'] = 0
                activity['eventCount'] = 0
                activity['stableCycle'] = None
                activity['lastSequenceEvent'] = now
                return
            if not activity['sequenceStarted']:
                return
            activity['eventCount'] += 1
            activity['lastSequenceEvent'] = now
            if event_type == 'sequence-dispatch-enter':
                activity['sequenceCommands'] += 1
            if event_type == 'sequence-stable-cycle':
                activity['stableCycle'] = body

    def emit(message, data=None):
        if message.get('type') == 'send':
            observe_activity(message.get('payload', {}))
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
        sequence_trace.exports_sync.setcommandlimit(
            args.max_sequence_commands)
        sequence_trace.exports_sync.setstablecycledetection(
            args.stable_cycle_repetitions)
        automation = session.create_script(
            AUTOMATION_SCRIPT.read_text(encoding='utf-8'),
            name=AUTOMATION_SCRIPT.name,
        )
        automation.on('message', emit)
        automation.load()
        if args.post_confirmation_trace_script is not None:
            trace_path = args.post_confirmation_trace_script.resolve()
            post_confirmation_trace = session.create_script(
                trace_path.read_text(encoding='utf-8'),
                name=trace_path.name,
            )
            post_confirmation_trace.on('message', emit)
            post_confirmation_trace.load()
        with activity_lock:
            activity['tracking'] = True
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
        title_windows = automation.exports_sync.windows()
        load_button = next((
            child
            for window in title_windows
            if window.get('className') == '#32770'
            and window.get('visible')
            for child in window.get('children', [])
            if child.get('id') == 1028 and child.get('visible')
        ), None)
        if load_button is None:
            raise RuntimeError('title load button was not found')
        emit({
            'type': 'automation',
            'action': 'open-load-menu',
            'result': automation.exports_sync.button_click(
                load_button['handle']),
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
        activation_result = (
            automation.exports_sync.schedule_native_load(item)
            if args.load_activation == 'schedule'
            else automation.exports_sync.notify_double(item)
        )
        emit({
            'type': 'automation',
            'action': 'activate-load',
            'result': {
                'mode': args.load_activation,
                'activation': activation_result,
            },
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
        confirm_button = next((
            child for child in confirmation.get('children', [])
            if child.get('id') == 6
        ), None)
        if confirm_button is None:
            raise RuntimeError('load confirmation has no Yes button')
        emit({
            'type': 'automation',
            'action': 'accept-confirmation',
            'result': invoke_control(
                pid, confirmation['handle'], 6, 0x00F5,
                activate=True),
        })

        if post_confirmation_trace is not None:
            time.sleep(5)
            emit({
                'type': 'automation',
                'action': 'arm-post-confirmation-trace',
                'result': post_confirmation_trace.exports_sync.arm(),
            })

        main_window = None
        if args.post_load_input_interval > 0:
            deadline = time.monotonic() + args.start_menu_timeout
            while True:
                post_load_windows = automation.exports_sync.windows()
                main_window = next((
                    window['handle']
                    for window in post_load_windows
                    if any(
                        child.get('className') == 'ToolbarWindow32'
                        for child in window.get('children', [])
                    )
                ), None)
                start_menu = next((
                    window for window in post_load_windows
                    if window.get('className') == '#32770'
                    and window.get('visible')
                    and any(
                        child.get('id') == 1027
                        for child in window.get('children', [])
                    )
                ), None)
                if main_window is not None and start_menu is None:
                    break
                if time.monotonic() >= deadline:
                    emit({
                        'type': 'automation',
                        'action': 'post-load-start-menu-timeout',
                        'result': {
                            'startMenu': start_menu,
                            'mainWindow': main_window,
                        },
                    })
                    break
                time.sleep(0.1)
            emit({
                'type': 'automation',
                'action': 'post-load-windows',
                'result': post_load_windows,
            })
            emit({
                'type': 'automation',
                'action': 'post-load-main-window',
                'result': main_window,
            })
            if main_window is None:
                raise RuntimeError('post-load game window was not found')

            game_window = automation.exports_sync.game_window()
            emit({
                'type': 'automation',
                'action': 'post-load-game-window',
                'result': game_window,
            })
            emit({
                'type': 'automation',
                'action': 'enable-post-load-game-window',
                'result': automation.exports_sync.enable_window(
                    game_window, True),
            })
            automation.exports_sync.post(game_window, 0x0006, 1, 0)
            automation.exports_sync.post(game_window, 0x0007, 0, 0)
            time.sleep(0.25)

        end = time.monotonic() + args.post_load_duration
        if args.max_sequence_commands < 1:
            raise ValueError('--max-sequence-commands must be positive')
        if args.post_load_idle_timeout < 0:
            raise ValueError('--post-load-idle-timeout cannot be negative')
        if args.stable_cycle_repetitions not in (0,) and (
                args.stable_cycle_repetitions < 4):
            raise ValueError(
                '--stable-cycle-repetitions must be 0 or at least 4')
        started_at = time.monotonic()
        with activity_lock:
            sequence_started_at = activity['sequenceStartedAt']
        if sequence_started_at is not None:
            started_at = sequence_started_at
        reported_post_load = False
        next_input = time.monotonic()
        while time.monotonic() < end:
            time.sleep(0.05)
            now = time.monotonic()
            with activity_lock:
                idle_since = (
                    activity['lastSequenceEvent']
                    if activity['lastSequenceEvent'] is not None
                    else started_at
                )
                idle = now - idle_since
                sequence_started = activity['sequenceStarted']
                stable_cycle = activity['stableCycle']
                event_count = activity['eventCount']
                sequence_commands = activity['sequenceCommands']
            if stable_cycle is not None:
                emit({
                    'type': 'automation',
                    'action': 'post-load-stable-cycle-stop',
                    'result': {
                        'elapsedSeconds': round(now - started_at, 3),
                        'eventCount': event_count,
                        'sequenceCommands': sequence_commands,
                        'stableCycle': stable_cycle,
                    },
                })
                break
            if (args.post_load_idle_timeout > 0 and sequence_started and
                    idle >= args.post_load_idle_timeout):
                emit({
                    'type': 'automation',
                    'action': 'post-load-idle-stop',
                    'result': {
                        'elapsedSeconds': round(now - started_at, 3),
                        'idleSeconds': round(idle, 3),
                        'sequenceStarted': sequence_started,
                        'eventCount': event_count,
                        'sequenceCommands': sequence_commands,
                    },
                })
                break
            if (
                main_window is not None
                and time.monotonic() >= next_input
                and (
                    not args.post_load_message_click
                    or sequence_commands >= 8
                )
            ):
                if args.post_load_message_click:
                    click_result = invoke_control(
                        pid, game_window, 0, 0,
                        activate=True, lparam=0x00DC0140,
                        move_cursor=True, left_click=True,
                        move_before_click=True,
                        click_hold_milliseconds=150,
                    )
                    emit({
                        'type': 'automation',
                        'action': 'post-load-dialogue-message-click',
                        'result': click_result,
                    })
                    next_input = (
                        time.monotonic() + args.post_load_input_interval
                    )
                    continue
                automation.exports_sync.post(
                    main_window, 0x0100, 13, 0x001C0001,
                )
                automation.exports_sync.post(
                    main_window, 0x0101, 13, 0xC01C0001,
                )
                click_result = invoke_control(
                    pid, game_window, 0, 0,
                    activate=True, lparam=0x00DC0140,
                    move_cursor=True, left_click=True,
                )
                emit({
                    'type': 'automation',
                    'action': 'post-load-dialogue-click',
                    'result': click_result,
                })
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
        with activity_lock:
            activity['tracking'] = False
            event_count = activity['eventCount']
            sequence_commands = activity['sequenceCommands']
        emit({
            'type': 'automation',
            'action': 'trace-statistics',
            'result': {
                'elapsedSeconds': round(time.monotonic() - started_at, 3),
                'eventCount': event_count,
                'sequenceCommands': sequence_commands,
                'maxSequenceCommands': args.max_sequence_commands,
                'stableCycleRepetitions': args.stable_cycle_repetitions,
                'traceStats': sequence_trace.exports_sync.tracestats(),
            },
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
