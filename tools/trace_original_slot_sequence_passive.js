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

function bytes(pointer, length) {
  return safeRead(
    () => Array.from(new Uint8Array(pointer.readByteArray(length))),
    null,
  );
}

function candidateSnapshot() {
  const indices = [];
  let count = 0;
  while (count < 0x100) {
    const value = safeRead(
      () => address(0x48b350).add(count * 4).readU32(), null);
    if (value === null || value === 0xffff) break;
    if (indices.length < 32) indices.push(value);
    ++count;
  }
  const records = [];
  for (let index = 0; index < 16; ++index) {
    records.push(safeRead(
      () => address(0x4b5ee0).add(index * 4).readU32(), null));
  }
  return {count, indices, records};
}

function stateSnapshot() {
  const scene = address(0x492f90);
  const engine = address(0x4b0770);
  return {
    sceneBytes: safeRead(
      () => Array.from(new Uint8Array(scene.readByteArray(32))), null),
    pending: safeRead(() => scene.add(0x08).readU32(), null),
    stream: safeRead(() => scene.add(0x0c).readU32(), null),
    record: safeRead(() => scene.add(0x20).readU32(), null),
    engineBytes: safeRead(
      () => Array.from(new Uint8Array(engine.readByteArray(32))), null),
  };
}

let dispatchCount = 0;
let commandCount = 0;
let maxRecordedCommands = 4096;
let stableCycleRepetitions = 4;
let suppressedCommandCount = 0;
let limitReported = false;
let captureStopped = false;
let sequenceSignatures = [];

function commandSignature(command, commandBytes) {
  return command + ':' + (commandBytes === null ? '' : commandBytes.join(','));
}

function publishStableCycle() {
  if (stableCycleRepetitions < 4) return;
  const count = sequenceSignatures.length;
  const maxPeriod = Math.min(
    256, Math.floor(count / stableCycleRepetitions));
  for (let period = 4; period <= maxPeriod; ++period) {
    let matches = true;
    for (let offset = 0; offset < period; ++offset) {
      const end = count - offset;
      const signature = sequenceSignatures[end - 1];
      for (let repeat = 1; repeat < stableCycleRepetitions; ++repeat) {
        if (signature !==
            sequenceSignatures[end - period * repeat - 1]) {
          matches = false;
          break;
        }
      }
      if (!matches) break;
    }
    if (!matches) continue;
    captureStopped = true;
    send({
      type: 'sequence-stable-cycle',
      period,
      commandCount: count,
      repetitions: stableCycleRepetitions,
    });
    return;
  }
}

rpc.exports = {
  setcommandlimit(limit) {
    const parsed = Number(limit);
    if (!Number.isSafeInteger(parsed) || parsed < 1) {
      throw new Error('command limit must be a positive integer');
    }
    maxRecordedCommands = parsed;
    suppressedCommandCount = 0;
    limitReported = false;
    captureStopped = false;
    sequenceSignatures = [];
  },
  setstablecycledetection(repetitions) {
    const parsed = Number(repetitions);
    if (!Number.isSafeInteger(parsed) || parsed < 0) {
      throw new Error('stable-cycle repetitions must be a non-negative integer');
    }
    stableCycleRepetitions = parsed;
    captureStopped = false;
    sequenceSignatures = [];
  },
  tracestats() {
    return {
      maxRecordedCommands,
      stableCycleRepetitions,
      commandCount,
      recordedCommandCount: sequenceSignatures.length,
      suppressedCommandCount,
    };
  },
};

send({type: 'ready', pid: Process.id, moduleBase: moduleBase.toString()});

Interceptor.attach(address(0x41ad06), {
  onEnter() {
    dispatchCount = 0;
    commandCount = 0;
    suppressedCommandCount = 0;
    limitReported = false;
    captureStopped = false;
    sequenceSignatures = [];
    send({
      type: 'sequence-load-enter',
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
    });
  },
  onLeave(retval) {
    send({
      type: 'sequence-load-leave',
      result: retval.toUInt32(),
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
    });
  },
});

Interceptor.attach(address(0x417a54), {
  onEnter() {
    send({
      type: 'scene-load-enter',
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
    });
  },
  onLeave(retval) {
    send({
      type: 'scene-load-leave',
      result: retval.toUInt32(),
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
    });
  },
});

Interceptor.attach(address(0x417ed2), {
  onEnter() {
    send({
      type: 'sequence-refresh-enter',
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
    });
  },
  onLeave(retval) {
    send({
      type: 'sequence-refresh-leave',
      result: retval.toUInt32(),
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
    });
  },
});

Interceptor.attach(address(0x41023c), {
  onEnter() {
    const object = this.context.ecx;
    this.sequenceObject = object;
    send({
      type: 'sequence-fields-reset-enter',
      object: object.toString(),
      objectBytes: bytes(object, 0x18),
    });
  },
  onLeave() {
    send({
      type: 'sequence-fields-reset-leave',
      object: this.sequenceObject.toString(),
      objectBytes: bytes(this.sequenceObject, 0x18),
    });
  },
});

Interceptor.attach(address(0x40b8b0), {
  onLeave(retval) {
    send({
      type: 'startup-interaction-state',
      mode: retval.toUInt32(),
      state: stateSnapshot(),
    });
  },
});

Interceptor.attach(address(0x4100a1), {
  onEnter() {
    const object = this.context.ecx;
    this.sequenceObject = object;
    send({
      type: 'sequence-entries-enter',
      object: object.toString(),
      objectBytes: bytes(object, 0x38),
      state: stateSnapshot(),
    });
  },
  onLeave(retval) {
    const object = this.sequenceObject;
    send({
      type: 'sequence-entries-leave',
      object: object.toString(),
      result: retval.toUInt32(),
      objectBytes: bytes(object, 0x38),
      state: stateSnapshot(),
    });
  },
});

Interceptor.attach(address(0x4109ef), {
  onEnter() {
    const ordinal = commandCount++;
    if (captureStopped) return;
    const object = this.context.ecx;
    const stream = safeRead(() => object.add(0x0c).readPointer(), null);
    const command = stream === null
      ? null
      : safeRead(() => stream.readU8(), null);
    if (command === null) return;
    if (ordinal >= maxRecordedCommands) {
      ++suppressedCommandCount;
      if (!limitReported) {
        limitReported = true;
        send({
          type: 'sequence-dispatch-limit',
          ordinal,
          command,
          maxRecordedCommands,
        });
      }
      return;
    }
    this.sequenceRelevant = true;
    this.sequenceCommand = command;
    this.sequenceOrdinal = ordinal;
    const commandBytes = bytes(stream, 24);
    sequenceSignatures.push(commandSignature(command, commandBytes));
    send({
      type: 'sequence-dispatch-enter',
      ordinal: this.sequenceOrdinal,
      command,
      object: object.toString(),
      stream: stream.toString(),
      commandBytes,
      caller: safeRead(
        () => Thread.backtrace(this.context, Backtracer.ACCURATE)[0]
          .toString(),
        null,
      ),
      candidates: command >= 0x40 ? candidateSnapshot() : null,
      state: command >= 0x40 ? stateSnapshot() : null,
    });
    if (ordinal >= 31) publishStableCycle();
  },
  onLeave(retval) {
    if (!this.sequenceRelevant) return;
    send({
      type: 'sequence-dispatch-leave',
      ordinal: this.sequenceOrdinal,
      command: this.sequenceCommand,
      result: retval.toUInt32(),
      candidates: this.sequenceCommand >= 0x40 ? candidateSnapshot() : null,
      state: this.sequenceCommand >= 0x40 ? stateSnapshot() : null,
    });
  },
});

for (const [value, name] of [
  [0x412230, 'initialize-action-candidates'],
  [0x4122f1, 'apply-campaign-configuration'],
  [0x4125c5, 'load-class-configuration'],
  [0x4129a4, 'load-unit-configuration'],
  [0x41856a, 'collect-sequence-candidates'],
  [0x41885a, 'calculate-trimmed-participant-stat'],
]) {
  Interceptor.attach(address(value), {
    onEnter() {
      send({
        type: 'sequence-function-enter',
        name,
        receiver: this.context.ecx.toString(),
        caller: safeRead(
          () => Thread.backtrace(this.context, Backtracer.ACCURATE)[0]
            .toString(),
          null,
        ),
        candidates: candidateSnapshot(),
        state: stateSnapshot(),
      });
    },
    onLeave(retval) {
      send({
        type: 'sequence-function-leave',
        name,
        result: retval.toUInt32(),
        candidates: candidateSnapshot(),
        state: stateSnapshot(),
      });
    },
  });
}

// 0x0042F754 owns the transition from a loaded script into the active
// scenario. A save can stop at command 0x22 until one of these calls returns;
// record the exact boundary instead of inferring it from the pending command.
const titleExitCallCounts = new Map();
for (const [value, name] of [
  [0x42c600, 'pump-cursor-interactions'],
  [0x4759bc, 'close-fixed-menu'],
  [0x474619, 'close-menu-slot-one'],
  [0x474652, 'close-menu-slot-two'],
  [0x42c557, 'drain-renderer-input'],
  [0x40ed36, 'configure-text-state'],
  [0x40ec84, 'configure-text-color'],
  [0x41e68f, 'refresh-surface'],
  [0x41f862, 'configure-audio'],
  [0x41e222, 'initialize-text'],
]) {
  Interceptor.attach(address(value), {
    onEnter() {
      const count = titleExitCallCounts.get(value) || 0;
      titleExitCallCounts.set(value, count + 1);
      if (count < 64) {
        send({
          type: 'title-exit-call-enter',
          address: '0x' + value.toString(16).padStart(8, '0'),
          name,
          ordinal: count,
          caller: safeRead(
            () => Thread.backtrace(this.context, Backtracer.ACCURATE)[1]
              .toString(),
            null,
          ),
        });
      }
    },
    onLeave(retval) {
      const count = titleExitCallCounts.get(value) || 0;
      if (count <= 64) {
        send({
          type: 'title-exit-call-leave',
          address: '0x' + value.toString(16).padStart(8, '0'),
          name,
          ordinal: count - 1,
          result: retval.toUInt32(),
        });
      }
    },
  });
}
