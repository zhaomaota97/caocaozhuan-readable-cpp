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

send({type: 'ready', pid: Process.id, moduleBase: moduleBase.toString()});

Interceptor.attach(address(0x41ad06), {
  onEnter() {
    dispatchCount = 0;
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

Interceptor.attach(address(0x4109ef), {
  onEnter() {
    const object = this.context.ecx;
    const stream = safeRead(() => object.add(0x0c).readPointer(), null);
    const command = stream === null
      ? null
      : safeRead(() => stream.readU8(), null);
    if (command === null || command < 0x40 || dispatchCount >= 16384) return;
    this.sequenceRelevant = true;
    this.sequenceCommand = command;
    this.sequenceOrdinal = dispatchCount++;
    send({
      type: 'sequence-dispatch-enter',
      ordinal: this.sequenceOrdinal,
      command,
      object: object.toString(),
      stream: stream.toString(),
      commandBytes: bytes(stream, 24),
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
    if (!this.sequenceRelevant) return;
    send({
      type: 'sequence-dispatch-leave',
      ordinal: this.sequenceOrdinal,
      command: this.sequenceCommand,
      result: retval.toUInt32(),
      candidates: candidateSnapshot(),
      state: stateSnapshot(),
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
