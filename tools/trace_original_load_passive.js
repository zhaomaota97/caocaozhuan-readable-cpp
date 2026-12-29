const moduleBase = Process.getModuleByName('Ekd5.exe').base;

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

const createFileA = Process.getModuleByName('kernel32.dll')
  .getExportByName('CreateFileA');
const readFile = Process.getModuleByName('kernel32.dll')
  .getExportByName('ReadFile');
const getLastError = new NativeFunction(
  Process.getModuleByName('kernel32.dll').getExportByName('GetLastError'),
  'uint', []);
const tracedFiles = new Map();
Interceptor.attach(createFileA, {
  onEnter(args) {
    const path = safeRead(() => args[0].isNull()
      ? null
      : args[0].readAnsiString(), null);
    if (path === null ||
        !(/^[RS]_\d\d\.EEX$/i.test(path) || /\.E5S$/i.test(path))) {
      return;
    }
    send({
      type: 'file-open',
      path,
      access: args[1].toUInt32(),
      creation: args[4].toUInt32(),
    });
    this.path = path;
  },
  onLeave(retval) {
    if (this.path !== undefined) {
      send({
        type: 'file-open-result',
        path: this.path,
        handle: retval.toString(),
        error: getLastError(),
      });
    }
    if (this.path !== undefined) {
      tracedFiles.set(retval.toString(), this.path);
    }
  },
});
Interceptor.attach(readFile, {
  onEnter(args) {
    this.path = tracedFiles.get(args[0].toString());
    if (this.path === undefined) return;
    this.buffer = args[1];
    this.requested = args[2].toUInt32();
    this.completed = args[3];
  },
  onLeave(retval) {
    if (this.path === undefined) return;
    const completed = safeRead(() => this.completed.readU32(), 0);
    send({
      type: 'file-read',
      path: this.path,
      requested: this.requested,
      completed,
      result: retval.toUInt32(),
      error: getLastError(),
      bytes: completed === 0 ? [] : safeRead(
        () => Array.from(new Uint8Array(
          this.buffer.readByteArray(Math.min(completed, 128)))),
        [],
      ),
    });
  },
});

function traceProcessExit(moduleName, exportName) {
  const entry = Process.getModuleByName(moduleName).getExportByName(exportName);
  Interceptor.attach(entry, {
    onEnter(args) {
      send({
        type: 'process-exit',
        function: exportName,
        processHandle: safeRead(() => args[0].toString(), null),
        exitCode: safeRead(() => args[1].toUInt32(), null),
        backtrace: safeRead(
          () => Thread.backtrace(this.context, Backtracer.ACCURATE)
            .map((frame) => frame.toString()),
          null),
      });
    },
  });
}
traceProcessExit('kernel32.dll', 'ExitProcess');
traceProcessExit('kernel32.dll', 'TerminateProcess');

const reportedExceptionKeys = new Set();
Process.setExceptionHandler((details) => {
  // C++ applications use system exceptions for ordinary control flow. They
  // can arrive hundreds of times during one load and publishing each one
  // serializes the native UI thread behind the trace transport. Keep fatal
  // memory faults, and report each distinct non-control-flow fault once.
  if (details.type === 'system') return false;
  const reportedAddress = safeRead(
    () => details.address.toString(), 'unknown');
  const exceptionKey = `${details.type}:${reportedAddress}`;
  if (reportedExceptionKeys.has(exceptionKey)) return false;
  reportedExceptionKeys.add(exceptionKey);
  send({
    type: 'native-exception',
    exceptionType: details.type,
    address: safeRead(() => details.address.toString(), null),
    memoryAddress: safeRead(
      () => details.memory === null ? null : details.memory.address.toString(),
      null),
    context: safeRead(() => ({
      pc: details.context.pc.toString(),
      eax: details.context.eax.toString(),
      ebx: details.context.ebx.toString(),
      ecx: details.context.ecx.toString(),
      edx: details.context.edx.toString(),
      esi: details.context.esi.toString(),
      edi: details.context.edi.toString(),
      esp: details.context.esp.toString(),
      ebp: details.context.ebp.toString(),
    }), null),
    backtrace: safeRead(
      () => Thread.backtrace(details.context, Backtracer.ACCURATE)
        .map((frame) => frame.toString()),
      null),
  });
  return false;
});

const user32 = Process.getModuleByName('user32.dll');
const enumWindows = new NativeFunction(
  user32.getExportByName('EnumWindows'), 'int',
  ['pointer', 'pointer']);
const enumChildWindows = new NativeFunction(
  user32.getExportByName('EnumChildWindows'), 'int',
  ['pointer', 'pointer', 'pointer']);
const getWindowThreadProcessId = new NativeFunction(
  user32.getExportByName('GetWindowThreadProcessId'), 'uint',
  ['pointer', 'pointer']);
const getWindowLong = new NativeFunction(
  user32.getExportByName('GetWindowLongA'), 'int',
  ['pointer', 'int']);
const getWindowTextLength = new NativeFunction(
  user32.getExportByName('GetWindowTextLengthA'), 'int',
  ['pointer']);
const getWindowText = new NativeFunction(
  user32.getExportByName('GetWindowTextA'), 'int',
  ['pointer', 'pointer', 'int']);
const getClassName = new NativeFunction(
  user32.getExportByName('GetClassNameA'), 'int',
  ['pointer', 'pointer', 'int']);
const getParent = new NativeFunction(
  user32.getExportByName('GetParent'), 'pointer', ['pointer']);
const getDlgCtrlId = new NativeFunction(
  user32.getExportByName('GetDlgCtrlID'), 'int', ['pointer']);
const postMessage = new NativeFunction(
  user32.getExportByName('PostMessageA'), 'int',
  ['pointer', 'uint', 'pointer', 'pointer']);
const sendMessage = new NativeFunction(
  user32.getExportByName('SendMessageA'), 'pointer',
  ['pointer', 'uint', 'pointer', 'pointer']);
const listControlLookup = new NativeFunction(
  address(0x46d1d5), 'uint', ['uint']);
const loadSelected = new NativeFunction(
  address(0x41ad06), 'uint', ['pointer', 'uint'], 'thiscall');
const confirmSelected = new NativeFunction(
  address(0x41ac86), 'void', ['pointer', 'uint'], 'thiscall');
const endDialog = new NativeFunction(
  user32.getExportByName('EndDialog'), 'int', ['pointer', 'pointer']);

let pendingConfirm = null;
let forcedListItem = null;

function windowText(window) {
  const length = getWindowTextLength(window);
  if (length <= 0) return '';
  const text = Memory.alloc(length + 1);
  return getWindowText(window, text, length + 1) > 0
    ? text.readAnsiString()
    : '';
}

function windowClass(window) {
  const text = Memory.alloc(256);
  return getClassName(window, text, 256) > 0
    ? text.readAnsiString()
    : '';
}

function childWindows(parent) {
  const windows = [];
  const callback = new NativeCallback((window) => {
    windows.push(window);
    return 1;
  }, 'int', ['pointer', 'pointer']);
  enumChildWindows(parent, callback, ptr(0));
  return windows;
}

function describeWindow(window) {
  return {
    handle: window.toString(),
    class: windowClass(window),
    title: windowText(window),
    controlId: safeRead(() => getDlgCtrlId(window), null),
    style: safeRead(() => getWindowLong(window, -16), null),
    procedure: safeRead(
      () => ptr(getWindowLong(window, -4)).toString(), null),
  };
}

function topWindows() {
  const windows = [];
  const callback = new NativeCallback((window) => {
    const processId = Memory.alloc(4);
    getWindowThreadProcessId(window, processId);
    if (processId.readU32() === Process.id) {
      const description = describeWindow(window);
      description.children = childWindows(window).map(describeWindow);
      windows.push(description);
    }
    return 1;
  }, 'int', ['pointer', 'pointer']);
  enumWindows(callback, ptr(0));
  return windows;
}

function candidateState() {
  const table = address(0x48b350);
  const values = [];
  let count = 0;
  for (; count < 0x100; ++count) {
    const value = safeRead(() => table.add(count * 4).readU32(), null);
    if (value === null || value === 0xffff) break;
    if (values.length < 32) values.push(value);
  }
  return { count, values };
}

function listObjects() {
  const global = address(0x4b68cc);
  const rows = [];
  let node = safeRead(() => global.readPointer(), ptr(0));
  for (let index = 0; node !== null && !node.isNull() && index < 32;
       ++index) {
    const object = safeRead(() => node.add(8).readPointer(), ptr(0));
    const vtable = object.isNull()
      ? null
      : safeRead(() => object.readPointer(), null);
    rows.push({
      node: node.toString(),
      next: safeRead(() => node.readPointer().toString(), null),
      window: safeRead(() => node.add(4).readU32(), null),
      object: object.isNull() ? null : object.toString(),
      vtable: object.isNull()
        ? null
        : vtable === null ? null : vtable.toString(),
      slots: object.isNull() ? null : [0, 4, 8, 12, 16, 20, 24, 28, 32, 36]
        .map((offset) => safeRead(
          () => object.add(offset).readU32(), null)),
      virtualSlots: vtable === null
        ? null
        : Array.from({ length: 28 }, (_, index) => index * 4).map((offset) =>
          safeRead(() => vtable.add(offset).readU32(), null)),
    });
    node = safeRead(() => node.readPointer(), null);
  }
  return {
    global: global.toString(),
    raw: [0, 4, 8, 12].map((offset) => safeRead(
      () => global.add(offset).readU32(), null)),
    rows,
  };
}

send({ type: 'ready', pid: Process.id, moduleBase: moduleBase.toString() });

function stateBytes() {
  return safeRead(
    () => Array.from(new Uint8Array(
      address(0x4b0770).readByteArray(32))),
    null,
  );
}

function sequenceState(name) {
  const scene = address(0x492f90);
  send({
    type: 'sequence-state',
    name,
    globalBytes: stateBytes(),
    pending: safeRead(() => scene.add(0x08).readU32(), null),
    stream: safeRead(() => scene.add(0x0c).readU32(), null),
    record: safeRead(() => scene.add(0x20).readU32(), null),
    evenName: safeRead(
      () => address(0x48b390).readAnsiString(), null),
    oddName: safeRead(
      () => address(0x48b3a0).readAnsiString(), null),
  });
}

Interceptor.attach(address(0x41af37), {
  onEnter() {
    const source = this.context.edx;
    send({
      type: 'decode-source',
      source: source.toString(),
      bytes: safeRead(
        () => Array.from(new Uint8Array(source.readByteArray(32))),
        null,
      ),
      state: stateBytes(),
    });
  },
});

Interceptor.attach(address(0x40cc65), {
  onLeave() {
    send({ type: 'decode-complete', state: stateBytes() });
  },
});

Interceptor.attach(address(0x417ed2), {
  onEnter() {
    sequenceState('sequence-refresh-enter');
  },
  onLeave(retval) {
    sequenceState('sequence-refresh-leave-' + retval.toUInt32());
  },
});

let decodedCommandCount = 0;
Interceptor.attach(address(0x40fce2), {
  onLeave(retval) {
    const command = retval.toUInt32() & 0xffff;
    if (decodedCommandCount < 512 && command >= 0x40) {
      send({ type: 'decoded-command', ordinal: decodedCommandCount, command });
    }
    ++decodedCommandCount;
  },
});

Interceptor.attach(address(0x4109ef), {
  onEnter() {
    const object = this.context.ecx;
    const stream = safeRead(() => object.add(0x0c).readPointer(), null);
    const command = stream === null
      ? null
      : safeRead(() => stream.readU8(), null);
    if (command === null || command < 0x40 || command > 0x50) return;
    send({
      type: 'dispatch',
      command,
      object: object.toString(),
      stream: stream.toString(),
      caller: safeRead(
        () => Thread.backtrace(this.context, Backtracer.ACCURATE)[0]
          .toString(), null),
      candidates: candidateState(),
    });
  },
});

Interceptor.attach(address(0x46d0f8), {
  onEnter(args) {
    this.scheduleConfirm = pendingConfirm !== null &&
      args[1].toUInt32() === 0x8001;
  },
  onLeave(retval) {
    if (!this.scheduleConfirm) return;
    const request = pendingConfirm;
    pendingConfirm = null;
    send({ type: 'scheduled-confirm-begin', item: request.item });
    confirmSelected(request.receiver, request.item);
    send({
      type: 'scheduled-confirm-end',
      item: request.item,
      dialogResult: retval.toUInt32(),
    });
  },
});

Interceptor.attach(address(0x4644a6), {
  onLeave(retval) {
    if (forcedListItem === null) return;
    retval.replace(ptr(forcedListItem));
    forcedListItem = null;
  },
});

for (const [value, name] of [
  [0x415d92, 'load-sequence-candidate-tables'],
  [0x41856a, 'collect-sequence-candidates'],
  [0x41885a, 'calculate-trimmed-participant-stat'],
  [0x4125c5, 'load-class-configuration-records'],
  [0x4129a4, 'load-unit-configuration-records'],
  [0x417a54, 'load-scene-persistence'],
  [0x41ad06, 'load-selected-save'],
  [0x41ac86, 'confirm-load'],
]) {
  Interceptor.attach(address(value), {
    onEnter() {
      send({
        type: 'function-enter',
        name,
        receiver: this.context.ecx.toString(),
        stackArgument: safeRead(
          () => this.context.esp.add(4).readU32(), null),
        caller: safeRead(
          () => Thread.backtrace(this.context, Backtracer.ACCURATE)[0]
            .toString(), null),
        candidates: candidateState(),
      });
    },
    onLeave(retval) {
      send({
        type: 'function-leave',
        name,
        result: retval.toUInt32(),
        candidates: candidateState(),
      });
    },
  });
}

rpc.exports = {
  state() {
    const scene = address(0x492f90);
    return {
      candidates: candidateState(),
      scene: {
        bytes: safeRead(
          () => Array.from(new Uint8Array(scene.readByteArray(32))), null),
        entry: safeRead(() => scene.add(0x04).readU32(), null),
        cursor: safeRead(() => scene.add(0x08).readU32(), null),
        stream: safeRead(() => scene.add(0x0c).readU32(), null),
        record: safeRead(() => scene.add(0x20).readU32(), null),
        commandBytes: safeRead(
          () => {
            const stream = scene.add(0x0c).readPointer();
            return stream.isNull()
              ? null
              : Array.from(new Uint8Array(stream.readByteArray(24)));
          },
          null),
      },
      party: Array.from({ length: 5 }, (_, index) => safeRead(
        () => address(0x4b09f0).add(index * 4).readU32(), null)),
      excluded: Array.from({ length: 5 }, (_, index) => safeRead(
        () => address(0x4b0a04).add(index * 4).readU32(), null)),
    };
  },
  menu(id) {
    const game = ptr(0x004b6a68).readPointer();
    return postMessage(game, 0x0111, ptr(id >>> 0), ptr(0));
  },
  windows() {
    return topWindows();
  },
  listObjects() {
    return listObjects();
  },
  inspectLoad(popup) {
    const outer = ptr(listControlLookup(popup >>> 0));
    if (outer.isNull()) return null;
    const receiver = outer.add(0x0c);
    return {
      outer: outer.toString(),
      object: receiver.toString(),
      window: safeRead(() => receiver.add(0x0c).readU32(), null),
      tail: safeRead(() => receiver.add(0x26c).readU32(), null),
      rows: Array.from({ length: 10 }, (_, index) => safeRead(
        () => receiver.add(0x50 + index * 4).readU32(), null)),
    };
  },
  send(handle, message, wparam, lparam) {
    return sendMessage(ptr(handle), message >>> 0,
      ptr(wparam >>> 0), ptr(lparam >>> 0)).toString();
  },
  post(handle, message, wparam, lparam) {
    return postMessage(ptr(handle), message >>> 0,
      ptr(wparam >>> 0), ptr(lparam >>> 0));
  },
  clickItem(handle, item) {
    const list = ptr(handle);
    const rect = Memory.alloc(16);
    rect.writeS32(1);
    sendMessage(list, 0x100e, ptr(item >>> 0), rect);
    const left = rect.readS32();
    const top = rect.add(4).readS32();
    const right = rect.add(8).readS32();
    const bottom = rect.add(12).readS32();
    const x = Math.floor((left + right) / 2);
    const y = Math.floor((top + bottom) / 2);
    const packed = (((y & 0xffff) << 16) | (x & 0xffff)) >>> 0;
    postMessage(list, 0x0200, ptr(0), ptr(packed));
    postMessage(list, 0x0201, ptr(1), ptr(packed));
    postMessage(list, 0x0202, ptr(0), ptr(packed));
    postMessage(list, 0x0203, ptr(1), ptr(packed));
    postMessage(list, 0x0202, ptr(0), ptr(packed));
    return { left, top, right, bottom, x, y };
  },
  selectItem(handle, item) {
    const list = ptr(handle);
    const state = Memory.alloc(20);
    state.writeByteArray(new Array(20).fill(0));
    state.writeU32(8);
    state.add(4).writeS32(item);
    state.add(12).writeU32(3);
    state.add(16).writeU32(3);
    sendMessage(list, 0x102b, ptr(item >>> 0), state);
    const parent = getParent(list);
    const controlId = getDlgCtrlId(list);
    const command = ((controlId & 0xffff) | (2 << 16)) >>> 0;
    const notification = postMessage(parent, 0x0111, ptr(command), list);
    return { parent: parent.toString(), controlId, command, notification };
  },
  activateItem(handle, item) {
    const list = ptr(handle);
    const rect = Memory.alloc(16);
    rect.writeByteArray(new Array(16).fill(0));
    sendMessage(list, 0x100e, ptr(item >>> 0), rect);
    const x = Math.floor((rect.readS32() + rect.add(8).readS32()) / 2);
    const y = Math.floor((rect.add(4).readS32() + rect.add(12).readS32()) / 2);
    const packed = (((y & 0xffff) << 16) | (x & 0xffff)) >>> 0;
    forcedListItem = item >>> 0;
    postMessage(list, 0x0201, ptr(1), ptr(packed));
    postMessage(list, 0x0202, ptr(0), ptr(packed));
    return { x, y };
  },
  loadDirect(popup, item) {
    const receiver = ptr(listControlLookup(popup >>> 0));
    if (receiver.isNull()) return null;
    return loadSelected(receiver.add(0x0c), item >>> 0);
  },
  confirmDirect(popup, item) {
    const receiver = ptr(listControlLookup(popup >>> 0));
    if (receiver.isNull()) return false;
    confirmSelected(receiver.add(0x0c), item >>> 0);
    return true;
  },
  inspectConfirm(popup) {
    const receiver = ptr(listControlLookup(popup >>> 0));
    if (receiver.isNull()) return null;
    const embedded = receiver.add(0x0c);
    const vtable = embedded.readPointer();
    return {
      receiver: embedded.toString(),
      vtable: vtable.toString(),
      handler: vtable.add(0x20).readPointer().toString(),
    };
  },
  scheduleConfirm(popup, item) {
    const receiver = ptr(listControlLookup(popup >>> 0));
    if (receiver.isNull()) return false;
    pendingConfirm = { receiver: receiver.add(0x0c), item: item >>> 0 };
    return postMessage(ptr(popup), 0x8001, ptr(0), ptr(0));
  },
  endDialog(handle, result) {
    return endDialog(ptr(handle), ptr(result >>> 0));
  },
};
