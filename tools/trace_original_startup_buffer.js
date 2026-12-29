const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const bufferSlot = moduleBase.add(0x00496f60 - 0x400000);
const bufferContainer = moduleBase.add(0x004aab68 - 0x400000);

function address(value) {
  return moduleBase.add(value - 0x400000);
}

function safeRead(reader, fallback = null) {
  try {
    return reader();
  } catch (_error) {
    return fallback;
  }
}

function pointerValue(pointer) {
  return pointer === null ? null : pointer.toString();
}

function hex(value) {
  return value === null
    ? null
    : '0x' + value.toString(16).padStart(8, '0');
}

function snapshot(label) {
  return {
    type: 'snapshot',
    label,
    buffer: pointerValue(safeRead(() => bufferSlot.readPointer())),
    container: {
      address: bufferContainer.toString(),
      mode: safeRead(() => bufferContainer.add(0x10).readU8()),
      capacity: hex(safeRead(() => bufferContainer.add(0x04).readU32())),
      base: pointerValue(safeRead(() => bufferContainer.add(0x0c).readPointer())),
    },
    initResult: hex(safeRead(() => address(0x0048b4c8).readU32())),
    menuChoice: hex(safeRead(() => address(0x0049773c).readU32())),
  };
}

function attach(offset, name, options = {}) {
  Interceptor.attach(address(offset), {
    onEnter() {
      const event = {
        type: 'enter',
        name,
        address: address(offset).toString(),
        caller: safeRead(() => this.returnAddress.toString()),
        receiver: safeRead(() => this.context.ecx.toString()),
        stack: safeRead(() => Array.from(
          { length: 8 },
          (_, index) => hex(this.context.esp.add(4 + index * 4).readU32()),
        ), []),
        snapshot: snapshot(name + '-enter'),
      };
      if (options.arguments) {
        event.arguments = options.arguments(this.context);
      }
      send(event);
    },
    onLeave(retval) {
      send({
        type: 'leave',
        name,
        result: retval.toString(),
        snapshot: snapshot(name + '-leave'),
      });
    },
  });
}

attach(0x0042bf8a, 'outer-game-loop');
attach(0x0041bf67, 'game-dialog-loop');
attach(0x0041ad06, 'load-selected-save');

let bufferLookupCount = 0;
Interceptor.attach(address(0x0047fa40), {
  onEnter() {
    const stack = this.context.esp;
    const requested = safeRead(() => stack.add(4).readU32(), null);
    // During battle this routine runs tens of thousands of times. Keep the
    // startup sample and the two save/decode requests that define the load
    // path; unrelated resource lookups add no evidence.
    this.logBufferLookup =
      bufferLookupCount < 32 || requested === 0x5000 || requested === 0x56dc;
    this.bufferLookupArguments = {
      thisPointer: this.context.ecx.toString(),
      requested,
      secondary: safeRead(() => stack.add(8).readU32()),
      mode: safeRead(() => stack.add(12).readU32()),
    };
    ++bufferLookupCount;
    if (this.logBufferLookup) {
      send({
        type: 'enter',
        name: 'buffer-lookup',
        address: address(0x0047fa40).toString(),
        caller: safeRead(() => this.returnAddress.toString()),
        receiver: safeRead(() => this.context.ecx.toString()),
        snapshot: snapshot('buffer-lookup-enter'),
        arguments: this.bufferLookupArguments,
      });
    }
  },
  onLeave(retval) {
    if (!this.logBufferLookup) return;
    send({
      type: 'leave',
      name: 'buffer-lookup',
      result: retval.toString(),
      snapshot: snapshot('buffer-lookup-leave'),
    });
  },
});

send({
  type: 'ready',
  pid: Process.id,
  moduleBase: moduleBase.toString(),
  snapshot: snapshot('attached'),
});
