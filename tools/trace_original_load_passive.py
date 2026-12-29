#!/usr/bin/env python3
# Trace original save loading without invoking game code from hooks.

from __future__ import annotations

import argparse
import json
import time
from pathlib import Path

import frida


SCRIPT = Path(__file__).with_suffix('.js')


def emit(event: dict) -> None:
    print(json.dumps(event, ensure_ascii=False), flush=True)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--pid', type=int, required=True)
    parser.add_argument('--menu', type=lambda value: int(value, 0))
    parser.add_argument('--list', type=lambda value: int(value, 0))
    parser.add_argument('--item', type=int)
    parser.add_argument('--activate-item', action='store_true')
    parser.add_argument('--load-popup', type=lambda value: int(value, 0))
    parser.add_argument('--confirm-popup', type=lambda value: int(value, 0))
    parser.add_argument('--inspect-load-popup', type=lambda value: int(value, 0))
    parser.add_argument('--inspect-confirm-popup', type=lambda value: int(value, 0))
    parser.add_argument('--schedule-confirm', action='store_true')
    parser.add_argument('--duration', type=float, default=5.0)
    parser.add_argument('--send-window', type=lambda value: int(value, 0))
    parser.add_argument('--send-message', type=lambda value: int(value, 0))
    parser.add_argument(
        '--send-wparam', type=lambda value: int(value, 0), default=0)
    parser.add_argument(
        '--send-lparam', type=lambda value: int(value, 0), default=0)
    parser.add_argument('--post-window', type=lambda value: int(value, 0))
    parser.add_argument('--post-message', type=lambda value: int(value, 0))
    parser.add_argument('--state', action='store_true')
    parser.add_argument('--no-windows', action='store_true')
    args = parser.parse_args()

    session = frida.get_local_device().attach(args.pid)
    script = session.create_script(
        SCRIPT.read_text(encoding='utf-8'), name=SCRIPT.name)
    script.on('message', lambda message, _data: emit(message))
    script.load()
    try:
        if args.menu is not None:
            emit({
                'type': 'menu-result',
                'result': script.exports_sync.menu(args.menu),
            })
            time.sleep(1.0)
        if args.list is not None:
            if args.item is None:
                parser.error('--item is required with --list')
            emit({
                'type': 'item-click',
                'result': script.exports_sync.click_item(
                    args.list, args.item),
            })
            time.sleep(1.0)
        if args.activate_item:
            if args.list is None or args.item is None:
                parser.error('--activate-item requires --list and --item')
            emit({
                'type': 'item-activate',
                'result': script.exports_sync.activate_item(
                    args.list, args.item),
            })
            time.sleep(1.0)
        if args.load_popup is not None and not args.schedule_confirm:
            if args.item is None:
                parser.error('--item is required with --load-popup')
            emit({
                'type': 'direct-load-result',
                'result': script.exports_sync.load_direct(
                    args.load_popup, args.item),
            })
            time.sleep(1.0)
        if args.inspect_load_popup is not None:
            emit({
                'type': 'load-object',
                'inspection': script.exports_sync.inspect_load(
                    args.inspect_load_popup),
            })
        if args.inspect_confirm_popup is not None:
            emit({
                'type': 'confirm-object',
                'inspection': script.exports_sync.inspect_confirm(
                    args.inspect_confirm_popup),
            })
        if args.confirm_popup is not None:
            if args.item is None:
                parser.error('--item is required with --confirm-popup')
            emit({
                'type': 'confirm-result',
                'result': script.exports_sync.confirm_direct(
                    args.confirm_popup, args.item),
            })
            time.sleep(1.0)
        if args.schedule_confirm:
            if args.load_popup is None or args.item is None:
                parser.error(
                    '--schedule-confirm requires --load-popup and --item')
            emit({
                'type': 'scheduled-confirm-request',
                'result': script.exports_sync.schedule_confirm(
                    args.load_popup, args.item),
            })
            time.sleep(1.0)
        if args.send_window is not None:
            if args.send_message is None:
                parser.error('--send-message is required with --send-window')
            emit({
                'type': 'send-result',
                'result': script.exports_sync.send(
                    args.send_window, args.send_message,
                    args.send_wparam, args.send_lparam),
            })
            time.sleep(1.0)
        if args.post_window is not None:
            if args.post_message is None:
                parser.error('--post-message is required with --post-window')
            emit({
                'type': 'post-result',
                'result': script.exports_sync.post(
                    args.post_window, args.post_message, 0, 0),
            })
            time.sleep(1.0)
        if args.state:
            emit({'type': 'state', **script.exports_sync.state()})
        if not args.no_windows:
            emit({
                'type': 'windows',
                'windows': script.exports_sync.windows(),
            })
        time.sleep(args.duration)
    finally:
        session.detach()
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
