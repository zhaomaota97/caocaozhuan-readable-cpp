#!/usr/bin/env python3
import argparse
import json
import threading

import frida


SCRIPT = r"""
const host = Process.findModuleByName('caocao_readable_host.dll');
if (host === null) {
  send({kind: 'error', message: 'caocao_readable_host.dll not loaded'});
} else {
  const target = host.base.add(0x21840);
  send({kind: 'ready', module: host.name, base: host.base.toString(),
        target: target.toString()});
  let reported = 0;
  Interceptor.attach(target, {
    onEnter(args) {
      const rowSize = args[0].toInt32();
      const rowCount = args[1].toInt32();
      const sourceStride = args[2].toInt32();
      const destinationStride = args[3].toInt32();
      const source = args[4];
      const destination = args[5];
      const address = destination.toUInt32();
      if (reported++ >= 20) return;
      const frames = Thread.backtrace(this.context, Backtracer.ACCURATE)
        .map(function (frame) {
          const module = Process.findModuleByAddress(frame);
          return module === null
            ? frame.toString()
            : module.name + '+0x' +
                frame.sub(module.base).toString(16);
        });
      const dangerous = rowSize === 0x18 && rowCount === 9 &&
          address >= 0x00492f00 && address < 0x00493000;
      send({kind: dangerous ? 'dangerous-copy' : 'copy-call',
            rowSize, rowCount, sourceStride,
            destinationStride, source: source.toString(),
            destination: destination.toString(),
            fixedVtable: ptr('0x00492f90').readU32(),
            frames});
    }
  });
}
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('pid', type=int)
    parser.add_argument('--seconds', type=float, default=300)
    args = parser.parse_args()
    done = threading.Event()
    session = frida.attach(args.pid)

    def on_message(message, data):
        payload = message.get('payload') if message.get('type') == 'send' else message
        print(json.dumps(payload, ensure_ascii=False), flush=True)
        if payload and payload.get('kind') == 'dangerous-copy':
            done.set()

    try:
        script = session.create_script(SCRIPT)
        script.on('message', on_message)
        script.load()
        done.wait(args.seconds)
    finally:
        session.detach()


if __name__ == '__main__':
    main()
