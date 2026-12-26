#!/usr/bin/env python3
"""Trace process-termination APIs and print their native call stacks."""

import argparse
import json
import threading
import time

import frida


SOURCE = r"""
const maxEvents = __MAX_EVENTS__;
const targets = [
  ['process', 'kernel32.dll', 'ExitProcess'],
  ['process', 'kernel32.dll', 'TerminateProcess'],
  ['process', 'kernelbase.dll', 'ExitProcess'],
  ['process', 'kernelbase.dll', 'TerminateProcess'],
  ['process', 'ntdll.dll', 'RtlExitUserProcess'],
  ['process', 'ntdll.dll', 'NtTerminateProcess'],
  ['process', 'ntdll.dll', 'ZwTerminateProcess'],
  ['thread', 'kernel32.dll', 'ExitThread'],
  ['thread', 'ntdll.dll', 'RtlExitUserThread'],
  ['thread', 'ntdll.dll', 'NtTerminateThread'],
  ['thread', 'ntdll.dll', 'ZwTerminateThread'],
  ['exception', 'ntdll.dll', 'KiUserExceptionDispatcher'],
  ['exception', 'ntdll.dll', 'RtlRaiseException'],
  ['exception', 'ntdll.dll', 'RtlReportFatalFailure'],
  ['exception', 'kernelbase.dll', 'RaiseException'],
  ['exception', 'kernel32.dll', 'RaiseException'],
];
let events = 0;
const attached = new Set();

function render(address) {
  const module = Process.findModuleByAddress(address);
  return module ? module.name + '+' + address.sub(module.base).toString(16) :
      address.toString();
}

for (const [scope, moduleName, exportName] of targets) {
  let target;
  try {
    target = Module.getExportByName(moduleName, exportName);
  } catch (_) {
    continue;
  }
  if (attached.has(target.toString())) continue;
  attached.add(target.toString());
  Interceptor.attach(target, {
    onEnter(args) {
      if (events >= maxEvents) return;
      ++events;
      const currentProcess = Process.id;
      const processTerminator = exportName === 'TerminateProcess' ||
          exportName === 'NtTerminateProcess' ||
          exportName === 'ZwTerminateProcess';
      const requestedProcess = processTerminator ? args[0].toUInt32() : null;
      if (processTerminator &&
          requestedProcess !== currentProcess) return;
      const frames = Thread.backtrace(this.context, Backtracer.ACCURATE);
      let exception = null;
      if (scope === 'exception' && args.length > 0 && !args[0].isNull()) {
        try {
          const record = args[0];
          const code = record.readU32();
          const address = record.add(0x0c).readPointer();
          const parameterCount = record.add(0x14).readU32();
          const parameters = [];
          for (let index = 0;
               index < Math.min(parameterCount, 15); ++index) {
            parameters.push(record.add(0x18 + index * 4).readU32());
          }
          exception = {
            code: '0x' + code.toString(16),
            address: address.toString(),
            renderedAddress: render(address),
            parameters,
          };
        } catch (error) {
          exception = {readError: String(error)};
        }
      }
      send({
        type: scope === 'exception' ? 'exception-api' : 'exit-api',
        scope,
        export: moduleName + '!' + exportName,
        arguments: Array.from({length: args.length}, (_, index) =>
            args[index].toString()),
        exception,
        backtrace: frames.slice(0, 32).map(render),
      });
      Thread.sleep(0.2);
    },
  });
}

send({type: 'ready', pid: Process.id});
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    parser.add_argument("--timeout", type=float, default=180.0)
    parser.add_argument("--max-events", type=int, default=32)
    args = parser.parse_args()

    session = frida.attach(args.pid)
    source = SOURCE.replace("__MAX_EVENTS__", str(args.max_events))
    errors = []
    finished = threading.Event()

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get("description"))
            finished.set()
            return
        payload = message.get("payload", {})
        print(json.dumps(payload, ensure_ascii=True), flush=True)

    script = session.create_script(source)
    script.on("message", on_message)
    script.on("destroyed", lambda *_: finished.set())
    script.load()
    deadline = time.monotonic() + args.timeout
    try:
        while not finished.wait(0.25) and time.monotonic() < deadline:
            pass
    except frida.InvalidOperationError:
        pass
    finally:
        try:
            session.detach()
        except frida.InvalidOperationError:
            pass
    if errors:
        raise RuntimeError(errors[0])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
