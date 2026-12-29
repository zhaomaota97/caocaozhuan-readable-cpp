const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const user32 = Process.getModuleByName('user32.dll');
const getWindowLong = new NativeFunction(
  user32.getExportByName('GetWindowLongA'),
  'int',
  ['pointer', 'int'],
);
const setWindowLong = new NativeFunction(
  user32.getExportByName('SetWindowLongA'),
  'int',
  ['pointer', 'int', 'pointer'],
);
const postMessage = new NativeFunction(
  user32.getExportByName('PostMessageA'),
  'int',
  ['pointer', 'uint', 'uint', 'uint'],
);
const sendMessage = new NativeFunction(
  user32.getExportByName('SendMessageA'),
  'int',
  ['pointer', 'uint', 'uint', 'pointer'],
);
const getAncestor = new NativeFunction(
  user32.getExportByName('GetAncestor'),
  'pointer',
  ['pointer', 'uint'],
);
const getDlgItem = new NativeFunction(
  user32.getExportByName('GetDlgItem'),
  'pointer',
  ['pointer', 'int'],
);
const endDialog = new NativeFunction(
  user32.getExportByName('EndDialog'),
  'int',
  ['pointer', 'int'],
);
const listControlLookup = new NativeFunction(
  moduleBase.add(0x0046d1d5 - 0x400000),
  'uint',
  ['uint'],
);
let insideLoad = false;
const wsprintfA = user32.getExportByName('wsprintfA');
Interceptor.attach(wsprintfA, {
  onEnter(args) {
    if (!insideLoad) return;
    send({
      type: 'load-wsprintf',
      output: args[0].toString(),
      format: safeLoad(() => args[1].readAnsiString()),
      first: safeLoad(() => args[2].toUInt32()),
      second: safeLoad(() => args[3].toString()),
      secondText: safeLoad(() => args[3].readAnsiString()),
    });
  },
});

const confirmTextDialog = new NativeFunction(
  moduleBase.add(0x0041ac86 - 0x400000),
  'void',
  ['pointer', 'uint'],
  'thiscall',
);
const loadSelectedSave = new NativeFunction(
  moduleBase.add(0x0041ad06 - 0x400000),
  'uint',
  ['pointer', 'uint'],
  'thiscall',
);
const allocateLoadBuffer = new NativeFunction(
  moduleBase.add(0x0047fa40 - 0x400000),
  'pointer',
  ['pointer', 'uint', 'uint', 'uint'],
  'thiscall',
);
const applyWindowMode = new NativeFunction(
  moduleBase.add(0x004745fe - 0x400000),
  'void',
  ['pointer', 'uint'],
  'thiscall',
);
const renderLoadedText = new NativeFunction(
  moduleBase.add(0x0047650f - 0x400000),
  'void',
  ['pointer'],
);
let dialogObject = ptr(0);

Interceptor.attach(moduleBase.add(0x00464e1f - 0x400000), {
  onEnter() {
    dialogObject = this.context.ecx;
    send({ type: 'dialog-object', value: dialogObject.toString() });
  },
});

function traceTarget(offset, name) {
  Interceptor.attach(moduleBase.add(offset - 0x400000), {
    onEnter() {
      const stack = this.context.esp;
      const stackArgument = name === 'decode-action-state'
        ? safeLoad(() => ptr(stack).add(4).readPointer(), null)
        : null;
      const stackArgumentBytes = name === 'decode-action-state' &&
          stackArgument !== null
        ? safeLoad(() => Array.from(new Uint8Array(
          stackArgument.readByteArray(0x40))))
        : undefined;
      const edxBytes = name === 'decode-action-state'
        ? safeLoad(() => Array.from(new Uint8Array(
          this.context.edx.readByteArray(0x40))))
        : undefined;
      send({
        type: 'target-enter',
        name,
        thisPointer: this.context.ecx.toString(),
        edx: this.context.edx.toString(),
        stack0: ptr(stack).readU32(),
        stack4: ptr(stack).add(4).readU32(),
        stack8: ptr(stack).add(8).readU32(),
        // This recovered function is __thiscall with one stack argument and
        // `ret 4`; EDX is not the source pointer for this call.
        loadStateBytes: stackArgumentBytes,
        stackArgument: stackArgument === null
          ? null
          : stackArgument.toString(),
        stackArgumentBytes,
        edxBytes,
        backtrace: name === 'decode-action-state'
          ? safeLoad(() => Thread.backtrace(
            this.context, Backtracer.ACCURATE)
            .map(value => value.toString()), [])
          : undefined,
        snapshot: runtimeSnapshot(name + '-enter'),
      });
    },
    onLeave(retval) {
      send({
        type: 'target-leave',
        name,
        result: retval.toString(),
        snapshot: runtimeSnapshot(name + '-leave'),
      });
    },
  });
}

function runtimeSnapshot(label) {
  const global = moduleBase.add(0x004b0770 - 0x400000);
  const scene = moduleBase.add(0x00492f90 - 0x400000);
  const candidates = moduleBase.add(0x0048b350 - 0x400000);
  return {
    label,
    global: safeLoad(() => Array.from(
      new Uint8Array(global.readByteArray(16)))),
    pending: safeLoad(() => scene.add(0x08).readU32()),
    stream: safeLoad(() => scene.add(0x0c).readU32()),
    record: safeLoad(() => scene.add(0x20).readU32()),
    candidates: safeLoad(() => Array.from(
      { length: 16 },
      (_, index) => candidates.add(index * 4).readU32())),
  };
}

function safeLoad(reader) {
  try {
    return reader();
  } catch (_error) {
    return null;
  }
}

traceTarget(0x0041ac86, 'confirm');
traceTarget(0x0041ad06, 'load');
traceTarget(0x0041c460, 'gate');
traceTarget(0x0040cc65, 'decode-action-state');
for (const [address, name] of [
  [0x0041ad96, 'after-confirmation'],
  [0x0041adc1, 'confirmed-branch'],
  [0x0041ade7, 'after-save-open'],
  [0x0041ae20, 'after-header-read'],
  [0x0041ae28, 'after-header-close'],
  [0x0041aea7, 'valid-save-header'],
  [0x0041af37, 'before-action-state-decode'],
  [0x0041b054, 'after-scene-load'],
  [0x0041b07e, 'before-editor-choice'],
  [0x0041b083, 'after-editor-choice'],
  [0x0041b087, 'editor-load-branch'],
  [0x0041b100, 'ordinary-load-branch'],
  [0x0041b13b, 'load-unwind'],
  [0x0041b154, 'load-return-value'],
]) {
  Interceptor.attach(moduleBase.add(address - 0x400000), {
    onEnter() {
      send({
        type: 'load-checkpoint',
        name,
        eip: this.context.eip.toString(),
        eax: this.context.eax.toString(),
        ecx: this.context.ecx.toString(),
        edx: this.context.edx.toString(),
        global: safeLoad(() => Array.from(new Uint8Array(
          moduleBase.add(0x004b0770 - 0x400000).readByteArray(8)))),
      });
    },
  });
}

traceTarget(0x0041c2b0, 'window-state-mode-byte');
traceTarget(0x004745fe, 'apply-window-state-mode');
traceTarget(0x0047650f, 'render-loaded-text');
traceTarget(0x00417a54, 'load-scene');
traceTarget(0x00417ed2, 'refresh-sequence-record');
traceTarget(0x0041856a, 'collect-sequence-candidates');
traceTarget(0x0041885a, 'participant-stat');

Interceptor.attach(moduleBase.add(0x004109ef - 0x400000), {
  onEnter() {
    const stream = safeLoad(() => this.context.ecx.add(0x0c).readPointer());
    const command = stream === null
      ? null
      : safeLoad(() => stream.readU8());
    if (command !== null && command >= 0x40) {
      send({
        type: 'sequence-command',
        command,
        snapshot: runtimeSnapshot('sequence-' + command.toString(16)),
      });
    }
  },
});

rpc.exports = {
  dumpObject(popupValue) {
    const outer = ptr(listControlLookup(ptr(popupValue).toUInt32()));
    const words = {};
    if (!outer.isNull()) {
      for (let offset = 0; offset < 0x40; offset += 4) {
        words[offset.toString(16)] = outer.add(offset).readU32();
      }
    }
    return { outer: outer.toString(), words };
  },
  schedule(popupValue, itemValue) {
    const popup = ptr(popupValue);
    const outer = ptr(listControlLookup(popup.toUInt32()));
    const item = itemValue >>> 0;
    send({
      type: 'scheduled',
      popup: popup.toString(),
      item,
    });
    const windowProc = ptr(getWindowLong(popup, -4) >>> 0);
    const message = 0x8000 + 0x45;
    let callback = null;

    // Select and focus the requested list row through the documented list-view
    // message, then deliver the native wrapper notification. Its callback
    // captures the actual dialog object; the object returned by the HWND
    // lookup is an outer control container and is not a valid dispatcher this.
    const list = getDlgItem(popup, 0x05cf);
    if (list.isNull()) {
      send({ type: 'list-not-found', popup: popup.toString() });
      return false;
    }
    const state = Memory.alloc(32);
    state.writeByteArray(new Array(32).fill(0));
    state.writeU32(8);
    state.add(4).writeS32(item);
    state.add(12).writeU32(3);
    state.add(16).writeU32(3);
    const selected = sendMessage(list, 0x102b, item, state);
    const root = getAncestor(list, 2);
    const notify = Memory.alloc(0x40);
    notify.writeByteArray(new Array(0x40).fill(0));
    notify.writePointer(list);
    notify.add(Process.pointerSize).writeU32(0x05cf);
    notify.add(Process.pointerSize + 4).writeS32(-101);
    notify.add(Process.pointerSize + 8).writeS32(item);
    notify.add(Process.pointerSize + 12).writeS32(0);
    notify.add(Process.pointerSize + 16).writeU32(3);
    notify.add(Process.pointerSize + 20).writeU32(0);
    notify.add(Process.pointerSize + 24).writeU32(8);
    const notified = sendMessage(root, 0x004e, 0x05cf, notify);
    const commanded = sendMessage(
      root, 0x0111, (2 << 16) | 0x05cf, list);
    send({
      type: 'selection',
      popup: popup.toString(),
      list: list.toString(),
      root: root.toString(),
      selected,
      notified,
      commanded,
      dialogObject: dialogObject.toString(),
    });

    callback = new NativeCallback((window, id, wparam, lparam) => {
      if (window.equals(popup) && (id >>> 0) === message) {
        setWindowLong(popup, -4, windowProc);
        if (outer.isNull()) {
          send({ type: 'load-skipped', reason: 'dialog-container-unavailable' });
          callback = null;
          return 0;
        }
        send({
          type: 'load-begin',
          windowProc: windowProc.toString(),
          receiver: outer.toString(),
          item,
        });
        // The normal dispatcher first runs the modal text confirmation. The
        // checkpoint probe substitutes only that confirmation, then invokes
        // the unchanged 0x0041AD06 slot loader on the UI thread. Merely
        // returning success from this callback would not load a save.
        const confirmation = moduleBase.add(0x00474b0f - 0x400000);
        const accepted = new NativeCallback(
          (window, text, fallback, flags) => {
            send({
              type: 'confirmation-accepted',
              window: window.toString(),
              text: safeLoad(() => text.readAnsiString()),
              fallback: fallback.toString(),
              flags: flags >>> 0,
            });
            return 1;
          },
          'int',
          ['pointer', 'pointer', 'pointer', 'uint'],
        );
        let result = null;
        let error = null;
        // 0x0041AD06 is a method of the native-layout subobject at +0x0C.
        // Its HWND field is therefore outer+0x0C+0x0C, not outer+0x0C.
        const target = outer.add(0x0c);
        const audioStopBranch = moduleBase.add(0x0041b100 - 0x400000);
        const originalAudioStopBranch =
          Array.from(new Uint8Array(audioStopBranch.readByteArray(5)));
        try {
          const globalBufferSlot =
            moduleBase.add(0x00496f60 - 0x400000);
          if (globalBufferSlot.readPointer().isNull()) {
            const allocation = allocateLoadBuffer(
              moduleBase.add(0x004aab68 - 0x400000), 0, 0, 4);
            globalBufferSlot.writePointer(allocation);
            send({
              type: 'load-buffer-initialized',
              allocation: allocation.toString(),
            });
          }
          send({
            type: 'load-preflight',
            target: target.toString(),
            window: safeLoad(() => target.add(0x0c).readPointer().toString()),
            slotText: safeLoad(() => target.add(0x78 + item * 0x32)
              .readAnsiString()),
          });
          Memory.protect(audioStopBranch, 5, 'rwx');
          audioStopBranch.writeByteArray([0xe9, 0x05, 0x00, 0x00, 0x00]);
          Interceptor.replace(confirmation, accepted);
          insideLoad = true;
          result = loadSelectedSave(target, item);
          insideLoad = false;
          if (result !== 0) {
            endDialog(popup, item);
          }
        } catch (reason) {
          error = String(reason) + '\n' + String(reason.stack || '');
          const scenePending = safeLoad(
            () => moduleBase.add(0x00492f90 - 0x400000).add(8).readU32());
          if (scenePending === 0x00000333) {
            // The hidden background runner's audio shim breaks the optional
            // CDAudioStop below. The save has already decoded and loaded its
            // scene at this point, so finish the exact non-audio tail of
            // 0x0041AD06 and let the normal game loop dispatch the sequence.
            moduleBase.add(0x004aab94 - 0x400000).writeU8(1);
            moduleBase.add(0x0048b4c8 - 0x400000).writeU32(1);
            const transition =
              moduleBase.add(0x004abf9c - 0x400000).readU32() | 8;
            moduleBase.add(0x004abf9c - 0x400000).writeU32(transition);
            moduleBase.add(0x00497738 - 0x400000).writeU32(0);
            const actionMode = moduleBase.add(0x004b0770 - 0x400000)
              .add(4).readU8();
            applyWindowMode(
              moduleBase.add(0x004b69b8 - 0x400000), actionMode);
            moduleBase.add(0x0048baec - 0x400000).writeU32(0xff);
            renderLoadedText(moduleBase.add(0x004a1128 - 0x400000));
            result = 1;
            endDialog(popup, item);
            send({
              type: 'load-nonaudio-tail-recovered',
              actionMode,
              transition,
            });
          }
        } finally {
          insideLoad = false;
          audioStopBranch.writeByteArray(originalAudioStopBranch);
          Interceptor.revert(confirmation);
        }
        send({
          type: 'load-end',
          result: String(result),
          error,
          snapshot: runtimeSnapshot('load-selected-leave'),
        });
        callback = null;
        return 0;
      }
      return 0;
    }, 'int', ['pointer', 'uint', 'pointer', 'pointer']);
    setWindowLong(popup, -4, callback);
    const posted = postMessage(popup, message, item, 0);
    send({
      type: 'posted',
      windowProc: windowProc.toString(),
      message,
      posted,
    });
    return posted !== 0;
  },
};
