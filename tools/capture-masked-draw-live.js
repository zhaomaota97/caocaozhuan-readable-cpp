const module = Process.getModuleByName('caocao_readable_host.dll');
const imageBase = 0x10000000;
const events = [];
const limit = 100;

function addr(value) {
  return module.base.add(value - imageBase);
}

function u32(value) {
  try { return addr(value).readU32() >>> 0; } catch (_) { return null; }
}

function arg(context, index) {
  return context.esp.add(4 + index * 4).readS32();
}

Interceptor.attach(module.base.add(0x6c60), {
  onEnter() {
    if (events.length >= limit) return;
    try {
      const index = u32(0x004bd044);
      const word = index * 4;
      const surface = index * 8;
      const clip = index * 16;
      const bitmap = this.context.esp.add(20).readPointer();
      const width = arg(this.context, 2) >>> 0;
      const height = arg(this.context, 3);
      const size = Math.min(0x80, ((width + 7) >> 3) * Math.max(0, height));
      let values = new Uint8Array(0);
      let bitmapError = null;
      try {
        values = new Uint8Array(bitmap.readByteArray(size));
      } catch (error) {
        bitmapError = error.stack || String(error);
      }
      const range = Process.findRangeByAddress(bitmap);
      events.push({
        args: [arg(this.context, 0), arg(this.context, 1), width, height],
        bits: Array.from(values, x => x.toString(16).padStart(2, '0')).join(''),
        bitmap: bitmap.toString(),
        bitmapSize: size,
        bitmapError,
        bitmapRange: range && {
          base: range.base.toString(), size: range.size,
          protection: range.protection,
        },
        index,
        surfaceX: u32(0x004b8598 + surface),
        surfaceY: u32(0x004b859c + surface),
        surfaceWidth: u32(0x004b9220 + word),
        surfaceHeight: u32(0x004b9ae0 + word),
        stride: u32(0x004ba570 + word),
        maskedMode: u32(0x004b75c0 + word),
        renderMode: u32(0x004b88b8 + word),
        foreground: u32(0x004b80e8 + word),
        background: u32(0x004b8408 + word),
        clip: [0x004bd120, 0x004bd124, 0x004bd128, 0x004bd12c]
            .map(a => u32(a + clip)),
        stack: Thread.backtrace(this.context, Backtracer.FUZZY)
            .slice(0, 16).map(p => p.sub(module.base).toString(16)),
      });
    } catch (error) {
      console.log('TRACE_ERROR ' + (error.stack || String(error)));
    }
  },
});

Interceptor.attach(module.base.add(0x20300), {
  onEnter() {
    try {
      const cursor = this.context.ecx;
      console.log('GLYPH ' + JSON.stringify({
        x: this.context.esp.add(4).readS32(),
        y: this.context.esp.add(8).readS32(),
        character: this.context.esp.add(12).readS32(),
        renderMode: this.context.esp.add(16).readS32(),
        surfaceState: cursor.readU8(),
        color: cursor.add(1).readU8(),
        tail: cursor.add(2).readU8(),
        shadowEnabled: cursor.add(0x34).readU32(),
        shadowIndex: cursor.add(0x20).readU32(),
      }));
    } catch (error) {
      console.log('GLYPH_ERROR ' + (error.stack || String(error)));
    }
  },
});

setInterval(() => {
  while (events.length) console.log('MASK ' + JSON.stringify(events.shift()));
}, 100);

console.log('READY ' + module.base.add(0x6c60).toString());
