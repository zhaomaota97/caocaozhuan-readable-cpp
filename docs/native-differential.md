# Native differential testing

The C++ implementation is tested against the shipped 32-bit Windows executable,
not against Ghidra pseudocode. The first suite covers the text-layout cursor
and option functions at `0x0040EB54`, `0x0040EB97`, `0x0040EBD7`,
`0x0040EBFC`, `0x0040EC3F`, `0x0040ECF4`, `0x0040ED0A`, `0x0040ED20`,
`0x0040ED6D`, `0x0040ED8C` and `0x0040EDAB`.

The runner starts a suspended copy of `Ekd5.exe` in its normal resource
directory, installs small x86 thiscall trampolines with Frida, invokes the
original function, and captures the documented state bytes. The matching C++
probe consumes the same vector file. A test passes only when every output row
and the complete `0x28` byte state snapshot are identical. Differential probes
must be built by the Win32 generator because the oracle and its pointer fields
use the native 32-bit ABI.

```powershell
python tools/run_native_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build-win32\Release\text_layout_cursor_probe.exe `
  --output verification\native-text-layout-cursor.json
```

The executable SHA-256 must match `reference/manifests/reference-modules.json`.
This prevents a different game build from being accepted as the oracle.

The item-card suite invokes `0x0044B046` through its discarded-ECX, three-stack
argument boundary, invokes `0x00451913` directly after restoring its native
entry point, and also compares `0x00443653` plus `0x00448FF5`. It covers the
complete construct/open/decode/close/destruct order, banner and card geometry,
five texture draws and eight line draws per card, text-cursor calls, record
pointers, delay order, final rectangles, both camera clip modes, wrapping pause
label geometry, three shadow passes, the fixed backdrop and both dialog-record
redraws around the label. Its eight vectors produce thirty-two matching
snapshots with output SHA-256
`7cbeb0aebbdf2dba249b73be0bf583b7526ca77a277aef25481962aaf6c9d6d6`:

```powershell
python tools/run_item_card_overlay_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build-win32\Release\item_card_overlay_probe.exe `
  --output verification\item-card-overlay.json
```

The pause-transition suite invokes `0x00443A0D` directly with both record sides
and invokes `0x004490DA` for both front and back transition requests. It
compares every record-width lookup, cached-image draw, recursive capture lookup,
grayscale redraw, pause-backdrop draw, source-buffer choice, pixel restore,
compact-value subtraction and palette doubling. Its eight vectors produce
sixteen matching snapshots with output SHA-256
`6d5e22c935b85a1c82fefae9e27bbf92809f07f8da7faa95ff124af4cf24df9e`:

```powershell
python tools/run_pause_transition_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build-win32\Release\pause_transition_probe.exe `
  --output verification\pause-transition.json
```

The campaign-transition suite invokes `0x0044B5A8` through its discarded-ECX,
three-stack argument boundary, `0x0044BAC2` through its discarded-ECX,
zero-stack argument boundary, and `0x0044BD27` through its receiver,
one-stack condition-text boundary. It replaces every internal call edge reached
by these procedures and the `GetClientRect`/`wsprintfA` imports, then compares
checkerboard setup, inward and row-wise refresh order, timing-style forwarding,
both GBK title branches, the fixed “开始作战” and “胜利条件” titles,
thirty-byte condition wrapping, newline and embedded-NUL handling, both
`wsprintfA` format/value paths, reward text, item card rectangle/receiver/slots,
bottom-up versus top-to-bottom row reveal, final map refresh and camera/task
state. Its twenty-four vectors produce seventy-two matching snapshots and cover
zero/negative dimensions, even and odd column counts, every width threshold,
multiple reward and turn-limit values, empty/multiline/long condition text,
negative client coordinates and wrapped rectangle arithmetic:

```powershell
python tools/run_campaign_transition_overlay_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build-win32\Release\campaign_transition_overlay_probe.exe `
  --output verification\campaign-transition-overlay.json
```

The record-accessor suite uses the same native oracle mechanism but captures a
complete `0x3D10` byte record. It compares each returned scalar (at its declared
width), pointer-return offsets relative to the record, and a CRC-32 of the
entire post-call buffer. The 78-vector suite also invokes `0x00408BE3` through a
three-argument thiscall trampoline and covers both encoded-record variants,
unwritten sentinels, oversized depth/hit-point fields, zero normalization and
the `0xFF`-dependent paired flags. It additionally checks the paired 654-byte
record serializers at `0x0040CC65` and `0x0040CF6A`, including little-endian
field order, low-word truncation, untouched object gaps and exact end pointers.
The unit-condition helper at `0x0040C7A9` is checked across the native state
bands and `0xFFFF` sentinel. The action helpers at `0x0040D51B` and
`0x0040DA45` verify the native entry table at `0x4A1140`, action-icon
selection, key-binding increment, condition addition and the `999999` clamp.
The latest vectors cover the `0x0040C537` header remap and end pointer, the
count-masked lower-band saturating progression at `0x0040C674`, the signed
band-selected delta at `0x0040C812`, and complete fixed-field, 200-triplet,
17-binding and sentinel-block initialization at `0x0040CB81`:

```powershell
python tools/run_game_record_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build-win32\Release\game_record_probe.exe `
  --output verification\native-game-record.json
```

The trivial-call suite covers exact no-op, constant-return and scalar helper
functions. Its Frida trampolines preserve each recovered entry point's thiscall
or cdecl convention and subtract the recovered `ret n` cleanup before restoring
the host stack. Vector rows supply up to three arguments. Outputs include the
normalized return width, all 16,384 object bytes, seven global-state words and
two 16-bit globals:

```powershell
python tools/run_trivial_calls_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --output verification\native-trivial-calls.json
```

The 2,334-row suite covers these helpers. After correcting the return width of
`read_first_packed_word` (`0x00418C00`), an address-filtered native run passes
its complete object/global snapshot with output SHA-256
`ae20cf79a7aff7c4894f5726168d632b225fbb4f9271b773f7368b9973147d80`.

The suite also verifies multi-field initialization through complete object
snapshots and the native seeded PRNG through consecutive vectors. Consecutive
PRNG rows share the modeled `0x48ECD4` state exactly as they do in the native
process, so an incorrect multiplier, addend, truncation or returned bit range
cannot pass.

Vectors may also provide an object-pointer injection offset and size, plus an
independent size for each of the three external arguments. The native worker
and C++ probe create identically patterned auxiliary buffers, substitute the
same argument positions, compare every post-call byte, and verify that the
embedded object pointer was not overwritten. The raw process address is
normalized only after that preservation check. Pointer-returning copy functions
are normalized relative to their caller buffer, not the object.

Vector rows may additionally provide an object edit offset and 32-bit value.
Both probes apply that edit after constructing the identical object pattern, so
the suite can exercise both outcomes of byte predicates and zero a selected
indexed field. Native and C++ snapshots still compare the entire post-call
object, preventing the edit from hiding unrelated writes.

Rows that need arbitrary multi-field argument edits use the
`argument_buffer_edits` field. Its entries are `argument:offset:value` and are
separated by `|`; offsets are decimal and values are 32-bit hexadecimal. This
keeps pointer-bearing fixtures from overlapping fields that are written later.

Rows may also inject a modeled global value before the call. Native and C++
snapshots then compare the global after the function, allowing consume/clear
and flag predicates to exercise both branches while preserving the same state
model on both sides.

Renderer vectors snapshot the selected entries from the native parallel BSS
arrays at `0x4B9220`, `0x4B9AE0`, `0x4B88B8` and `0x4B8278`. The C++ model keeps
those arrays in one shared address window so index arithmetic and adjacent
layout match the native image. The text-conversion clear vector additionally
compares all 257 bytes beginning at `0x4BCDE8` and the six following code-page
fields after the call.

The renderer-surface extension also snapshots primary and secondary state and
color arrays, each selected surface's complete 16-byte clip structure,
vertical-orientation state and the draw base at `0x4BA21C`. It verifies the
surface configuration functions at `0x0047D1F1` and `0x0047D239`, clip
calculation at `0x0047D281`, and pixel-address calculation at `0x0047D308`
against the shipped executable.

The draw-palette vectors additionally compare all 192 bytes beginning at
`0x4BD060` and the count at `0x4BD760`. They cover packed-nibble expansion and
mode-7 direct copying. The palette block ends immediately before the clip array
at `0x4BD120`; the snapshot boundary is intentionally `0xC0` bytes.

The virtual-dispatch suite installs per-vector fake vtables and records the
callee-visible `ECX`, stack arguments, pre-callback field values and post-call
field mutations. It covers signed near-zero counters, `INT_MIN - 1` wraparound,
the selector-controlled `-1` store, zero values and both stack-cleanup paths.
Run it with:

```powershell
python tools/run_vtable_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\vtable_dispatch_probe.exe `
  --output verification\native-vtable-dispatch.json
```

The dialog-entry suite replaces the native `DialogBoxParamA` and
`CreateDialogParamA` IAT slots and their C++ boundary entries with recording
callbacks. It covers eight entry points at `0x4680B2`, `0x46A9CD`, `0x479F5F`,
`0x46B799`, `0x46C030`, `0x46D098`, `0x46D0C8` and `0x41BF43` with twenty-four
snapshots.
It verifies parent-field offsets `0x54`, `0x50` and `0x04`, null and nonzero
parents, passed and global instance handles, integer resource templates,
high-bit truncation for dynamic templates, the fixed `KANKYOU` template pointer,
global and null parents, dialog procedures, `this` or null LPARAM values, the
callee-cleanup calling convention and the complete return values of both Win32
entry points. Run it with:

```powershell
python tools/run_dialog_entry_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_entry_probe.exe `
  --output verification\native-dialog-entry.json
```

The suite passes with output SHA-256
`f0e0ebc61c1ea7c2795ccfd67f99a88e76bc1fe8019c3e64ef0c84f3f4078918`.

The import-thunk suite replaces both the original executable's
`DdeClientTransaction` and `RtlUnwind` IAT entries with recording stdcall
callbacks. It compares zero, patterned and all-bits-set argument vectors,
verifies the DDE return value and checks that the tail dispatch preserves the
four-argument unwind path. Run it with:

```powershell
python tools/run_import_thunks_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\import_thunks_probe.exe `
  --output verification\native-import-thunks.json
```

The exception-record suite supplies complete synthetic exception records and
compares the native MSVC matcher at `0x00482430`. It covers valid records plus
wrong code, parameter count, magic and nonzero type-information slot branches.
Run it with:

```powershell
python tools/run_exception_record_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\exception_record_probe.exe `
  --output verification\native-exception-record.json
```

The abnormal-termination suite installs synthetic x86 exception-registration
records into `FS:[0]` and invokes the native function at `0x00480F9A` through a
guarded trampoline that restores the original registration afterwards. It covers
matching and zero saved state, wrong handler, wrong nested registration and both
`0xFFFFFFFF` boundary cases. Run it with:

```powershell
python tools/run_abnormal_termination_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\abnormal_termination_probe.exe `
  --output verification\native-abnormal-termination.json
```

The tick-count suite replaces both copies' `GetTickCount` entries with a
deterministic clock. It verifies function `0x0047EB97` returns the quotient,
not the remainder, across divisor boundaries and unsigned 32-bit extremes:

```powershell
python tools/run_tick_count_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\tick_count_probe.exe `
  --output verification\native-tick-count.json
```

The Win32 image-wrapper suite replaces `SetDIBColorTable`, `CreateDIBSection`,
`GetObjectA`, `BitBlt`, `ImageList_Draw`, `ImageList_GetIconSize` and
`DeleteObject` in both implementations with recording callbacks. It checks
the argument forwarding, the three fixed zero arguments in the three-argument
`CreateDIBSection` wrapper, the exact 24-byte `BITMAP` query and `bmBits` read
at offset 20, the fixed `SRCCOPY` raster operation, stdcall cleanup, ignored
callback success values where the native function ignores them and preserved
return values. It also covers image-list icon reuse, drawing, width, height and
paired-size queries, plus GDI-object deletion and its forwarding wrapper. The
callbacks verify the image-list index at holder offset four, the fixed draw
flags, zero fallback on a failed icon-size query, and clearing the holder after
deletion. The same suite covers all three inverted pointer-safety predicates,
including an absent image list that must not reach `ImageList_Destroy`. Four
thiscall CD-audio wrappers are checked against
recording `koeicda.dll` import replacements so their holder offset and return
value are compared without producing sound:

The MCI-audio suite covers fourteen functions from `0x0041F05F` through
`0x0041F8C9` with twenty-six vectors. Both implementations replace
`mciSendCommandA` with a recording callback, and the native worker also mutes
every WINMM and KOEI audio import before resuming the suspended process. The
vectors verify the device-present gate, status item 4, stopped states `0x20E`
and `0x211`, pause commands and flags, the low-16-bit window notification, the
post-play device recheck, device disappearance during playback, AVI device
initialization, paused-only status, seek-before-play, active close, hook
removal, client invalidation, MCI video-rectangle centering, client-to-screen
translation, overlay placement and all fixed wrappers.
Only API-defined fields are compared: the otherwise uninitialized
callback slot in pause and status parameter blocks is not treated as an
observable value.

```powershell
python tools/run_mci_audio_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\mci_audio_probe.exe `
  --output verification\mci-audio.json
```

```powershell
python tools/run_win32_image_wrappers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\win32_image_wrappers_probe.exe `
  --output verification\native-win32-image-wrappers.json
```

The thread-lifecycle suite covers `0x0044C2E3`, `0x0044C36B` and
`0x0047C2AA` through `0x0047C66B`, a 26-function group. It replaces `CreateThread`,
`SetThreadPriority`, `GetExitCodeThread`, `SuspendThread`, `ResumeThread`,
`TerminateThread`, `ExitThread` and `PeekMessageA` with recording callbacks.
The 54 vectors compare the complete `0x40`-byte thread object, the normalized
return value, and the ordered API event sequence. Cases cover suspended
creation, the `0x103` active-exit code, every handle/state gate, stop-flag
exit, terminate-versus-pump shutdown, wait completion, the vector initializer,
all three vector-field getters and setters, the no-op member, both direct and
wrapper running queries, worker restart, cleanup registration, file loading and
the `HM00.E5` to `HM42.E5` map-resource selection, fixed resource lookup,
worker start and selected-value publication, followed by the wait loop across
three active polls and exit:

```powershell
python tools/run_thread_lifecycle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\thread_lifecycle_probe.exe `
  --output verification\native-thread-lifecycle.json
```

The runner installs these callbacks only after the original startup entry is
reached, skips that entry once sampling is complete, and kills the process
afterward. All WINMM and KOEI CD-audio imports remain muted during the run.

The renderer-surface suite covers `0x0041E68F`, `0x0047C883`, `0x0047C966`
and `0x0047CAE3`. It replaces the palette, device-context, palette-selection and
blit imports with ordered recording callbacks. Fourteen vectors compare the
selected surface index, update/disable/legacy modes, merged dirty rectangle,
draw-base pointer and the complete ordered API event sequence. Cases include
zero-sized and contained rectangles, right/bottom growth, left/top expansion,
width/height clipping, both palette modes, disabled and missing-source paths,
nonzero `RealizePalette`, valid surface selection and the out-of-range gate:

```powershell
python tools/run_renderer_surface_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\renderer_surface_probe.exe `
  --output verification\native-renderer-surface.json
```

The palette-rebuild suite covers `0x0047F445`, `0x0047F56C`, `0x0047C754`
and `0x0047CD4F`. It replaces `GetDC`, `GetDeviceCaps`,
`GetSystemPaletteEntries`, `CreatePalette`, `SelectPalette`,
`RealizePalette`, `GetPaletteEntries`, `SetDIBColorTable`, `DeleteObject`,
`InvalidateRect`, `UpdateWindow` and `ReleaseDC` with ordered recording
callbacks. Eleven vectors compare the complete `0x404`-byte logical palette
payload, the full `0x400`-byte palette and native-entry blocks, range globals,
returned handles and every platform call. Cases cover the system-color reserve
at low, middle and high ranges, an odd device-capacity value, the all-black
reserved-entry path, a zero initial palette, legacy updates across one or two
DIB surfaces, both zero and non-zero `RealizePalette` outcomes, and two seeded
color-cube initialization states:

```powershell
python tools/run_palette_rebuild_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\palette_rebuild_probe.exe `
  --output verification\native-palette-rebuild.json
```

The surface-initialization suite covers `0x0047D340` and `0x0047CF49`. It
replaces `GetObjectA` and `ShowWindow` with ordered recording callbacks and
uses controlled bitmap buffers for the selected surface draw bases. Six vectors
compare every one of the sixteen surface slots, all clip and rectangle arrays,
dirty extents, draw-base selection, queue count/read/write preservation,
actual framebuffer contents and platform event order. Cases cover a normal
rectangle fill, the mode-7 zero fill, zero width, zero surfaces, a valid final
surface selection and an out-of-range final selection that preserves the last
refreshed surface:

```powershell
python tools/run_surface_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_initialization_probe.exe `
  --output verification\native-surface-initialization.json
```

The surface-cleanup suite covers `0x0047EF1F` and `0x0047D107`. It replaces
`SelectObject`, `DeleteObject`, `SetMapMode` and `DeleteDC` with ordered
recording callbacks. Six vectors compare all sixteen surface, retained-object
and bitmap slots together with the main-DC restore state, palette handle and
every platform call. Cases cover mixed releaseable and skipped surfaces, the
standalone release path, missing surface/retained-object gates, palette-only
teardown and completely empty teardown:

```powershell
python tools/run_surface_cleanup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_cleanup_probe.exe `
  --output verification\native-surface-cleanup.json
```

The surface-pixel suite covers `0x0047D3EB`. Fourteen vectors compare the
selected surface index, merged dirty rectangle and a CRC of the complete
16 KiB framebuffer after invoking the original pixel-plot routine. Cases cover
replace, XOR, mode-7 XOR, AND, OR, tail replacement, an unknown state, all four
clip directions, source offsets and both vertical-orientation branches:

```powershell
python tools/run_surface_pixel_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_pixel_probe.exe `
  --output verification\native-surface-pixel.json
```

The surface-horizontal-line suite covers `0x0047D77B`. Fourteen vectors call
the original pointer-based span routine and compare its selected surface index,
untouched dirty rectangle and complete 16 KiB framebuffer CRC. Cases cover all
six states, mode-7 XOR, each mask operation, negative and single-pixel spans,
mask wrap, source offsets, orientation and a non-zero surface slot:

```powershell
python tools/run_surface_horizontal_line_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_horizontal_line_probe.exe `
  --output verification\native-surface-horizontal-line.json
```

The surface-vertical-line suite covers `0x0047D89B`. The same fourteen-state
matrix also verifies each selected surface's row stride at `0x004BA570`, the
pointer-based vertical span ABI, orientation and the absence of an internal
dirty-rectangle update:

```powershell
python tools/run_surface_vertical_line_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_vertical_line_probe.exe `
  --output verification\native-surface-vertical-line.json
```

The rectangle-intersection suite covers `0x0047D689`. Twelve vectors compare
the returned gate with the complete four-dword output rectangle and include
signed containment, disjoint axes, corner contact and positive/negative center
overflow:

```powershell
python tools/run_surface_rectangle_intersection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_rectangle_intersection_probe.exe `
  --output verification\native-surface-rectangle-intersection.json
```

The surface-pattern-pixel suite covers `0x0047DB25`. Fifteen vectors compare
all surface modes, mode-7 XOR, masked replacement, clipping, offsets and
orientation against the complete framebuffer while preserving sentinel dirty
rectangles:

```powershell
python tools/run_surface_pattern_pixel_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_pattern_pixel_probe.exe `
  --output verification\native-surface-pattern-pixel.json
```

The surface-line suite covers `0x0047DA09`. Fourteen vectors compare the
post-call four-integer array, sentinel dirty rectangle and complete framebuffer
across horizontal, vertical, diagonal, shallow and steep slopes, reversed
endpoints, 16-byte mask wrapping, clipping and mode-7 XOR:

```powershell
python tools/run_surface_line_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_line_probe.exe `
  --output verification\native-surface-line.json
```

The surface-clipped-line suite covers `0x0047D4BE`. Twenty-two vectors compare
the selected framebuffer, all four dirty-rectangle fields and the complete
16-byte expanded pattern mask across surface offsets, every drawing state,
horizontal and vertical spans, diagonal clipping and intersections:

```powershell
python tools/run_surface_clipped_line_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_clipped_line_probe.exe `
  --output verification\native-surface-clipped-line.json
```

The surface-rectangle suite covers solid fill `0x0047DC50` and dispatcher
`0x0047DBC3`. Twenty-two vectors compare the complete framebuffer and dirty
rectangle across clipping, all drawing states, state-four fallthrough, primary
and tail colors, orientation, surface offsets, reversed coordinates, all three
dispatch modes and an invalid mode:

```powershell
python tools/run_surface_rectangle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_rectangle_probe.exe `
  --output verification\native-surface-rectangle.json
```

The surface-bitmap suite covers draw entry `0x0047E09B` and capture entry
`0x0047E251`. Twenty-two vectors compare framebuffer and bitmap CRCs, bitmap
samples and dirty rectangles across 4bpp expansion, mode-7 direct data, all six
draw states, orientation, offsets and independent draw/capture clipping:

```powershell
python tools/run_surface_bitmap_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_bitmap_probe.exe `
  --output verification\native-surface-bitmap.json
```

The surface-masked-bitmap suite covers `0x0047E382`. Twenty-three vectors
compare the complete framebuffer and source bitmap, output samples and dirty
rectangles across the secondary-mode palette, one-bit expansion, modes `0`
through `6`, mode `-1`, whole-rectangle and temporary-buffer paths, clipping,
signed coordinates, surface offsets and normal, flipped and non-selected
surface orientations:

```powershell
python tools/run_surface_masked_bitmap_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_masked_bitmap_probe.exe `
  --output verification\native-surface-masked-bitmap.json
```

This suite locks down an easily misread native distinction: the whole-rectangle
fast path uses the secondary mode table at `0x4B75C0`, not the primary surface
state. Modes `0` and `5` use paired expansion, mode `4` uses single-color
expansion, and modes `1`, `2` and `3` must take the temporary-buffer blend path
even when no pixels are clipped.

The renderer-palette-frame suite covers palette extraction `0x0047E9F1` and the
deferred surface-update counter `0x0047EBA5`. Twenty vectors compare complete
output buffers, counter and dirty-rectangle state across mode-7 direct and
mode-dependent palette offsets, shifts from zero through 31, selected palette
slots, increment/decrement/clamp/overflow cases and the final flush that resets
the dirty rectangle to the selected surface dimensions:

```powershell
python tools/run_renderer_palette_frame_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\renderer_palette_frame_probe.exe `
  --output verification\native-renderer-palette-frame.json
```

The surface-pattern-fill suite covers `0x0047DD8F`. Nineteen vectors compare
the complete framebuffer and dirty rectangle across repeated eight-byte pattern
rows, every drawing state, both orientations, mode-7 XOR and clipping:

```powershell
python tools/run_surface_pattern_fill_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_pattern_fill_probe.exe `
  --output verification\native-surface-pattern-fill.json
```

The surface-outline suite covers `0x0047DF7B`. Eighteen vectors compare the
framebuffer and dirty rectangle across all drawing states, clipped edges,
degenerate rectangles and the original edge-selection early-return behavior:

```powershell
python tools/run_surface_outline_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_outline_probe.exe `
  --output verification\native-surface-outline.json
```

The input-pump suite covers `0x0047EA6A`, `0x0047EA7B`, `0x0047EAC4` and
`0x0047EAF5`. Eleven vectors replace `PeekMessageA`, `TranslateMessage` and
`DispatchMessageA` with ordered recording callbacks. They compare the return
flag, returned input word and source field, the complete 16-word ring, wrapped
read index, left/right mouse-button state and every message-pump event. Cases
include empty pumping, queued input, a pump that makes input available, no-op
operation, queue draining, recognized mouse transitions and an unrecognized
message that must reach translate and dispatch unchanged:

```powershell
python tools/run_input_pump_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\input_pump_probe.exe `
  --output verification\native-input-pump.json
```

The window-geometry suite covers work-area query `0x0047EC2B` and client-size
window resizing `0x0047EC82`. Nine vectors replace
`SystemParametersInfoA`, `GetSystemMetrics`, `SetWindowPos`, `GetClientRect`,
`GetWindowRect` and `MoveWindow` with ordered recording callbacks. They compare
work-area and screen fallbacks, caption and frame subtraction, early block-copy
behavior, client-size correction loops, repeated-client termination, initial
surface clamping, centering, bottom-right clamping, default positioning and the
final outer-window dimensions and coordinates:

```powershell
python tools/run_window_geometry_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_geometry_probe.exe `
  --output verification\native-window-geometry.json
```

The memory-bitmap helper suite covers `0x0047F33E`, `0x0047F36E`,
`0x0047F975` and `0x0047F9B6`. Eleven vectors replace `GetDC`,
`CreateCompatibleDC`, `SetStretchBltMode`, `ReleaseDC`, `GetDeviceCaps`,
`GlobalAlloc`, `GlobalLock`, `GlobalUnlock` and `GlobalFree` with ordered
recording callbacks. They compare the compatible-DC failure path, the complete
`BITMAPINFO` buffer including untouched bytes, holder state and allocation-mode
gates, global-allocation failure, a null lock result, all three release states
and the complete post-call holder bytes:

```powershell
python tools/run_memory_bitmap_helpers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\memory_bitmap_helpers_probe.exe `
  --output verification\native-memory-bitmap-helpers.json
```

The surface-creation suite covers `0x0047EE0D` and `0x0047EE63` with fifteen
vectors. The creator path replaces the eight GDI APIs it uses and compares the
resulting `BITMAPINFO` header, returned DC, all sixteen surface object and
retained-object slots, vertical-orientation and height-delta arrays, and every
ordered graphics call. Cases cover normal creation, zero and negative computed
heights, negative widths, compatible-DC failure, DIB-section failure and a null
retained object. The resize path verifies the saved-index dimension writes and
width `-1` gate, then compares teardown, rebuild failure, post-rebuild
selected-index reload, palette deletion and draw-base restoration. The native
run and C++ probe both expose the same controllable rebuild callback, including
its success-only selected-index update:

```powershell
python tools/run_surface_creation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\surface_creation_probe.exe `
  --output verification\native-surface-creation.json
```

The renderer-setup suite isolates `0x0047CB16` directly with eight vectors. It
replaces the surface creator, palette initializer, `CreateFontA`,
`CreateDIBitmap`, `GetDC`, `CreateCompatibleDC`, `SelectObject`, `SetMapMode`,
`GetTextMetricsA`, `GetVersionExA` and the bitmap-color-table helper with
ordered callbacks. Each row compares the return value, every ordered call, all
renderer handles, sixteen surface/object/retained slots, the full one-bit
`BITMAPINFO`, the complete `0x38`-byte `TEXTMETRICA`, the legacy-palette flag
and reset selected index. Cases exercise early return, zero and negative
counts, first and middle failures, and all sixteen successful surfaces:

```powershell
python tools/run_renderer_setup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\renderer_setup_probe.exe `
  --output verification\renderer-setup.json
```

This suite also corrected the modeled `TEXTMETRICA` extent from `0x60` to the
actual x86 Win32 size of `0x38`. Its last bytes overlap the draw-palette tail at
`0x4BD0E0`; the reconstruction now mirrors that shared native storage in both
directions instead of maintaining two inconsistent test-only views.

This pass also corrected `0x0047F3E6` from the misleading one-argument Ghidra
shape to its assembly-proven two-argument contract: the caller supplies a
24-byte `BITMAP` buffer and the routine returns `bmBits` from that buffer. The
38-vector image-wrapper differential was rerun successfully with the corrected
ABI.

The renderer-registration suite isolates `0x0047CA88` with six vectors. It
replaces `0x0047EE0D` and `0x0047EC82` with ordered callbacks, calls the real
native registration routine, and compares the returned previous index, advanced
surface count, selected index, all sixteen width and window array entries, and
both child calls. Cases cover first, middle and sixteenth slots, zero and
negative dimensions, and the exact native window-flag conversion:

```powershell
python tools\run_renderer_registration_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\renderer_registration_probe.exe `
  --output verification\renderer-registration.json
```

The window-state suite isolates `0x0047C0E9`, `0x0047257E` and `0x0047252B` with
eleven vectors. It replaces `IsWindowVisible`, `ShowWindow`, `SendMessageA`,
`InvalidateRect`, `UpdateWindow`, `SetParent`, surface selection, mode selection
and pixel plotting with ordered callbacks and compares all fixed handle globals
and every event. It covers the native popup command and non-zero visibility,
the repaint routine's direct branch, game-window four-window sequence,
null-associated-window calls, ignored high-bit update result, and the complete
child-window reparent/draw/restore sequence including a null child handle:

```powershell
python tools\run_window_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_state_probe.exe `
  --output verification\window-state.json
```

The suite passes all eleven snapshots with output SHA-256
`eaa0c3b034e37e1b12235ee684fea54cab373e149302846a2eac6a61cee89d72`.

The cursor-position suite isolates `0x004261DD` with four vectors. It replaces
`GetActiveWindow`, `GetCursorPos` and `ScreenToClient`, calls the original
`__thiscall` routine, and compares the returned pointer offset, both coordinate
words, the complete tracker bytes and every API call. The inactive branch and a
negative-coordinate active branch prove that the returned object extends through
offset `0x24`, correcting the tracker model from `0x24` to `0x28` bytes:

```powershell
python tools\run_cursor_position_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\cursor_position_probe.exe `
  --output verification\cursor-position.json
```

The window-hit suite isolates `0x0047C156` with six vectors. It runs the real
cursor conversion through replaced Win32 APIs, then replaces `ClientToScreen`,
`GetWindowRect` and `IsWindowVisible` to compare the result and ordered calls.
Coverage includes points outside the main window, hidden windows, popup and
secondary hits, both windows visible, and inclusive right/bottom boundaries:

```powershell
python tools\run_window_hit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_hit_probe.exe `
  --output verification\window-hit.json
```

The window-client-rectangle suite isolates `0x00461B6A` with nine vectors. It
replaces `GetParent`, `ClientToScreen`, `ScreenToClient` and `GetClientRect` with
ordered callbacks, then compares the translated rectangle, wrapping 32-bit
result and every API argument. Coverage includes non-zero and negative origin
translations, each individual success result being zero, signed negative return
values, multiplication overflow, signed rectangle-coordinate wrapping and a
null parent. The verified helper now also backs the shared dialog-header and
action-terrain paths instead of duplicating the conversion. Run it with:

```powershell
python tools\run_window_client_rectangle_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_client_rectangle_probe.exe `
  --output verification\window-client-rectangle.json
```

This suite passes with output SHA-256
`5b371681e4993fa2e897ba80bca4230ede7c4acf87936ad0fdf6d1c51846cc9c`.

The character-glyph dispatch suite isolates `0x0047E698` with five vectors. It
replaces the `0x0047E6B9` bitmap builder with a callback, calls the original
entry, and compares the recomposed character plus all 32 generated bytes:

```powershell
python tools\run_character_glyph_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\character_glyph_probe.exe `
  --output verification\character-glyph.json
```

The glyph-bitmap suite isolates `0x0047E6B9` with six vectors. It replaces
`PatBlt`, `SetBkMode`, `SetTextColor`, `TextOutA` and `GetDIBits`, seeds the
renderer DC/bitmap and overlapping text-metric globals, and compares all 32
output bytes plus every ordered call:

```powershell
python tools\run_glyph_bitmap_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\glyph_bitmap_probe.exe `
  --output verification\glyph-bitmap.json
```

The same runner isolates the single-byte glyph builder `0x0047E79B` with five
vectors. It compares the 16 output bytes, space fast path, text argument,
metric-derived clipping and ordered GDI calls:

```powershell
python tools\run_glyph_bitmap_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\single_glyph_bitmap_probe.exe `
  --vectors tests\vectors\single_glyph_bitmap.tsv `
  --function 0x47e79b --output-size 0x10 `
  --suite single-glyph-bitmap `
  --output verification\single-glyph-bitmap.json
```

The animated-palette suite isolates `0x0047E867` with four vectors. It replaces
the palette, DIB, screen-DC and device-capability calls, then compares the
complete 1 KiB logical and native palette blocks plus every ordered event:

```powershell
python tools\run_animated_palette_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\animated_palette_probe.exe `
  --output verification\animated-palette.json
```

The window-procedure suite isolates `0x0047EF5F` and `0x0047F304` with six
vectors. It replaces paint, palette, default-window, activation, destruction and
process-exit calls, then compares the returned message result, callback state,
selected surface, input queue, mouse-button state and shutdown exit code:

```powershell
python tools\run_window_proc_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_proc_probe.exe `
  --output verification\window-proc.json
```

The activation vector uses `0x4BC010`; the close hand-off uses the separate
`0x4BC014` slot. Keeping both paths distinct is required for the callback event
stream to match the shipped executable.

The window-layout suite isolates ten functions from `0x0047B410` through
`0x0047BDE5` with nineteen vectors. It replaces the iconic, zoomed, show,
positioning, message, window-style,
rectangle-adjustment, title, repaint, surface-selection and window-resize calls
and compares the complete fifteen-word layout object plus the ordered native
event stream. Coverage includes positive, negative and overflowing grid
coordinates, signed height limits, already-normal windows, both iconic and
zoomed restoration, client-size clamping, the native style mask, title bytes,
surface clipping, work-area centering and both primary and auxiliary outer-frame
dimensions. The frame vectors also fix the observable metric-call order:
`GetSystemMetrics(0x37)` precedes `GetSystemMetrics(4)`. The restoration vectors
also distinguish the `WM_SIZE` inner height from the one-pixel-taller
`SetWindowPos` height:

```powershell
python tools\run_window_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_layout_probe.exe `
  --output verification\window-layout.json
```

The tile-lookup suite isolates `0x00435991` and `0x00435884` with twenty-one
vectors. It builds the native `0x004AEB38` map container and proves that the
action table begins after the `0x640` header while the occupant table uses the
separate `0x0C80` container offset. It compares both returned bytes, the
unsigned-dimension rejection sentinel, the `0x72`/`0x73` occupant threshold and
the ordered `0x0047FA40` container accesses:

```powershell
python tools\run_tile_lookup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\tile_lookup_probe.exe `
  --output verification\tile-lookup.json
```

The action-eligibility suite isolates `0x004390EF` with twenty vectors. It
replaces both validation stages, the `0x00425AB0` action-state accessor and
the `0x00406710` allegiance predicate, then compares the final eligibility
result and the complete ordered call trace:

```powershell
python tools\run_action_eligibility_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_eligibility_probe.exe `
  --output verification\action-eligibility.json
```

The action-selection suite isolates `0x00439522` with fifteen vectors. It
replaces the `0x00425B50` branch flag and compares the returned initial action
class plus the exact action-table index:

```powershell
python tools\run_action_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_selection_probe.exe `
  --output verification\action-selection.json
```

The action-affordability suite isolates `0x0043A1F4` with twenty vectors. It
replaces the projected-value, class-byte and state-class dependencies, then
compares the affordability result and exact action-record accesses:

```powershell
python tools\run_action_affordability_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_affordability_probe.exe `
  --output verification\action-affordability.json
```

The action-candidates suite isolates `0x00435AAD` with ten vectors. It replaces
the `0x0043652E` expansion callback and compares the output buffer, returned
cursor and every forwarded mode and limit:

```powershell
python tools\run_action_candidates_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidates_probe.exe `
  --output verification\action-candidates.json
```

The action-expand-candidates suite isolates `0x0043652E`. It patches the
indexed unit coordinate pair in the original process, replaces `0x00435D06`
with a callback, and compares ten complete call snapshots, including masked
unit indices, little-endian positions, modes, limits and returned cursors:

```powershell
python tools\run_action_expand_candidates_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_expand_candidates_probe.exe `
  --output verification\action-expand-candidates.json
```

The candidate-expansion suite isolates `0x00435D06` by replacing its neighbor,
occupant, group and direction callbacks. Twelve snapshots compare every callback
argument and the full 64-byte output across all shape selectors, filters,
limits, wrapping paths and the shape-6 perimeter:

```powershell
python tools\run_candidate_expansion_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\candidate_expansion_probe.exe `
  --output verification\candidate-expansion.json
```

The neighbor-coordinate suite isolates `0x004359F5` with ten snapshots. It
checks pointer identity across repeated calls, 32-bit argument masking, byte
wrapping, zero and saturated map dimensions, all cardinal and diagonal vectors,
and the original table's unbounded low-byte indexing. The reconstruction keeps
the recovered 256-entry low-byte slice from the native `.data` image because
the shipped function masks the direction but does not range-check it. The one-
shot startup path is implemented through the recovered heap-vector registration
dependency; the suspended-process probe marks initialization complete so it can
test the coordinate transformation before CRT startup:

```powershell
python tools\run_neighbor_coordinates_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\neighbor_coordinates_probe.exe `
  --output verification\neighbor-coordinates.json
```

The suite passes with output SHA-256
`d007b3df5d71f67e6e79f7e90eb53a802028c0e2d47e34f7c7624684d28e741e`.

The direction-candidate suite isolates `0x00435BF2` with twelve snapshots. It
replaces bounds, occupant and allegiance dependencies while exercising the real
`0x00418CD0` coordinate-pair constructor. The vectors cover enemy, ally and
unfiltered selection, empty tiles, out-of-bounds coordinates, input and filter
low-byte masking, output cursor behavior and the exact dependency-call order:

```powershell
python tools\run_direction_candidate_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\direction_candidate_probe.exe `
  --output verification\direction-candidate.json
```

The suite passes with output SHA-256
`6cfd3c58a082fc1637d3528d4a58d8fbfdea0acf9e386f312cf01b67c07a75b2`.

The action-record suite isolates seven functions with 60 native snapshots. It
verifies the selected `0x48`-byte record address, the complete `0x73` record
scan order, inclusive boundaries and assembly-proven EAX high bits. It also
checks condition and branch classification, triplet/effect lookup, the complete
action-score dependency call order, 8-bit score wraparound, and both signed
saturating score limits with exact thiscall stack cleanup:

```powershell
python tools\run_action_records_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_records_probe.exe `
  --output verification\action-records.json
```

The suite passes with output SHA-256
`71c7cb9437a21b4878ec0f39f701bd1d53acc98eef061d47a33d0c8c4fdf63e1`.

The action-stat suite isolates ten functions with 31 native snapshots. It
replaces the shared record scorer, verifies class-specific record fields and
limits, selects canonical action records through the unit index, applies every
quality band and checks the final 400 clamp:

```powershell
python tools\run_action_stats_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_stats_probe.exe `
  --output verification\action-stats.json
```

The suite passes with output SHA-256
`f66c97de3f57b1b8a857277474f48855c4e0726751dfaeeccd0422b7226fef83`.

The action-priority suite isolates `0x0043B73F` with 39 native snapshots. It
replaces all eleven dependency calls and compares their ordered trace as well as
the result. Coverage includes swapped source/target resolution, all strength
bands and markers, every action multiplier group, target-allegiance and global
action-index paths, actions `0x2E` and `0x2F`, and the class-0C action-14 bonus:

```powershell
python tools\run_action_scores_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_scores_probe.exe `
  --output verification\action-scores.json
```

The suite passes with output SHA-256
`d9aa5f328d83df5ec4428fc26b1a5efc984caeaf756b6455cbceaa8f5a6ae0e2`.

The action-priority suite isolates `0x0043BFAA` with 32 native snapshots. It
replaces fifteen dependencies and compares the complete ordered call trace,
both random branches, marker side identity and the final action-point cap:

```powershell
python tools\run_action_priority_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_priority_probe.exe `
  --output verification\action-priority.json
```

The suite passes with output SHA-256
`4654459eea96b9898c45e72fe5b3047cbc12f92a4cd44f98fc923912f8d32d28`.

The action-search suite isolates `0x0045AFCA` with 20 native snapshots. It
replaces action lookup, unit configuration and value access, position,
neighbor, occupant, reciprocal-reachability and target-matching dependencies,
then compares both the result and the complete ordered call trace. Coverage
includes the global gate, low and `0x200+` selector paths, missing units,
configuration and zero-value rejection, direct matching, one-way and reciprocal
reachability failure, a later adjacent candidate, all eight direction visits,
early-exit behavior and forwarding through the `0x400..0x402` selector family:

```powershell
python tools\run_action_search_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_search_probe.exe `
  --output verification\action-search.json
```

The suite passes with output SHA-256
`58d7b597131433c2953fde1beb3c98a9b3f95c250700a18c486bca1278e534bb`.

The action-candidate-bonus suite isolates `0x00438D96` with 25 native
snapshots. It replaces eligibility, candidate action lookup, combat score,
capacity, action limit and four unit-byte dependencies, then compares the
result and every ordered callback. Coverage includes the empty `0xFF` list,
all six mode jump-table entries, ineligible candidates, source-target matching,
score/capacity and density bands, multiple candidates, negative input and
32-bit signed overflow flooring to zero:

```powershell
python tools\run_action_candidate_bonus_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_bonus_probe.exe `
  --output verification\native-action-candidate-bonus.json
```

The suite passes with output SHA-256
`d5a4a7155701e86d48211379df1cf3977c108f0aea468992f9fedbba93dedc94`.

The action-candidate-selection suite isolates `0x004395AE` with 63 native
snapshots. It replaces the candidate seed, eligibility, priority, unit/action
statistics, search, class, marker, bonus and random dependencies, then compares
the selected score and the complete ordered call trace. Coverage includes the
outer gates, candidate expansion modes, every action dispatch group, both
density outcomes, ordered dependency side effects and bonus modes zero, one and
five:

```powershell
python tools\run_action_candidate_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_selection_probe.exe `
  --output verification\native-action-candidate-selection.json
```

The suite passes with output SHA-256
`481b466a579041df2a38cf7c59e20f66cb38575b48745b7d7ca9d5280c3d1fdf`.

The action-candidate-dispatch suite isolates `0x00435B3E` with ten native
snapshots. It replaces direct tile occupancy and directional expansion, then
compares the returned buffer offset, complete output bytes and ordered call
trace. Coverage includes empty and occupied direct tiles, ignored high mode
bits, forwarded mode-one limits, both expansion flags and the unconditional
fallback mode:

```powershell
python tools\run_action_candidate_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_dispatch_probe.exe `
  --output verification\native-action-candidate-dispatch.json
```

The suite passes with output SHA-256
`55ff7c7678114e1d4d95431a7065f1ab17e063d26faf6455c9fbb14143752fe1`.

The action-candidate-aggregate suite isolates `0x004391DC` with ten native
snapshots. It replaces action-state classification, branch and group lookup,
candidate construction, tile lookup, candidate scoring and range expansion,
then writes both native action lists and compares the returned score byte, the
selected candidate and action globals, and the complete ordered trace. Coverage
includes group-two rejection, direct cumulative and preferred scores, 32-bit
overflow to a non-preferred value, fallback clamping of high and negative
results, exact preferred rewards and later-action replacement:

```powershell
python tools\run_action_candidate_aggregate_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_aggregate_probe.exe `
  --output verification\native-action-candidate-aggregate.json
```

The suite passes with output SHA-256
`1486dd34c8f66751815d6c9dabf379a5eb544f3b8ff0be25e3ad27b333148c65`.

The action-tile-bonus suite isolates `0x0043A4BF` with eight native snapshots.
It replaces the map-code lookup and chance-stat accessor, then compares the
returned 32-bit score and every ordered dependency call. Coverage includes the
exact `0x12`/`0x16` range boundaries, values immediately below and above the
range, the strict ten threshold, a duplicated second read, a differing second
read and the `0xFF` chance maximum:

```powershell
python tools\run_action_tile_bonus_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_tile_bonus_probe.exe `
  --output verification\native-action-tile-bonus.json
```

The suite passes with output SHA-256
`42b4f1adb933a0323353296edea2abf06824805ab851ca25f00c292eb014829a`.

The action-record-variant suite isolates `0x0041DF70` and `0x0043F8BE` with
seven native snapshots. It replaces the action-record byte accessor, marker
presence and value queries, and class-table byte accessor, then compares the
returned byte and complete ordered trace. Coverage includes record indices zero
and `0x73`, marker zero and nonzero values, marker precedence, absent-marker
fallback and class selectors zero, five and `0xFF`. The native trace confirms
that `0x0043F8BE` returns its selected byte in `AL` despite the decompiler's
`void` type:

```powershell
python tools\run_action_record_variant_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_record_variant_probe.exe `
  --output verification\native-action-record-variant.json
```

The suite passes with output SHA-256
`ea84e178646ac7e50296edd7fdf2f3323bac249b31514923a476a01b8ebabe09`.

The action-tile-walk suite isolates `0x00437A04`, `0x00437BFA`, `0x00437C7A`
and `0x00437CE9` with thirteen native snapshots. It replaces the map-container,
occupant, unit-relation and neighbor dependencies, then compares the complete
range, visibility and blocked maps, the candidate cursor and the ordered call
trace. Coverage includes coordinate bounds, hidden and blocked paths, all four
direct directions, all four diagonal directions, the complete y-major map
sweep, zero-size maps and the native low-byte argument and return semantics:

```powershell
python tools\run_action_tile_walk_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_tile_walk_test.exe `
  --output verification\native-action-tile-walk.json
```

The suite passes with output SHA-256
`49f9a0dc6273e55be821d713d5df3432dce6853aa97ac5d9c91fca61a8c03e08`.

The action-range-expansion suite isolates `0x00436586` with 21 native
snapshots. It replaces the four lower tile/neighbor/sweep routines and compares
the returned candidate byte, every ordered shape callback and the complete
secondary candidate list. Coverage includes all sixteen jump-table entries,
center-before-shape order, the ignored mode high bit, the invalid `0xFF` mode,
blocked returns, list reset, candidate hit and the non-intuitive candidate miss
that returns the last examined candidate rather than the sentinel:

```powershell
python tools\run_action_range_expansion_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_range_expansion_test.exe `
  --output verification\native-action-range-expansion.json
```

The suite passes with output SHA-256
`220376e197352ac69b360226e7b56a33ed28698c0cb290de5a746d7d7d1b9baf`.

The action-neighbor-relation suite isolates `0x00437D59` with seven native
snapshots. It replaces action-index selection, marker lookup, neighbor stepping,
the coordinate-pair copy, occupant lookup and group classification, then
compares the return value and every ordered dependency call. Coverage includes
the marker short circuit, empty and sentinel coordinates, first and second
opposite-group hits, reversed group values, all same-group neighbors and a
32-bit action-index value above the low-byte range:

```powershell
python tools\run_action_neighbor_relation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_neighbor_relation_test.exe `
  --output verification\native-action-neighbor-relation.json
```

The suite passes with output SHA-256
`19ed5f14ac17f23c3b5bc47ac846d852e9085472b2a4f6d7f3ed67d056b13192`.

The action-path-search suite isolates `0x00437E2E` with eight native snapshots.
It replaces the map storage, mask and group gates, path buffer, occupant lookup,
coordinate copy and comparison, four-way neighbors, adjacent-opponent gate,
action code, action cost and failed-search area adjustment. The comparison
covers the complete ordered trace, returned path byte and sixteen-byte path
buffer. Cases include direct arrival, the native reverse-looking target/start
argument order, adjacent-enemy rejection, strict budget rejection, equal-cost
first-direction stability, two-step reversal, no route, disabled finalization
and starting at the destination. The no-route cases intentionally preserve the
original extra path-count increment and previous buffer-byte rotation:

```powershell
python tools\run_action_path_search_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_path_search_test.exe `
  --output verification\native-action-path-search.json
```

The suite passes with output SHA-256
`c7f8f76fd5b74719a588847044beddb5d819186076c22d637e4f3ad25b2ea2e8`.

The nearest-action-candidate suite isolates `0x0043F040` with eight native
snapshots. It replaces output and scratch initialization, cardinal neighbor
coordinates, coordinate copying, occupant and action-code lookup, class-row
byte selection and the map dimensions. Coverage includes the target tile, an
action-class rejection, first-ring selection, all four expanding chains,
full-map fallback, stable row-major distance ties, no candidate and an invalid
target. Every row compares the return pointer, output coordinate and exact
ordered call trace:

```powershell
python tools\run_action_candidate_lookup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_lookup_test.exe `
  --output verification\native-action-candidate-lookup.json
```

This suite passes with output SHA-256
`4cb9a9e6efb48c9bbfca69dd9614a6960d3eb11ed63313d67684e2b7b0747106`.

The fixed-exit-registration suite isolates thirty-nine native wrappers with seventy-eight
snapshots. Every wrapper forwards one fixed callback address to
`0x00481100` and preserves its result. The suite replaces the registration
entry, exercises both a patterned nonzero result and zero, and compares the
callback address, returned value and exact call trace:

```powershell
python tools\run_fixed_exit_registrations_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\fixed_exit_registrations_test.exe `
  --output verification\native-fixed-exit-registrations.json
```

This suite passes with output SHA-256
`8b972607ed279829bbb4d6072c7122f42e1c261df701db41e953cefeb8bb62d9`.

The static-lifecycle-sequence suite isolates thirteen native entry points with
thirteen snapshots. It replaces both layers of each entry with address-recording
stubs and compares the exact ordered pair of initialization and cleanup
registration calls:

```powershell
python tools\run_static_lifecycle_sequences_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\static_lifecycle_sequences_test.exe `
  --output verification\native-static-lifecycle-sequences.json
```

This suite passes with output SHA-256
`73ac70cdc6afca14aecb1bdb6131293b0d1282d1011d56dced784b980e6a396e`.

The object-table lifecycle suite isolates the six `0x0042B0AF` through
`0x0042B2A1` initialization/cleanup groups with eighteen native snapshots. It
seeds the complete `0xF618`-byte global object region identically in both
processes, hooks all five range constructor/destructor callbacks, and replaces
the exit-registration vector. Every row compares the full-region FNV-1a hash
before and after execution plus the exact callback address and object offset
sequence. Coverage includes all `0x200`, `0x68`, `0x44`, `0x35`, `0x1B`, and
`0x3A` records, reverse destruction, the nested `0x0042B4D0` to `0x0042B510`
call, identity constructors that preserve every byte, and the six fixed exit
registration addresses:

```powershell
python tools\run_object_table_lifecycles_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\object_table_lifecycles_probe.exe `
  --output verification\native-object-table-lifecycles.json
```

This suite passes with output SHA-256
`8ae76411b55c0baedb61c75c337e1db585d4aa84eb8c955107750968753b50c0`.

The action-area-fill suite isolates `0x00438178` with nine native snapshots. It
replaces the tile code and occupant lookups, block buffer, map width, unit
record and chance access, unit-coordinate accessor, coordinate comparison,
action-class lookup and cardinal neighbor helper, while allowing the native
function to recurse into itself. Coverage includes the amount-eight short
circuit, zero and nonzero cells, another occupant versus the acting unit, the
`0xFF` chance rejection, classes `0x0F` and `0x10`, class `0x14` recursion,
empty-cell creation and the amount-ten/one recursion split. Each snapshot
compares the complete 256-byte block map and every ordered dependency call:

```powershell
python tools\run_action_area_fill_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_area_fill_test.exe `
  --output verification\native-action-area-fill.json
```

The suite passes with output SHA-256
`f6504100dad7162b159f29d9408e81fd9cdd1b7735cce55b3bb46a3e60d43a20`.

The action-cost suite isolates `0x0043F7CF` with eight native snapshots. It
replaces unit-class selection, class-row byte lookup and action-record marker
query, then compares the low-byte result and every ordered dependency call.
Coverage includes class zero, class `0x1A`, the `0x1B` rejection boundary,
an action index above 8 bits, the `0xFF` unavailable cost with and without the
marker, the marker-one replacement, and a class value whose high bits are
discarded by native `AL` storage:

```powershell
python tools\run_action_cost_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_cost_test.exe `
  --output verification\native-action-cost.json
```

The suite passes with output SHA-256
`1d422a5c3d5663dd37bd09495f1dbd838470484761d53fe8764977093f4c52c2`.

The action-record-state suite isolates `0x00407818`, `0x0043F917`,
`0x0043F935` and `0x0043F98E` with 21 native snapshots. It replaces the action
class byte, marker presence and value, state read and state store dependencies,
then attaches to `0x00407818` to prove that `0x0043F917` invokes it even though
the result is discarded. Every row compares the return byte, resulting state,
the complete 64-byte object and the exact ordered dependency trace. Coverage
includes special classes `0x10`, `0x11` and `0x2B`, marker fallback values,
state values zero, one, `0xFE` and `0xFF`, all six direction-state selectors,
both enabled-flag paths, negative truth values and indexes above five:

```powershell
python tools\run_action_record_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_record_state_test.exe `
  --output verification\native-action-record-state.json
```

The suite passes with output SHA-256
`bd4c303522c18f4b7325060a955d8a56f98d5d6615c088dd11440a50e4280683`.

The action-record-operations suite isolates `0x0040727B`, `0x0043F6CD`,
`0x0043F70E` and `0x0043F74F` with 18 native snapshots. It replaces the
class-table byte, record score, both score-limit selectors, saturating arithmetic
and state-mask dependencies, then attaches to
`0x0040727B` to prove that `0x0043F74F` invokes it directly. Every row compares
the return value, complete 64-byte object and exact ordered dependency trace.
Coverage includes score clamps, both score-cap selectors in both comparison directions, mask
short-circuiting, and state bytes zero through four and `0xFF`:

```powershell
python tools\run_action_record_operations_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_record_operations_test.exe `
  --output verification\native-action-record-operations.json
```

The suite passes with output SHA-256
`823b4a6d967313c59db729521c7a153fdc451847d8648229c19298b980d295d4`.

The image-context-wrapper suite isolates the six cleanup entry points
`0x0040B5B3`, `0x0040B5FF`, `0x0040B64B`, `0x0040B697`, `0x0040B6E3` and
`0x0040B72F`. It replaces the palette and image-list cleanup callees, verifies
the fixed ECX holder address for each wrapper, the exact single call and the
return-value propagation across seven snapshots:

```powershell
python tools\run_image_context_wrappers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\image_context_wrappers_test.exe `
  --output verification\native-image-context-wrappers.json
```

The suite passes with output SHA-256
`e0f02800d793c3b48507f6699368875613ee093e4a1870d208b38ef790dc3f00`.

The native-forwarder suite isolates `0x0047462C`, `0x004351C0`,
`0x004430E0`, `0x00406760`, `0x00473010` and `0x004730B0` with seventeen
native snapshots. It replaces the CD-audio query, tile action and range
classifiers, non-digit copy operation and base object initializer. Coverage
includes patterned and zero audio results, four action/range combinations, the
record selector at indexes zero, one, `0x1FF`, `0x200`, `0xFFFFFFFF` and one
unbounded max-index wrap, plus both constructor vtables. Every row compares the
effective return value, exact ordered dependency trace, selected record address,
constructor self argument, installed vtable and preserved object tail:

```powershell
python tools\run_native_forwarders_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_forwarders_test.exe `
  --output verification\native-forwarders.json
```

The suite passes with output SHA-256
`8113c35783a6f8481bb0cb66789a1206d78200295afa6e762a9fa381a4889496`.

The cursor-lifecycle suite isolates `0x00425FA8`, `0x00425BAF`,
`0x00425BA0` and `0x0041EFAF` with six native snapshots. It captures the
`DestroyCursor` import and the ECX holder observed by `0x00425FA8`, then
compares the complete 24-handle destruction order, the fixed or forwarded
holder, and the effective return value. Cases cover patterned and zero handles,
different Win32 return values, both fixed surface holders and high-bit handle
arithmetic. The differential also confirms that the loop leaves EAX equal to
`0x18` rather than propagating the final `DestroyCursor` result:

```powershell
python tools\run_cursor_lifecycle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\cursor_lifecycle_test.exe `
  --output verification\native-cursor-lifecycle.json
```

The suite passes with output SHA-256
`bf726bd10d1dbff64f03da1ca5e291b3651a37fec23fc7ddc6007a6868a11b3a`.

The start-dialog-flow suite isolates `0x0041BF67` with seven native snapshots.
It boots the shipped image through `0x00483BC0`, replaces `DialogBoxParamA`, and
patches each dependency call site in place so the original function's control
flow, stack cleanup and global-state reads remain live. WINMM and KOEICDA
imports are muted for the duration. Cases cover the immediate `0xFFFF` exit,
successful and failed selection checks after option zero, options one and two,
an unmapped option followed by option zero, and a high-bit option followed by
option zero. Every row compares the effective return, exact ordered call trace,
dialog count, status byte, selected option, end marker, container result, clear
buffer and dialog argument validity:

```powershell
python tools\run_dialog_flow_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_flow_probe.exe `
  --output verification\native-dialog-flow.json
```

The suite passes with output SHA-256
`01f6f0cdfe667ff03f7858b1eb192c1890e35a48e5dcec1d815b23ca5bf91103`.

The game-session-dialog suite isolates `0x0045E6B3` with five native snapshots.
It boots the shipped image through `0x00483BC0`, replaces `MessageBoxA` and
`DialogBoxParamA`, and patches every dependency call site in place so the
original function retains its exception frame, stack cleanup, global stores and
loop control. WINMM and KOEICDA imports are muted. Cases cover successful
allocation with all 15 selectors, `0xFF` for every selector, alternating valid
and invalid selectors, allocation failure, zero active units and signed-limit
high bits. Every row compares the return table, all 31 words, the overlapping
secondary word, object-slot result, exact ordered call trace, dialog and
message arguments, initialization arguments and destruction flag:

```powershell
python tools\run_dialog_session_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_session_probe.exe `
  --output verification\native-dialog-session.json
```

The suite passes with output SHA-256
`41dbc93c3c639e4b6911fb078d5f61b826648830edbe90104d32a6e5547bc577`.

The game-session-constructor suite isolates `0x0045BE6D`, `0x004613F3`,
`0x0045C01B` and `0x0045F680`, plus the session-ordering chain, rank mapper,
active-mode refresh wrapper and session-initialization dependencies, with
one hundred thirteen native snapshots. It boots the shipped image through `0x00483BC0`, patches
every constructor dependency call site in place, and mutes WINMM and KOEICDA.
The six constructor rows compare its returned object, exact initialization and
allocation order, all four holder addresses, buffer sizes, mode flags, failure
message addresses and the complete `0x300`-byte object with guard bytes. Cases
cover success and each individual or combined allocation failure. A separate
direct call compares the complete render-block buffer including untouched guard
bytes. Lifecycle rows compare the four-holder release order, both destruction
flag paths and their exact clear/free trace. Ordering rows compare ascending and
descending stable insertion sorts, the truncated byte arguments passed by the
native caller, every mode-to-comparator dispatch, global mode refresh for all
valid values and the invalid path, all six comparator results under masked high
argument bytes, and the complete post-call record buffers. Forty-one action-icon
rows compare remainder and fixed-index mappings from record byte `0x2B`, including
the 512-record boundary. Five owned-handle rows compare null, `CloseHandle`
failure and successful release through all forwarding layers, including the exact
closure argument trace and post-call handle state:

Twenty-five unit-action rows cover direct action mapping, 53-entry type-table
fallbacks, the `0x35` boundary and the low-12-bit action mask. Five palette-tint
rows compare every remapped byte and zero-pixel preservation. Five complete
session rows compare decode indices, ordered callbacks, 0x900-byte image copies,
the tinted drawable prefix, mode-dependent ordering, marker and limit fields,
and the complete 512-entry unit-word table. Session pointer slots are excluded
from the object hash because process-relative addresses are not observable
state.

```powershell
python tools\run_dialog_session_constructor_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_session_constructor_probe.exe `
  --output verification\native-dialog-session-constructor.json
```

The suite passes with output SHA-256
`7559e3dc5431c7ab52c04d2ed9f3e133f7edb7e721380cab270889129385bda7`.

The session-dialog-layout suite adds eight snapshots for `0x0045D350`,
`0x0045D37A`, `0x0045D3A2` and `0x0045D3CC`. It compares found and missing
session entries against the complete post-call object buffer and verifies the
native unsigned quotient/remainder mapping into the seven-column grid:

```powershell
python tools\run_trivial_calls_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --vectors tests\vectors\session_dialog_layout.tsv `
  --suite session-dialog-layout `
  --output verification\native-session-dialog-layout.json
```

This suite passes with output SHA-256
`7d6eac6ea5cdf4dbe67b670652ed964ae19d8064010a654f6c57145de5e1fd53`.

The session-dialog-UI suite isolates fifteen dialog and unit-drawing functions with 49
native snapshots. It replaces `GetDlgItem`, `EnableWindow`, `SendMessageA`,
`PtInRect`, `wsprintfA`, `SendDlgItemMessageA`, `SetCapture` and `GetCapture`
at their import thunks, plus `SetActiveWindow`, and replaces the transitive
hover refresh/notifier, selected-unit activation, draw begin/end, surface
selection and item/unit rendering targets with matching callbacks, so the
original control flow, object stores and calling conventions remain live.
Cases cover the exact two-thirds progress boundary, unsigned
`0xFFFFFFFF << 1` division, selection `0xFF`, enabled and null dialog
attachment paths, complete `WM_COMMAND` arguments, the commander-count label,
both hover regions, inclusive top-left and exclusive bottom-right coordinates,
negative coordinates, an empty rectangle, hover miss, capture ownership,
changed and unchanged cached regions and both capture-mismatch paths. Every row
compares the effective byte return, the complete post-call object buffer,
ordered dependency calls, dialog item identity, formatted bytes, rectangle
addresses, selected-unit masks and point coordinates. The process-relative unit
pointer slot is excluded from the post-call hash while every other object byte
remains compared. Empty and multi-entry render loops verify the complete ordered
begin/item/surface/end/status sequence. Direct unit-drawing vectors additionally
verify native surface selection, state configuration, grid coordinates,
indexed bitmap addresses, the `0x30` square dimensions and overlay ordering.
Session-entry vectors cover the invalid-item early return, graphics-buffer
capture initialization, normal and captured
shaded unit paths, all three selection palettes, drawable and item grid
coordinates, the native `Lv. %2d` format, non-digit unit-name extraction and
centering, the exact palette-blend arguments, the zeroed surface state and
secondary draw of the captured bitmap, and each ordered text-layout operation:

```powershell
python tools\run_session_dialog_ui_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\session_dialog_ui_probe.exe `
  --output verification\native-session-dialog-ui.json
```

This suite passes with output SHA-256
`ab292f2c6473e195c3d7c57d15f3d0801ace5df1f9f82008f3b721cd4c784f61`.

The indexed-palette-blend suite isolates `0x0042FD5A` with fourteen native
snapshots. Each row supplies deterministic `0x300`-byte palette and
`0x1000`-byte reverse-lookup tables, then compares the complete destination
buffer and both post-call tables. Cases cover the zero-blend mask mapping,
optional mask palettes, the `factor == 0 && blend == 0x10` full-copy path,
both brightness modes, zero-weight output, all-zero masks, low-nibble masks and
high-weight 32-bit wraparound. The high-weight vectors caught a native detail
that is easy to miss: the intermediate shifted result is narrowed to 8 bits
before the `> 15` clamp. Saturating the full 32-bit result produces different
palette indices and therefore different pixels. Run it with:

```powershell
python tools\run_palette_blend_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\palette_blend_probe.exe `
  --output verification\palette-blend.json
```

This suite passes with output SHA-256
`227506170ad4a950e342ae5381e7c43731fff78fe504e72837f026412433f1af`.

The reverse-palette suite verifies `0x0047FAD0`, `0x0042FB10` and
`0x0042FCC6` with fourteen native snapshots. It compares the returned byte and
the complete post-call `0x300` palette and `0x1000` reverse-lookup buffers. The
nearest-palette vectors cover each dominant channel, low and high values and
the native `10..245` boundaries; reverse-table vectors compare every generated
lookup byte for three deterministic palettes. The first implementation was
corrected by disassembly and native output: channel differences are absolute,
while the standalone `0x0047FAD0` helper is directionally saturated. Run it
with:

```powershell
python tools\run_palette_reverse_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\palette_reverse_probe.exe `
  --output verification\palette-reverse.json
```

This suite passes with output SHA-256
`e6c29fce5a50a371937e19fa4b30089b1b60aafad586f3cadbd8c1c41b0648e2`.

The palette-loading suite verifies `0x0041E050`, `0x0041E1F3` and
`0x0041E1E9` with twelve native snapshots. It
replaces the resource reset, open, decode and close dependencies with recording
callbacks while leaving the real reverse-table rebuild live. Cases cover the
`PMPALET.E5`, `SPALET.E5` and `LOGO_P.E5` paths, invalid mode, open failure,
close failure, the low-16-bit resource-index mask and success at the maximum
index. Two additional rows verify the mode-7 palette refresh and its forwarding
wrapper, including first entry `10`, count `0xEC` and source offset `0x1E`.
Snapshots compare every call and argument, palette and lookup hashes, and the
zero versus retained resource handle. The native trace corrected an
important cleanup detail: after decoding, the handle is closed before palette
narrowing and the stack destructor closes it again after the reverse-table
rebuild. Run it with:

```powershell
python tools\run_palette_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\palette_loading_probe.exe `
  --output verification\palette-loading.json
```

This suite passes with output SHA-256
`9c5109ef003d6a1eb494e984b9fd39709c1ee17d116dd9d2d88beb88c6859086`.

The render-frame counter suite verifies `0x0041E5DB` and `0x0041E5F6` with five
native snapshots. It replaces `0x0047EBA5` with a recording callback and covers
retain from zero, retain wraparound from `0xFF`, release from zero, release one
and release from `0xFF`. Each row compares the final byte lock counter and the
exact update adjustment trace. Run it with:

```powershell
python tools\run_render_frame_counter_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\render_frame_counter_probe.exe `
  --output verification\render-frame-counter.json
```

This suite passes with output SHA-256
`436820c7163b7046e3edbb2e2154c9415112d964762eb490e54501709a49a940`.

The timing-wait suite verifies `0x00403340`, `0x0042C45F`, `0x0042C479`,
`0x0042F7F0` and `0x0042C4E0` with nine native snapshots. The tick provider is
deterministic and each call advances by seventeen units; the message pump is a
recording callback. Cases cover direct and wrapped deadline assignment,
first-sample-after-deadline, a second sample exactly at the deadline, signed
comparison followed by a second sample that overshoots, ready and not-ready
predicates, and one zero-pump plus one two-pump wait loop. Every row compares
the unsigned result, deadline bytes, exact tick count and pump count. Run it
with:

```powershell
python tools\run_timing_wait_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\timing_wait_probe.exe `
  --output verification\timing-wait.json
```

This suite passes with output SHA-256
`9dd5b503e57392fce3a65ac00d6109f5bbfd010d4a64bf65fc0b2e44eaac4a4f`.

The palette-transition suite verifies `0x0041E222`, `0x0041E231`,
`0x0041E405` and `0x0041E5C2` with nine native snapshots. Device color depth,
the message pump, surface mode, palette animation, deadline assignment, wait,
and the two fixed-window boundaries are deterministic recording callbacks. The
fixed-window functions are separately verified by the window-transition suite
below. Cases cover direct and wrapped black output, both color
depths, all eleven descending fade steps, all ten ascending restore steps, the
final three-tick restore, negative nonzero fade arguments and release-before-
fade ordering. Every row compares the complete ordered event trace, source
palette CRC at each animation, and the unchanged loaded palette. Run it with:

```powershell
python tools\run_palette_transition_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\palette_transition_probe.exe `
  --output verification\palette-transition.json
```

This suite passes with output SHA-256
`3dae93fb16d46cf398857957607141a809c711b81e739cc93cf13a62a66a0b3e`.

The window-transition suite verifies `0x00462A32`, `0x00462BDE`, `0x00462B2C`,
`0x00462CF4`, `0x00462E1A`, `0x00462D7C`, `0x00462DC9`, `0x00462F79`,
`0x0046308D`, `0x00463111`, `0x00463183`, `0x004632B1`, `0x0046337D`,
`0x004633CF`, `0x0046341D`, `0x00463442`, `0x0046359E`, `0x00472403`,
`0x00475D21`, `0x00475E67`, `0x00475EFA`, `0x00475F45`, `0x00475FC7` and
`0x00476063` with 80 native snapshots. Windows, device contexts,
rectangle updates,
image-list measurement and rendering, compatible-DC selection, `BitBlt`,
painting and heap allocation, surface capture/configuration and the bitmap
boundaries are deterministic callbacks while all twenty-four reconstructed control
functions execute normally. Cases cover image-list geometry and 32-bit size
wraparound, missing lists, visible and invisible invalidation gates, direct and
three-operation blend rendering, paint and virtual-message branches, and the
combined call order, all thirteen toolbar arguments in both creation outcomes,
the existing-window short circuit and conditional attachment, toolbar paint,
disabled-icon DrawStateA, redraw invalidation, both background erase outcomes,
message forwarding, client capture and allocation failure, zero dimensions,
missing bitmap handles, visibility-message acceptance and denial,
plus the complete resize and teardown order. Activation and release cases also
exercise the real begin/end functions. Existing coverage retains invisible and
visible first activation, locked and wrapping activation counts, exact-zero
deactivation, negative count clamping, first surface initialization with the
complete GDI call order, locked and invalid acquisitions, exact-zero surface
rebuilding and all
five-method release/flush orderings. Every row compares the complete ordered
call trace and full post-call object CRC. The adjacent image renderer
`0x00472403` additionally checks enabled and disabled branches, right-edge and
mirrored-left placement, low-byte flag masking with high-bit input, and the
native disabled-path width/height quirk while preserving icon destruction. Run
it with:

```powershell
python tools\run_window_transition_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_transition_probe.exe `
  --output verification\window-transition.json
```

Eight added constructor cases compare exact child creation, title and class
addresses, styles, wrapped `+2` text dimensions, failed creation, companion
parenting and activation, bitmap dimensions, both plus-`0x0C` surface paths,
toolbar reuse, all child offsets and measured geometry, and the title-only
`+0x38` store. This suite passes with output SHA-256
`9978741863bd0f0b1eb54e11473b61324279f6787600dd502c355d754cc681cd`.

The window-runtime suite verifies `0x00476029`, `0x00476176`, `0x004761D9`,
`0x00476203`, `0x0047645E`, `0x004764B8`, `0x00476894`, `0x00476930`,
`0x00476E53` and `0x00476E88` with 20 native snapshots. It covers both
action-module offsets and aliases, invalid-window short-circuiting, the
complete lock/activate/unlock order, fixed title and session construction,
successful and failed publication, hide/destroy/reconstruct ordering,
message-five arguments, SW_SHOW restoration, menu reset, common-control and
session initialization success/failure, high-bit masking and unsigned
left-shift semantics for control messages, and forward initialization followed
by reverse destruction of the three fixed color objects. Run it with:

```powershell
python tools\run_window_runtime_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_runtime_probe.exe `
  --output verification\window-runtime.json
```

This suite passes with output SHA-256
`415802ee57c51af26eea121e97f35484bada4dee9be36cf6a79beade9b7ee465`.

The action-detail-hover suite verifies `0x0040BEF7`, `0x0047733C`,
`0x00477442`, `0x0047748B` and `0x0047753D` with 17 native snapshots. It covers
all three detail rows, direct child and unrelated cursor windows, every
rectangle lookup, no-hit results, capture start, row transitions, redraw
ordering, capture release versus retain, unchanged-row short-circuiting, the
native dead comparison produced by masking to 16 bits and then comparing with
32-bit `0xFFFFFFFF`, stack text-window construction/open/destruction, the global
action-selection table lookup and row-dialog byte arguments. Run it with:

```powershell
python tools\run_action_detail_hover_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_detail_hover_probe.exe `
  --output verification\action-detail-hover.json
```

This suite passes with output SHA-256
`a6a189953c265d40d230d64757c2b5d37294492903882d488ea799fb8aec0862`.

The window-dialog-content suite verifies `0x00471FDE`, `0x00472000` and
`0x00472281` with 13 native snapshots. It covers the default-color forwarding
wrapper and its rejected item type in addition to the type gate, handled and
fallback backgrounds, the `0x1305`/`0x130A`/`0x1302` message order, text and
image rectangles, predicate and alternate highlight colors, enabled and
disabled images, signed and wrapping text metrics, both header-column records,
the global header text, valid and invalid child windows, dialog-unit insets and
`SetWindowPos` argument order. Every row compares the return value and complete
ordered dependency trace. Run it with:

```powershell
python tools\run_window_dialog_content_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_dialog_content_probe.exe `
  --output verification\window-dialog-content.json
```

This suite passes with output SHA-256
`830f762d79c1cb5ac8ba27bedbbe1ba355f5b13585be8fb11c1de9d585e62b8d`.

The window-paint-forwarder suite verifies `0x0047109E` and `0x0047128B` with
four native snapshots. It compares the requested system color `0x0F`, complete
argument forwarding and ordering for both the background and border paths,
signed rectangle values, valid and null rectangle/point arguments, exact
device-context and window values, and the discarded dependency results. The
underlying renderers `0x004710C8` and `0x004712B1` are deterministic dependency
boundaries here and remain independently tracked for their own reconstruction.
Run it with:

```powershell
python tools\run_window_paint_forwarders_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_paint_forwarders_probe.exe `
  --output verification\window-paint-forwarders.json
```

This suite passes with output SHA-256
`e8caa704488c5bdc03232b0c18c9578c15728abb935ce30c7c422fc9a5f9f779`.

The window-paint-runtime suite verifies `0x004710C8` and `0x004712B1` with
seven native snapshots. It covers palette forwarding, two-level child-window
ancestry walking, client-to-screen-to-client origin conversion, null and
explicit rectangles and points, one-time initialization of both resources and
their complete exit-registration order, system-color versus custom-color
resource selection, the solid-brush fallback, signed geometry and return values,
and the border path's conditional zero-size clip region. Internal renderer and
palette dependencies remain deterministic boundaries for independent
reconstruction. Run it with:

```powershell
python tools\run_window_paint_runtime_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_paint_runtime_probe.exe `
  --output verification\window-paint-runtime.json
```

This suite passes with output SHA-256
`ed72d0ceeba9ae5b559a1bca3812578dfe07a11836f5c6a811567da89ffee1e6`.

The window-message-dispatch suite verifies `0x00470686` with seven native
snapshots. It covers the exclusive notification path, both mouse branch values,
other mouse messages, commands, ordinary messages and zero-valued callbacks.
Every row compares the callback order and arguments. The mouse path also
preserves the original partial-register operation: its first argument takes the
low word from `lparam` while retaining the high word of the receiver pointer.
Run it with:

```powershell
python tools\run_window_message_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_message_dispatch_probe.exe `
  --output verification\window-message-dispatch.json
```

This suite passes with output SHA-256
`4a97a6efa9047df1a81c76b8f47b28c35eb8a7421f7fe2dd1f395d225d00a699`.

The tiled window-paint suite verifies `0x0040AD27` with six native snapshots.
It covers selector rejection, compatible-DC reuse and creation failure,
resource-preparation failure, existing-DC preservation, signed negative
rectangle origins, positive modulo-`0x30` source offsets, null and explicit
points, one- and two-dimensional tile traversal, bounded edge blits, exact
`SelectObject` and `BitBlt` arguments, the fixed `0x00CC0020` raster operation
and the native return value. Resource preparation remains a deterministic
thiscall boundary for its independently tracked reconstruction. Run it with:

```powershell
python tools\run_window_paint_tiled_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_paint_tiled_probe.exe `
  --output verification\window-paint-tiled.json
```

This suite passes with output SHA-256
`a420a38d5aab7568d75347152bceffc8a59f3850727b1b5dbbef346db96e15e1`.

The tile-resource suite verifies `0x0040A83B` with twelve native snapshots.
It covers all five cache-invalidation predicates, the exact selector-derived
lookup call, surface initialization and palette-shading failures, compatible
bitmap creation and reuse, 216-byte descriptor refresh, solid background fill,
the complete `0x30`-aligned render grid, nonpositive geometry, ignored
dependency return values and ordered surface cleanup. The deeper surface,
and image-list routines are deterministic boundaries with independent
verification records; palette construction is verified separately below. Run
it with:

```powershell
python tools\run_window_paint_tile_resource_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_paint_tile_resource_probe.exe `
  --output verification\window-paint-tile-resource.json
```

This suite passes with output SHA-256
`cec15d70460a07d9e1ddde28f2c2bc883ff8e00cd43438c84366df3f54f06f0d`.

The window-palette suite verifies `0x0040B3AC` and `0x0040B540` with ten native
snapshots. It checks existing-handle deletion, heap-retry save/restore,
`0x404`-byte allocation failure, the exact eight-bit red ramp, fixed palette
BGR conversion and four-bit shifts, `CreatePalette` failure, temporary-buffer
release, lazy palette creation, existing-handle reuse, `SelectPalette`
foreground flags including signed values, `RealizePalette`, call ordering and
the final holder and return values. Run it with:

```powershell
python tools\run_window_palette_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_palette_probe.exe `
  --output verification\window-palette.json
```

This suite passes with output SHA-256
`5f4b068e58006be32c1b0bce31e5082f860faf47636f66bf5713d125733832e9`.

The bitmap-surface suite verifies `0x004096A0`, `0x0040971D`, `0x0040979D`,
`0x0040995F`, `0x004099F5`, `0x00409B08`, `0x0040A51C`, `0x00409B6D`,
`0x0040A363`, `0x0040A4A2`, `0x0040A4F0`, `0x00409CAA`, `0x00409D6E`,
`0x00409EEC`, `0x00409F80`, `0x00409FE8`, `0x0040A095`, `0x0040A154`,
`0x0040A1C2`, `0x0040A28B`, `0x0040A58A`, `0x0040A79D`, `0x0040AA39` and
`0x004306AA`, `0x0043087A`, `0x00430948`, `0x00430A76`, `0x004303C0` and
`0x0043053E` with 152 native
snapshots. GDI calls and the deeper bitmap, materialization and heap boundaries
are deterministic recording callbacks while the target functions execute
normally. Cases cover supplied, created and failed display DCs; null header and
bit metadata; absent and present old bitmaps; raw `0x428`-byte DIB metadata and
palette construction; initialized-surface geometry rebuilding; padded source-row
copying; header, data and error-cleanup allocation failures; zero dimensions;
successful and failed DIB and bitmap
creation; matching and mismatching depth including a high nonzero 32-bit value
that must not compare equal to its low 16 bits; scratch release and clearing;
allocation success and failure; retry-flag round trips; reverse-row copying and
narrow row strides; zero and missing dimensions or bits; every selector and
positive-height branch; full, clear-marker and partial owner teardown with
ordered GDI cleanup; ImageList rendering with existing, refreshed and absent
bitmap/mask paths plus both initialization failures; and packed one-bit mask
generation with output CRCs, source/output strides, allocation failure,
preparation failure, zero width, zero height and non-eight-bit metadata. The
resource path additionally covers type-2 lookup with low-16-bit identifier
masking, find/load/lock failure order, null locked data, the four supported
bitmap formats, header-word fallback and exact palette-pointer advancement.
The palette-creation path covers halftone success/failure and null DC, missing
bits, explicit and default entry counts, heap-retry restoration, descriptor
allocation failure, BGRX color conversion, palette creation failure and
descriptor release.
The palette-selection path covers the signed display-depth threshold, existing
and missing palettes, halftone and bitmap palette creation success/failure,
background-realization flag zero, `RealizePalette` return propagation and the
null-DC temporary-display path. The stretch path covers missing metadata and
bits, positive, zero and negative destination dimensions, exact destination and
source dimension query order, palette creation failure continuing through
stretch setup, mode `3`, source origin zero, source geometry, bitmap metadata
and bits identity, usage zero and raster operation `0x00CC0020`.
The compatible-DC path covers bitmap repair success/failure, existing, zero and
failed compatible DC creation, bitmap selection, destination and source query
order, `StretchBlt` identity and dimensions, temporary-DC deletion and the same
fixed raster operation. The dispatcher path covers a missing header, exact
bitmap selection at zero and eight bits, DIB fallback at `24` bits, and the full
32-bit mismatch case `0x00010008` against an eight-bit header.
The `ImageList_DrawEx` path covers list creation failure, existing and repaired
bitmap/mask handles, simultaneous repair order, either repair failing, zero
destination extents, exact background and foreground color order, draw flags,
mask flags, and the early return that skips draw and destroy when either handle
remains null.
The resource-descriptor check compares all 72 cached three-byte entries against
runtime palette entries `0xAE` through `0xF5` and covers a complete match plus
first, middle and final-entry mismatches.
The palette-bitmap shader covers direct RGB and transparent-reference colour
sums, preserved zero pixels, mode-dependent transparent clearing, four-bit
channel clamping, native `MulDiv` rounding and the fixed 16x16x16 reverse
lookup. The surface palette shader covers exact `0x01000000` indexed-colour
decoding, direct RGB decoding, initialized high-depth palette scaling, a zero
base-colour fallback, low-depth dispatch when palette entry `0x12` is at least
`0x0F`, and the no-op low-highlight result.
The grayscale path covers zero-index preservation, byte-wrapped RGB component
summation, native division by three and reverse-palette lookup. The checkerboard
path covers matching x/y parity, row-major indexing, zero-source preservation
in fill mode and unconditional zeroing in clear mode.
The magnify/blend path covers transparent and occupied `1x1` inputs, full rows
and columns, multi-row holes, border holes, scattered and diagonal patterns, and
three complete `30x30` images compared across the native `0x4000`-byte output
slot. It verifies the 2x2 expansion layout, top/right/down edge fusion, the
down-right second blend, transparent-cell diagonal corner filling, reverse
palette lookup and unchanged source bitmap.
The common-tint path verifies saturated RGB addition before reverse lookup.
The exposure path covers component settings below eight, including the
zero-valued maximum subtraction, and settings above eight with component-wise
addition, four-bit saturation and the native `red, blue, green` parameter
ordering.
Every row compares the
ordered call trace, returned handle or materialization result and the complete
post-call surface CRC, with process-relative scratch pointers normalized to
presence. Run it with:

```powershell
python tools\run_bitmap_surface_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\bitmap_surface_probe.exe `
  --output verification\bitmap-surface.json
```

This suite passes with output SHA-256
`c78cd815a43e5d86b1c1e49749d42d97d0a79563451c93e9458b76ffce207abe`.

The status-record suite covers `0x0042896A`, `0x004289F8`, `0x00428A69`,
`0x00428B22`, `0x00428B87`, the record initializer `0x00428C1E` and its
template helper `0x0042A4B0`. Thirty-one
vectors compare the returned scalar or pointer class, all 8,192 native record
bytes, both 32-bit coordinate globals, the selected status word and the ordered
status-map redraw count. The cases distinguish active from inactive identifier
matches, record slots zero and 127, signed `0xFFFF`, missing records, both
sentinel return widths, all record-state bands, both optional field writes and
the exact nine-byte table address plus byte-1 copy. Initializer cases cover
ordinary identifiers, both selected-record branches for `0x1000`, the complete
`0x4001` subtype mask, boundary record slots, all nine parameter words and both
tested templates. Run it with:

```powershell
python tools/run_status_records_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_records_probe.exe `
  --output verification\status-records.json
```

This suite passes with output SHA-256
`c71b7526d1707ff877558d3a8e86b25cd97f8b4113b370dee1fed900251f6a65`.

The free-position suite verifies `0x00428DAB` with eleven vectors. Both the
native worker and C++ probe replace the PRNG and footprint validator with
ordered callbacks, then invoke the real selector and compare its X/Y outputs,
callback counts, errors and the complete 8,192-byte status-record region. Cases
cover the second draw, non-avoidance mode, unsigned mode narrowing, retries
after an invalid footprint, inactive-record filtering, occupied first and last
slots, independent X/Y mismatches, the legacy `0x7FFF` active mask and a match
on the second seeded record. Run it with:

```powershell
python tools\run_position_records_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\position_records_probe.exe `
  --output verification\position-records.json
```

This suite passes with output SHA-256
`57f8a3290664650d8cc510dc67f387f4fd72e99f41de4e168b3f4ff8f5071a0e`.

The status-record creation suite verifies `0x00426DB2`, `0x00428EB0`,
`0x00429017`, `0x0042909D` and `0x004290FB` with twenty-seven vectors. The
probe executes the real `0x426DB2` creation path inside the fallback function;
only the state-slot initializer, container lookup, palette restore, selection
finish, PRNG position selector, footprint validator and nested child calls are
replaced at their native boundaries. Every row compares the complete
8,192-byte record region, all 15 state bytes, all 15 age bytes, the exact
four-entry `0x38`-byte `0x49CF30` table, X/Y and selected words, return value,
returned record index and the ordered dependency-call trace. Run it with:

```powershell
python tools\run_status_record_creation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_record_creation_probe.exe `
  --output verification\native-status-record-creation.json
```

This suite passes with output SHA-256
`bc97861b8540cd04ac15de0857622bbe00ead7b7b664bf9fa4f363377bff8a00`.

The status-record resource suite executes the real `0x00426C6A` resource
initializer, `0x00426ABD` selection-finish routine and `0x00426AF3` active
selection check. Four map vectors cover
normal indices, the `0xFFFE` shifted-index boundary, 16-bit slot multiplication
and truncation of a shifted type word. The probe replaces only the reset,
container, resource-open, decode, close, destructor and row-copy boundaries.
Each row compares the complete ordered dependency trace, the `0x0048BAEC`
global, the return value and an FNV-1a hash of the complete 245,760-byte map
slot buffer. Three selection vectors additionally compare the returned native
record address for `0xFFFF`, a selected record and an index above the normal
record count. Four additional vectors cover active, inactive, unselected and
out-of-range selected words. Run it with:

```powershell
python tools\run_status_record_resource_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_record_resource_probe.exe `
  --output verification\native-status-record-resource.json
```

This suite passes with output SHA-256
`5e235bfc4dc559780d606f5fbf00844dbb7b2e6787ebcf08677ae37a8041cb6a`.

The action-identity table suite verifies `0x0047980D`. Both implementations
start from clean unit storage, seed configuration bytes, search the real unit
records and compare the complete 512-dword output table. Cases cover an empty
selection set, below-limit and complementary filtering, the exact `0x23`
boundary, non-kind-two rejection, mixed eligible records, insertion sorting and
unsigned ordering of a high-bit identity. Run the common suite with:

```powershell
python tools\run_trivial_calls_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --output verification\native-trivial-calls.json
```

The window-image constructor `0x00463322` is covered by the same common suite.
It initializes the native object and count, clears fields `+0x0C/+0x10`, installs
vtable `0x00486F10`, and returns the receiver. The suite passes all 2,488
snapshots with output SHA-256
`8c8009a9a98302aba4e85028bc05fc67ad1002af68a12066414f36aa1a3d8006`.

The action-list suite verifies `0x0047993A`, `0x00479728`, `0x00479795`,
`0x00479A01`, `0x00479954` and `0x004799B0`. It compares the selected
`0x004B7504` index, the first four `0x004B6CF0` table dwords and the ordered
events at the panel-visible, refresh, redraw, `ShowWindow`, surface-selection,
rebuild, unit lookup and rebuild-filter boundaries. Seventeen reachable vectors
cover hidden and visible refresh, invalid indices, found and fallback selection,
mode-zero lookup, hidden and invalid selections, empty/replacement/earlier
toggles, invalid units, single-action replacement and ensure-selected recovery.
The `select-absent` vector is an undefined synthetic state: native execution
performs the literal address calculation `0x004B6CF0 + 0xFFFF * 4`, reads
`0x004F6CEC` outside the `0xCE000`-byte image and raises an access violation.
The verification report records that fault explicitly rather than redirecting
the instruction or treating the invalid state as a successful panel refresh.
Run it with:

```powershell
python tools\run_action_list_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_list_probe.exe `
  --output verification\native-action-list.json
```

The suite passes 17 comparable snapshots plus one expected native access fault
with output SHA-256
`082e55e812f81d8ce570e7338dc7899e683be8ada5566b75f99aca10db011961`.

The action-list-selection suite verifies `0x0047ADE4`. Native execution replaces
the item-query, identity-selection, unit lookup, unit-status begin/load and
`SetActiveWindow` boundaries while preserving the original signed-index branch,
low-12-bit read, full-dword mode check and fixed global addresses. Five vectors
compare the ordered query, identity, status and activation calls together with
the selected index and action-table dwords. They cover a negative index, mode
off, a nonzero upper word at object offset `0x54`, low-bit truncation, zero
identity and the maximum positive index:

```powershell
python tools\run_action_list_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_list_probe.exe `
  --vectors tests\vectors\action_list_selection.tsv `
  --suite action-list-selection `
  --function 0x0047ADE4 `
  --output verification\native-action-list-selection.json
```

The suite passes all five snapshots with output SHA-256
`311db35d5a208d28ea6831103bf39083f1977afd3f2c7a38c7d0e4f3dd89b283`.

The window-control-helper suite verifies `0x0041B8AF`, `0x0041B8CF`,
`0x0041C290`, `0x0041C3C0`, `0x0041C430` and `0x0041C4B0`. Native execution
replaces only `SendMessageA`, `EndDialog` and the verified vtable-destructor
boundary, preserving each original call site, receiver offset and return
path. Thirteen vectors compare exact message arguments, the embedded object's
normalized `+0x0C` offset, the dialog result and the EAX return of the `0x1004`
notification that later layout code consumes:

```powershell
python tools\run_window_control_helpers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_control_helpers_probe.exe `
  --output verification\native-window-control-helpers.json
```

The suite passes all thirteen snapshots with output SHA-256
`30fddcf4dc57012b6e653855432a457416d42aafcc3a1021a2e52c7d46d2fd13`.

The action-status-text suite verifies `0x00478A0F`. It executes the real native
routine, replaces only the `SetWindowTextA` boundary, and compares the complete
GBK output byte-for-byte. Twelve vectors cover the disabled `0xFF` unit,
neutral and non-neutral stats, every status mask in native order, all masks
combined, low/high/normal stat values, the action-complete bit and a combined
case. Run it with:

```powershell
python tools\run_action_status_text_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_status_text_probe.exe `
  --output verification\native-action-status-text.json
```

The suite passes all 12 snapshots with output SHA-256
`25ce7fa582ac08ca21da2580967cbb7304a1b35231347b483ecf3d54dcd10f3c`.

The action-panel suite verifies `0x00478688`. The native worker executes the
real unit lookup and status-text routines while replacing only the Win32,
container, surface and five separately tracked nested-panel boundaries. Eleven
vectors compare the ordered control lookup, enable, text and visibility calls;
the action table slot used by control `0x404`; found and absent units; all four
team groups; the 53-entry native class table including index `0x34`; signed level formatting; the
action-image width flow; both container reads; surface configuration; and the
final identity-controlled `0x52B`/`0x432` branch. Run it with:

```powershell
python tools\run_action_panel_refresh_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_panel_refresh_probe.exe `
  --output verification\native-action-panel-refresh.json
```

The suite passes all 11 snapshots with output SHA-256
`2a4119b4e04e5834abfe07c6a46c176cbbbd4659993270d804c62039791a0c36`.

The action-equipment panel suite verifies `0x00478615`, `0x004658C0` and the
in-chain helper `0x00409580`. It executes both real native entry points and
replaces only `GetDlgItem`, `SendMessageA` and the list/layout/selection
boundaries. Nine vectors compare control `0x521` presence, the initialization
and notification branches, all 68 equipment slots, class-zero and high-class
lookups, zero/full levels, a selected-list terminator and the fixed post-filter
layout and row-zero selection order. Run it with:

```powershell
python tools\run_action_equipment_panel_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_equipment_panel_probe.exe `
  --output verification\native-action-equipment-panel.json
```

The suite passes all 9 snapshots with output SHA-256
`550141d179eda041cb445f16d82542bbf9657aac3361aa9dec199554bca00164`.

The action-summary suite verifies `0x00476987` and its redraw child
`0x00476A79`. Native execution supplies the real formatting routine, while
the unit lookup, action score, team-byte and Win32 boundaries are observed.
Nine vectors cover a missing `0x566` control, unknown units, all team decision
edges, summary-mode gating and the fixed five-control redraw sequence. The
native order is unit lookup, unit-record access, team read, score calculation,
value assignment, then redraw. Run it with:

```powershell
python tools\run_action_summary_panel_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_summary_panel_probe.exe `
  --output verification\native-action-summary-panel.json
```

The suite passes all 9 snapshots with output SHA-256
`e27ae578e79ee8f541412cd9d3a90faea36efb1d6fb750d51784da94ae17dcde`.

The action-terrain panel suite verifies `0x00477B62`. Native execution keeps
the real class strings, rating table, description lookup and action-image
arithmetic while replacing the Win32, equipment record, unit lookup, resource
and GDI boundaries. Twelve vectors compare the control `0x5A6` gate, all nine
equipment compatibility slots, five ordered ratings, movement and class byte
extrema, the 53-entry class-name table, fixed 200-byte class descriptions,
`UNIT_MOV.E5` and mode-three tinted branches, the `0x72/0x73` unit boundary,
`HITAREA.E5` decode, close/destroy separation, surface configuration, bitmap
centering and surface-zero restoration. Run it with:

```powershell
python tools\run_action_terrain_panel_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_terrain_panel_probe.exe `
  --output verification\native-action-terrain-panel.json
```

The suite passes all 12 snapshots with output SHA-256
`8032b42c5437ee3b70054f9e41205e99a32d718df6287fefe13a3aae5b51247b`.

The complete-action-layout suite verifies `0x00460863`. Native execution keeps
the real fixed source-window and control identities while replacing only the
Win32 boundaries and target rectangle. Eight vectors compare attach order,
client-rectangle lookup, signed 32-bit centering, two-pixel extents, origin
move and show command across normal, negative, odd, dimension-wrap and zero
cases. Run it with:

```powershell
python tools\run_complete_action_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\complete_action_layout_probe.exe `
  --output verification\native-complete-action-layout.json
```

The suite passes all 8 snapshots with output SHA-256
`6ea449eec53213079b5fcd5910147959e2df94bbd693ce968d8a140907f11b04`.

The action-panel-redraw suite verifies `0x0047963C`. Native execution replaces
only `GetDlgItem` and `RedrawWindow`, then records the exact control lookup and
invalidation sequence. Three snapshots cover normal, high-bit and null dialog
identities. Each invocation resolves controls `0x560`, `0x564` and `0x565` in
order and passes a null update rectangle, null region and `RDW_INVALIDATE`.
The three snapshots match with output SHA-256
`2d8e5c6aaa25ba043fb32b095de6a3e04e49bc8a7da7090e5f2f74e12115d5c1`.
Run it with:

```powershell
python tools\run_action_panel_redraw_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_panel_redraw_probe.exe `
  --output verification\native-action-panel-redraw.json
```

The direct-sound suite verifies ten functions from `0x0047463F` through
`0x00474A07`. Native execution replaces `sndPlaySoundA`, `GetCurrentDirectoryA`
and the six-tick wait entry, while all remaining WINMM and KOEI audio imports
stay muted. Thirty-three vectors compare the stopped-object reset, restart-mode
mapping, enable and idle gates, filename templates and boundary indices, mode
one, `0xFFFF`, loop, repeated and failure paths, active-flag stop, remembered
restart and selector dispatch. They also compare exact playback flags,
current-directory prefix and final object state. The snapshots match with output
SHA-256
`8f560e87382a32129d79adae832d0bb7b5413b431c87a98d600999dc7298369d`.
Run it with:

```powershell
python tools\run_direct_sound_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\direct_sound_probe.exe `
  --output verification\native-direct-sound.json
```

The unit-field lookup suite verifies `0x004796DC`. Native execution runs the
real table scan and its `0x0045F670` field reader with no imported-platform
replacement. Seven snapshots clear and seed the real `0x004B2C50` records to
cover a zero identity in an all-zero table, a missing nonzero identity, the
first record, the last permitted record `0x72`, duplicate identities resolving
to the first match, a high-bit identity and a nonmatch beside the maximum
record. Run it with:

```powershell
python tools\run_trivial_calls_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --vectors tests\vectors\unit_field_lookup_4796dc.tsv `
  --suite unit-field-lookup-4796dc `
  --output verification\native-unit-field-lookup-4796dc.json
```

The suite passes all 7 snapshots with output SHA-256
`7ddea584079052316b5388aae736702f60b849a9782cb1101d5bbd8a1cef1055`.

The action-dialog lifecycle suite verifies `0x00479B59`, `0x00479BBD`,
`0x00479BD9` and `0x00479BF1`. The worker replaces only `IsWindow`,
`CreateDialogParamA`, `ShowWindow`, the preparation boundary `0x004607FF`,
the independently verified session-close function `0x0047645E` and the
separately verified status
reset `0x00426C32`. Eight snapshots compare the exact call order and pointer
arguments for reused and newly created dialogs, creation failure, the guarded
prepare path, close order, all three hidden windows and menu reset dwords. Run
it with:

```powershell
python tools\run_action_dialog_lifecycle_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_dialog_lifecycle_probe.exe `
  --output verification\native-action-dialog-lifecycle.json
```

The suite passes all 8 snapshots with output SHA-256
`f206cfd041483a8afca1858406702da7b6f6fa2922be803fbe6cdb6d439ccb53`.

The native-object lifecycle suite verifies 15 functions from `0x004624CF` through
`0x004757F0`, including the two text-composite destructors at `0x0040E120` and
`0x004756A0`. Each vector runs in a fresh native process and replaces only the
dependencies of the function under test. Twenty-seven snapshots compare owned
pointer cleanup, linked-list head/tail/miss removal, window-procedure
unregistration, object-count and global-map teardown, optional heap deletion,
layout field `0x18` release, subobject/base order and the complete wrapper
chains. The added vectors also compare the `+0x0C` wrapper offset, `+0x1C` range
base, stride `0x34`, count `0x32` and fixed destructor `0x00475880`. Run it with:

```powershell
python tools\run_native_object_lifecycle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_object_lifecycle_probe.exe `
  --output verification\native-object-lifecycle.json
```

The suite passes all 27 snapshots with output SHA-256
`09e94514aabebd1573d200e3f701d6a2051e13f0e3deb960d061e4acc685ea7e`.

The window-tracker suite verifies `0x0046254D` and `0x0046280A` while rechecking
the already translated map/node initializers at `0x0040B8C0` and `0x004624A4`.
Its thirteen snapshots replace the native allocator and `SetWindowLongA`, then
compare the normalized linked-list pointers, all node fields, the global map,
allocation request sizes and ordered API calls. Coverage includes empty-map
creation, allocation failure, duplicate and missed keys, head and tail append,
new and existing global maps, saved window procedures and failed node creation.
The action-panel runtime and message paths now call the verified tracker
implementation instead of invoking `0x0046280A` through a placeholder address.
Run it with:

```powershell
python tools\run_window_tracker_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_tracker_probe.exe `
  --output verification\window-tracker.json
```

This suite passes with output SHA-256
`2a963e91437251666002701faa4f7ac859d4274ee08edfefdc095ccc7c00e827`.

The action-window exit suite verifies `0x004785D6` and `0x00478606`. Native
execution replaces the fixed initialization and exit-registration boundaries,
plus the restored `0x00475790` destructor entry, to compare call order and the
exact `0x004B6C78` object identity. Run it with:

```powershell
python tools\run_action_window_exit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_window_exit_probe.exe `
  --output verification\native-action-window-exit.json
```

The suite passes both snapshots with output SHA-256
`d8fa94297b1ee80193ad4288ff93de8d249d496623ceb15977db1b7e3a54fcea`.

The dialog-value synchronization suite verifies `0x00468E1A`, `0x00468E67` and
`0x0046A72E`. Native execution replaces only the six dialog, window-text and
capture imports under test, preserving each native function's original ABI.
Eight snapshots cover equal and unequal integers with both translation outcomes,
equal text, equal-length different text, different-length text, a matching
capture owner and a nonmatching owner. They also compare the `0x2C` increment
and its 32-bit wraparound. Run it with:

```powershell
python tools\run_dialog_value_sync_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_value_sync_probe.exe `
  --output verification\native-dialog-value-sync.json
```

The suite passes all eight snapshots with output SHA-256
`32c8c4a1a9a5508c4745c67b2b11ec497ae1cbc51cc141ac541bd95e7e8e10e2`.

The action-record count suite verifies `0x00467676`. Native execution replaces
its condition-band, configuration-clear and record-triple entries while running
the original loop, pointer arithmetic and comparison in the shipped binary.
Seven snapshots cover no configured records, every configured record matching,
sparse configuration, odd and first-128 masks, a wide selection that cannot
equal a record byte, and `0xFFFFFFFF` condition-address wraparound. The worker
normalizes only the documented low byte consumed by `0x004065F0`; the original
instruction leaves unrelated high register bits in that argument. Run it with:

```powershell
python tools\run_action_record_count_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_record_count_probe.exe `
  --output verification\native-action-record-count.json
```

The suite passes all seven snapshots with output SHA-256
`a8338082909f3dd61cf775ad24a001c268cfae0652d7988a189dc83adb2ae3cb`.

The bitmap-surface cleanup suite verifies `0x0040ACBC`, `0x0047126D` and
`0x0047127C`. Native execution replaces `DeleteDC`, `DeleteObject` and the
verified `0x0040B890` destructor boundary while preserving the original
conditional reads and call order. Six snapshots cover all four independent
presence combinations for the global device context and surface field `0x20`,
plus both fixed-surface wrappers. They compare exact delete arguments and the
fixed receiver identities `0x004B6598` and `0x004B6058`. Run it with:

```powershell
python tools\run_bitmap_surface_cleanup_wrappers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\bitmap_surface_cleanup_wrappers_probe.exe `
  --output verification\native-bitmap-surface-cleanup-wrappers.json
```

The suite passes all six snapshots with output SHA-256
`ddbceb5940036f32ae827bfb6aa0005c23a5f864125f02d06707c77c43f6c04d`.

The RichEdit message-helper suite verifies `0x00465392` and `0x00465453`.
The first helper records the fixed `0x004B69B0` receiver and sound zero passed
to the verified `0x004746AD` forced-sound entry. The second replaces only the
`SendMessageA` import while executing the native array read, choice switch,
message constants, signed return addition and caller cleanup in the shipped
binary. Five snapshots cover the fixed sound call, index seven, index `-1`,
choices zero through two, an unknown choice and signed message-return wrapping.
Run it with:

```powershell
python tools\run_rich_edit_message_helpers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\rich_edit_message_helpers_probe.exe `
  --output verification\native-rich-edit-message-helpers.json
```

The suite passes all five snapshots with output SHA-256
`ca35315623266b5c9ca47bcfb43b87aaad46d61d9813c9cfa13f0f9a62b40309`.

The native-object wrapper suite verifies sixteen lifecycle functions from
`0x004758E9` through `0x0047B350`. Constructor
snapshots compare the complete `0x40`-byte holder or `0x120`-byte composite
object and the global live-object count, including `0xFFFFFFFA + 6` wraparound.
Destructor snapshots replace only verified dependency boundaries while
preserving the original call order. They verify receivers at offsets `0x18` and
`0x10`, plus both composite teardown orders (`0xE0`, `0xB4`, `0x80`, `0x4C`,
`0x18` and `0x80`, `0x4C`, `0x18`) followed by the base subobject. Fixed-object
vectors compare the complete `0x120` bytes at `0x004B6A98` or `0xB4` bytes at
`0x004B6BC0`, plus the exact initialize-then-register order. The layout-wrapper
vectors compare the complete nested `0x00472B40` construction and the fixed
control-name return. Run it with:

```powershell
python tools\run_native_object_wrappers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_object_wrappers_probe.exe `
  --output verification\native-object-wrappers.json
```

The suite passes all sixteen snapshots with output SHA-256
`d783763e8950036c521948f203662b8b8e4afc74af7fe2652441fe34d3edf474`.

The action-lookup suite verifies `0x00463F9C` and `0x004768C0`. Native execution
replaces only `SendMessageA` for the first function while preserving its
thiscall receiver, request initialization and caller cleanup in the shipped
binary. The request starts with command 4, the supplied action index and a zero
third dword; the control writes a nine-dword response and the function returns
the final dword at offset `0x20`. The action-table function runs without
replacement and compares all 512 output words plus its return count. Its byte
`memset` receives `0xFFFF`, so every unwritten dword is the native
`0xFFFFFFFF`. Six snapshots cover signed action indices, response wrapping,
empty and edge selections, and selections crossing all six 32-bit input masks.
Run it with:

```powershell
python tools\run_native_action_lookup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_lookup_probe.exe `
  --output verification\native-action-lookup.json
```

The suite passes all six snapshots with output SHA-256
`5cc0e343de07d12cd63ebba6b28a26c09224aedc9f776d868088f38eaf2416ad`.

The action-layout suite verifies `0x00463CFB`, `0x00463D83`, `0x004640CD`,
`0x00479D12`, `0x0047AE51`, `0x00479C45`, `0x0047AF8A` and `0x0047AE9C`.
Native
execution replaces only the startup-heap allocate/free boundaries and
window message/client-rectangle/visibility imports while preserving the
original loops, virtual width calls, field writes, `MulDiv` operations and
caller cleanup. For the orchestration function, only its five verified
dependency boundaries are replaced, preserving its native branch, loop,
global-table reads and call order. The selector setter additionally replaces
the verified forced-sound boundary and captures its message before the full
layout refresh. The construction snapshot replaces only its two verified
base-construction and layout-assignment boundaries, preserving the native
vtable overwrite, mode-field writes, eleven-entry temporary array, assignment
call and final selected-slot clear. The dialog-entry snapshot replaces its
verified construction, dialog-opening and destruction boundaries, preserving
the native stack-object identity, constructor/open/destructor order and the
instance and parent arguments. The dialog-procedure snapshots replace only the
vtable, dialog-ending and selector-setting boundaries. They preserve the
`WM_INITDIALOG` global installation and forced `0x402` LPARAM, the virtual
dispatch short circuit, the low-word command mask, exact `EndDialog` arguments,
both selection commands, unknown-command behavior, and `WM_DESTROY` clearing
with and without a stored object. The twenty-seven snapshots cover empty, copied
and replacing arrays;
exact free and allocation arguments; preservation of adjacent object bytes;
all nine request dwords for action indices including `-1`, zero and a high-bit
value; equal, empty, single-item and redistributed panel widths; both table
modes; signed selected slots; and empty, two-, three- and four-item updates.
They also cover changed and unchanged selectors, the complete action-panel
construction sequence, its stack-lifetime dialog invocation and every branch
of the dialog procedure.
Run it with:

```powershell
python tools\run_native_action_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_layout_probe.exe `
  --output verification\native-action-layout.json
```

The suite passes all twenty-seven snapshots with output SHA-256
`e48b404c3e959ec89a00ad30cc7f0b9e396fd54b12cd335c9d7da239318d2343`.

The action-initialization suite verifies `0x004623A6`, `0x0046436D` and
`0x0047A3CC`. Native execution replaces only the window placement, drawing,
control lookup, DPI and message imports plus the already verified mode,
session-end and final-layout boundaries. The original centering arithmetic,
work-area clamps, `MulDiv` image-list sizing, action-column switch, GBK string
copies, per-item width reads, `0x101B` message layout, conditional hide order
and final initialization order remain in the shipped binary. Eleven snapshots
cover visible, hidden and iconic anchors, top-left and bottom-right clamping,
72/96/120-DPI image lists, all eleven column mappings in both mode branches,
an empty action list and an unknown value retaining the preceding column data.
Run it with:

```powershell
python tools\run_native_action_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_initialization_probe.exe `
  --output verification\native-action-initialization.json
```

The suite passes all eleven snapshots with output SHA-256
`5b04c0ee7356666aaf80a02aebf73b42d2ab44aa78c6bfd6c0e9b7cc1e51e00a`.

The format-buffer suite verifies `0x00480422`. Native execution calls the
shipped variadic function directly, so the original stack-argument pointer,
global output cursor callback, `0x00480138` dispatcher, cursor advancement and
trailing zero write remain in place. Seven snapshots cover literals, escaped
percent, character, fixed width, string plus alternate hexadecimal, star width
and signed decimal formatting. Every snapshot compares the first 64 bytes of a
buffer prefilled with `0xA5`. Run it with:

```powershell
python tools\run_native_format_buffer_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_format_buffer_probe.exe `
  --output verification\native-format-buffer.json
```

The suite passes all seven snapshots with output SHA-256
`04d21cae87a36811673563a184898991aa830f2acf7a2b8a30c82f8f230b42fc`.

The text-draw suite verifies `0x0047130C`. Native execution calls the shipped
function directly while replacing only `SetBkMode`, `GetTextColor`,
`SetTextColor` and `DrawTextExA`, so the original color save/restore, rectangle
adjustment order, conditional shadow pass and foreground pass remain in place.
Ten snapshots cover ordinary and missing shadows, explicit and `-1` text
lengths, empty strings, zero-length drawing, negative coordinates,
`INT_MIN`/`INT_MAX` rectangle wrapping, non-null draw parameters and extreme
colors. Each snapshot compares every import call in order, both rectangle
states and the restored rectangle. Run it with:

```powershell
python tools\run_native_text_draw_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_text_draw_probe.exe `
  --output verification\native-text-draw.json
```

The suite passes all ten snapshots with output SHA-256
`131f6a335ee71e5c9922194a9cd1fa3ab6c19df9d12756310ae1c448b6fbc110`.

The action-text-render suite verifies `0x00464D62`. Native execution calls the
shipped function with a real action-row layout, the native global mode object,
and a thiscall vtable entry. Only the GDI imports are replaced, while the
shipped global-mode branch, virtual row query, action index load, HDC load,
text count, shadow selection and `0x0047130C` boundary remain in place. Twelve
snapshots cover global mode one and zero, zero and non-zero virtual results,
white and non-white current colors, the special and ordinary window colors,
empty text, negative and wrapping rectangles, a maximum action index, and
unusual global values. The suite corrected the ordinary shadow color to
`0x00FFFFFF`, matching the machine code. Run it with:

```powershell
python tools\run_native_action_text_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_text_render_probe.exe `
  --output verification\native-action-text-render.json
```

The suite passes all twelve snapshots with output SHA-256
`8f158c05800c23b67980092ac599176652cb6030e9d25853a0f5725d8b4f4a8e`.

The action-row-render suite verifies `0x0047A64F`. Native execution calls the
shipped row renderer with the original action-record, unit, class-table and
drawing boundaries, replacing only the already isolated dependencies. Six
snapshots cover all eleven columns, selected and unselected status colors,
missing-unit fallbacks, `Exp == 0xFF`, class identity cutoffs, signed row
coordinates that wrap, and DC text-color restoration. Each snapshot compares
the complete generated text sequence, style flags, colors, rectangles,
lookup order and restored state. Run it with:

```powershell
python tools\run_native_action_row_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_row_render_probe.exe `
  --output verification\native-action-row-render.json
```

The suite passes all six snapshots with output SHA-256
`0622bb9f43ec8b22056cc548722a90516c83267dcb6133f6c43be948ea30a66d`.

The action-panel-message suite verifies `0x00464A97`. Native execution calls
the shipped window procedure and replaces only its isolated dependency
boundaries. The `WM_DRAWITEM` path proves that the palette receives the HDC at
`DRAWITEMSTRUCT+0x18` and that `wParam` is ignored; initialization proves that
`WM_SETTEXT` goes to the newly stored control at object `+0x10`. Twenty-three
snapshots cover matched and unmatched paint, child, equal-child and no-child
initialization, return mismatches, all three notification handlers, wrong-window
rejection, activation, three owner-draw messages, refresh and range boundaries.
Run it with:

```powershell
python tools\run_native_action_panel_message_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_panel_message_probe.exe `
  --output verification\native-action-panel-message.json
```

The suite passes all 23 snapshots with output SHA-256
`eed6c86b95cbd93f7fe6e728cc04ddc0eb37ebdedb4a25efc037c3e0d0d7875b`.

The action-panel-runtime suite verifies twenty-nine adjacent functions as a batch.
`0x00464FEF` covers ordered reset and conditional array release;
`0x00464E1F` covers previous-item toggling and the exact three-word `0x1030`
request; `0x00464F8E` covers availability/current-item gates, the draw request
and terminal vtable `+0x30` call; `0x00465225` covers capture ownership,
negative-item cleanup and conditional redraw; `0x00464E90` covers pointer-window
routing, current-item selection, the `0x102C`/`0x102B` sequence, capture setup
and the `0x205` cleanup path; `0x004652B9` covers top-level window traversal,
active-window gating, nested capture entry/exit, double-click action routing,
mouse activation and unchanged message forwarding; `0x00465053` covers the
resize, timer, close, command, pointer, focus and activation message classes,
including the exact close-value range and secondary-object request; `0x004651F7`
verifies the shared-palette then panel-draw order; `0x00464994` covers the four
fixed action-panel objects, `0x00464A44` covers the origin-child attach gate and
`0x0046400E` covers the conditional control-count query; `0x00464239` covers the
rectangle branches, repeated secondary-window lookup and cached-height update.
`0x004649AF` covers the visible-row interval and signed absolute-parity color
selection. `0x00463FDA` covers the native 12-byte `0x100D` item-data request and
raw return value; `0x00464060` covers the found/missing split, `0x1015`
single-item update and `UpdateWindow`; `0x00463DFA` covers the `0x1008` deletion,
`0x102A` notification and surrounding window-update scope. `0x004644A6`
covers cursor acquisition, `WindowFromPoint` ownership, `ScreenToClient`, the
laid-out-top rejection, the final `0x1012` point request and cached-height
updates. Repeated native runs proved that its success path returns a different
uninitialized stack value each time, so the probe marks only that path as
`ret=uninitialized` while comparing every side effect and preserving the stable
`0xFFFFFFFF` failures. `0x00464535` re-queries the control result before every item probe
and once after the loop, stops only on a `0x102C` result of exactly two, and
returns `-1` only when the final WPARAM equals the newly queried count.
`0x00464599` selects selected/unselected text and row colors from the exact
`0x102C` result and vtable `+0x20` value, including the odd/even unselected color
table, and is now the default `+0x2C` dispatch target. `0x004643DF` hides the
horizontal scroll bar, uses native signed division for
full-page alignment or a direct positive-row height, and applies that delta to
the control window height. Disassembly corrected two Ghidra ambiguities: the
captured-control function reads the current item through vtable `+0x10`, not by
calling `0x00464535`, and the pointer function's `and eax,0xFFFF` is compared
against 32-bit `-1`, so its first guard is unreachable. `0x0046403F` sends the
zero-argument `0x102A` control notification. `0x00463E67` increments unsigned
capture depth and releases capture only from the action control. `0x00463F36`
and `0x00463F67` preserve the signed nested window-update scope, locking only on
the first entry, clamping non-positive counts to zero and unlocking at that
boundary. `0x00463ECD` walks the style chain to the top-level window and gates
availability on zero capture depth plus the exact dialog-owner lookup. The
availability vector temporarily restores the original `0x00463ECD` entry before
calling it, then reinstalls the callback used by the other runtime cases.
`0x00463636` forwards child attachment through the readable object path with two
child-handle vectors. `0x0046364F` destroys the child window at offset `0x08`,
ignores the Win32 result and clears the dialog and control handles.
`0x00463691` covers the positive-height size synchronization and no-op path,
the base-first left-click scan across zero, missing and matching 20-byte action
records, direct-sound index zero on the first match, command repaint order and
unhandled fallback. Its repaint dependency now uses the separately verified
readable routine `0x0047257E`.
`0x0046305A` preserves the full-dword zero/nonzero visibility mapping to
commands zero and five. One hundred twenty-eight snapshots
compare every state write, message field, vtable call, capture operation and
return value. Run it with:

```powershell
python tools\run_native_action_panel_runtime_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_action_panel_runtime_probe.exe `
  --output verification\native-action-panel-runtime.json
```

The suite passes all 128 snapshots with output SHA-256
`616056a290070df190cc91e475ce3348df02b59b023e489e5f1ade952de0a5bd`.

The rich-edit-navigation suite verifies `0x00463811`, `0x004638F9`,
`0x004639D7` and `0x00463A66`. Native execution keeps the shipped message
branch, point transformation, line scan, flag update, vtable dispatch, fixed sound-zero
call in place while replacing only `SendMessageA`, the two injected vtable
entries, the addressed sound routine and the two drawing boundaries. Twenty-eight snapshots cover transformed and blocked points, zero and
negative line counts, all three line intervals and inclusive start boundaries,
line-centre signed division, line flag word updates, all four style-bit branches, exact mode-one shadow selection,
`WM_CLOSE`, `WM_COMMAND` zero/high-bit results,
all four native mouse messages, passthrough messages, remapped packed
coordinates and a left-button hit outside every line. Run it with:

```powershell
python tools\run_native_rich_edit_navigation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\rich_edit_navigation_probe.exe `
  --output verification\rich-edit-navigation.json
```

The suite passes all twenty-eight snapshots with output SHA-256
`21a608c06eac3192d5feb071b60b7ebdf7d7ec6e6ea8aff0a44984dd8bef5e05`.

The action-dialog-commands suite verifies `0x00467721`, `0x00467EF5` and
`0x00466340`. Native execution keeps the shipped negative-index branches,
action-record lookup, fixed click sound, availability call and `EndDialog`
calls in place while replacing only those isolated dependency boundaries.
Seven snapshots cover the negative and successful image draw paths, the
negative and byte-valued dialog close paths, and the negative, unavailable and
available identity-close paths. The probes compare draw parameters and widths,
sound and lookup order, the dialog handle, the complete 32-bit end result and
the preserved receiver object. Run it with:

```powershell
python tools\run_action_dialog_commands_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_commands_probe.exe `
  --output verification\action-dialog-commands.json
```

The suite passes all seven snapshots with output SHA-256
`f5177b74389a7a1ef2130e8261fa1a767ac558bc3f873fce2574f9c9c85e866c`.

The action-dialog-runtime suite verifies `0x004654E1`, `0x004659F9`,
`0x00466388`, `0x004663F9`, `0x00466446`, `0x00466548`, `0x004670B5` and
`0x004676EF`. Native execution calls the shipped routines while replacing only
their isolated Win32, record, virtual-method, drawing, layout and column-refresh
boundaries. Twenty-two snapshots cover matching and rejected panel paint
windows; negative, byte-valued and unsigned high-limit action comparisons;
selected, unavailable, red-highlight and nonmatching-status draw rows;
equipment reach with absent, present and high marker divisions; accepted,
rejected and negative reach refreshes; all three combat-status columns; all
thirteen action columns and the empty layout; and image-list installation
followed by column refresh. The traces compare API arguments, rectangle
delivery, dependency order, signed division, complete return values and both
object and draw-item state. Run it with:

```powershell
python tools\run_action_dialog_runtime_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_runtime_probe.exe `
  --output verification\action-dialog-runtime.json
```

The suite passes all twenty-two snapshots with output SHA-256
`cfc42beceff36fac0a5cf4c055ec358852391ecefe587d07442f976bbfc13e90`.

The action-dialog-predicates suite verifies `0x004653A9` and `0x00467146`.
Native execution keeps both shipped comparison and condition paths in place
while replacing only action-record lookup and the condition-state callback.
Eleven snapshots cover direct signed differences, negative and high-bit
wrap-around, both action-state byte comparators, unknown comparison modes,
negative eligibility and short-circuiting, a nonzero record dword, both
condition-state outcomes, and the final condition-table byte index. The traces
compare lookup order, exact condition addresses, return values, record contents
and the complete action-state table. Run it with:

```powershell
python tools\run_action_dialog_predicates_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_predicates_probe.exe `
  --output verification\action-dialog-predicates.json
```

The suite passes all eleven snapshots with output SHA-256
`25044e874ad37afd2d7b44db8b5eb6736452985a17b465db1e4e2e30c8fce4d0`.

The window-child-handlers suite verifies `0x004629DF`, `0x00462A0C`,
`0x00462AF9` and `0x00462F3D`. Native execution keeps each shipped call order
and virtual-slot dispatch while replacing only the three Win32 boundaries, the
child painter and the test virtual method. Eight snapshots cover normal and
high-bit message forwarding, the exact five-argument paint call, child and null
detach paths, destroy-time detach-before-dispatch, null and non-null child
handles, and a non-destroy passthrough message. Traces compare API arguments,
call order, child state observed by the virtual method, return values and every
object byte except the vtable pointer. Run it with:

```powershell
python tools\run_window_child_handlers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_child_handlers_probe.exe `
  --output verification\window-child-handlers.json
```

The suite passes all eight snapshots with output SHA-256
`7c476b1cb1f1d153f15453a47b2ed3c1b8c318330ed3ed0adfa6ea4d928b8dda`.

The window-object-state suite verifies `0x00460B9E`, `0x00460D59`,
`0x00461C20`, `0x00461C40`, `0x00461C70`, `0x00461C90`, `0x00455F7C` and
`0x00455FA3`, `0x00460C6C` and `0x00460CB1`. Five are newly registered by this
suite; the other five are already-verified dependencies retained as regression
snapshots. Native execution keeps the fixed `0x004B5FF0` window handle,
the repeated `0x004B3D08 + 0x50C` condition reads, packed dimensions at
`+0x508`, the `0x004B4250` six-pixel extents and signed division semantics.
Seventeen snapshots cover both hide-marker branches, normal and one-cell maps,
negative derived extents, full distance initialization, flag reset, both
condition offsets, both geometry getters, the frame draw sequence, the capture
success path and all four inclusive-boundary failures. Object bytes and every
observable Win32 callback are compared exactly. Run it with:

```powershell
python tools\run_window_object_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_object_state_probe.exe `
  --output verification\window-object-state.json
```

The suite passes all seventeen snapshots with output SHA-256
`f396569e30234126594e16b2f0be38aae4257853575d3c97cc8e24250607c4f5`.

The fixed-window-procedure suite verifies the fourteen identical wrappers from
`0x00460295` through `0x004607B4`. Disassembly establishes four stack arguments,
`WM_COMMAND` dispatch through the `DefWindowProcA` import, every other message
through the cdecl game procedure at `0x0047EF5F`, preservation of the callee's
EAX result and `ret 0x10` cleanup. Native execution replaces only those two
dependency boundaries. Twenty-eight snapshots exercise `WM_COMMAND` and a
different message for every wrapper, comparing the full 32-bit return value,
argument forwarding and the exact dependency branch. Run it with:

```powershell
python tools\run_native_window_procedures_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\native_window_procedures_probe.exe `
  --output verification\native-window-procedures.json
```

The suite passes all twenty-eight snapshots with output SHA-256
`1d25605713754fec20fd73cc91f451e1ee793be7776b81b86758876f588c6edc`.

The window-class-registration suite verifies seventeen functions from
`0x0045FBBE` through `0x0046022C`. Each creates the original 0x28-byte
`WNDCLASSA` layout, preserves the exact class style, window-procedure identity,
icon and cursor policy, system background and class name, then truncates the
registration atom to its low 16 bits. Native execution replaces only
`LoadCursorA`, `LoadIconA` and `RegisterClassA`. Thirty-four snapshots compare both atom
boundaries and inspect every class-structure field, callback order and returned
value. The test also preserves distinct wrapper addresses in the C++ image,
because `lpfnWndProc` identity is observable even though the wrappers have
identical native bodies. Run it with:

```powershell
python tools\run_window_class_registration_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_class_registration_probe.exe `
  --output verification\window-class-registration.json
```

The suite passes all thirty-four snapshots with output SHA-256
`0a2fcd4a9fb933a08aa824885b39bad7280584bc1475cf7c853b44b23221beb3`.

The window-startup-forwarder suite verifies `0x00403147`, `0x0044F840`,
`0x0044F880`, `0x004519E6`, `0x0045F850` and `0x0045F85F`. The first restarts
the fixed `0x004B69B0` sound state with the zero-extended unit byte at `+0x2C`
plus 100. The next two preserve the native thiscall `ret 4` wrappers around
indexed table slots five and six. The capture wrapper forwards all five cdecl
arguments unchanged, while the remaining pair initialize the fixed
`0x004B5F80` window object and then register callback `0x0045F880` in that order.
Native execution replaces only the five dependency boundaries. Twenty snapshots
cover zero, one, signed/high-bit and maximum arguments plus the exact callback
order and fixed-object identity. Run it with:

```powershell
python tools\run_window_startup_forwarders_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\window_startup_forwarders_probe.exe `
  --output verification\window-startup-forwarders.json
```

The suite passes all twenty snapshots with output SHA-256
`b26042446933558e0b4eaee5a97215cb029494fedf5c424b4abd628cb31bce87`.

The title-list row suite isolates `0x00473C61`, `0x00473E33`, `0x004740E5`,
`0x004741DF` and `0x00474237`. Each native operation runs in its own suspended
`Ekd5.exe` process so fixed dependency replacements cannot leak between
functions. Twenty-two vectors compare the complete ordered render, cursor,
capture, rectangle, bitmap, timing and action traces, including fixed and
variable row stride, empty and multi-string lists, forced and disabled rows,
release inside and outside, state short-circuiting and signed boundaries:

```powershell
python tools\run_startup_title_list_row_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\startup_title_list_row_probe.exe `
  --output verification\startup-title-list-row.json
```

The suite passes all twenty-two snapshots with output SHA-256
`461355668be3ca8b4c87f09930a11f2632f7d58629b47d6686b456c0d676ec5d`.

The title-string dialog suite verifies `0x0042E4B9` inside the original process.
It replaces every renderer, input, resource, scrollbar, window and lifecycle
dependency while preserving the native dialog orchestration itself. Nine
vectors compare non-scroll selection, the plain-background cancel path, an
initial-selected scroll list with row hover, scrollbar dragging followed by the
full background/text redraw and a later cancel, zero-row clamping, ignored
cancel, overflow-free and outside scrollbar clicks, and an empty list. Every
snapshot compares the ordered dependency trace, absolute return byte, updated
selected byte and the five scrollbar fields:

```powershell
python tools\run_startup_title_string_dialog_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\startup_title_string_dialog_probe.exe `
  --output verification\startup-title-string-dialog.json
```

The suite passes all nine snapshots with output SHA-256
`aac87f03ebf950b6732a2d6cddad7ac3f509548b09b9f8078687a89b6bb1cbd3`.

The startup-object suite verifies `0x00401000`, `0x00401386`, `0x004017AF`,
`0x004018BD` and `0x004019A4` together with the three concrete object
initializers. Thirty-nine vectors
compare the full 0xFE0-byte receiver, returned allocation values and ordered
retry/allocation callbacks. Coverage includes empty, mixed, signed-stride,
fully populated and preinitialized pointer tables, successful and failed
registrations, the `0x75`-entry boundary, retry restoration, and the native
insertion sort over adjacent eight-byte scene records, and collision marking
over counted scene records with signed X/Y bounds. The vectors cover stable
primary keys, cross-field tie breaking, signed values, positive, zero and
negative sprite dimensions, the full `0x74`-record collision boundary and
wrapped 32-bit bounds, record-capacity clamping, contiguous insertion,
individual allocation success/failure and mixed-capacity paths. Pointer values
are normalized once per written slot so overlapping tables remain comparable
across process address spaces without hiding the native `+0x294` cursor-alias
behaviour. Output SHA-256 is
`883920d30a8738f99097b7d129ebf0906278c77e12066f298aa12b5be5cae4a4`.

The scene-resource loading suite verifies `0x004014F8` by replacing its seven
native dependencies with observable deterministic entries while executing the
original function body itself. Fourteen vectors compare the full `0xFE0`-byte
receiver, return value, low-byte resource selection and exact ordered trace from
scene destruction through temporary-record destruction. Coverage includes
resource-open failure, close and allocation-layout failures that must not alter
control flow, unsigned division of `0xFFFFFFFF`, positive and negative
dimensions, wrapped signed multiplication, wrapped decoded and tile-size
additions, output and end-pointer wrapping and single-path resource cleanup:

```powershell
python tools\run_scene_resource_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_resource_loading_probe.exe `
  --output verification\scene-resource-loading.json
```

The suite passes all fourteen snapshots with output SHA-256
`3f24f9e39fae1b6aa8dc596eb75b7e5b3084fcce7f34288169e12a3222ed9957`.

The scene-group record suite verifies `0x00401C88` and `0x00401E3C` by replacing
the native ID-table offset, tile-origin, screen-extent and append dependencies
while executing the original two functions. Fourteen vectors compare the full
`0xFE0`-byte scene buffer, return byte, exact ordered dependency trace and every
coordinate pair handed to `0x004019A4`. Coverage includes the `0xFF` terminator,
negative and wrapped X coordinates, exclusive width and height limits, rejection
compaction, immediate `0x74` total-record termination, continuation at `0x75`,
low-byte request-count truncation and wrapper ID truncation:

```powershell
python tools\run_scene_group_record_addition_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_group_record_addition_probe.exe `
  --output verification\scene-group-record-addition.json
```

The suite passes all fourteen snapshots with output SHA-256
`100295a93848f0d11c6ea6f368247eae68dac447b1b06f54f3989ff49422d885`.

The scene-layer presentation suite executes the original `0x0040205E`,
`0x0040208B` and `0x00402221` bodies while replacing fixed-sound, surface-state,
frame, draw and capture dependencies. Thirteen vectors compare the full
`0xFE0`-byte scene buffer, move-all return dword and exact ordered dependency
trace. Coverage includes zero and `0xFF` sound bytes, low-byte capture indexes,
signed geometry, empty and populated scenes, layer-zero movement, capture-only
mode, X/Y and flag descriptor changes, descending record order, collision
filtering and wrapped coordinate addition:

```powershell
python tools\run_scene_layer_presentation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_layer_presentation_probe.exe `
  --output verification\scene-layer-presentation.json
```

The suite passes all thirteen snapshots with output SHA-256
`e780dc2837cd8c4ef680dcf7b4c7bec39a66f2d8d60de01e7d80c5a13fa32b0a`.

The scene-record renderer suite executes the original `0x0040227F` body while
replacing frame, surface-state, bitmap, blended-bitmap and combined-bitmap
dependencies. Six vectors compare the complete `0xFE0`-byte scene buffer and
ordered dependency trace. Coverage includes plain framed two-pass drawing,
selector and overlay blend paths, combined layered drawing, the exclusive
`0x28` overlay cutoff, low-byte index masking and signed geometry:

```powershell
python tools\run_scene_record_presentation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_record_presentation_probe.exe `
  --output verification\scene-record-presentation.json
```

The suite passes all six snapshots with output SHA-256
`6e64e520c103b8f0b045c66c79d6975396819ee89d1db5958647e6701eda71b8`.

The scene-object table lifecycle suite executes the original `0x00403470`,
`0x004034B0` and `0x004032F0` bodies while replacing only the native release
dependency. Ten vectors compare the complete `0x140`-byte object, returned
receiver identity and all 80 ordered release addresses. Coverage includes both
zero-fill and patterned initialization, null and populated tables, duplicate
addresses, direct table release and delete-flag values that differ in low bit
zero and one:

```powershell
python tools\run_scene_object_table_lifecycle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_object_table_lifecycle_probe.exe `
  --output verification\scene-object-table-lifecycle.json
```

The suite passes all ten snapshots with output SHA-256
`5af411c42fc8460f268d8fdb8649e04a482790f4b8a1142915f5638675887360`.

The scene lifecycle reset suite executes the original `0x0040284F`,
`0x004025AE` and `0x0040269B` bodies while replacing only message pumping,
sleep, thread-exit query and object release. Nine vectors compare the complete
`0x80`-byte receiver, nested `0x140`-byte object table, return values and the
exact wait/release trace. Coverage includes null and polling wait paths,
`STILL_ACTIVE` exit semantics, the 50 ms sleep, zero and nonzero reset wait
flags, empty and populated nested tables, the wrapper state exchange, both
cleared ranges, owned-handle state, and restoration of both position fields:

```powershell
python tools\run_scene_lifecycle_reset_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_lifecycle_reset_probe.exe `
  --output verification\scene-lifecycle-reset.json
```

The suite passes all nine snapshots with output SHA-256
`db677fb5655c2aad47c7b0c880110209d5eac89c19e3c7800a96beb9797c218d`.

The scene header restore suite executes the original `0x00419184`,
`0x00402805` and `0x00402F21` bodies while replacing only the seek and read dependencies. Eleven
vectors compare the complete `0x40`-byte receiver, return value and ordered
dependency trace. Coverage includes zero, patterned and maximum seek values,
read-return preservation, short, exact and long reads, unsigned division of zero,
remainder and maximum wrapped durations by `50`, and preservation of the header
and duration on every non-exact read. The size path covers zero dimensions,
large dimensions and wrapped multiplication across all four header bytes:

```powershell
python tools\run_scene_header_restore_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_header_restore_probe.exe `
  --output verification\scene-header-restore.json
```

The suite passes all eleven snapshots with output SHA-256
`60deb0e7164e7a4e544aa5ce4533b139cb52dc49345d81bf0000cf01246607fe`.

The scene thread start suite executes the original `0x00402F7F` body while
replacing file opening, thread creation and thread-priority operations. Five
vectors compare the complete `0x80`-byte scene object, return value and ordered
dependency trace. Coverage includes file-open failure with both zero and
nonzero proposed thread handles, a successful open whose thread creation
returns null, a valid worker start with priority `2`, the maximum handle and
zero-versus-patterned object initialization:

```powershell
python tools\run_scene_thread_start_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_thread_start_probe.exe `
  --output verification\scene-thread-start.json
```

The suite passes all five snapshots with output SHA-256
`a5fff8a5aaea1a636ed15780091fc9fdd758dcef77287c64d0de7871768e391d`.

The ATL destructor wrapper suite executes the original `0x00472EF0`,
`0x00472F10` and `0x00475880` bodies while replacing only their leaf
destructors. Six vectors compare the complete `0x80`-byte receiver and ordered
dependency trace. Coverage includes zero-initialized and patterned receivers,
the `0x00472EF0` forward to `0x00472F10`, the lambda member offset `+0xC` and
the ATL window-module offset `+0x20`:

```powershell
python tools\run_atl_destructor_wrappers_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\atl_destructor_wrappers_probe.exe `
  --output verification\atl-destructor-wrappers.json
```

The suite passes all six snapshots with output SHA-256
`17d8eb6fb546562d4a784b77eec26b82a6bc0314a07471a9ab9c23796b64c3da`.

The action/window constructor suite executes the original `0x00473080`,
`0x00475620`, `0x00475700`, `0x004757B0` and `0x00475850` bodies while
replacing the `SendMessageA` import. Fifteen vectors compare the complete
`0xB00`-byte receiver, return identity, native object-count delta and ordered
message trace. Coverage includes the `0x1004` query result, the complete
nine-dword `0x1007` request layout for zero, nonnegative and negative message
results, zero-, patterned- and `0xFF`-initialized composite receivers, the
text object at `+0x0C`, layouts at `+0x18` and `+0x68`, and all fifty
stride-`0x34` window modules through the last object at `+0xA34`:

```powershell
python tools\run_action_window_constructors_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_window_constructors_probe.exe `
  --output verification\action-window-constructors.json
```

The suite passes all fifteen snapshots with output SHA-256
`18e1b352001121229e880b06048c05fbc03a76c90de76cd5a7473e837a89d9e7`.

The composite object suite covers `0x00472960`, `0x00472A50`, `0x00472AB0`,
`0x00472CB0`, `0x00472F50`, `0x00472B80`, `0x00472DE0`, `0x004726A0`,
`0x00472600`, `0x004726D0`, `0x00472750`, `0x00473110`, `0x004728C0` and
`0x004729C0`, plus `0x0043E3A0`, `0x0045F6B0` and `0x0045F720`, with
thirty-four snapshots. It compares the complete `0x2400`-byte
receiver, native object-count
delta, return identity, ordered subobject offsets and the conditional heap-free
call. The fourth vector field supplies the flags argument, and the native free
boundary is intercepted so the ownership branch can be tested without
releasing the snapshot buffer. The range destructors are invoked at their
native nested bases, so the `+0x6A0` root in `0x00472600` reaches image offsets
`+0x730`, `+0x744` and `+0x758`, not the root offsets themselves. The suite also
traces the text-window base destructor separately from the image-object
destructor, verifying that `0x004729C0` destroys `+0x2028` before offset zero. It
caught and corrected the `0x00403380` argument order: `0x00472F50` constructs
three render blocks with stride `0x20`, not thirty-two blocks:

```powershell
python tools\run_composite_constructors_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\composite_constructors_probe.exe `
  --output verification\composite-constructors.json
```

The suite passes all thirty-four snapshots with output SHA-256
`ad6fb91d2f3320a1bea41ced0c5ddf79c5f007c1251e1e629d8711cf109bb718`.

The startup notice-control suite executes `0x0040BB48`, `0x0040BB78`,
`0x0040BBA8` and `0x0044C601` while replacing only the fixed text renderers,
title dispatch, scene event and message pump. Eighteen vectors compare the
complete `0x16`-byte action and notice buffers, transition state, ordered
copy/notice/dispatch/event/pump trace, empty and escaped text, and each side of
the `0x6E` transition mask. The fixed-scene vectors also prove the one-pushed-
zero event ABI, signed count snapshot, zero-count and negative-count exits,
first-iteration and mid-loop termination, and completion through the exact
count. Native disassembly confirms that `0x004180C1` consumes that stack
argument with `ret 4`:

```powershell
python tools\run_startup_notice_control_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_notice_control_probe.exe `
  --output verification\startup-notice-control.json
```

The suite passes all eighteen snapshots with output SHA-256
`acb7236adb522a9c4fe07b63221da6eed979de689344315438fce4a980f896ad`.

The fixed-scene unit-mode suite executes `0x0044C658` and `0x0044C74D` while
replacing only `0x0044F7D0`, `0x0044F840`, `0x0044F860`, `0x0044F880` and
`0x0044C8E6`. Twenty-five vectors compare the return value and ordered
query/set/area trace for both receiver bypasses, no candidates, both primary
fallback results, configuration types three and four, ignored types, the
inclusive `0x23`/`0x73` primary and `0`/`0x23` secondary scan boundaries,
ignored adjacent records, multiple candidate queries, zero and nonzero record
zero identities, friendly counts at `0x0F` and `0x10`, and raw identities with
significant upper bits. The native calls receive the full identity dword;
truncation to each scene word's low 16 bits remains inside the separately
verified query functions:

```powershell
python tools\run_fixed_scene_unit_mode_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\fixed_scene_unit_mode_probe.exe `
  --output verification\fixed-scene-unit-mode.json
```

The suite passes all twenty-five snapshots with output SHA-256
`2d456f5181e0426b9d84b66b7ecb34843269fd615057c93c84d526b4a0858411`.

The native message-dialog pair executes `0x00474BD7` and `0x00474C11` while
replacing only `wvsprintfA` and `MessageBoxA`. Fourteen vectors compare the
formatted ANSI bytes, main-window handle, both fixed caption byte sequences,
message flags, and the confirmation return path. Coverage includes literal,
signed, unsigned, hexadecimal, character, width, percent, string and mixed
conversions, a 120-byte result, and MessageBox result values `0`, `2`, `4` and
`6`. The native assembly compares with the literal `4`, not `IDYES` (`6`), and
the suite caught and preserves that distinction:

```powershell
python tools\run_native_message_dialog_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\native_message_dialog_probe.exe `
  --output verification\native-message-dialog.json
```

The suite passes all fourteen snapshots with output SHA-256
`047f77b994f97bde18c518387118e39e964bd0826a83c43e6686a67ebd204ac7`.

The fixed-dialog pair `0x00474B78` and `0x00474B59` executes through the real
initializer and `DialogBoxParamA` path. Nine snapshots compare the complete
24-byte stack receiver, dialog instance, resource `0x0153`, parent, fixed dialog
procedure and return values. The wrapper rows verify that the current main
window at `0x004B6A68` replaces the caller parent and that its result is
discarded. Coverage includes zero, maximum, single-bit and alternating
arguments:

```powershell
python tools\run_fixed_dialog_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\fixed_dialog_probe.exe `
  --output verification\fixed-dialog.json
```

The suite passes all nine snapshots with output SHA-256
`0bbbf8dfeb8187d4d7e6c5dc6a36ffd7145e7c2b2c7613549d75ba34d6b39331`.

The fixed confirmation pair `0x00474B0F` and `0x00474AF0` executes through the
real receiver initializer and `DialogBoxParamA` import while replacing only the
dialog import. Eight snapshots compare the complete six-dword receiver, parent,
resource `0x0154`, fixed procedure, forwarded main-window handle and the strict
result comparison with literal `6`. Coverage includes accepted, rejected and
retry results, a null text field that must retain native address `0x0048E848`,
an all-zero row and a maximum forwarded row:

```powershell
python tools\run_exit_confirmation_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\exit_confirmation_probe.exe `
  --output verification\exit-confirmation.json
```

The suite passes all eight snapshots with output SHA-256
`47e06e082a943d2e3946b6eae204a1dd910c30cc4a230d2d4954dd759ef76c66`.

The program-exit coordinator `0x00474BA7` replaces only the three native
dependency entry points `0x00474AF0`, `0x0047C0E9` and `0x0042B7B7`, then calls
the real function. Six snapshots compare the global-state gate and the ordered
dependency trace. Coverage includes zero, negative and high-byte nonzero
confirmation results, proving that the assembly tests the full EAX register
rather than only AL, and verifies the fixed argument addresses `0x0048E878`,
`0x0048E860` and one:

```powershell
python tools\run_program_exit_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\program_exit_probe.exe `
  --output verification\program-exit.json
```

The suite passes all six snapshots with output SHA-256
`84d6a7d3e0e6ac4132021efc636221c22445e760642545f8ff06bcd9454928b8`.

The CD-audio state pair executes `0x004744D4` and `0x0047454C` while replacing
only the two `koeicda.dll` import slots. Six snapshots compare the complete
32-byte holder, device offsets, the cleared track field, playback-position
offsets `+0x1C` through `+0x1F`, imported-call ordering, the preserved full EAX
result from `CDAudioStop`, and the failure/zero-minute paths from
`CDAudioGetPlayingPos`:

```powershell
python tools\run_cd_audio_state_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\cd_audio_state_probe.exe `
  --output verification\cd-audio-state.json
```

The suite passes all six snapshots with output SHA-256
`42513d9dda2f2e60b62d03550b797808f5352a4eddf37ecb05d6c175806dd3d7`.

The default CD-audio wrapper chain is also covered by
`audio_wrapper_wiring_test`. It verifies that `0x00474619` reaches
`0x004744D4`, that the `0x004743CE` default reaches
`0x0047443F` and then the real stop/terminate sequence, and that the fixed
`0x004B69B8` initializer dependency resolves to `0x004743CE` instead of the
placeholder used by earlier drafts.

The draw-state lifecycle trio `0x0046E377`, `0x0046E77E` and `0x0046E749`
executes through real recursive child destruction while replacing only
`0x00473110`, `0x004628BE`, `0x0046279F` and `EnableWindow`. Eleven snapshots
compare three nested object buffers, zero and two-child chains, active/inactive
windows, high-bit flags, ordered recursive frees, unregister calls and base
destruction:

```powershell
python tools\run_draw_state_lifecycle_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\draw_state_lifecycle_probe.exe `
  --output verification\draw-state-lifecycle.json
```

The suite passes all eleven snapshots with output SHA-256
`69a9e792c886d1aadaca7e51e0b3be1e2476b9b8e1ae8dc99cc4b7a423bfa9ae`.

The item-label formatter `0x00461EF3` executes as the real cdecl target through
the shipped `Ekd5.exe`. Six added snapshots replace only its quantity, state,
record and import dependencies. They compare the missing-index and early-state
rejections, masked category-table lookup, bounded quantity buffer, one-argument
zero-quantity format, `0xFF` suffix format and numeric quantity format. The
visible item-detail branch now runs this formatter instead of a stub:

```powershell
python tools\run_window_item_layout_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_item_layout_probe.exe `
  --output verification\window-item-layout.json
```

The adjacent quantity selector `0x004621BB` executes through its real cdecl
address and is reached by the real item-label formatter. Seventy vectors cover
every category from `0x00` through `0x3A`, both out-of-range categories, the
early and late quantity byte selection, selector masking, wrapped negative
record indexes, null caller buffers, and all empty, `0xFF`, zero, suffix-number
and plain-number output paths.

The item-list rebuild `0x0047072D` also runs as the real native target. Fifteen
vectors compare all 104 record-visibility probes and row creations, both row
and visible-row counters, the initial scroll reset, dialog and client-in-parent
rectangles, first-row dimensions, parent lookup and centered `MoveWindow`
arguments. Coverage includes empty, single, alternating, last-only and full
lists, zero-size measurements, oversized non-client areas, negative odd centers,
and 32-bit wrapping in multiplication, subtraction and addition.

The combined window-item layout suite passes all 132 snapshots with output
SHA-256
`21cd99cd1e9137990ca81387acde0d9e9f2cf0fdcbaafb4925bff350f489efa9`.

The CD-audio state chain now executes the real `Ekd5.exe` functions
`0x004743E1`, `0x00474458`, `0x004745B1`, `0x004744D4` and `0x0047454C`.
Thirty-one snapshots replace only the eight imported `koeicda.dll` entry points
and the three native dependencies used by the state selector. The differential
trace compares the complete holder buffer, every returned value and the ordered
call trace. It covers initialization failure and success, zero and nonzero open
handles, declined and repeated `SOUSOU` retries, the exact prompt result of one,
positive and high-bit drive letters, unchanged and changed playing tracks,
stop-before-play order, failed playback, maximum track values, status bit
`0x2000`, and the exclusive track `0x16` cutoff:

```powershell
python tools\run_cd_audio_state_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\cd_audio_state_probe.exe `
  --output verification\cd-audio-state.json
```

The suite passes all thirty-one snapshots with output SHA-256
`85036b2287f9226feb0bdc996a45e1ed169d74037a8bdcf61d954873eeca4da6`.

The menu-state suite now covers `0x00475967` and `0x00475CEA` in addition to
the five existing menu-entry paths. Thirty-three vectors execute the original
native addresses while replacing the ordered Win32 menu APIs. They compare the
fixed application instance and `APPMENU` string address, current and replacement
menu handles, set-menu and redraw order, destruction of the previous menu, and
every zero-based `CheckMenuItem(..., 0x400)` call for counts zero, one, three
and six:

```powershell
python tools\run_menu_state_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\menu_state_probe.exe `
  --output verification\menu-state.json
```

The expanded suite passes all thirty-three traces with output SHA-256
`0006eb6a23099ad4e5fb9e75fa94aec90ac1d7872227dcad73f94b6943bf52a6`.

The dialog-owner chain executes `0x00462904`, `0x0046E7E6` and `0x0047774E`
through their shipped addresses. Ten snapshots compare tracker resolution,
the exact `0x00486A98` owner-class pointer, correct and incorrect virtual class
results, missing keys, direct and parent-window ownership, and the null-parent
terminal path. The already verified `0x00462650` linked-list lookup is replaced
at its native boundary, while the owner lookup itself still runs the real
window-style and parent imports:

```powershell
python tools\run_dialog_owner_chain_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\dialog_owner_chain_probe.exe `
  --output verification\dialog-owner-chain.json
```

The suite passes all ten snapshots with output SHA-256
`222aeeea7a6e689a551a4c266731be0b8e24cc1101ad96452f1e1892886478ac`.

The styled-text renderer `0x0046146F` executes through its shipped address with
sixteen vectors. The suite replaces only its Win32, formatter, image-resolution
and surface boundaries and compares the filled rectangle, ordered dependency
trace, two texture draws, all three `DrawTextA` rectangles and colours, font
creation, clipping restoration and surface-destruction marker. Vectors cover
modes one through nine, explicit and null text, zero and negative proportions,
zero split targets, maximum mode-five text and generic render-block fallback:

```powershell
python tools\run_styled_text_renderer_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\styled_text_renderer_probe.exe `
  --output verification\styled-text-renderer.json
```

The suite passes all sixteen snapshots with output SHA-256
`2ecc7785b943d07e72a283555f9c456534e3b805d47353a8f8a20a4f17c8ff7d`.

The window-hover renderer pair `0x004775C6` and `0x00477697` executes through
its shipped addresses with eleven vectors. The suite replaces the Win32 control
id, client rectangle and system colour imports, the selected/default paint
boundaries and the final styled-text call while leaving the record triple reader,
render-block initializer and field initializer at their real native addresses.
It proves the actual four-stack-argument convention of `0x004775C6`, including
the unused leading argument, rather than the misleading three-argument reading:

```powershell
python tools\run_window_hover_renderer_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_hover_renderer_probe.exe `
  --output verification\window-hover-renderer.json
```

Vectors cover all three selected-control IDs, matching low-byte and mismatching
hover indexes, both record controls, unmatched controls, visible and negative
client rectangles, system colours 13/14, selected-record table indexing and the
complete render-block mutation. The suite passes all eleven snapshots with
output SHA-256
`747910e6e8e59220d64776186466817aca1695a29811bd2a6a87cbd92ea1083e`.

The action-detail window procedure `0x00477794` executes through its shipped
stdcall address with seventeen vectors. The suite supplies the dialog-owner
predicate, capture APIs, dialog item lookup, hover helpers, three fixed tracker
boundaries, the selected-record refresh boundary, static/hover painters and
the imported `GetCapture`/`ReleaseCapture`/`GetDlgItem` entries. It compares the
ordered dependency trace, return value, global lock `0x004B750C`, hover byte
`0x0048EBA4` and three image-source selections. Coverage includes cursor
blocking and activation, destruction reset, three-control initialization,
static and button painting, capture mismatch/block/active mouse-move paths,
blocked/not-owner/capture-other/active single-click paths and the double-click
path:

```powershell
python tools\run_action_detail_window_procedure_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_detail_window_procedure_probe.exe `
  --output verification\action-detail-window-procedure.json
```

The suite passes all seventeen snapshots with output SHA-256
`79ab66f9aa3d5a02c554bc5864cdb20c1b09e1813c95628820aa517d15a2d22f`.

The adjacent action-window procedures `0x004782E6`, `0x00478553` and
`0x00478641` execute through their shipped stdcall addresses with thirteen
vectors. The native runner controls only the selected-record refresh boundaries,
the Win32 show/parent imports, default/styled border renderers and the fixed
action-panel message dispatcher. It compares the ordered dependency trace and
the full procedure return values. Coverage includes terrain initialization and
destroy, both paint messages, unit initialization and both paint messages,
unhandled paths, action-panel initialization with lParam replacement by control
`0x521`, draw-item forwarding, mouse movement and destroy:

```powershell
python tools\run_action_window_procedures_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_window_procedures_probe.exe `
  --output verification\action-window-procedures.json
```

The suite passes all thirteen snapshots with output SHA-256
`27a452bfae2ee6eef41f3bf356962eb9da3d63acad6d9b8aacf624ff5a98bb92`.

The settings-tab selector `0x004790DA` executes through its shipped address
with six vectors. The native runner replaces only `IsWindowVisible` and
`ShowWindow`, while direct-sound dispatch and global selected-index access stay
at their recovered boundaries. It compares ordered visibility, show and sound
trace plus the published selected index. Coverage includes first selection,
same-page selection, visible and hidden page changes, `-1` normalization and a
hidden same-page request:

```powershell
python tools\run_settings_tab_switch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\settings_tab_switch_probe.exe `
  --output verification\settings-tab-switch.json
```

The suite passes all six snapshots with output SHA-256
`3e8909926acd00c7e4a7a719cf1415df372670b16249992a0fae38e68a469e82`.

The settings-window initializer `0x00478F7B` executes through its shipped
`thiscall` address with four vectors. The runner replaces the Win32 dialog
imports and the already verified text-object, exit-registration, tracker,
string-copy, tab-selection and panel-refresh boundaries. It compares the full
ordered event trace, repeated control-parent lookup, instance propagation,
five copied GBK names, five resource/procedure pairs, returned page handles,
preserved initialization-flag bits, selected index and final panel refresh.
Coverage includes cold and warm entry plus zero and nonzero high flag bits:

```powershell
python tools\run_settings_window_initialization_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\settings_window_initialization_probe.exe `
  --output verification\settings-window-initialization.json
```

The suite passes all four snapshots with output SHA-256
`6248fe55604e6c8cddb1af22c891409f8cf90f5696f3cce26a0dcd6d25f6487f`.

The summary dialog procedure `0x00476ADF` and selected-button renderer
`0x00476B85` execute through their shipped addresses with eleven vectors. The
runner replaces only the already verified summary refresh, border, unit lookup,
five action value, five unit field, five unit value, render-block and Win32
control/rectangle boundaries. It compares the complete ordered trace, selected
record stride, repeated action value order, unit field/value order, control ID,
mode-dependent zeroing and swap, block arguments, client rectangle and render
mode. Coverage includes four dialog messages, all five controls, statuses zero
through four, an unmatched control and unit index `0xFF`:

```powershell
python tools\run_settings_summary_window_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\settings_summary_window_probe.exe `
  --output verification\settings-summary-window.json
```

The suite passes all eleven snapshots with output SHA-256
`dcb313ce622be943d725963a463c635de2d88037d9b170321f3dad5d004bc603`.

The secondary settings dialog `0x00479164` and its status-button renderer
`0x004794A2` execute through their shipped addresses with twenty-seven vectors.
The runner replaces the verified settings initialization, tab selection, panel
refresh/redraw, border renderers, selected-record dependencies and Win32
show/parent/message/control boundaries. It compares the complete ordered event
trace and the final selected action-list index. Coverage includes draw-item and
owner-draw forwarding, destroy reparenting, initialization, both Notify codes,
valid and invalid tab notifications, command IDs zero through two, previous
selection including the zero clamp, next selection and the `0x200` rejection,
`WM_SYSCOMMAND` close/maximize filtering, child reparenting, both colour
messages, repaint and an unhandled message. The renderer coverage includes all
three controls, unit bits `0x10` and `0x04`, repeated action-score order, unit
field replacement, unmatched controls and missing unit `0xFF`:

```powershell
python tools\run_settings_dialog_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\settings_dialog_probe.exe `
  --output verification\settings-dialog.json
```

The suite passes all twenty-seven snapshots with output SHA-256
`85f6fd35a00e5e01cdda50e9418c2887e9c061ee21721d539964c18e3154b833`.

The settings list-view spacing helper `0x00479DA1` and action-record comparison
callback `0x00479F91` execute through their shipped addresses with thirty-one
vectors. The runner replaces `SendMessageA` and the already verified unit lookup,
record identity, rank/byte, unit field, action-score and unit-stat boundaries. It
compares the complete ordered event trace and final signed 32-bit result.
Coverage includes every spacing kind zero through ten and an invalid kind; every
comparison mode zero through ten and an invalid mode; both missing-unit fallback
branches for modes four through ten; rank masking; native call order; and wrapped
unsigned subtraction:

```powershell
python tools\run_settings_sort_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\settings_sort_probe.exe `
  --output verification\settings-sort.json
```

The suite passes all thirty-one snapshots with output SHA-256
`d19f9eac20dcc725a58658af5c2ee031034b49bf2a3dd27d900872d7a7a00c06`.

The suspend and resume wrappers `0x0047BD26` and `0x0047BD9D` execute through
their shipped no-argument addresses with four vectors. The runner replaces the
verified MCI, CD-audio, direct-sound and fixed-field accessor boundaries. It
compares the complete ordered trace and checks both normal and high-bit field
values for each wrapper:

```powershell
python tools\run_suspend_resume_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\suspend_resume_probe.exe `
  --output verification\suspend-resume.json
```

The suite passes all four snapshots with output SHA-256
`bf271e12749305a002de0f5e3b4c136d0c5b2425242a1bb2b11719722260be1b`.

The startup mode setter `0x0040BBD0`, display refresh `0x0040BC37` and
reset/wait wrapper `0x0040BDD7` execute through their shipped addresses with
fourteen native snapshots. The runner replaces only the verified startup byte
readers, cursor initialization, resource lookup, unit-resource decode, surface
selection/mode, layout reset, frame retain/refresh, palette load, bitmap draw,
frame wait and transition wait boundaries. It compares the complete ordered
trace, final two-byte startup mode, transition state and three menu caches.

Coverage includes normal and high argument bits, editor-mode forcing to `0xFF`,
all three valid display modes, cache hit and miss paths, the distinct mode-two
cache-order behavior, mode-one byte wraparound, palette argument widening and
the reset/wait return state. The high 16 bits of the palette resource argument
are not compared because the shipped callee masks the first argument to 16 bits.

```powershell
python tools\run_startup_transition_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_transition_probe.exe `
  --output verification\startup-transition.json
```

The suite passes all fourteen snapshots with output SHA-256
`a05048b733becaeb0faf5d3d673bb1d763c598e4d43e5a221467094b4334e5c1`.

The startup-splash offset renderer `0x0041ECF8` and two-phase splash title
sequence `0x0040B940` execute through their shipped addresses with fourteen
native snapshots. The runner replaces only the already verified secondary
surface configuration, fixed text/notice operation, text cursor setters,
client-rectangle, surface refresh, splash renderer and palette/timing
boundaries. It compares the complete ordered dependency trace, including wrapped
32-bit rectangle arithmetic, signed half-width division, surface-mode masking,
resource selection, the client-rectangle top bias and both exact delay phases.

Coverage includes negative and wrapping offsets, high surface-mode bits,
negative and maximum-valued client rectangles, selectors `0` through `4`,
low-byte selector truncation, selector `5`, a high-byte-only selector and both
nonzero and zero fixed-surface states. In the splash sequence, the first phase
uses the five fixed resource addresses and the second phase uses the caller
text; both repeat the `2`/`0x18` and `1`/`0x15` shadow renders with the original
palette restore, text draw, deadline, `0x14`/`0x28` delays and fades:

```powershell
python tools\run_startup_splash_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_splash_probe.exe `
  --output verification\startup-splash.json
```

The suite passes all fourteen snapshots with output SHA-256
`0e148dd05ea4dd2dceb2b7dedf471dae1efe837e3f2768c1cc9385caa0350c1b`.

The startup text renderer `0x0041E9B4` executes through its shipped address
with fourteen native snapshots. The runner replaces only the already verified
string-length, private-heap, row-reversal, masked-surface, error-display and
Win32 GDI boundaries. It compares the complete ordered trace, every
`CreateFontA` argument, both heap-lock transitions, the full 0x30-byte
`BITMAPINFO` allocation before and after rendering, DIB arguments, bitmap
cleanup, text count and final draw coordinates.

Coverage includes vertical centering, full centering with odd dimensions,
top-left priority, explicit and fallback string lengths including unsigned
`0xFFFFFFFF`, allocation and DIB creation failures, one-pixel and zero-rounded
widths, a negative measured width, wrapped rectangle coordinates, nonzero heap
retry state and surfaces whose pixel counts are not a multiple of 32. The test
also proves that only the six RGB bytes are written at palette offsets
`0x28`..`0x2E`; both reserved bytes retain their allocator prefix exactly as in
the shipped implementation:

```powershell
python tools\run_startup_text_render_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_text_render_probe.exe `
  --output verification\startup-text-render.json
```

The suite passes all fourteen snapshots with output SHA-256
`c94d7ac1ce32359a60d665c7dba1297efc54f1e20ca4c057e1538a3ce7b91083`.

The startup frame-render functions `0x0041E8BA`, `0x0041E8E1`, `0x0041E61F`
and `0x0041E64A` execute through their shipped addresses with twelve native
snapshots. The runner replaces only the already verified surface selection,
bitmap draw/capture, surface mode, primary-surface configuration and fixed UI
resource decode boundaries. It compares the complete ordered dependency trace
and all three cache globals after each call.

Coverage includes fixed-size forwarding, wrapped signed coordinates, unsigned
modulo reduction for selectors `0xE4` and `0xFFFFFFFF`, cache A and B hits, both
side-dependent miss directions, hit-order precedence and the high-bit color
used as the configured primary state:

```powershell
python tools\run_startup_frame_render_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_frame_render_probe.exe `
  --output verification\startup-frame-render.json
```

The suite passes all twelve snapshots with output SHA-256
`a6d7dafb5bb2c2bc40dbcdc5b4393420257dc50b4b56da7f7dbac76e3adeee9f`.

The startup action-name lookup `0x0041EEC0` and AVI mouse hook `0x0041EFBE`
execute through their shipped addresses with eleven native snapshots. The
runner replaces only the already verified record-offset and string-comparison
helpers plus the two imported hook boundaries. It compares every scanned record
index, the returned match, completion state, exact MCI parameter block and the
complete arguments forwarded to `CallNextHookEx`.

Coverage includes matches at the first, middle and final table entries, a
prefix-only miss and a full-table miss; negative hook codes, a non-left-click
message, the continuation-disabled MCI path, continuation-enabled equality and
mismatch, and signed/high-bit values:

```powershell
python tools\run_startup_ui_callbacks_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_ui_callbacks_probe.exe `
  --output verification\startup-ui-callbacks.json
```

The suite passes all eleven snapshots with output SHA-256
`288477094b91a844f0872b7cf5c8c199df37a32e2a535951a191201d27a8989a`.

The startup unit gallery `0x0041E6F9` executes through its shipped address with
two native snapshots. The runner replaces only its already verified frame,
rectangle, surface, resource, text and wait dependencies and the imported
`SetCursor` boundary. It compares all 228 frame numbers, coordinates, decoded
image address, move/shadow/color/tail order, early and late formatted indices,
release and wait ordering, and both exit paths. Because the original forwards
an uninitialized stack slot to `SetCursor`, the suite records setter invocation
but treats its pointer identity as undefined:

```powershell
python tools\run_startup_unit_gallery_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_unit_gallery_probe.exe `
  --output verification\startup-unit-gallery.json
```

The two snapshots cover the complete gallery and early exit for wait result two,
with output SHA-256
`c070818a2da1d8bc8af61f7a78b33687a21790121ea4e3c92dc944f97d03f2ee`.

The fixed-window hide sequence `0x004607FF` executes through its shipped
address with two native snapshots. The runner substitutes only the imported
`SendMessageA` and `ShowWindow` boundaries plus fixed surface selector
`0x0047CAE3`. It compares the complete ordered trace for all `0x15` table
entries, the special `WM_COMMAND` path at index two, all window hide calls and
the final surface selection. The two vectors exercise normal and high-bit
window addresses while varying the `SendMessageA` result:

```powershell
python tools\run_window_hide_sequence_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_hide_sequence_probe.exe `
  --output verification\window-hide-sequence.json
```

Both snapshots match with output SHA-256
`e1228799b7ce8cb9f21d5bed72c8650e8b5973ce9aa31da0ecb99b9d81a4a1ab`.

The file-path and retry-open chain covers `0x004811A0`, `0x00418E90`,
`0x00418ED4`, `0x00418F06` and `0x00418F5C` with twenty-two native snapshots.
The runner executes the four helpers at their shipped addresses and replaces
only the imported current-directory and create-file boundaries. It compares
complete output strings, returned destination identity, queried directory
bytes, all create arguments, every path-builder invocation, every handle result,
the holder's final dword and the native 32-bit return value.

Coverage includes modes zero through six and the default read path, high-word
truncation, an already-populated holder, success after retry, seven failed
write-only attempts, read-only fallback after seven failures, both paths
exhausted and immediate success. The differential caught and corrected the
requirement that each retry rebuilds its path rather than reusing one computed
path:

```powershell
python tools\run_file_open_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\file_open_probe.exe `
  --output verification\file-open.json
```

All twenty-two snapshots match with output SHA-256
`778866f7a92c43ea726b1c0c67f1d0a09dbbce90e5b40bfe1f8b9b015f66c781`.

The startup window-text pair `0x0047650F` and `0x00476612` executes through
their shipped addresses with ten native snapshots. The runner replaces only
the editor predicate, string-length, surface, frame, palette, rectangle,
configuration, fixed-text setters, direct formatted-text call and final window
refresh boundaries. It compares every call in order, the direct text pointer
contents, both action and notice widths, the repeated width read before the
rectangle, signed centering, surface `0x12`/`0x13`, selectors zero and one, and
the native wrapping of rectangle and centering arithmetic.

Coverage includes the editor-mode early return for both functions, remainder
widths, a format-string canary, empty text, negative width and height, text
longer than the available width, and high-bit dimensions:

```powershell
python tools\run_startup_window_text_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_window_text_probe.exe `
  --output verification\startup-window-text.json
```

All ten snapshots match with output SHA-256
`f3ba58d269b812c68d6c51bfb3fa759db40e78ccd4b52aa04bcb06af4559e107`.

The startup alignment/progress bar `0x00476715` executes through its shipped
address with eight native snapshots. The runner replaces only the editor
predicate, surface selection, frame, mode, configuration, palette lookup and
expansion, rectangle and final window-refresh boundaries. It compares the
complete ordered trace, both palette thresholds, both rectangle spans, the
mapped bar width, the 200-pixel end coordinate and the selector-two refresh.

Coverage includes zero, one, the exact `0x0F/0x10` and `0x54/0x55` threshold
pairs, the maximum byte and editor-mode early return:

```powershell
python tools\run_startup_progress_bar_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\startup_progress_bar_probe.exe `
  --output verification\startup-progress-bar.json
```

All eight snapshots match with output SHA-256
`9c854b29452384f644602ca7b4507c7a199f7747f05a8bf729ec97a5525b115f`.

The turn-ratio bar `0x0047631D` executes through its shipped address with
eight native snapshots. The runner replaces only the surface, frame, palette,
rectangle, text-state and formatted-draw boundaries. It compares the complete
ordered trace and covers low-byte truncation, full and proportional fills,
zero numerator, `255/1`, unit and zero height, and the Windows `MulDiv`
zero-denominator result:

```powershell
python tools\run_turn_ratio_bar_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\turn_ratio_bar_probe.exe `
  --output verification\turn-ratio-bar.json
```

All eight snapshots match with output SHA-256
`e9b7e455b5f089e08f72e69d58ff514f82968b15f9808ba8e99225bc470c97a5`.

The window-size map path `0x0047BF83` executes through its shipped address with
ten native snapshots. The runner replaces only `SendMessageA`, the state refresh
at `0x00453E32`, camera movement at `0x00454B7E`, `InvalidateRect` and
`UpdateWindow`. It compares the complete ordered trace and every resulting
layout field. Coverage includes an absent layout object, the state refresh gate,
horizontal and vertical clamps, zero and high-bit dimensions, signed negative
grid division, the low-word/high-word split, top trim subtraction, and all
32-bit wrapping boundaries.

```powershell
python tools\run_map_camera_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_camera_probe.exe `
  --output verification\map-camera.json
```

All ten snapshots match with output SHA-256
`797580f49333840311e060a4ec22a13d2fd607c626b1775fc730d53c27aeb4b7`.

The map-region wrappers and state refresh `0x00453B13`, `0x00453B48` and
`0x00453E32` execute through their shipped addresses with seven native
snapshots. The runner replaces `0x0045218F` plus the render-frame lock pair and
compares the complete ordered trace and final `+0x50` state. Coverage includes
positive and signed-negative divided pixel origins, high-bit 32-bit inputs,
byte-argument forwarding, the skipped state path, and state refresh bytes
including high-bit origins and extents. For `0x00453B48` and the byte arguments
of `0x00453E32`, only the contract-defined low byte is compared because the
original leaves the upper 24 register bits undefined.

```powershell
python tools\run_map_state_refresh_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_state_refresh_probe.exe `
  --output verification\map-state-refresh.json
```

All seven snapshots match with output SHA-256
`c618f3f0dde0349e68717036ab41a8a66bd392aa6c2303f7797fac64bc08e457`.

The fixed map-region center path `0x0045A0CE` executes through its shipped
address with ten native snapshots. The runner replaces the fixed-origin setter,
camera coordinate readers, checkerboard initialization/clear pair, region
renderer, deadline setter and wait routine. It compares the complete ordered
trace and the final fixed state bytes. Coverage includes inactive and forced
entry, dimension clamping, inverted horizontal and vertical regions, centered
origin values at difference two and three, signed-negative camera division,
byte-saturating edge subtraction and zero map dimensions.

```powershell
python tools\run_map_region_center_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_region_center_probe.exe `
  --output verification\map-region-center.json
```

All ten snapshots match with output SHA-256
`c06805dc175ea8a93188fc1990cef801d9f90664c3945bb37f76eb22435ecf60`.

The map-camera movement path `0x00454B7E` executes through its shipped address
with eight native snapshots. The runner replaces the visibility query, map
region refresh, visible viewport refresh and render-frame lock pair. It compares
the complete ordered trace, both `48`-pixel origins and the final visible-path
selection. Coverage includes unchanged hidden and visible origins, direct and
relative moves, signed-negative clamping, right/bottom map limits, negative
origins with 32-bit wrapping, and a nonmatching high-byte mode.

```powershell
python tools\run_map_camera_move_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_camera_move_probe.exe `
  --output verification\map-camera-move.json
```

All eight snapshots match with output SHA-256
`688078c75487d22cacc0d6c1e17ce469dc1206b65252ead797c2c7b01b13e451`.

The map-viewport pair `0x0044A6DB` and `0x004611FA` executes through both
shipped addresses with ten native snapshots. The runner replaces the surface
selection, visibility query, render-frame lock pair, surface configuration,
container query, bitmap capture/restore and rectangle drawing boundaries. It
compares the complete ordered trace and every viewport field. Coverage includes
capture and restore paths, the restore-then-rebuild sequence, hidden popup
windows, signed-negative origins and extents, byte offsets, 32-bit width wrap
and nonmatching saved flags.

```powershell
python tools\run_map_viewport_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_viewport_probe.exe `
  --output verification\map-viewport.json
```

All ten snapshots match with output SHA-256
`a8f192ad1a98926592c24d4eea2a2d1e02593a50001d3b48a65aba4133a5c733`.

The minimap drag path `0x00460EC2` executes through its shipped address with
fourteen native snapshots. The runner replaces surface selection, minimap border
drawing, distance reset, `GetCapture` and `ReleaseCapture`. It compares the
complete ordered trace and all `0x60` bytes of minimap state. Coverage includes
inactive and unchanged objects, signed non-grid movement, left/right/top/bottom
clamping, out-of-bounds reset and recapture, matching and nonmatching capture
windows, high-bit active flags, and 32-bit anchor subtraction.

```powershell
python tools\run_window_object_drag_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\window_object_drag_probe.exe `
  --output verification\window-object-drag.json
```

All fourteen snapshots match with output SHA-256
`0be8822c6a445c20d6099b3a8ead2651d3a24bdc94503c5e13e86b2678b5891c`.

The map reachable-area renderer `0x0044A436` executes through its shipped
address with nine native snapshots. The runner replaces surface selection,
surface mode, surface configuration and rectangle drawing while leaving the
real unit-record reads and state helpers in place. It compares the complete
ordered draw trace. Coverage includes the no-unit path, all color groups, the
state value above three folding back to group zero, both individual and combined
overlay mask bits, nonconfigured records, the final record at index `0x72`, and
nonzero map offsets applied to multiple records.

```powershell
python tools\run_map_reachable_area_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_reachable_area_probe.exe `
  --output verification\map-reachable-area.json
```

All nine snapshots match with output SHA-256
`861b24cb1b4c6d2e442201f47b604ab0c23740d52ab27ec524fd7a65b8bd71c1`.

The full map-initialization path `0x0044A88A` executes through its shipped
address with six native snapshots. The runner replaces surface state, frame
locking, the fixed-container lookup, bitmap drawing, nested reachable-area and
viewport rendering, and `SetActiveWindow`, while retaining the real signed map
dimension reads and arithmetic. Coverage includes zero and exact-cell extents,
truncated fractional cells, multiple nonzero map offsets, signed-negative
dimensions, high-bit 32-bit multiply wrap, the cleared saved-viewport flag and
the exact final restore/activation order.

```powershell
python tools\run_map_initialization_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_initialization_probe.exe `
  --output verification\map-initialization.json
```

All six snapshots match with output SHA-256
`4f0f2336220f9dace661e0b63fd8c849c4e989b5b313688968b1522b63400077`.

The map phase transition `0x0044AC28` executes through its shipped address with
thirteen native snapshots. The runner replaces checkerboard initialization,
message pumping, map-column refresh, frame locking, text rendering, timing waits,
unit action-mask clearing, map rebuilding and camera restoration while retaining
the original signed division, byte narrowing, threshold branches, formatting,
loops and call order. It compares the full ordered trace plus `0x520` state,
camera and all `0x73` unit records. Coverage includes friendly and enemy passes,
thresholds below and at `0x2D0` and `0x3C0`, final and two-digit rounds,
positive and negative phase flags, preserved and cleared action masks,
signed-negative camera coordinates and 32-bit client-rectangle wrapping.

```powershell
python tools\run_map_phase_transition_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\map_phase_transition_probe.exe `
  --output verification\map-phase-transition.json
```

All thirteen snapshots match with output SHA-256
`2cf97eb6c9bea0c2eb9a1f132f8847df47d9936459160d96e1e8e53310af339b`.

The small-map window initializer `0x0044A971` executes through its shipped
address with ten native snapshots. The runner replaces the local resource
lifecycle, `SMLMAP.E5` open/decode/close path, texture-container lookup,
work-area query and the Win32 geometry/text imports. It compares the complete
ordered call trace and all `0x520` state bytes. Coverage includes the text-height
correction and no-correction branches, the exact one-eighth threshold, right
edge clamping, signed-negative extents, high-bit dimensions and 32-bit rectangle
wrapping.

```powershell
python tools\run_map_window_geometry_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\map_window_geometry_probe.exe `
  --output verification\map-window-geometry.json
```

All ten snapshots match with output SHA-256
`fb2935b7dee5d3515c1c287902c83173d0345d5ed7d3cc09a87b19a365d70f4f`.

The inactive-unit cleanup `0x0044CC03` executes through its shipped address
with twelve native snapshots. The runner seeds all `0x73` fixed unit records and
replaces only `0x00441744`, comparing the exact ordered reset trace. Coverage
includes the zero and `0x72` boundaries, mixed record types, nonzero low, high
and high-bit count fields, shuffled source order and adjacent filtering:

```powershell
python tools\run_inactive_unit_cleanup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\inactive_unit_cleanup_probe.exe `
  --output verification\inactive-unit-cleanup.json
```

All twelve snapshots match with output SHA-256
`69b7092cf14113d941d439659ef4ca034b0ea46507f2eb28bbc840a8165720a9`.

The termination bridge `0x0048286E` executes through its shipped address with
five native snapshots. The runner replaces only `0x00482770`; the vectors cover
zero invocations, one and three invocations, and zero, high-bit and
`0xDEADBEEF` return values:

```powershell
python tools\run_runtime_abort_bridge_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\runtime_abort_bridge_probe.exe `
  --output verification\runtime-abort-bridge.json
```

All five snapshots match with output SHA-256
`7a00dc31d68eddf72d45d4151894702e8a27983030db5c1c8f55273b04b846fd`.

The main abort entry `0x00482770` and CRT `_abort` `0x00483E80` execute
through their shipped addresses with six native snapshots. The runner replaces
the exception callback slot, CRT abort entry, runtime-error notification,
signal dispatch and process exit with returning hooks. It compares callback
presence, ordered call traces, the fixed category/signal/status arguments and
the complete final EAX values. Coverage includes absent and present callbacks,
repeated invocations, zero, high-bit and nonzero hook results:

```powershell
python tools\run_runtime_termination_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\runtime_termination_probe.exe `
  --output verification\runtime-termination.json
```

All six snapshots match with output SHA-256
`b01eede035a9853f9fb9a95d98cf3d3d5d220792a2a3d2aca140f71a5df43a3f`.

The action-dialog command filler `0x00466A73` executes through its shipped
address with four native snapshots. The runner replaces the key-binding query,
window-control notification and action-record insertion callbacks, then
compares all seventeen binding probes, the complete `0x88`-byte record buffer,
ordered notification/insertion traces and the returned inserted count. Coverage
includes no bindings, both boundary commands, all commands and alternating
commands with high-bit action-index wrapping:

```powershell
python tools\run_action_dialog_command_fill_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_command_fill_probe.exe `
  --output verification\action-dialog-command-fill.json
```

All four snapshots match with output SHA-256
`c9b6024b2615da9a2181be793fa15a5583ae3ba468c3330cd8c686398dfac3e7`.

The unit-status transfer pair `0x0042A5C3` and `0x0042A766` executes through
both shipped addresses with six native snapshots. The runner compares the full
`0x40`-byte source and destination buffers plus the returned `+0x24` pointer.
Coverage includes every sparse field, preserved gaps, low and high initialized
destinations, wrapping arithmetic and high-bit values:

```powershell
python tools\run_unit_status_transfer_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\unit_status_transfer_probe.exe `
  --output verification\unit-status-transfer.json
```

All six snapshots match with output SHA-256
`f804878c6fb2b244e5b78fca6704d56cde87b0c2a1592d506cfb5e0507ccd2b4`.

The status-record step at `0x0042A4F5` executes through its native thiscall
`ret 4` boundary with seven snapshots. The runner seeds the map container and
two-dimensional footprint, then compares the return value, all `0x40` record
bytes after pointer normalization, the complete `0x100`-byte template buffer
and preservation of the template pointer. Coverage includes index advancement,
count wrap, zero count, a blocked footprint, out-of-bounds placement and a
stack direction whose upper 16 bits must be ignored:

```powershell
python tools\run_status_record_step_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_record_step_probe.exe `
  --output verification\status-record-step.json
```

All seven snapshots match with output SHA-256
`72caceb9ff23b4adf81309c2d17f7755aff6492cfc42bbb3250251226fa14ae5`.

The status-record stream parser at `0x0042A361` executes through its native
thiscall boundary with ten snapshots. The runner replaces the fixed container
entry at `0x0047FA40`, byte-table reader `0x00427F04`, byte-table advance
`0x00427F2E` and movement step `0x0042A4F5`, recording each callback in order.
It compares complete `0x40`-byte records, normalized return kinds and exact
container/read/step/advance order across counter promotion, immediate and
deferred termination, movement and direction commands, unrecognized command
classes, offset wrapping and truncated offset words:

```powershell
python tools\run_status_record_stream_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_record_stream_probe.exe `
  --output verification\status-record-stream.json
```

All ten snapshots match with output SHA-256
`180ead6100c23809d7413ac455f48b7e133c79688c4b6864febf9c63daa5f990`.

The grid-state reset at `0x004297CA` is now covered by the grid-table runner.
The native process allocates a full backing container, places its data pointer
at the container base and invokes the shipped reset through its original
address. The snapshot compares the complete `0x1F40` flag block, the full
returned `0x9C50` map extent including its preserved final 16 bytes, all
published geometry/state words and four pointer aliases normalized to the
container base. This case also guards the recovered `0x9C50` container offset:
the post-reset pointers are `0x4E28`, `0x61EC`, `0x61EC`, `0x61EC` rather than
zero-relative grid offsets. All twelve vectors in the grid-table suite match;
output SHA-256 is
`a09fc529da892f07502865396c1958b0b84acf48e0b4a09ed8d7f269a5b17907`.

The map-resource loader `0x00428857` executes through its shipped address with
all 256 possible selector bytes. The runner replaces the ten calls in the
recovered function and compares the complete ordered trace, the 16-bit decode
index after wraparound, the mapped word written at the queried `0x4AEB38`
container base and preservation of the adjacent container word. This exhaustive
selector sweep caught a native table tail that the initial transcription had
truncated by seven `0xFF` entries; the readable implementation now carries the
complete native 256-byte table:

```powershell
python tools\run_map_resource_loading_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_resource_loading_probe.exe `
  --output verification\map-resource-loading.json
```

All 256 snapshots match with output SHA-256
`b4c4647c24b9e6f37a89de559b5c9c1c28de30f941eb8c1231485850ce194b62`.

The status-window setup chain executes the shipped functions `0x00419D22`,
`0x00419EC4`, `0x00419EED` and `0x00419F22`. Fourteen vectors cover empty and
nonempty message ranges, both class passes, selectors `0..3` and the
out-of-range no-op, existing and missing dialog handles, both wait modes and
partial receiver state. The runner replaces only native Win32/message,
dialog-creation, timing and action-table boundaries and compares the complete
ordered call trace, return values and all `0x40` receiver bytes. All fourteen
snapshots match with output SHA-256
`c88e342f7ba2d993fe9d93415f5f1590f69dfe92503458c294dd99321bd2f2f5`.

The runtime world reset `0x00429FF6` executes through its shipped address with
six vectors. The runner replaces only `LoadCursorA`, `SetCursor` and the five
verified native dependencies. It compares the loaded cursor handle, both set
cursor arguments, all callback ordering, and final values of `0x00498070`,
`0x0049CEE4` and `0x0049CEE0`. All six snapshots match with output SHA-256
`1564058786267f7c83b951c412ca6584057d1a78ab9ef6c26d7efa7cc8710f82`.

The status-world transition `0x0042A054` executes through its shipped address
with nine vectors. The runner replaces the scene-byte reader, container lookup,
record lookup, unit-status unpack, every field reader and the marker clearer,
the identifier classifier, record creation and the final map/palette/text/window
callbacks. It compares the complete ordered callback trace, low-16-bit
identifier semantics, the full sentinel, all 128 records, the full source
container, both text buffers and the final scene-mode byte. Cases include
inactive mode, no matches, all matches, alternating matches, first/middle/last
matches, valid and invalid high nibbles, and all-zero/all-`0xFF` seeds:

```powershell
python tools\run_status_world_transition_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\status_world_transition_probe.exe `
  --output verification\status-world-transition.json
```

All nine snapshots match with output SHA-256
`7eb9eeb829065a584ac2f3fcfdd25b75c77297162ffbc889f863e86f88602cb1`.

The status battle-layout switch `0x0042739B` executes through its shipped
address with eleven vectors. The runner replaces the fixed table clear, map
container reads, tile lookup, record creation/initialization, coordinate
transform and all selector stores, then compares the complete ordered callback
trace and all `0x70` selector bytes. Cases cover empty dimensions, inactive and
active cells, `0xFF` low bytes, early sentinel termination, every `F100` to
`F800` slot, mixed slots, the independent `F900` path and invalid tile values:

```powershell
python tools\run_status_battle_layout_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\status_battle_layout_probe.exe `
  --output verification\status-battle-layout.json
```

All eleven snapshots match with output SHA-256
`1da97a202c9ea0e37e638bb2424560f462c5c81d5f2301a0eda0e17c9331887f`.

The status-record retirement path `0x00429D44` executes through its shipped
address with ten vectors. The runner seeds the complete `0x40`-byte record and
global action mask `0x498070`, invokes the original function, and compares every
record byte plus the final mask. Cases include valid slots zero through `0x1F`,
out-of-range slots `0x20` and `0xFFFF`, sparse masks, and all-zero/all-one
states:

```powershell
python tools\run_status_record_finish_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\status_record_finish_probe.exe `
  --output verification\status-record-finish.json
```

All ten snapshots match with output SHA-256
`f12ba9c4a249c7c66e8dd6b766d63360684d5097dc7bf7cae5dd728306ef3b72`.

The status-record maintenance loop `0x00429C95` executes through its shipped
address with eight vectors. Each vector seeds all `0x80` fixed records, calls
the original routine, and compares the complete `0x2000`-byte table and global
mask. Cases cover marker filtering, non-two immediate retirement, continuing
and immediately finished state-two streams, alternating records, first/last
boundaries and sparse markers:

```powershell
python tools\run_status_record_maintenance_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\status_record_maintenance_probe.exe `
  --output verification\status-record-maintenance.json
```

All eight snapshots match with output SHA-256
`4feca82b5c089b131c85d0792258f5f04b72f763d1ed7e16fafa23cfd8a60495`.

The status occupancy check `0x004295A6` executes through its shipped address
with thirteen vectors. The runner replaces only the map rectangle probe, seeds
all 128 fixed status records and both excluded-index globals, then compares the
low-word result and the complete six-argument probe trace. Cases cover blocked
terrain, disabled unit checks, center and edge overlaps, adjacent coordinates,
both exclusion indices, valid/invalid map boundaries and derived probe
arguments:

```powershell
python tools\run_status_occupancy_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\status_occupancy_probe.exe `
  --output verification\status-occupancy.json
```

All thirteen snapshots match with output SHA-256
`bb0f0794096abbcd37993c3aa5a91d5ef8bb6382fe428eafff5184e0967077ac`.

The status pair-direction path `0x00429AF7` executes through its shipped
address with eight vectors. The runner replaces the `+0x2E` reader and endpoint
classifier with trace callbacks, seeds both complete records, and compares the
exact call path and argument words. Cases cover equal and unequal x/y pairs,
high-bit coordinates, wrapped values and the equal-coordinate state-read branch.
The downstream scene-selection differential also confirms that callers observe
the final dependent call's low AX word, so the readable implementation now
returns that value instead of discarding it:

```powershell
python tools\run_status_pair_direction_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\status_pair_direction_probe.exe `
  --output verification\status-pair-direction.json
```

All eight snapshots match with output SHA-256
`5c53a8ab6cf2693d01c38c6702cceb114e1397770bad699def385f42eb4339c1`.

The dialog-tracking pair `0x0046D0F8` and `0x0046D22E` executes through its
shipped addresses with seventeen vectors. The runner mutes native audio imports,
replaces tracker allocation, initialization, registration and lookup with trace
callbacks, and builds a live receiver vtable for all eight dispatch slots. It
compares lookup hit/miss behavior, holder mutation, exact vtable order, the
conditional bold update, both reparent paths, the repaint path and every
preserved result:

```powershell
python tools\run_dialog_tracking_procedures_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\dialog_tracking_procedures_probe.exe `
  --output verification\dialog-tracking-procedures.json
```

All seventeen snapshots match with output SHA-256
`49ed3bc9b723e6f6591e32585827fd8517df528058637f3e059e833164854cd3`.

The simple dialog forwarders `0x0044049E`, `0x0045BAB4`, `0x004350C0` and
`0x00425BE0` execute through their shipped addresses with ten vectors. The
runner mutes native audio imports, replaces the four called procedures with
argument traces, supplies live receiver and stack-pair objects, and compares
the exact forwarded words. The `0x004350C0` cases specifically preserve the
native partial-register behavior: only the low byte of the pair address and
the low byte of the second argument are replaced before the four arguments are
pushed, while `0x00442B03` receives the original first argument and second
argument as its final two words:

```powershell
python tools\run_simple_dialog_forwarders_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\simple_dialog_forwarders_probe.exe `
  --output verification\simple-dialog-forwarders.json
```

All ten snapshots match with output SHA-256
`f2f34db59d95a3ed33c9b995a865fe5afa0ea3d4900c06ac1d360d1c5abdf407`.

The action-class predicates `0x0043FF6E`, `0x004400A2`, `0x004400E1` and
`0x0044015A` execute through their shipped addresses with fifty-three vectors.
The runner replaces the action-class reader, score reader and byte-mask
predicate with exact call traces, then compares results and side effects. Cases
cover high bits in the class return, every relevant class byte through twenty
plus `0xFF`, unsigned division boundaries at scores zero, four, five, nine, ten
and `0xFFFFFFFF`, record-index wrapping, and mask outcomes through both zero and
high nonzero values. The suite also proves that the incoming stack argument to
`0x0044015A` is not forwarded to `0x0040721B`:

```powershell
python tools\run_action_class_predicates_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_class_predicates_probe.exe `
  --output verification\action-class-predicates.json
```

All fifty-three snapshots match with output SHA-256
`cf22d0c3f531b8770353ef7c981c8335ef1235d5e9186f5e7aad63a959cc8806`.

The target-action availability check `0x004401A8` executes through its shipped
address with fourteen vectors. The runner replaces the map-container lookup,
class-byte read, action-code read and movement-cost read with ordered traces.
The cases distinguish the native `0xFF` branch, which bypasses the class check
and continues to movement cost, from a non-`0xFF` class index whose record byte
must be one. They also cover zero-width and 255-width coordinate arithmetic,
action-code truncation, high register bits in the cost result and every
short-circuit boundary:

```powershell
python tools\run_action_target_availability_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_target_availability_probe.exe `
  --output verification\action-target-availability.json
```

All fourteen snapshots match with output SHA-256
`85b64a997872880981c3e3ca77eabb8f46e27d82b722ee70e4e108acfe761d45`.

The neighbor-occupancy check `0x004402FC` executes through its shipped address
with ten vectors. The runner replaces the class-position, direction-step and
pair-copy procedures with exact ordered traces and the occupant lookup with a
full-width returning callback. Cases cover target `0xFF`, all-empty neighbors,
each of the four match positions, no match, target truncation, an occupant
result with nonzero high bytes, and a valid `y` coordinate of zero:

```powershell
python tools\run_action_neighbor_occupancy_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_neighbor_occupancy_probe.exe `
  --output verification\action-neighbor-occupancy.json
```

All ten snapshots match with output SHA-256
`d5abeb619f4202e6bf9eedcc1fbcdca25fbcfeca27c90093f1b602b1db0e8900`.

The neighbor-decision check `0x00440252` executes through its shipped address
with fourteen vectors. The runner replaces the occupancy, pair-comparison,
state-read, pair-copy and state-store procedures with ordered callbacks. Cases
cover nonzero full occupancy results, hidden high bits in both packed arguments,
matching and mismatching coordinates, first-state `0`, `1`, `3`, `4` and hidden
high bytes, distinct first and second state reads, nonzero high comparison bits,
and the complete twenty-byte receiver before/after snapshot:

```powershell
python tools\run_action_neighbor_decision_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_neighbor_decision_probe.exe `
  --output verification\action-neighbor-decision.json
```

All fourteen snapshots match with output SHA-256
`5dd2a9b2b3620a6a5565e3c373f7b1e2d3c309ef62bd40304a9d48b717c1031b`.

The bounded-parameter dispatcher `0x00406F54` executes through its shipped
address with twenty-one vectors. Cases cover selectors hidden above the low
byte, every selector from zero through seven, values immediately below, at and
above each limit, and `0xFFFFFFFF` for both unsigned byte and dword clamping.
Each snapshot compares the complete `0x24`-byte receiver after the call:

```powershell
python tools\run_bounded_parameters_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\bounded_parameters_probe.exe `
  --output verification\bounded-parameters.json
```

All twenty-one snapshots match with output SHA-256
`7eeb22eb151efea759325d7ef7ccb61151f0d66343da773b97192749705ee150`.

The editor-condition refresh `0x00449CAE` executes through its shipped address
with four vectors. The runner traces the predicate and both conditional calls,
covering zero, one, hidden high nonzero and `0xFFFFFFFF` predicate results while
comparing exact fixed receivers and call order:

```powershell
python tools\run_editor_condition_refresh_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\editor_condition_refresh_probe.exe `
  --output verification\editor-condition-refresh.json
```

All four snapshots match with output SHA-256
`a8ccce6208abdc10801a04ca51390b06522f4a7ee949e53cd7c05fdb0a8e38c8`.

The cursor-field refresh `0x00453EA8` executes through its shipped address with
five vectors. The runner traces the fixed tracker poll and both ordered field
reads, then compares the 24-byte receiver region around `+0x1B70`. Cases cover
zero, small, high-bit, wrapped and mixed 32-bit values:

```powershell
python tools\run_cursor_field_refresh_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\cursor_field_refresh_probe.exe `
  --output verification\cursor-field-refresh.json
```

All five snapshots match with output SHA-256
`c0a4df27bffe7cfb54daf63a44367f23f294c77d77a555d2277604f0f6219d58`.

The object-storage initializer `0x0044F8A0` executes through its shipped
address with five vectors. The native probe replaces the range-repeat entry
and the final identity helper, assert-checks the callback against
`0x0044F940`, and compares all `0x524` bytes after the two dword clears. The
runner distinguishes the expected identity callback from any unexpected
callback instead of treating a test-stub address as native evidence:

```powershell
python tools\run_object_storage_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\object_storage_initialization_probe.exe `
  --output verification\object-storage-initialization.json
```

All five snapshots match with output SHA-256
`2bb9a396f5d7ae81e49e1f24dcd0ee5ffde66d51e75b7570954fdd88ecabbf3e`.

The record-stream codec batch verifies unit encode/decode `0x0044F153` and
`0x0044F384` together with class encode/decode `0x00442BF6` and `0x00442E26`.
Four native snapshots compare return pointers, all `0x4F2` encoded unit bytes,
all `0x520` decoded unit bytes, the complete `0x1A` class stream and all `0x24`
decoded class bytes. Inputs cover zero, low, alternating and all-ones byte
patterns:

```powershell
python tools\run_record_stream_codecs_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\record_stream_codecs_probe.exe `
  --output verification\record-stream-codecs.json
```

All four snapshots match with output SHA-256
`b9c3979babd2af0579d2ef5efb3e1ffc74b8c4223d0bab43bcc7af665e4704bd`.

The state-stream persistence pair verifies write entry `0x0044F5BE` and read
entry `0x0044F6E6`. Four native snapshots compare the exact cursor-mode order,
file read/write offsets and sizes, the complete `0x1703`-byte encoded payload,
all `0x520` decoded unit bytes, all 115 decoded `0x24`-byte class records and
the `0x640` map region. The runner also exposed and locked down the distinct
`0x0E` cdecl cursor transition before correcting the two entry directions:

```powershell
python tools\run_state_stream_persistence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\state_stream_persistence_probe.exe `
  --output verification\state-stream-persistence.json
```

All four snapshots match with output SHA-256
`8ba7a1fca7e629b1646ebcef084bd663a948ab71294f855b3b889596b9310c64`.

The map-selection clamp `0x0044FC4B` is verified with twenty native snapshots.
Cases cover no selected record, selected records outside and inside the visible
rectangle, left/right width correction, vertical walking, camera-coordinate
wraparound, zero and all-ones width values, and small visible extents. The
runner also locks the repeated camera reads and the native width-based vertical
boundary read:

```powershell
python tools\run_map_selection_clamp_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\map_selection_clamp_probe.exe `
  --output verification\map-selection-clamp.json
```

All twenty snapshots match with output SHA-256
`c22405d0634d59204ab77d85cb69cfa22f789274bfd054e4e9b373470368ab03`.

The unit-coordinate label `0x0044FAF1` is verified with sixteen native
snapshots. The runner replaces every dependency edge reached by the function and
compares the exact record, string-length, camera, formatter, viewport, text-state,
move, frame and draw event sequence. Cases cover zero values and a masked high
unit index, low and maximum values, negative and equal/past X/Y bounds, signed
negative pixel division, camera wraparound, a wrapped extent, low-byte color and
shadow truncation, and one-pixel viewport extents:

```powershell
python tools\run_unit_coordinate_label_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\unit_coordinate_label_probe.exe `
  --output verification\unit-coordinate-label.json
```

All sixteen snapshots match with output SHA-256
`b6b0e2f6f7c8a894d3db34820846263eda858bb1b200e5dda94a0d154a1ef1c7`.

The dialog constructor `0x0041C260`, save entry `0x0041A466` and load entry
`0x0041A347` are verified with sixteen native snapshots. The constructor is
executed through its shipped entry before any replacement is installed and
compares all `0x280` object bytes across four seed patterns. Both entry suites
cover the busy gate, negative, zero, nine, ten and high-bit dialog results,
mode arguments 0 and 1, and destruction after both result branches:

```powershell
python tools\run_save_dialog_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\save_dialog_probe.exe `
  --output verification\save-dialog.json
```

All sixteen snapshots match with output SHA-256
`612c4befc55bf11343f0d1c2a86103f0cbe8710af7586b9eeb23e80b900ab70e`.

The load-success continuation `0x0041A3F9` is verified with eleven native
snapshots. It compares the mode read before the dialog call, the cancellation
branch with no UI cleanup, the mandatory menu update after success, low-byte
truncation for selectors `0x102` and `0x103`, the mode-2 fixed status
clear/fade/close order, the mode-3 fixed receiver and byte value 5, and
the unmodified return of high-bit and negative dialog results:

```powershell
python tools\run_load_state_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\load_state_sequence_probe.exe `
  --output verification\load-state-sequence.json
```

All eleven snapshots match with output SHA-256
`1ae73e430b5e076b809520ff26330ea46ab2572a97d39a33d4a10793f2e6569b`.

The status UI toggle `0x00449DE6` is verified with seven native snapshots. The
suite mutates the configuration field after either the border or menu call to
prove that the native function performs three independent reads and passes each
fresh value to the next consumer. It also verifies the unused second argument
of `0x0047BC88` and the zero-flag clear path:

```powershell
python tools\run_status_ui_toggle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\status_ui_toggle_probe.exe `
  --output verification\status-ui-toggle.json
```

All seven snapshots match with output SHA-256
`c8b4ab9cd8b5a244f3fedbe61b00ef3dbdc397170e8037ee315c39d3b9e1d78d`.

The popup-window toggle `0x00449D96` is verified with five native snapshots.
The vectors cover mode rejection, already-visible and hidden branches, and
handle changes performed inside the visibility callback to prove that the
native code rereads `0x004B5FD8` before the chosen action. Trace comparison
includes the exact render/show/render order and show command 5:

```powershell
python tools\run_popup_window_toggle_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\popup_window_toggle_probe.exe `
  --output verification\popup-window-toggle.json
```

All five snapshots match with output SHA-256
`fcb9b2bb5b039ca879b7ada74cc01ed623cd351ad5be98cef6adfe8d3a738c83`.

The configuration-dialog sequence `0x0046838C` is verified with three native
snapshots. Instrumented constructor/open/destroy edges prove the exact
`0xEA4`-byte stack-object lifetime, receiver identity, instance/parent argument
order and the mandatory destruction after modal return:

```powershell
python tools\run_configuration_dialog_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\configuration_dialog_sequence_probe.exe `
  --output verification\configuration-dialog-sequence.json
```

All three snapshots match with output SHA-256
`246551fb02cc6f198591efb79ec363217392654e3cd9b0cb10625fd5a9c718b7`.

The save-prompt sequence `0x0044ED5B` is verified with four native snapshots.
The suite compares surface/palette refresh order, fixed mode receiver
`0x004AC63C`, fixed mode `4`, title mode `1`, text pointer `0x0048E210`, the
conditional save call and the unconditional final text initialization:

```powershell
python tools\run_save_prompt_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\save_prompt_sequence_probe.exe `
  --output verification\save-prompt-sequence.json
```

All four snapshots match with output SHA-256
`ff2fda36601bc06b10ccbea1597ab476840a32c8d20d2ac1144075367bb5c2d1`.

The battle-phase processor `0x0044EBFD` is verified with five native snapshots.
The runner replaces every dependency edge, seeds the game-window slot separately
for each vector and compares the complete title/menu/overlay/dialog/UpdateWindow,
sequence, 35-unit scan, action-index/configuration/read/saturation/store, reset
and final-sequence trace. Coverage includes inactive and active receivers,
sequence terminals 2 and 4, no units, low-and-wrapped unit masks, mixed units
and all 35 scanned units:

```powershell
python tools\run_battle_phase_process_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\battle_phase_process_probe.exe `
  --output verification\battle-phase-process.json
```

All five snapshots match with output SHA-256
`7b5f824f6c3b8c45c45c038f8702e598c3a004a4625f48d6496c1b0e25126c7e`.

The cursor initialization function `0x00425FE0` is verified with six native
snapshots. The runner replaces its `ClientToScreen`, `SetCursorPos` and
`SetCursor` import slots and seeds both the game-window global and fixed cursor
table. It compares the complete event order, screen-point mutation, final
0x20-byte receiver and return value across success, failure, signed, high-bit,
null-cursor and boundary cases:

```powershell
python tools\run_cursor_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\cursor_initialization_probe.exe `
  --output verification\cursor-initialization.json
```

All six snapshots match with output SHA-256
`82a072655447e5bfd7e2b7fed974bfcef398b503f6700f79ade632a6ffa7c159`.

The cursor resource table `0x00425C60` is verified with six native snapshots.
The runner replaces `LoadCursorA` through its import slot and seeds the program
instance and all 24 table entries. It compares every resource identifier,
instance/null-instance selection, loaded pointer, first-failure short circuit,
untouched trailing entries and return value:

```powershell
python tools\run_cursor_resource_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\cursor_resource_loading_probe.exe `
  --output verification\cursor-resource-loading.json
```

All six snapshots match with output SHA-256
`f84a4ac237c7e4100dc6b1335c3acc69d2639d2f084eef72f828ce8f9eab9d6b`.

The dialog message forwarders `0x0046EA8E`, `0x0046EB6B` and `0x0046F2E7` are
verified with ten native snapshots. The runner replaces both `GetDlgItem` and
`EndDialog`, installs callbacks in the two original virtual slots, and compares
the exact event order, fixed and forwarded parameters, WM_COMMAND end-dialog low-word
masking, high-bit pointers and complete return values:

```powershell
python tools\run_dialog_message_forwarders_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --cxx-probe build-win32\Release\dialog_message_forwarders_probe.exe `
  --output reference\manifests\dialog-message-forwarders-differential.json
```

All ten snapshots match with output SHA-256
`71c93c3e06fe345d6f0f707c230c827d89fc1615db1da29bb2a7486f8872e246`.

The dialog window activation pair `0x0046E70C` and `0x0046E9F9` is verified with
eight native snapshots. The runner replaces `IsWindowEnabled`, `EnableWindow` and
`IsWindow`, intercepts tracker attachment `0x0046280A` and lookup `0x0046D1D5`,
and installs a callback in virtual slot `+0x24`. It compares the exact event
order, receiver `+0x14`, pointer normalization, high-bit values and strict
one-or-zero result mapping:

```powershell
python tools\run_dialog_window_activation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_window_activation_probe.exe `
  --output reference\manifests\dialog-window-activation-differential.json
```

All eight snapshots match with output SHA-256
`0c094126935690ad47af785dfbf419932f5d4ae465d7cf99884323ecb6255f81`.

The dialog control actions `0x0046DB13`, `0x0046DD05` and `0x0046E32E` are
verified with twelve native snapshots. The runner replaces the fixed
message-forwarding routine, the deadline setter and waiter, the sound reset path
and the `EndDialog` import, and installs a callback in virtual slot `+0x28`. It
compares command low-word filtering, full argument forwarding, event order,
mode-dependent sound selection, both close paths, quantity-byte dialog results
and high-bit values:

```powershell
python tools\run_dialog_control_actions_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_control_actions_probe.exe `
  --output reference\manifests\dialog-control-actions-differential.json
```

All twelve snapshots match with output SHA-256
`8e24ef33d92ca4bf232f752d754dc27d8450eabb105b56a357e371a41d8be0f1`.

The dialog owner message forwarder `0x0046E3C8` is verified with eleven native
snapshots. The runner replaces `SendMessageA`, `GetActiveWindow`,
`SetActiveWindow`, the owner lookup and owner-window access, then installs the
outer virtual method. Cases cover both system-command child notifications,
primary and secondary command routing, send-then-dispatch messages, same and
multi-level owner activation, generic dispatch and high-bit arguments:

```powershell
python tools\run_dialog_owner_forwarding_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_owner_forwarding_probe.exe `
  --output reference\manifests\dialog-owner-forwarding-differential.json
```

All eleven snapshots match with output SHA-256
`06b309f62d8e0ef3489e06a3cb7d8c14d001db179a1fbfd5bf2d096abec8b919`.

The dialog positioning helper `0x0046DB60` is verified with eight native
snapshots. The runner replaces `GetWindowRect` and `SetWindowPos`, seeds the fixed
main-window global, and supplies the already verified nested-field boundary.
Cases cover ordinary centering, child-bottom clamping, negative coordinates,
truncating division, high-bit coordinates and wrapping numerator arithmetic:

```powershell
python tools\run_dialog_window_positioning_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_window_positioning_probe.exe `
  --output reference\manifests\dialog-window-positioning-differential.json
```

All eight snapshots match with output SHA-256
`b3ae194fdd3f168a8accf1f640ce7de9278a3c9748e232961f4fba73beab1154`.

The unit-detail dialog initializer `0x0046F034` is verified with eight native
snapshots. The runner replaces the class-band and dialog-entry boundaries, seeds
the fixed game-window global, and compares the complete `+0x0C` through `+0x13`
state bytes plus both injected events. Cases cover bands zero through three and
`0xFF`, byte truncation, high-bit selection values and high-bit parent handles:

```powershell
python tools\run_unit_detail_dialog_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\unit_detail_dialog_probe.exe `
  --output reference\manifests\unit-detail-dialog-differential.json
```

All eight snapshots match with output SHA-256
`332d63000ab03563a581fb68ca420a84c8dea3d2d46d630a15ce60b76fdf78ef`.

The unit-detail population `fill_unit_detail_dialog` is verified with twelve
native snapshots. The runner substitutes the resource record loader, the two
nested-band calls, class and cost selectors, both label formatters, availability
and skill-row selectors, the skill-row byte boundary, plus `SetDlgItemTextA`,
`GetDlgItem`, `ShowWindow`, `SetDlgItemInt` and `EnableWindow`. It compares the
full call order and arguments for hidden and visible quantity controls, the
`0xFF` cost text branch, all level bands, availability match and wildcard paths,
high-bit unit indices, quantity truncation and every distinct mapped skill
control. The original classifier remains unmodified in the native run:

```powershell
python tools\run_unit_detail_dialog_population_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\unit_detail_dialog_population_probe.exe `
  --output verification\unit-detail-dialog-population.json
```

All twelve snapshots match with output SHA-256
`b86f843de13c204e48a5da71848205655d0e28773b5613069ad83a2c6a0a4f74`.

The session lifecycle cleanup `0x0044F053` is verified with nine native
snapshots. The runner replaces every internal call edge reached by the procedure
and the `ShowWindow` import, while preserving the original direct global reads
and writes for the saved mode, dismissed flag and fixed window. It compares the
resume/reset branch, the queue gate after initialization, two- and three-entry
drain sequences, exact fixed scene and title receivers, the weather, overlay,
receiver-pair, notice and title activation order, status bit `0x8000`, viewport
clearing and the state byte read after the final cleanup callback:

```powershell
python tools\run_session_lifecycle_cleanup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\session_lifecycle_cleanup_probe.exe `
  --output verification\session-lifecycle-cleanup.json
```

All nine snapshots match with output SHA-256
`dcaa8d31bb6f5903336ef853018c7d7509ab6759d83be78b5f1ac56a2b2da725`.

The rich-edit message dispatcher `0x0046EBC7` and mode switch `0x0046EDBA` are
verified with eleven native snapshots. The runner supplies the two inline editor
objects at receiver `+0x18` and `+0x68`, replaces their virtual slot `+0x24`
callbacks and the outer slot `+0x04`, and substitutes the window getter,
visibility query, show call, sound-control update and `SendMessageA`. Vectors
cover both mode directions, visible and hidden windows, byte truncation, first
and second editor message consumption, the exact signed `-0x227` notification
code, both returned switch modes, notification mismatch and generic fallback:

```powershell
python tools\run_rich_edit_mode_switch_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\rich_edit_mode_switch_probe.exe `
  --output reference\manifests\rich-edit-mode-switch-differential.json
```

All eleven snapshots match with output SHA-256
`778c36f0fd76cd290fa3afb8423b3e84f31e1fc28701043a4b5af8aa2f059d16`.

The dual-panel initializer `0x0046EC96` is verified with six native snapshots.
The runner supplies both inline editor objects, replaces their slot `+0x24`
callbacks, and substitutes window centering, tracker installation, mode
switching, `GetDlgItem`, `wsprintfA` and `SendMessageA`. It compares the complete
control lookup and initialization order, both fixed label formats, the
sixteen-byte `0x1307` payload and text pointers, the final `0x130C`, and the
initial mode-zero switch. Cases cover nonzero virtual results, null handles,
high-bit handles and distinct list/editor windows:

```powershell
python tools\run_rich_edit_dual_panel_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\rich_edit_dual_panel_probe.exe `
  --output reference\manifests\rich-edit-dual-panel-differential.json
```

All six snapshots match with output SHA-256
`32809fedf91e4a64fa47d8dea84278c8454f5eb96323dc3d9f1e048c74ac35e7`.

The embedded rich-edit modal initializer `0x0046EEE5` is verified with nine
native snapshots. The runner supplies the embedded editor at receiver `+0x0C`,
replaces its virtual slot `+0x24` callback and functions `0x004643DF` and
`0x004623A6`, and substitutes `GetDlgItem`, `GetWindowRect`, `ScreenToClient`
and `SetWindowPos`. It compares the exact lookup/initialization/resize order,
the ten-row argument, signed coordinate conversion and delta addition, control
flags `0xD`, outer-window flags `0xE`, result propagation and final centering.
The vectors cover zero and negative deltas, null controls, high-bit handles,
coordinate overflow and high-entropy return values:

```powershell
python tools\run_rich_edit_embedded_modal_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\rich_edit_embedded_modal_probe.exe `
  --output reference\manifests\rich-edit-embedded-modal-differential.json
```

All nine snapshots match with output SHA-256
`ea682a06ead701d7051554aed4000772f3dfb6ef468163f510eb1c9b8b672292`.

The embedded choice-dialog handler `0x0046F0AC` is verified with nine native
snapshots. The runner replaces both virtual receiver slots, functions
`0x00471FDE` and `0x0040D79C`, and `EndDialog`. It checks the editor-first
short circuit, item `0x2B`, the signed `< 200` gate for result `0x405`, the three
low selection bytes, exact end-dialog result and unconditional outer fallback.
Vectors include nested consumption, passthrough, negative and high-bit results,
the `199/200` boundary, zero and high-entropy values:

```powershell
python tools\run_rich_edit_choice_dialog_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\rich_edit_choice_dialog_probe.exe `
  --output reference\manifests\rich-edit-choice-dialog-differential.json
```

All nine snapshots match with output SHA-256
`5050e11ee267b2df324a0b930cc63c80bd972dda10658836bc1952b7e56a0e10`.

The rich-edit modal initializer `0x0046F161` is verified with eight native
snapshots. The runner replaces the fixed-field read, tracker installation,
two-column layout, action insertion, centering, the embedded virtual slot and
all eight dialog/window APIs. It compares the exact control lookup order,
`0x475` value, tracker holder, `0x5B1/0x3EB` child array, `0x130C`, disable and
show sequence, repeated editor control lookup, action-zero record pointer,
close-menu mutation, parent lookup and final centering:

```powershell
python tools\run_rich_edit_modal_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\rich_edit_modal_initialization_probe.exe `
  --output reference\manifests\rich-edit-modal-initialization-differential.json
```

All eight snapshots match with output SHA-256
`8b54dee92b8ebba49100678595bc10f04ec37317539a1ed03b438acff2c5671e`.

The dialog drag handler `0x0046E81F` is verified with eight native snapshots. The
runner replaces `GetCapture`, `ClientToScreen`, `SetWindowPos`, `SendMessageA`,
`SetCapture`, `LoadCursorA`, `SetCursor` and `ReleaseCapture`, seeds the native
drag globals, and compares every message branch, signed coordinate conversion,
event order and resulting cursor/origin state:

```powershell
python tools\run_dialog_drag_actions_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_drag_actions_probe.exe `
  --output reference\manifests\dialog-drag-actions-differential.json
```

All eight snapshots match with output SHA-256
`fc89f9a238da6ddf532f0d98ad0b477e8c22a2a959ff6e96a520138271f6fa89`.

The dialog fragment renderer `0x0046D43A` is verified with eight native
snapshots. The runner replaces every fixed draw primitive, seeds the native
window-width global and supplies empty, multiline, double-byte, overlong and
boundary-width fragment streams. It compares the complete surface/frame/background
event order, text origin, row pitch, y limit and native byte-count advancement:

```powershell
python tools\run_dialog_fragment_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_fragment_render_probe.exe `
  --output reference\manifests\dialog-fragment-render-differential.json
```

All eight snapshots match with output SHA-256
`ad0a19e319d06c72e2cb40feda9701b9aa01e6a599b1772dff452d524b5cf410`.

The dialog format renderer `0x0046DCBB` is verified with seven native snapshots.
The runner invokes the original variadic function with typed argument layouts and
replaces only `0x0046D43A`, capturing the exact formatted bytes and hidden
receiver. The cases cover literals, empty output, signed negative, unsigned large,
hexadecimal, string and three-argument percent formatting:

```powershell
python tools\run_dialog_format_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_format_render_probe.exe `
  --output reference\manifests\dialog-format-render-differential.json
```

All seven snapshots match with output SHA-256
`a11bdfe12420320c7970000bbe034f72dfd0350a29dc5e683158dcd675dc1c26`.

The purchase and sale prompt builder `0x0046DDE0` is verified with six native
snapshots. The runner replaces the two price helpers, entry identity and the
variadic dialog formatter, and invokes the original function through its native
thiscall entry. The cases cover both modes, zero and maximum quantities,
high-price values and 32-bit total wrapping. The native trace confirms that mode
zero uses `0x0040C7A9` with modifier zero and the `0x00486D88` sell format, while
nonzero mode uses `0x0040E070` and the `0x00486D68` buy format:

```powershell
python tools\run_dialog_purchase_message_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\dialog_purchase_message_probe.exe `
  --output reference\manifests\dialog-purchase-message-differential.json
```

All six snapshots match with output SHA-256
`d9a13f2b0f348fa1de86bf2ca3c46161ceadc7915b4e057d3b22db68b304c021`.

The rich-edit modal layout function `0x0046F335` is verified with eight native
snapshots. The runner replaces the complete GDI font and text-measurement path,
all dialog/window geometry APIs, child traversal and classification, style and
text mutation, focus, parent lookup and centering. The cases cover empty and
newline-delimited text, the one-character empty-line fallback, control growth,
shrink clamping, null and non-null captions, static/button filtering, unsorted
three-button placement and multiple default-focus buttons:

```powershell
python tools\run_rich_edit_modal_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\rich_edit_modal_layout_probe.exe `
  --output reference\manifests\rich-edit-modal-layout-differential.json
```

All eight snapshots match with output SHA-256
`df69dd1f7d20ea8696d695f5ba678032977d2f40be1b9aa8f1cfb90ba7ec5cd5`.

The unit-information preview chain at `0x0046FA85`, `0x0046FC40`,
`0x0046FD6F` and `0x0046FE96` is verified with eight native snapshots. The
runner invokes each original function through its native thiscall entry while
replacing the record selectors, tracker attachment, resource object, both LZSS
decoders, surface renderer, dialog controls, client-rectangle helper and every
Win32 geometry mutation. The cases cover both record refresh and standalone
preview calls, `0xFF` fallback indices, even and odd centering, and signed
32-bit coordinate overflow. Every call, argument, return path and ordering
matches:

```powershell
python tools\run_unit_info_preview_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\unit_info_preview_probe.exe `
  --output reference\manifests\unit-info-preview-differential.json
```

All eight snapshots match with output SHA-256
`231a1ffa38b5acf61f2f8fe0b133a19e62a8711c2779fc56d4f4572e5bb51c36`.

The scene render-loop suite executes the original `0x00401E5C` body while
replacing its sorting, collision, message, frame, layer, character-refresh,
record, cursor, timing, sound and deadline dependencies. Eight vectors compare
the complete `0x1000`-byte scene buffer and exact ordered trace. Coverage
includes the null-frame target early exit, empty layers with and without final
presentation, collision-gated capture, move-all capture, cursor suppression of
the per-layer wait, character refresh, two-layer ordering, sound restart and
final layer-zero presentation:

```powershell
python tools\run_scene_render_loop_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\scene_render_loop_probe.exe `
  --output reference\manifests\scene-render-loop-differential.json
```

All eight snapshots match with output SHA-256
`f8735f4eee2cfb21f88db56d835a2fd0d2b1a70a223d00c414831ad7d6ee24dc`.

The status-region dialog path `0x00449CEC` executes through its shipped address
with eight native snapshots. The runner replaces only the editor-mode predicate,
status UI toggle, title lookup, dialog presenter, render-frame count/release and
fixed-map center dependencies. It compares the exact ordered trace and final
frame lock count across inactive editor mode, the stage threshold, normal and
below-threshold titles, the empty fallback, 249-byte and 250-byte titles, and a
zero-frame-lock path:

```powershell
python tools\run_status_region_dialog_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\status_region_dialog_probe.exe `
  --output verification\status-region-dialog.json
```

All eight snapshots match with output SHA-256
`096d869f395ef571166211aa970541c6ade17aeec2cb2b968a35fc618dffe603`.

The shared map-region renderer `0x0045218F` executes through its shipped
address with twelve native snapshots. The runner replaces its fixed-container
lookup, map width, frame retain/release, message pump, occupancy predicate,
bitmap and marker calls, cursor selection, overlay dispatch and unit-sprite
dispatch. It compares the exact lookup offsets, pump order, per-cell arguments,
bitmap bytes, selection paths and row padding. Coverage includes empty regions,
clear cells, friendly and enemy marker colors, fixed and layered markers,
overlay plus fill layers, matching and alternate cursor textures, an occupied
first cell, two-dimensional padding and signed camera coordinates:

```powershell
python tools\run_map_region_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\map_region_render_probe.exe `
  --output verification\map-region-render.json
```

All twelve snapshots match with output SHA-256
`4244ef71d06278b791764c6a862cc06b1b2e0b829d8cda17ec45cf61495a4b98`.

The action-panel main renderer `0x004404BD` executes through its shipped address
with sixteen native snapshots. The runner replaces the clamp and map-region
configuration, camera geometry, text-surface setters, both gauge renderers,
mode-specific combat/relation/priority/action/item helpers, icon lookup and
bitmap draw, mode-zero ownership/terrain/chance helpers, secondary-text renderer,
camera-state store and frame release. It compares the complete ordered event
stream across every mode, owned/short/long status paths, positive and negative
camera coordinates, predicate branches, item conditions `0x3F`, `0x40` and other
values, and the unknown-mode fallback:

```powershell
python tools\run_action_panel_main_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_panel_main_render_probe.exe `
  --output verification\action-panel-main-render.json
```

All sixteen snapshots match with output SHA-256
`f863832fd622c497e81187244808da6311e682339c9b88d49d79c85a9134155c`.

The unit-sprite chain `0x0043E572`, `0x0045137C` and `0x0043EB1F` is
differential-verified with forty-one native snapshots. The runner preserves the
predicate and mask decisions, class and condition-state lookups, fixed-container
offsets, terrain and action-13 composition, class-one row reversal, tint and
condition adjustment, every bit-2/4/8 status-icon branch and both condition-mode
parities. The default map-region renderer now dispatches occupied cells through
this verified chain rather than a no-op:

```powershell
python tools\run_unit_sprite_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\unit_sprite_render_probe.exe `
  --output verification\unit-sprite-render.json
```

All forty-one snapshots match with output SHA-256
`78f2a9d5db1b4232d7a4564e46992726f0f0987727d0b0f221beffc316c7b1dd`.

The map-region helper group `0x00451DBD`, `0x00451ECD` and `0x00452744` is
differential-verified with seventeen native snapshots. The runner replaces the
marker surface configuration and bitmap draw, overlay texture lookup, condition
mode and offset-bitmap draw. It compares the full marker buffer checksum,
cursor result and exact lookup/draw trace across changed and unchanged marker
colors, signed coordinates, all cursor modes and edge cells, every valid overlay
byte and an invalid overlay byte:

```powershell
python tools\run_map_region_helpers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\map_region_helpers_probe.exe `
  --output verification\map-region-helpers.json
```

All seventeen snapshots match with output SHA-256
`aa7e52b7a8fd28a558c27f502d0fe3304ea372939ea9cd47b66037c1d008ab86`.

The unit effect dispatcher `0x0043E69F` executes through its shipped address
with thirty-one native snapshots. The runner replaces record coordinate
selection, fixed-camera configuration, tile-origin lookup, all six attribute
accessors, container lookup, resource loading, scene append/presentation and
destroy operations, action selection and action toggling. It compares the exact
ordered trace for every less/equal/greater result, mode-six single bits,
precedence combinations and the bit-`0x80` override, invalid modes, full dword
masking, the `0xFF` unit fallback, successful and failed append paths, ignored
load results, zero-context finalized presentation and final action identity:

```powershell
python tools\run_unit_effect_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\unit_effect_dispatch_probe.exe `
  --output verification\unit-effect-dispatch.json
```

All thirty-one snapshots match with output SHA-256
`07c67e768343e41d366b3968d23fa739ba8d8f0aa1d77b18292250d0124778a4`.

The action-tile sound selector `0x0043F38B` executes through its shipped
address with thirty-one native snapshots. The runner replaces the action-code
lookup and direct-sound reset entry points and compares the exact ordered trace
for selector masking and early return, every selector sound group, all five
action-code overrides, default action codes, the `0xFFFF/0xFFFF` shortcut,
single-byte `0xFF` coordinates, the ignored high coordinate word and the fixed
sound state plus zero restart argument:

```powershell
python tools\run_action_tile_sound_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_tile_sound_probe.exe `
  --output verification\action-tile-sound.json
```

All thirty-one snapshots match with output SHA-256
`dcbd7c5281a5af5936fc83899d71eb040dd89e5725caefd42822a04beb3f4033`.

The adjacent action-result helpers are verified through their shipped entry
points. `0x0043F4D3` is checked with eight snapshots for selector byte masking
and the fixed `0xFFFF/0xFFFF` tile pair. `0x0043FBD0` is checked with eight
snapshots for direct mode storage, reset dispatch, the exact `0x0048E030`
format pointer and the resolved record value passed to title action zero.
`0x0043FCC9` is checked with nine snapshots for state bypass, signed camera
division and one-cell render coordinates:

```powershell
python tools\run_action_pointer_sound_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_pointer_sound_probe.exe

python tools\run_action_mode_choice_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_mode_choice_probe.exe

python tools\run_action_map_refresh_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_map_refresh_probe.exe
```

The output SHA-256 values are
`3bfe5897392800f67cae1c1011e137f9db8688b92aeb37c430476ade022c53b7`,
`fdef2bbe2d9df36abe7ca5d47c4c5267d1a5e3084d1b2f8e7eef1253d8a027b4` and
`7ea6ebc76bf6ffb4facf063cc59c51a43df735eafe163e5d08b207be5552fd0b`.

The unit-action image refresh `0x0043FD34` is verified with eight snapshots.
The runner replaces the state predicate, both fixed-container lookups, the row
reversal, byte copy and final bit operation, then compares every callback in
native order. The vectors cover equal and unequal boolean states, non-boolean
arguments, all flag transitions and four unit-class offsets:

```powershell
python tools\run_action_image_refresh_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_image_refresh_probe.exe `
  --output verification\action-image-refresh.json
```

All snapshots match with output SHA-256
`f5dce78d352548464f8934749c6f57f75b6c7d699ddec386d74c849d93d329df`.

The movement-image preparation `0x0043FE2C` is verified with seven snapshots.
The runner captures resource reset before icon resolution, the exact
`UNIT_MOV.E5` open path, fixed-container decode and close, class-image copy,
state-bit preservation, the nested `0x0043FD34` refresh and final destruction:

```powershell
python tools\run_action_movement_image_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_movement_image_probe.exe `
  --output verification\action-movement-image.json
```

All snapshots match with output SHA-256
`f28e22fbd35899805ad0fbc87335e5e29e939fcc9e6f93071029704463fd5aa7`.

The action commit sequence `0x00441744` is verified with twelve native
snapshots. The runner replaces all twenty-two exercised dependencies and
compares the ordered branch trace plus the complete 32-byte receiver state. The
vectors cover early return, the selected-action path, second-argument handling,
conditional disabled-action restoration, both selector outcomes in the
zero-form branch, action-record saturation, no-record-update, the full
ascending `0x73` unit boundary, and both matching status paths. The implementation
also preserves the native resident-map receiver `0x004B3D08` instead of
substituting the map object:

```powershell
python tools\run_action_commit_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_commit_sequence_probe.exe `
  --output verification\action-commit-sequence.json
```

All twelve snapshots match with output SHA-256
`a8e24d105d65f6950a64f22c900bd2f1c0a7b24a17268046345b778c1df8e93e`.

The disabled-action restore wrapper `0x0044197B` is verified with five native
snapshots. The runner replaces `0x0040C00D` and `0x0045965D`, compares the
ordered load/restore trace, verifies that the fixed receiver is `0x004B5DF0`,
checks pointer identity between the loaded `0xCC`-byte buffer and the forwarded
argument, and covers indices `0`, `0x0D`, `0x19`, `0x1A` and `0xFFFFFFFF`:

```powershell
python tools\run_action_restore_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_restore_sequence_probe.exe `
  --output verification\action-restore-sequence.json
```

All five snapshots match with output SHA-256
`97736f338e2d522de00cd250db6488da6a9299438dba9be96c759d23e04d0cec`.

The camera-alignment trio `0x00454F10`, `0x0045503F` and `0x00455123` is
verified with twenty native snapshots. The runner replaces `0x00454CEF`,
executes the real alignment, centering and follow paths against deterministic
unit records, and compares the ordered resulting origins. Coverage includes
unchanged and both movement directions, negative signed pixel origins and
coordinates, zero and nonzero mode branches including a high-byte-only mode,
zero and negative extents, unaligned extents, independent width/height
clamping, centered follow, both follow directions, zero-sized maps and signed
wrapped coordinate walking:

```powershell
python tools\run_map_camera_alignment_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\map_camera_alignment_probe.exe `
  --output verification\map-camera-alignment.json
```

All twenty snapshots match with output SHA-256
`bfd5fcc63d37b80c882d16d9fc76e3c4609e3ffbbb46a4b722a38c25aaf968b3`.

The camera-origin motion set `0x0045461C`, `0x00454CEF` and `0x0045573C` is
verified with seventeen native snapshots. The runner replaces the region refresh, frame wait
and movement dependencies, then compares the complete refresh/wait/move trace
and both invalidated origin bytes. Coverage includes all state extents, either
invalid origin byte, unchanged origins, one-axis and two-axis movement, a
one-cell move, signed pixel-origin conversion and a target carrying unrelated
high bytes. The recenter wrapper additionally covers positive, negative,
sub-cell and high-bit pixel origins at `+0x48`/`+0x4C`:

```powershell
python tools\run_map_camera_origin_motion_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\map_camera_origin_motion_probe.exe `
  --output verification\map-camera-origin-motion.json
```

All seventeen snapshots match with output SHA-256
`d650cd0796d0bec2cf1d53366d75bcf00168b9ac0ad77c1a43267df7b0f0ce1d`.

The unit map-focus entry `0x00455298` is verified with ten native snapshots.
The runner executes the shipped thiscall receiver and replaces its initialize,
state, frame-release, coordinate, copy, origin, cursor and panel dependencies.
It compares the complete ordered call trace and final frame-lock byte. Coverage
includes skipped states zero, one and three, active state two with zero, two and
`0xFF` frame locks, zero and maximum coordinate bytes, and mixed boundary
coordinates:

```powershell
python tools\run_map_unit_camera_focus_differential.py `
  --exe D:\Game\三国志曹操传\三国志曹操传\Ekd5.exe `
  --working-directory D:\Game\三国志曹操传\三国志曹操传 `
  --cxx-probe build-win32\Release\map_unit_camera_focus_probe.exe `
  --output verification\map-unit-camera-focus.json
```

All ten snapshots match with output SHA-256
`d3b7e49ce7ce6e5f855f12db48eb866a38b85e67d22a24b9a0ce50d2d44634f2`.

The map edge-scroll cursor loop `0x00455CB2` is verified with seven native
snapshots. The runner executes the shipped thiscall receiver and replaces the
cursor selector, map-state setter, delay starter, interaction query, timing
predicate, cursor refresh, record increment and map refresh dependencies. It
compares the complete ordered call trace and final record byte. Coverage
includes immediate interaction exit, repeated timing misses, one and two cursor
toggles, zero-delay behavior and record-byte wrap from `0x07` to zero:

```powershell
python tools\run_map_cursor_scroll_differential.py `
  --exe D:\Game\涓夊浗蹇楁浌鎿嶄紶\涓夊浗蹇楁浌鎿嶄紶\Ekd5.exe `
  --working-directory D:\Game\涓夊浗蹇楁浌鎿嶄紶\涓夊浗蹇楁浌鎿嶄紶 `
  --cxx-probe build-win32\Release\map_cursor_scroll_probe.exe `
  --output verification\map-cursor-scroll.json
```

All seven snapshots match with output SHA-256
`765ed31d1bceb32d8918e9e01d3f37f291b467c392be114f1f25717806c6efa3`.

The map unit-hover entry `0x0045576D` is verified with eight native snapshots.
The runner executes the shipped thiscall receiver and replaces all twenty-nine
direct dependencies with ordered recording callbacks. It compares the complete
call sequence, including the fixed record, player and command formats and each
conditional status-icon overlay. Coverage includes the `0xFF/0xFF` early exit,
a single-axis `0xFF` continuation, signed negative camera origins, half-screen
adjustment boundaries, player and command branches, mixed icon selections, and
the optional edge-scroll interaction:

```powershell
python tools\run_map_unit_hover_differential.py `
  --exe D:\Game\三国志曹操传\三国志曹操传\Ekd5.exe `
  --working-directory D:\Game\三国志曹操传\三国志曹操传 `
  --cxx-probe build-win32\Release\map_unit_hover_probe.exe `
  --vectors tests\vectors\map_unit_hover.tsv `
  --output verification\map-unit-hover.json
```

All eight snapshots match with output SHA-256
`01fd2e5117ebc2741cad71149976884fbe6624995360b69f4137badc8cca7502`.

The action-panel update sequence `0x00441488` is verified with ten native
snapshots. The runner replaces all eighteen direct dependencies and compares
the complete ordered call trace. Coverage includes mode-zero display after one
discarded variant read, mode-one display followed by unit alignment, selection
and panel rendering, mode-two item display followed by selected-mode rendering,
both `0xFF` return paths, suppressed reset versus reset-before-update behavior,
cursor early exit after one tick, the normal two-tick path with a four-tick
delay, an unhandled mode, and final close/refresh/clear/display cleanup:

```powershell
python tools\run_action_panel_update_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_panel_update_sequence_probe.exe `
  --output verification\action-panel-update-sequence.json
```

All ten snapshots match with output SHA-256
`6eee49873910cf188fc7b6ff319b37c5e6619b1240e7013971a5954ff1fae690`.

The map-marker patterns `0x0045389F`, `0x00453913` and `0x00453978` are
verified with twelve native snapshots. The runner replaces the bounds-checked
marker write with a recording callback and executes the three shipped functions
directly. It compares the ordered successful marker coordinates and the final
`0x004359F5` scratch pair across orthogonal and diagonal centers, corners and
edges, entire-map traversal, zero width and height, and packed arguments with
nonzero high bytes:

```powershell
python tools\run_map_marker_patterns_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\map_marker_patterns_probe.exe `
  --output verification\map-marker-patterns.json
```

All twelve snapshots match with output SHA-256
`d69f266bb36ebc34b1eb951ca18497153f496757e9080557a494f04a76a3aa08`.

The map-outline dispatcher `0x00452898` is verified with thirty-six native
snapshots. The runner executes the shipped thiscall receiver with all pattern
bytes `0` through `15`, both values of the optional center flag, origin and
high-edge coordinates, map-bound rejection, the entire-map path, and zero
dimensions. It replaces `0x00453840` only for ordered successful-cell capture,
so the original adjacent, diagonal and full-map helper calls remain part of the
differential:

```powershell
python tools\run_map_outline_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\map_outline_probe.exe `
  --output verification\map-outline.json
```

All thirty-six snapshots match with output SHA-256
`517a208df0f275a6a26440ca72449250f7b0d83b0732479a691c1df7fae323db`.

The map-marker entry functions `0x004539DC` and `0x00453A40` are verified with
twelve native snapshots. The runner executes both shipped thiscall receivers,
checks the packed X/Y stack argument instead of treating it as a pointer,
asserts the exact `0x640`-byte zero fill and map-container identity, supplies
the unit coordinate record through `0x00403360`, and observes the final
row-major cell write through `0x0047FA40`. Coverage includes selectors above
and below the `0xFF` cutoff, include-center zero and one, high-byte truncation,
zero-based unit indices, low-byte unit truncation, edge and out-of-bounds
coordinates, and the disabled-unit `0xFF` path:

```powershell
python tools\run_map_marker_entries_differential.py `
  --exe D:\Game\三国志曹操传\三国志曹操传\Ekd5.exe `
  --working-directory D:\Game\三国志曹操传\三国志曹操传 `
  --cxx-probe build-win32\Release\map_marker_entries_probe.exe `
  --output verification\map-marker-entries.json
```

All twelve snapshots match with output SHA-256
`93b405fdf13f7e888556b8cda70f857999e59002fea4fcaeb312cec776d23007`.

The map-cursor resolver `0x004544D3` is verified with fifteen native snapshots.
The runner executes the shipped thiscall receiver against a sentinel-filled map
object, replaces `0x0047FAD0` to record both saturating subtractions and
`0x00453B48` to record the final refresh rectangle, and compares both accepted
cell bytes and the complete ordered trace. Coverage includes refresh modes zero
through four plus `0xFF`, negative viewport coordinates, exclusive right and
bottom bounds, zero and negative extents, positive and negative pixel-origin
quotient truncation, and negative whole-cell origins:

```powershell
python tools\run_map_cursor_resolve_differential.py `
  --exe D:\Game\三国志曹操传\三国志曹操传\Ekd5.exe `
  --working-directory D:\Game\三国志曹操传\三国志曹操传 `
  --cxx-probe build-win32\Release\map_cursor_resolve_probe.exe `
  --output verification\map-cursor-resolve.json
```

All fifteen snapshots match with output SHA-256
`a13396278bb915b34b18427aa3932fe30af177da99ed17ff8fdc6d1913865390`.

The map-cursor position bridge `0x00454003` is verified with fourteen native
snapshots. The runner executes the shipped thiscall function while recording
the static and scratch pair initializers, exit registration, client rectangle,
active-window query, two-byte comparison, invalidation preparation, coordinate
copy, frame retain/release and cursor resolve in complete order. Coverage
includes first initialization with preserved high flag bits, unchanged cells,
exclusive map and client edges, inactive-window rejection, negative pixel
origins, forced X invalidation through object byte `+0x54`, and the no-refresh
path. Audio imports are muted before execution in the suspended process:

```powershell
python tools\run_map_cursor_position_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_cursor_position_probe.exe `
  --output verification\map-cursor-position.json
```

All fourteen snapshots match with output SHA-256
`54a2556d188c9d9655f25c7142e1d507cc70d13ae1482fef8df8e825f2d1c480`.

The unit action-selection flow `0x0045533D` is verified with twelve native
snapshots. The runner invokes the shipped thiscall entry while replacing every
reached dependency edge and records the status/override gate, both pre-gate
coordinate initializers, range fill, mode and group expansion arguments,
outline geometry and clearing, map and camera refresh order, mode-specific
action byte, selection and message-pump sequence, invalid-cell, empty-occupant
and inverse identity-group retries, exact prompt addresses, cancellation sound
and wait, selected-unit publication, object cleanup and cursor reset. Audio
imports are muted before execution in the suspended process:

```powershell
python tools\run_unit_action_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_action_selection_probe.exe `
  --output verification\unit-action-selection.json
```

All twelve snapshots match with output SHA-256
`ffe704822954763a595258dc8f53309d815accd9f43cb6eb3116ab8dd6c4e015`.

The configured-unit holder validation `0x004560F0` is verified with seven
native snapshots. The runner seeds the fixed unit-record table and compares the
holder `+4` identity read, active-record search, configuration kind, unsigned
nonzero `+0x10` gate, missing and inactive records, last-record lookup, and the
high-bit value branch that distinguishes the native unsigned `jbe` from a
signed comparison. Audio imports are muted before execution in the suspended
process:

```powershell
python tools\run_trivial_calls_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --vectors tests\vectors\configured_unit_holder_4560f0.tsv `
  --suite configured-unit-holder-4560f0 `
  --output verification\configured-unit-holder-4560f0.json
```

All seven snapshots match with output SHA-256
`cffd9e11086ac56cd318b46beba7bb1334b7dfc498118b9354b2e9b896b8c50f`.

The unit-record initializer `0x00442613` is verified with five native snapshots.
The runner invokes the original thiscall entry point and compares the complete
`0x4000`-byte sentinel-filled object. Coverage includes argument low-byte values
zero through eight and `0xFF`, plus high-byte noise that must be discarded. The
snapshot proves the ordered `0x0000FFFF`, argument-byte, three-`0xFF`, zero,
verified `0x00443120` byte setter, zero and verified `0x00418CB0` word setter
sequence. Audio imports are muted before execution in the suspended process:

```powershell
python tools\run_trivial_calls_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --vectors tests\vectors\unit_record_initializer_42613.tsv `
  --suite unit-record-initializer-42613 `
  --output verification\unit-record-initializer-42613.json
```

All five snapshots match with output SHA-256
`63de742d2de39cd14c53d9c630df6db767ab151035360723c6223f39b5c35af5`.

The packed-identity classifier `0x004174A2` is verified with eight native
snapshots. The runner supplies the packed byte stream through the object's
`+0x0C` pointer and resets the `+0x08` cursor before each invocation. Coverage
includes a first-selector mismatch, both value sentinels, first and second
selector mismatches, distinct and equal accepted values, and the `0x200`
exclusive upper-bound cases for both reads. Every snapshot compares the full
object buffer, packed-stream consumption state and return value. Audio imports
are muted before execution in the suspended process:

```powershell
python tools\run_trivial_calls_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\trivial_calls_probe.exe `
  --vectors tests\vectors\packed_identity_4174a2.tsv `
  --suite packed-identity-4174a2 `
  --output verification\packed-identity-4174a2.json
```

All eight snapshots match with output SHA-256
`5e7782777846a6ee9ac875867e4f6ec6d5808e6eeb3f7f5f197a9d166006368d`.

The unit-frame rendering pair `0x00432E21` and `0x00432E7D` is verified with
six native snapshots. The runner invokes both original thiscall entry points,
records the fixed `0x0048C950` lookup and `0x004AE4C8` container resolution,
and replaces the draw and capture edges through `0x0047E09B` and
`0x0047E251`. Coverage includes index zero, the low-byte maximum, a truncated
high-byte index, both negative sentinel coordinates and receiver offsets across
the complete `0x4000`-byte object. Each output compares the exact call order,
coordinates, `0x40` by `0x50` extent, resolved bitmap identity and complete
post-call buffer; only the stored allocation pointer is normalized to its
object-relative offset. Audio imports are muted before execution in the
suspended process:

```powershell
python tools/run_unit_frame_rendering_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/unit_frame_rendering_probe.exe `
  --output verification/unit-frame-rendering.json
```

All six snapshots match with output SHA-256
`6870a2f9efec054b9995eef2a5accd2957eff1c730bcd0cc4c1adbb625078abc`.

The unit-frame movement, animation and presence functions `0x00432AF4`,
`0x00432ED9`, `0x00433070` and `0x004331BE` are verified with twelve native
snapshots. The runner executes all four original thiscall entry points, records
the eight-entry identity scan and native velocity, and replaces every reached
frame, container, resource, timer, palette and blend edge. Four movement cases
cover already-arrived, independent X and Y movement, mixed direction, missing
identity and the final-coordinate clamp; four animation cases cover base
restore, capture/decode-only, the complete descending fifteen-frame blend and a
truncated high-byte index; three presence cases cover the complete sixteen-frame
disappearance, the black-palette non-animated appearance path and the
nonblack-palette animated path. Audio imports are muted
before execution in the suspended process:

```powershell
python tools/run_unit_frame_movement_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/unit_frame_movement_probe.exe `
  --output verification/unit-frame-movement.json
```

All twelve snapshots match with output SHA-256
`550b15b6d892996aaa9be4e52ed6dc6d0c9683cd16ea8d660728842e12eacd01`.

The action-record order sorter `0x004326AC` runs at its shipped address with
five native snapshots. The runner seeds the fixed `0x004A1B68` record table and
compares all twenty-five resulting order dwords and the fixed completion
sentinel. Coverage includes already descending, ascending, all-equal,
`0xFF`/zero boundaries and alternating ranks, proving the unsigned rank
comparison and stable tie behaviour:

```powershell
python tools/run_action_record_order_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_order_probe.exe `
  --output verification/action-record-order.json
```

All five snapshots match with output SHA-256
`5ba8caf3239796ec1d60f7a571a5ad29f81828e88ddea91cf7d1f135e52c5543`.

The campaign-transition message predicates `0x004333D2` and `0x00433404` run at
their shipped addresses with six native snapshots. The runner replaces the
text-restore, query and six-argument selection edges while comparing every
argument, the fixed text identity, the `0x004B2C10` branch selection and the
canonical zero-or-one return value. Coverage includes zero and nonzero low
query bytes, ignored high bytes and both transition branches:

```powershell
python tools/run_campaign_transition_messages_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_messages_probe.exe `
  --output verification/campaign-transition-messages.json
```

All six snapshots match with output SHA-256
`9f172697f21c1dc52b710c0136ce2718af337b7c2772459677016b8c68a6dd06`.

The campaign-transition tile marker pair `0x00433726` and `0x0043378D` runs at
the shipped addresses with six native snapshots. The runner replaces the
camera-coordinate, container and map-refresh edges, seeds the fixed map width,
and compares the complete `0x4000`-byte destination buffer plus every reached
argument. Test rows cover markers `3` and `0xFF`, varying map widths, original
coordinate indexing and 32-bit wraparound. The runner normalizes only the high
bytes left undefined by the native `mov ax` and `mov al` instructions at
callbacks that consume 16- and 8-bit values:

```powershell
python tools/run_campaign_transition_tiles_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_tiles_probe.exe `
  --output verification/campaign-transition-tiles.json
```

All six snapshots match with output SHA-256
`9f3702c133c82c760e6dbbc083a4027aa1038b0420a4a6b135a96e952e0d1ec5`.

The startup title and credits renderers `0x00432385` and `0x00432546` execute at
their shipped addresses in a suspended process. The runner replaces the bitmap
container lookup, full-screen draw, frame retain/release, offset text, surface
configuration, direct text draw, palette restore, deadline and wait edges. It
compares the complete ordered event stream, including every rectangle, text
byte, shadow color and offset, and both differing terminal waits:

```powershell
python tools/run_startup_credits_splash_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/startup_credits_splash_probe.exe `
  --output verification/startup-credits-splash.json
```

Both snapshots match with output SHA-256
`a4b3a264585409a8d2c23d244aa583276411e0dfe886122d8c9132db77c09b05`.

The transition-page orchestrator `0x00433359` executes at its shipped address
with seven native snapshots. The runner replaces every page, predicate, common
finish, follow-up and closing-text edge, seeds both native globals, and compares
the complete ordered call stream. Coverage includes immediate skip, each page
prefix, all four pages, nonzero high predicate bytes and both follow-up flags:

```powershell
python tools/run_campaign_transition_flow_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_flow_probe.exe `
  --output verification/campaign-transition-flow.json
```

All seven snapshots match with output SHA-256
`e8d13fe5b3c8914d4ffb6700499d3e194243ebdfc23ce1f4f6ead86b2bba0bb9`.

The first transition page renderer `0x0043353C` executes at its shipped address
with four native snapshots. The runner replaces the scratch-pair thiscall, text
restore, tile mark/clear, interface selection, deadline/wait, action reset,
status event, map refresh and fixed receiver edges. It compares all ten text
restores, both selections, the six row advances, seven marks, seven clears,
three status values and complete post-call coordinate/object state. Test rows
cover X wrap, Y wrap, both-wrap and nonzero as well as zero object pointers:

```powershell
python tools/run_campaign_transition_first_page_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_first_page_probe.exe `
  --output verification/campaign-transition-first-page.json
```

All four snapshots match with output SHA-256
`615c4aab012257019d0640c56b5ad0d23e886df9a4199fcf0c7ae9061d1f33ba`.

The second transition page renderer `0x004337F4` executes at its shipped
address with six native snapshots. The runner replaces the scratch-pair copy,
text restore, tile mark/clear, fixed action restore, interface selection,
deadline/wait, action reset, status event, direct sound, action score/variant,
record coordinates, object renderer, outline, map state and map region edges.
It compares sixteen text restores, four selections, eight events, both marker
operations, the complete action-rendering argument set, both outline selectors,
both sound resets and complete post-call coordinate/object/record state. Test
rows cover low-byte marker wrap, pair X overflow, zero and high-bit action and
record pointers, coordinate-byte order and the native low-word contract of the
outline packed argument:

```powershell
python tools/run_campaign_transition_second_page_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_second_page_probe.exe `
  --output verification/campaign-transition-second-page.json
```

All six snapshots match with output SHA-256
`334b2e05df5f71558d6863670222d2904a0b0333a70f9a3196abf229808510e2`.

The third transition page renderer `0x00433BC8` executes at its shipped address
with six native snapshots. The runner replaces the scratch-pair copy, text
restore, tile mark/clear, fixed action restore, interface selection,
deadline/wait, status event, direct sound, score/variant/coordinates, action
renderer, map mode, outline, map-state and map-region refresh, byte-pair
dispatch, map initialization, dialog initialization/state and fixed dialog
finalization edges. It compares nineteen text restores, five selections, seven
events, two action restores and renders, four map modes, four outlines, five map
refreshes, ten marker/clear pairs and the complete post-call
coordinate/object/record state. Test rows cover low-byte X increment, six
high-byte decrements with `0x00`/`0xFF` wraparound, pair-byte copying into the
packed coordinate global, zero and high-bit object/record pointers, and the
native low-word contract for packed outline arguments:

```powershell
python tools/run_campaign_transition_third_page_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_third_page_probe.exe `
  --output verification/campaign-transition-third-page.json
```

All six snapshots match with output SHA-256
`ab84da93fbcfda45ebccbce48ccd7c8b553eecb4d02c03d9f99abc2286fab2f4`.

The fourth transition page renderer `0x0043419F` executes at its shipped address
with six native snapshots. The runner replaces the scratch-pair thiscall of the
map subsystem, text restore, tile mark/clear, status event, interface selection,
deadline/wait, direct sound, hovered-unit panel, map refresh, record coordinate
copy, fixed action restore, action-object reset and map edges. It compares
twenty-five text restores, eleven selections, fourteen events, nine marker/clear
pairs, six four-tick marker moves, the hovered byte pair, the fixed action target
and the complete post-call coordinate/object/record state. Test rows cover X/Y
wraparound, single-byte `X + 1` overflow from `0xFF` to zero, high-bit and null
object/record pointers, the 32-bit-argument/byte-arithmetic split at the native
action edge, and empty marker states:

```powershell
python tools/run_campaign_transition_fourth_page_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_fourth_page_probe.exe `
  --output verification/campaign-transition-fourth-page.json
```

All six snapshots match with output SHA-256
`497ea3d6427e6d114a6717e9b05e20661fa5cb954e1dcfb710a1cfaa50f55eb8`.

The transition initializer `0x00434F84` executes at its shipped address with
six native snapshots. The runner replaces the three fixed identity lookups,
record-coordinate probe/copy, low-byte resource probe and scan-record byte
edges. It compares all lookup and resource arguments, the complete resulting
unit pointers and coordinate, the resource-success count and the final
follow-up flag. Test rows cover lookup results zero, `0xFE`, `0xFF` and a
high-bit pointer address, a scan hit at the first and last records, a nonzero
scan probe that permits scanning to continue, and two hits where the second
zero probe terminates the scan. The native caller passes register garbage in
the high bytes of the resource-probe argument, so the worker compares the
instruction-level low-byte contract rather than undefined upper bits:

```powershell
python tools/run_campaign_transition_initialization_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_initialization_probe.exe `
  --output verification/campaign-transition-initialization.json
```

All six snapshots match with output SHA-256
`c20708a9f0071e4ab6e04956d28d1a160a684f0917db7d251002fcc5195c6086`.

The transition follow-up branches `0x004347FF` and `0x00434D33` execute at
their shipped addresses with thirteen native snapshots. The worker replaces the
text restore, status event, interface selection, resource query, direct sound,
deadline/wait, action-growth, score-limit/cap, clamped-add, title action,
record-byte, nested state-band and draw-table insertion edges. It compares the
complete ordered trace, all fixed text and title pointers, action-growth
amounts, score-cap arguments, all 104 record probes and the exact insertion
values. Test rows cover every resource-count and query outcome, the low-byte
query contract, both delayed failure paths, an empty scan and active records at
the first, middle and last indices:

```powershell
python tools/run_campaign_transition_followup_actions_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_followup_actions_probe.exe `
  --output verification/campaign-transition-followup-actions.json
```

All thirteen snapshots match with output SHA-256
`342d4734ee496d7498ca565e26841fe76034bbe1efa6020b45e165e816e61fdd`.

The action-value display suite invokes `0x00405C6C`, `0x00406E17`,
`0x004073B8`, `0x004082D6` and `0x00408950` at their shipped addresses. Three
native worker modes isolate parent-function internal edges from the two functions
that need their own real implementations. The runner replaces the draw,
record/tier accessors, growth, progress, carry render, mode, progress event,
direct sound, title and action-toggle edges. It compares all 32-bit and byte
arguments, ordered call traces, return widths, twelve record bytes and the full
score word. Fifteen vectors cover display refresh, selected-index rejection,
progress caps, both active carry limits, lane saturation, all six growth fields,
the seven-lane table scan, mode-gated rebuild events, the complete `0x44` item
scan and invalid lanes:

```powershell
python tools/run_action_value_display_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_value_display_probe.exe `
  --output verification/action-value-display.json
```

All fifteen snapshots match with output SHA-256
`29b57fd6bfcc16e8fe25518995b5f45472186413ab86820e87237d6f25b00a18`.

The action-record stream pair `0x00408F2E` and `0x00409188` executes directly
at the shipped addresses without internal replacements. Eight vectors compare
the complete `0x60`-byte object and buffer before/after calls, the returned
offset `0x20`, the 32-byte field order, little-endian selected and score words,
zero-cleared upper word bytes and every untouched sentinel outside the mapped
fields:

```powershell
python tools/run_action_record_stream_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_stream_probe.exe `
  --output verification/action-record-stream.json
```

All eight snapshots match with output SHA-256
`4ae4d7d3f80d7c100ad0a98c63ff6ac2179fd7bb758a57c94ce58cbf2c344902`.

The training growth accumulator `0x004089CB` replaces record-byte, tier and
15/30-point subtraction edges. Twelve vectors compare every row/index argument,
tier-origin pointer, subtraction order, saturation result and the final 32-bit
growth value. Coverage includes zero progress wrapping, rows zero through
`0x26`, remainder classes zero/one/two, duplicated previous-row accumulation,
rows above `0x26`, byte-width row/index truncation and high-bit arithmetic:

```powershell
python tools/run_action_growth_accumulator_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_growth_accumulator_probe.exe `
  --output verification/action-growth-accumulator.json
```

All twelve snapshots match with output SHA-256
`7ae650d1e155d564e41e118617662bcaedb8d89a63ad7e773127e1950a73961f`.

The growth-lane selector `0x00407DEC` replaces the condition band, predicate,
active-state, three-byte lane store, selected-record word, configuration-clear,
condition byte and fixed-value publication edges. Thirty-two vectors compare
the complete ordered call trace and full `0x40`-byte action record. Coverage
includes all supported and rejected selector widths, band and predicate stops,
passive and active progress boundaries, the distinct second active query for
derived requests, explicit-value clamping and `0xFF`, selector-two's forced
stored value with pre-override completion flags, wide selector truncation,
32-bit negative-index wrapping, selected-record values above a byte and both
publication gate failures:

```powershell
python tools/run_action_growth_selection_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_growth_selection_probe.exe `
  --output verification/action-growth-selection.json
```

All thirty-two snapshots match with output SHA-256
`a738493902e2e7276be264301f29bb32638dbfd2531efd2d1814dd5517254463`.

The growth-row preparation `0x00407FE7` replaces class-byte and saturating
subtraction edges. Twenty vectors compare every row/index lookup, both subtract
arguments and results, the full ordered trace and the complete `0x40`-byte
action record. Coverage includes progress groups zero through two, tier values
one through three, zero-tier rollover with and without a preceding group,
complete and exhausted scans for both row bands, low and middle table indexing,
the unsupported-selector path that still performs decrement side effects,
one-byte class and selector truncation, and a fully nonzero decrement dword:

```powershell
python tools/run_action_growth_row_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_growth_row_probe.exe `
  --output verification/action-growth-row.json
```

All twenty snapshots match with output SHA-256
`d5dfbeb8f6f723bd2fe3de0fcdcf63fe667e2b70586ca14ae43003517c87c293`.

The action-data loading chain now covers all eight entries `0x0041B606`,
`0x0041B6CF`, `0x0041B72F`, `0x0041B666`, `0x0041B78F`, `0x0041B7EF`,
`0x0041B84F` and the `0x0041B639` orchestration. Nineteen vectors compare
every destination address, source offset, stream selector, low-word selector,
variant and decoder stride in exact call order. Coverage includes failure
short-circuits for every stream, complete `0x200`, `0x68`, `0x35`, `0x1B`,
`0x3A` and `0x44` record loops, first/final fixed destinations, the seven-step
orchestration including fixed resource initialization at `0x00492E20`,
negative and high-bit variants, and an unsupported driver operation:

```powershell
python tools/run_action_data_loading_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_data_loading_probe.exe `
  --output verification/action-data-loading.json
```

All nineteen snapshots match with output SHA-256
`89827cf3ad4373b6a68b6feb41df6bab8377d0d4db09eab227727bf70b80f330`.

The configuration-window selection chain `0x0041B8EF` and `0x0041B92D`
replaces dialog-item lookup, query results, five fixed state-mask pairs, the
choice and type selector scans, audio teardown and forwarding, mode-message
processing, resource-mode synchronization and secondary-window repaint. Six
vectors compare the complete ordered dependency trace across checked and
unchecked masks, negative query results, high state bits, first-match selector
short-circuiting, both audio branches, equal and unequal resource modes, and
visible/hidden repaint behavior:

```powershell
python tools/run_configuration_window_selection_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/configuration_window_selection_probe.exe `
  --output verification/configuration-window-selection.json
```

All six snapshots match with output SHA-256
`80c0faa77d98af1eb402d9d7ad345b7b292fb46e9451add55270a7b273c8fc5f`.

The centered full-screen text chain `0x0047622D` and `0x00449EA4` is
differential-verified with fifteen native snapshots. The suite compares every
render dependency and pointer in exact order across even, odd, zero, negative,
integer-minimum and integer-maximum metrics; empty, odd, 33-character and
high-bit text lengths; the fixed `0x004B0758` wrapper text; surface `0x12`
palette selection; full-surface rectangle and text attributes; and the nested
outer/inner render-frame balance:

```powershell
python tools/run_centered_fullscreen_text_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/centered_fullscreen_text_probe.exe `
  --output verification/centered-fullscreen-text.json
```

All fifteen snapshots match with output SHA-256
`c419b3f070d181b219104a62aebe814673678229d17f0fe9ebe3851283af79bb`.

The adjacent notice-record formatter `0x00449E52` is differential-verified with
seven native snapshots. The suite covers selector zero, one, two, the late
in-range values `0x38` and `0x39`, the excluded boundary `0x3A`, and `0xFF`.
It compares the strict pre-call branch, loaded record index, fixed destination,
22-byte overlapping move, source checksum, and untouched versus copied notice
buffer state:

```powershell
python tools/run_notice_record_text_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/notice_record_text_probe.exe `
  --output verification/notice-record-text.json
```

All seven snapshots match with output SHA-256
`a1bb1b465c798d636be667ab415a35c8624bf0a15ca521b431e33c2f3524fc70`.

The weather-resource renderer `0x00449EF0` is differential-verified with eight
native snapshots. The suite compares temporary-resource initialization,
`WEATHER.E5` opening, palette block `0x1C7E0`, all six native weather indices,
the exact decode index and palette result, unconditional close/destroy
sequencing, and result values across zero, `0x7FFFFFFF`, `0x80000000` and
`0xFFFFFFFF`:

```powershell
python tools/run_weather_resource_text_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/weather_resource_text_probe.exe `
  --output verification/weather-resource-text.json
```

All eight snapshots match with output SHA-256
`29f8dec1f6d30a7cbd6e81cb26498291a80b94279c787abcb06838ffd23acf10`.

The weather-selection updater `0x00449F91` is differential-verified with twelve
native snapshots. The suite replaces temporary-resource init/destroy, random
selection, weather-table lookup, timer APIs, palette lookup, scene lifecycle,
record addition, surface selection, and the adjacent `WEATHER.E5` refresh. It
compares the complete ordered trace and receiver selection across direct values
zero through five, unchanged weather, random decrement/increment, zero and seven
wrapping, request-byte truncation, and signed width/height boundary halves:

```powershell
python tools/run_weather_selection_update_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/weather_selection_update_probe.exe `
  --output verification/weather-selection-update.json
```

All twelve snapshots match with output SHA-256
`bc28a38c0692e2d912807eff2e33674d2061e7e1e4d0b2231a0d6aa4dcf59c09`.

The startup runtime helpers `0x004805A0`, `0x004806BD`, `0x00482230` and
`0x004827DE` are differential-verified with thirteen native snapshots. The
runner replaces `GetCurrentDirectoryA`, the masked bitmap renderer, the native
abort hook and the termination target while retaining the shipped control-flow
and stack-cleanup instructions. Vectors cover five drive-letter byte classes,
disabled and enabled masked drawing with complete argument traces and high-bit
flags, matching and nonmatching exception records, hook result wrapping, and
the stdcall five-argument cleanup:

```powershell
python tools/run_startup_runtime_helpers_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/startup_runtime_helpers_probe.exe `
  --output verification/startup-runtime-helpers.json
```

All thirteen snapshots match with output SHA-256
`064fda668628808f2f38b7e60fcee43ea76a348d7b97c4f63332a743d29706a5`.

The event and overview bridges `0x00421879` and `0x004698AF` are
differential-verified with seven native snapshots. The runner replaces the
fixed scene renderer, timing deadline setter, timing pump and overview message
receiver while executing the shipped wrappers. Vectors cover zero, positive,
negative and extreme signed centre coordinates; distinct receiver pointers; and
overview hook results zero, one and a high-bit pattern while comparing the full
eight-byte message:

```powershell
python tools/run_runtime_bridge_helpers_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/runtime_bridge_helpers_probe.exe `
  --output verification/runtime-bridge-helpers.json
```

All seven snapshots match with output SHA-256
`7d6ec108792910d293437eb5295cdea5ac25b695960698039a8a64ca58f38312`.

The conditional event-scene helpers `0x004217FF` and `0x004218A9` are
differential-verified with twelve native snapshots. The runner executes the
shipped functions while replacing `wsprintfA`, the fixed palette lookup and the
scene loader. Vectors cover request-byte truncation, modulo-100 formatting,
scene-loader results including zero and high-bit patterns, the nonzero render
gate, and positive, negative and extreme signed centre coordinates:

```powershell
python tools/run_event_scene_helpers_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/event_scene_helpers_probe.exe `
  --output verification/event-scene-helpers.json
```

All twelve snapshots match with output SHA-256
`02e65f5083860806387efbf0a31a0367c7bbb458019b34b3eca19e41e6646e67`.

The action dispatch helpers `0x0042097A`, `0x00420CB2` and `0x00420E25` are
differential-verified with fifty-one native snapshots. The runner replaces the
coordinate tile-code lookup, all four condition predicates, the target-range
selector, range branch, direction-state setter, both record-mask updates, the
record action accessor and the action-list refresh while executing the shipped
dispatch functions. Vectors cover every five-entry condition group, all
direction-state branches, unknown and high-bit outer actions, low-byte unit
selection, every property mask, the no-mutation path and high-bit action-index
forwarding:

```powershell
python tools/run_action_dispatch_helpers_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dispatch_helpers_probe.exe `
  --output verification/action-dispatch-helpers.json
```

All fifty-one snapshots match with output SHA-256
`6144e7da5197b33641a51240054724602db4b01287f9ea4020a0713c51dc895e`.

The condition-weight selector `0x0042128B` is differential-verified with
twenty-six native snapshots. The runner patches the six dependency entries in
the spawned original process so the shipped selector executes its own gate,
class branches, selected-record arithmetic, score narrowing, multiply and
divide instructions. The vectors cover gate zero, condition reject and
high-byte acceptance, class zero/one lower/equal/higher comparisons, direct
class two, unsupported classes, score zero through `0xFF`, high score bytes,
full 32-bit unit identity, `0xFFFFFFFF * 0x48` wraparound and a high gate word.
The matching unit test separately asserts the ordered dependency sequence and
absence of record or score calls on rejected paths.

```powershell
python tools/run_action_condition_weight_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_condition_weight_probe.exe `
  --output verification/action-condition-weight.json
```

All twenty-six snapshots match with output SHA-256
`d23e990738bf210e93dc3aefa85d5c6d76dd759f1adaf8e88d4f52bd6d9f07a1`.

The action-selection weight `0x004213A3` is differential-verified with
twenty-two native snapshots. The runner replaces all five dependencies in the
spawned original process and compares the complete ordered call trace, including
the acting record pointer, selected unit and action records, class record,
predicate result, second identity lookup and score record. The suite covers
predicate rejection, class and slot gates, selected values below, equal to and
above the acting value, scores zero through `0xFF`, high score bytes, high
predicate words, byte truncation of the action and slot selector, identity
`0xFFFFFFFF` plus `0xFFFFFFFF * 0x48` wraparound, and a changed second identity.

```powershell
python tools/run_action_selection_weight_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_selection_weight_probe.exe `
  --output verification/action-selection-weight.json
```

All twenty-two snapshots match with output SHA-256
`a8e6a3108767435abaa7748d919eb1805907646c1abc93b6af0a51f545796ba9`.

The compiler adjustor thunk `0x00480BD0` is differential-verified with eight
native snapshots. The spawned original and the naked C++ reconstruction both
jump into a target that returns ECX, which proves the return-address pop, first
argument transfer into ECX, target-address stack exchange, effective argument
cleanup and indirect tail jump for adjustments spanning zero, low values,
positive and negative boundaries, and `0xFFFFFFFF`.

```powershell
python tools/run_runtime_adjustor_thunk_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/runtime_adjustor_thunk_probe.exe `
  --output verification/runtime-adjustor-thunk.json
```

All eight snapshots match with output SHA-256
`34e9c89adbb029f773d07ccaeae011283e2e13178edb77d9455c113746d0f9db`.

The action-record refresh `0x00468BD1` is differential-verified with eight
native snapshots. The spawned original and C++ reconstruction replace the same
three thiscall dependencies and compare their complete ordered call traces. The
suite covers minimum and negative-one indices with no calls, zero, one, normal,
upper and maximum positive indices, high-bit record pointers, and preservation
of the selected pointer through the apply call.

```powershell
python tools/run_action_record_refresh_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_refresh_probe.exe `
  --output verification/action-record-refresh.json
```

All eight snapshots match with output SHA-256
`b1f09cc9d7fec68f0ba53be95e2642f551aa1c1dc6ef6b3cf9c8f39226e2207d`.

The action-record application `0x004688EB` is differential-verified with twenty
native snapshots. The suite replaces every measured dependency in the spawned
original and compares the complete ordered trace, including the exact cost-table
pointer, repeated measurements, affordability-factor division, object lifetime,
capture boundaries, signed quantity failure path, second binding read, wrapped
binding sum, wrapped consumed product, clamped display value, candidate-count
calls and old/new selection boundaries. It also proves the original performs a
second `0x0040E070` call for every candidate whose first measurement passed the
old threshold.

```powershell
python tools/run_action_record_apply_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_apply_probe.exe `
  --output verification/action-record-apply.json
```

All twenty snapshots match with output SHA-256
`1112151fdc986543ad6e4b3e1a5c12e52be723611716e8020992321bcc20d9e9`.

The action-record availability check `0x00468C09` is differential-verified with
fourteen native snapshots. The suite replaces the record selector, selectability
predicate, cost reader and shared-state reader, then compares the ordered trace
and result for negative and maximum indices, predicate zero and high-bit truth,
equal and unequal affordability, zero costs and totals, high action bytes,
maximum 32-bit values and high-word indices.

```powershell
python tools/run_action_record_availability_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_availability_probe.exe `
  --output verification/action-record-availability.json
```

All fourteen snapshots match with output SHA-256
`381615656fa15a198c30e23fdaddbff4f67deaa4ca105d1b5be1db213448e9c9`.

The action-record removal path `0x00468CDC` is differential-verified with twelve
native snapshots. The suite replaces the three indexed getters, controller scan
and triplet store, and installs a controlled vtable+0x58 target in the spawned
original. It compares the repeated first getter, scan-block byte positions,
signed 199/200 boundary, changed second read, high action words, missing-action
early success and store arguments.

```powershell
python tools/run_action_record_removal_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_removal_probe.exe `
  --output verification/action-record-removal.json
```

All twelve snapshots match with output SHA-256
`be478b8f053e7c8ee95a28c392770eeac14c00d41f8729346f521a53e2070af9`.

The action-record commit path `0x00468D7E` is differential-verified with sixteen
native snapshots. The suite replaces validation, band lookup, removal, triplet
store, dialog notification, source-word read and selection toggle. It compares
the full ordered trace for validation and removal failures, all band values,
high validation and removal words, action bytes at zero, `0xFE` and `0xFF`,
record bytes two and three, and masked/overwide source words forwarded unchanged.

```powershell
python tools/run_action_record_commit_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_commit_probe.exe `
  --output verification/action-record-commit.json
```

All sixteen snapshots match with output SHA-256
`eb1a0966ae6ed5004187cbcc4d3ee1aa7cc76129b963952af73dcd4e19407136`.

The action-record class-stat value function `0x00461E1B` is differential-verified
with eighteen native snapshots. The suite replaces both class selectors, the
state-band predicate, scaled/base value readers and both branches of the
early-state contribution. It compares the complete ordered dependency trace for
action `0xFF`, class mismatches, classes zero through eight, base and scaled
values, early-flag and branch-class matches, nonzero units and full 32-bit
parameter widths.

```powershell
python tools/run_action_record_stat_value_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_stat_value_probe.exe `
  --output verification/action-record-stat-value.json
```

All eighteen snapshots match with output SHA-256
`b1deb3993a8f0ea578742078c45ee0c71d07be2bf1fcf977ba825f9f8b75a515`.

The signed action-panel difference formatter `0x004693CD` is
differential-verified with eleven native snapshots. It proves the empty-string
copy branch and the exact `+%d`/`%d` format strings over zero, positive and
negative values, byte boundaries and both 32-bit integer limits, and verifies
that the original returns the caller's buffer pointer unchanged.

```powershell
python tools/run_action_delta_format_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_delta_format_probe.exe `
  --output verification/action-delta-format.json
```

All eleven snapshots match with output SHA-256
`197c6412846867894e96d3b6296d0f1b8d14ee869275035c311f11f6d705298b`.

The action-record delta panel updater `0x00468EBE` is differential-verified
with twelve native snapshots. The suite replaces both candidate-selection
getters, validation, band lookup, all stat value readers, the class-stat
calculator, the formatter, dialog lookup and both dialog writers. It covers
all receiver-index branches, valid and invalid action records, full 32-bit
statistics and differences, the sixteen-call candidate-before-current order,
nine numeric controls and eight text controls. The invalid-action branch
canonicalizes the native caller's uninitialized unit byte because
`0x00461E1B` returns before reading it. A widened internal text buffer preserves
the observable full string without reproducing the original eight-byte stack
overflow.

```powershell
python tools/run_action_record_delta_display_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_record_delta_display_probe.exe `
  --output verification/action-record-delta-display.json
```

All twelve snapshots match with output SHA-256
`b55e631e270e6cff960c1068f50aec04c0c7eac772b2422d886a12fa2ef95e8b`.

The selected-record delta display `0x004683EF` is differential-verified with six
native snapshots. The suite replaces record selection and the controller delta
updater while leaving the real audio imports muted. It covers negative one,
the signed minimum, zero, one, the signed maximum and an additional positive
row; negative indices bypass selection and pass the exact
`FF/00/00/01/00/00/00/00` record, while positive indices preserve the resolved
pointer, controller, call order and complete receiver-state hash.

```powershell
python tools\run_action_record_delta_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_record_delta_selection_probe.exe `
  --vectors tests\vectors\action_record_delta_selection.tsv `
  --output verification\action-record-delta-selection.json
```

All six snapshots match with output SHA-256
`6ab01d1fb4323dbd097c126f1a25043c17b4afd1d2babecdead185c738f2120d`.

The action attack image preview `0x00403B8F` is differential-verified with six
native snapshots. The suite replaces the icon selector, record-mode reader,
container lookup, resource lifecycle, row reversal and byte-copy dependencies.
It covers all four destination modes, the no-operation default paths, selector
and icon bytes at zero, `0x80`, `0xA5`, `0xFE` and `0xFF`, the exact
`UNIT_ATK.E5` path, container offsets `0`, `0x6900`, `0xA900` and `0xE900`, the
`0x4000` byte copies, the `0x40` by `0x100` reversal direction, resource-close
before image dispatch and destruction after dispatch.

```powershell
python tools/run_action_attack_image_preview_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_attack_image_preview_probe.exe `
  --output verification/action-attack-image-preview.json
```

All six snapshots match with output SHA-256
`035f15619e56374c6c2c3b99371e61098dead9b018a1ad8c90d5893dded53164`.

The action special image preview `0x00403D85` is differential-verified with
eleven native snapshots. The suite replaces the icon selector, mode reader,
container lookup, resource lifecycle, row reversal and byte-copy dependencies.
It covers fixed `0x24`-byte unit-record selection, receiver byte one,
`UNIT_SPC.E5`, every normal and highlighted direction mode, indexed `+0x84` and
`+0x254` slot gates, selected indices through `0xFF`, highlighted displacement
4 versus 8, out-of-range modes, the `0x900` byte image operations and final
`+0x60C`/`+0x610` offsets.

```powershell
python tools/run_action_special_image_preview_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_special_image_preview_probe.exe `
  --output verification/action-special-image-preview.json
```

All eleven snapshots match with output SHA-256
`1752a2fd68841f964adb158fa4acbfc5c0066ed3e9c0f68303722a160fcc7c2d`.

The action-unit preview sequence `0x00404186` is differential-verified with
eight native snapshots. The suite replaces the special-image refresh, record
coordinate getter, two-byte copy, signed camera readers, timing/frame pair,
tile and unit renderers, image lookup and renderer, coordinate label, sound,
unit class, saturating subtraction, score and byte-bit dependencies. It covers
the unsupported-operation scan, multi-entry list iteration and restored first
byte, zero-versus-nonzero unit-image branches, all local/item/default sound
paths, flag-selected sound pairs, positive and negative signed camera division,
cell-coordinate tile versus pixel-coordinate unit calls, the four- and
two-tick render windows, availability below versus equal to `score/5`, and
unsigned subtraction saturation.

```powershell
python tools/run_action_unit_preview_sequence_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_unit_preview_sequence_probe.exe `
  --output verification/action-unit-preview-sequence.json
```

All eight snapshots match with output SHA-256
`906e11cf9f76f613991420537e2c7ea381bbeac7ffea4539beb7d2bbe66de3c5`.

The action-ready check `0x00406181` is differential-verified with six native
snapshots. The suite writes the real fixed gate at `0x00492E04`, replaces the
condition-ratio and unsigned random-percentage dependencies, and covers the
successful predicate, predicate failure, nonzero global and receiver-byte
gates, the full `0xFF` byte gate, and low-byte truncation of a wider ratio.
Every snapshot verifies the returned 0/1 value, receiver byte one restored from
`+0x10`, and dword `+0x604` cleared.

```powershell
python tools/run_action_ready_check_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_ready_check_probe.exe `
  --output verification/action-ready-check.json
```

All six snapshots match with output SHA-256
`7f8c625795349e5d8f89530db067cf3b574eec28dcb47c49fedbf00cc9cbb81d`.

The action-panel initializer `0x004061FC` is differential-verified with six
native snapshots. The suite replaces unit/class lookup, target coordinates,
two-byte copy, special-class lookup, four fills, candidate expansion, the two
predicates and the fixed-state store. It compares every initialized byte,
dword, candidate-array boundary, expansion seed, state field and call order for
normal, duplicate-unit, alternate-class and `0xFE`/`0xFF` edge vectors.

```powershell
python tools/run_action_panel_initialize_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_panel_initialize_probe.exe `
  --output verification/action-panel-initialize.json
```

All six snapshots match with output SHA-256
`6a10e82020537b186d461010d95462a288303d1ee0443c857824ef58f46533a1`.

The action-panel run loop `0x004064F1` is differential-verified with four native
snapshots. The suite replaces initialization, update, render, secondary,
ready, value-display and tail-update dependencies while executing the shipped
loop itself. It covers two successful cycles, first-cycle ready failure,
second-cycle ready failure, and full-width nonzero ready values.

```powershell
python tools/run_action_panel_run_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_panel_run_probe.exe `
  --output verification/action-panel-run.json
```

All four snapshots match with output SHA-256
`790f73d8aa433f05dbd11fe654178b2ede32ce6cfc4de0262f6d62afdacd31c8`.

The action-panel render dependency `0x00405744` is differential-verified with
five native snapshots. The suite replaces both previews, selected-state access,
the two selector writes, target-coordinate lookup, camera following, random
predicate, text formatting, map refresh, restored-unit display and final close.
It covers the no-prompt path, random rejection, full display, high-byte
coordinates and the zero selector/unit boundary.

```powershell
python tools/run_action_panel_render_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_panel_render_probe.exe `
  --output verification/action-panel-render.json
```

All five snapshots match with output SHA-256
`4f7d5eb5632c3ef28168e9860c81c359d82952fec3d58c663755ad15d94e1360`.

The action-panel completion gate `0x0040639A` is differential-verified with
eight native snapshots. The suite uses the real fixed globals for
`0x00492E04` and `0x004B2C28`, replaces every dependency and records the final
recursive arguments. It covers high-gate reset, state-one action-marker
rejection, zero field, mask 8, target marker, range mismatch, and successful
recursive re-entry from gates zero and one.

```powershell
python tools/run_action_panel_tail_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_panel_tail_probe.exe `
  --output verification/action-panel-tail.json
```

All eight snapshots match with output SHA-256
`2686eb1856580fa3e996934fb96548d08d77fedaa45507bf034b490794fe35ce`.

The action-panel secondary updater `0x00405889` is differential-verified with
twelve native snapshots. The suite replaces the marker/state predicates,
candidate bit writes, random predicate, eight-argument row draw, attack and
movement readers and caps, class lookup, action-score publication, record-byte-5
and fixed-binding sound branches, sound dispatch and mask clear. It covers an
empty list, zero-valued rows, all literal and random action masks, random misses,
state-one and state-star random hits, direct and configuration-gated sounds,
zero and negative attack gates, and two candidates in one list.

```powershell
python tools/run_action_panel_secondary_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_panel_secondary_probe.exe `
  --output verification/action-panel-secondary.json
```

All twelve snapshots match with output SHA-256
`2f9728f217a577d970b308409dd1b1488506ec0bd1c3235afdda4368aa7adc4a`.

The action-panel score updater `0x00405E03` is differential-verified with
fifteen native snapshots. The suite replaces the two lane fills, class and
marker probes, combat score, attack and movement readers, condition ratio,
random predicate, three score bars and the fixed gate. It covers an empty list,
random misses and hits, `'9'`, `':'` at zero and nonzero byte `+0x608`, signed
negative truncation, `'<'` movement transfers including the zero-movement
fallback, attack caps below, equal to and above the score, and one-, two- and
three-candidate maximum propagation. The final state compares all three attack,
movement and score lanes, byte one, dword `+0x604`, both maximum dwords and the
bytes immediately after both cleared lanes.

```powershell
python tools/run_action_panel_update_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_panel_update_probe.exe `
  --output verification/action-panel-update.json
```

All fifteen snapshots match with output SHA-256
`efd0e886cf4c2fcf222e8974fdef2811b4984b4e53f13556618c6f5309ff6208`.

The selected-unit direction and image pair `0x004351DA` and `0x00435829` is
differential-verified with twenty-seven native snapshots. The runner executes
both shipped functions and replaces the native state, coordinate, direction
store and image-refresh boundaries while retaining their complete ordered calls.
The vectors cover equal units, both sentinels, every vertical and same-row
relation, near and far cells on both sides, diagonal offsets in every reachable
classification, the no-store path and both image-selector outcomes. The suite
also verifies the original function's non-obvious split between masked return
values and unmasked paired base-direction writes.

```powershell
python tools/run_action_unit_selection_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_unit_selection_probe.exe `
  --output verification/action-unit-selection.json
```

All twenty-seven snapshots match with output SHA-256
`082c03998dea788f97661949c29839f2d938f8222b83301bfdaeaf2b617126d7`.

The action-unit message formatter `0x0040C02F` is differential-verified with
eight native snapshots. The suite executes the shipped function, replaces the
class-byte, random-modulo and 200-byte record-loader boundaries, and compares
both the ordered dependency calls and the complete produced text. Coverage
includes direct records from the beginning, middle and final table positions,
indirect class/random selection, zero- and high-class bytes, empty records,
mixed escapes, bare backslashes and a trailing backslash.

```powershell
python tools/run_action_unit_message_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_unit_message_probe.exe `
  --output verification/action-unit-message.json
```

All eight snapshots match with output SHA-256
`3a4af0061e77bfaabbac865bcfdac7cbb7782aba6e2ae07089d0469391c20183`.

The action-unit label dispatcher `0x00462174` is differential-verified with six
native snapshots. The suite executes the shipped function and replaces only the
already-verified definition predicate and item-label formatter, comparing the
complete ordered calls and resulting text. It covers active and inactive
definitions, the exact `0xFF` bypass, a wide positive index that is not truncated,
and signed negative indices other than `-1`.

```powershell
python tools/run_action_unit_label_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_unit_label_probe.exe `
  --output verification/action-unit-label.json
```

All six snapshots match with output SHA-256
`bebd155ad0c33c1ec89f5f8449daa24f6d77eb306b0aafd8c0399972ebed54be`.

The action-sound dispatcher `0x0041DC43` is differential-verified with twelve
native snapshots. The suite executes the shipped thiscall entry and replaces its
initializer, seven family handlers, configuration decrement, class lookup and
action toggle. It covers every dispatch branch, an unknown code, zero and
nonzero result dwords, skipped and performed configuration decrements, both
class refreshes in native order and a negative mode value.

```powershell
python tools/run_action_sound_dispatch_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_sound_dispatch_probe.exe `
  --output verification/action-sound-dispatch.json
```

All twelve snapshots match with output SHA-256
`3288018694be1719dc9cdf327870bb20f2ffb7946fe0ea6ee3af99bd22fb3829`.

The action-sound state initializer `0x0041DBBC` is differential-verified with
six native snapshots. The suite executes the shipped thiscall entry and replaces
its definition-code and unit-class boundaries, comparing the complete ordered
calls, all three bound record addresses, both width-truncated inputs, the copied
definition code and the two control fields. Coverage includes zero and maximum
sound/unit bytes, a wide definition byte, a large class index and 32-bit class
pointer wrapping.

```powershell
python tools/run_action_sound_state_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_sound_state_probe.exe `
  --output verification/action-sound-state.json
```

All six snapshots match with output SHA-256
`055a5fa7ba97c74fe3eb569c60a5a94a2805801f2e87c8774b2b54bb40da8f6c`.

The action-sound result marker `0x0043DDA8` is differential-verified with five
native snapshots. It verifies the fixed state address, sound and object-unit
forwarding, mode one/restart zero arguments, zero and full-width success results,
and the conditional marker-6 merge on clean, preset and saturated object bytes.

```powershell
python tools/run_action_sound_result_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_sound_result_probe.exe `
  --output verification/action-sound-result.json
```

All five snapshots match with output SHA-256
`4cb9e2dcb9bfdf6517650c2e017b72c516845272368ae57c9221256d6871dc81`.

The action-value record card renderer `0x00450036` is differential-verified with
sixteen native snapshots. The suite executes the shipped cdecl entry and
replaces every unit, action, camera, text, timing, map, gauge and bitmap
boundary while storing controlled class-name and lookup pointers. It compares
the complete ordered call stream, all three icon placements, the full card
capture, every gauge frame, both optional-value animation thirds, the final
delay and map refresh. Coverage includes missing and `0xFF` channels, positive
and negative deltas, 100-point clipping, coordinate/camera signed division,
32-bit arithmetic wrapping, zero-length animation inputs and both delayed
branches.

```powershell
python tools/run_action_value_record_draw_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_value_record_draw_probe.exe `
  --output verification/action-value-record-draw.json
```

All sixteen snapshots match with output SHA-256
`74596c7a703492300ad958351d2b7c07c27e04f266f90ebb3bc15c7a16d02771`.

The compact action-unit card renderer `0x00450984` is differential-verified with
sixteen native snapshots. The suite executes the shipped cdecl entry and
replaces the unit predicate/class/coordinate, camera, text, timing, map, lookup,
capture, bitmap and gauge boundaries plus the delegated `0x00450036` branch. It
compares the complete ordered stream for the zero no-op, byte-`+5` special
route, normal card, state shadows `0/1/2/3`, both selected-region heights,
negative camera pixels, positive and negative animations, secondary/extras-only
inputs, both final delays, 32-bit extremes and a single-axis animation.

```powershell
python tools/run_action_unit_card_draw_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_unit_card_draw_probe.exe `
  --output verification/action-unit-card-draw.json
```

All sixteen snapshots match with output SHA-256
`55fe01017c297ac758095b99e0251bca370c430fe85ecd217fd033f377c47819`.

The twenty-seven-frame action animation `0x004044E9` is
differential-verified with twelve native snapshots. The suite executes the
shipped thiscall entry while replacing both coordinate/predicate streams,
camera and record accessors, timing/frame boundaries, image/sprite lookup,
capture and map/unit rendering, sound, copy/tint/adjust, selection, label and
preview calls. It compares the complete ordered event stream for the baseline,
all three attack sounds, ordinary and class-dependent death/retreat paths,
capture-enabled six-step tint expansion, target effects with and without
highlight fields, both primary and secondary labels, signed camera extremes and
32-bit threshold wrapping.

```powershell
python tools/run_action_unit_frame_animation_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_unit_frame_animation_probe.exe `
  --output verification/action_unit_frame_animation.json
```

All twelve snapshots match with output SHA-256
`32a79d60d668aa9537f099bfb9970210715d5b7c01200bc5860bf763d6e2ae43`.

The unit range-destination validator `0x0043E273` is differential-verified with
ten native snapshots. The suite executes the shipped cdecl entry while
replacing the status, coordinate, range-expansion and global-byte dependencies.
It compares the complete ordered event stream for status fallback, the masked
unit index, status-seven acceptance and `0xFF` rejection, the last table entry,
global bit-2 acceptance and rejection, ignored global bits, and extreme packed
coordinates.

```powershell
python tools/run_unit_range_check_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/unit_range_check_probe.exe `
  --output verification/unit-range-check.json
```

All ten snapshots match with output SHA-256
`8fb3319dc412c6d10626759bfb69bb9efb97f1fb004fdf83460f95a92850854e`.

The loyalty-gauge animations `0x0040D2A9` and `0x0040D3AE` are
differential-verified with twenty-eight native snapshots. The suite executes the
shipped thiscall entries while replacing
the saturating byte subtraction, bar renderer, timing waits and pump, and the
selector-zero action-window renderer. It compares the complete ordered event
stream and final object byte for increasing and decreasing zero/exact updates,
five integer step sizes, upper and lower saturation, values already outside the
normal one-to-100 range, maximum byte deltas, and deltas below the five-step
quotient.

```powershell
python tools/run_loyalty_gauge_animation_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/loyalty_gauge_animation_probe.exe `
  --output verification/loyalty-gauge-animation.json
```

All twenty-eight snapshots match with output SHA-256
`de6c2faaf64ade15c33dda7cc12360ba8444059311d7190c6a821c91af67e01b`.

The campaign transition request inserter `0x0040D79C` is differential-verified
with nine native snapshots. The suite executes the shipped thiscall entry,
replaces the temporary text-window lifecycle, title action and unit-detail
initializer boundaries, and compares the return byte, the complete 619-byte
receiver state and the ordered lifecycle call stream. Vectors cover insertion
at the first slot and tail, multiple blanks, zero and high-bit selection bytes,
the `0xFF` request bypass, an entirely full table, and the distinction between
the overflow return index `200` and the original class and selection bytes
passed to the unit-detail dialog. This resolves the recovered-assembly versus
Ghidra control-flow conflict from the binary itself.

```powershell
python tools/run_campaign_transition_request_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/campaign_transition_request_probe.exe `
  --output verification/campaign-transition-request.json
```

All nine snapshots match with output SHA-256
`4b10c3d6806f822b8788be758d6c77a3785bd21dc7f170ac529aa6cedde86d20`.

The dialog entry helpers `0x0046B41F`, `0x0046B742` and `0x0046B6B6` are
differential-verified with seventeen native snapshots. The suite replaces the
selected-entry resolver, fixed condition-value lookup and action-window dispatch
boundaries, then compares return values, ordered calls and the complete eight-byte
mutated slot. Vectors cover signed negative indices, zero and high selected
indices, upper-byte modifiers, the `0xFFFF` sentinel, and registration commands
at the base, offset and byte-wrap boundaries.

```powershell
python tools/run_action_dialog_entry_helpers_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_entry_helpers_probe.exe `
  --output verification/action-dialog-entry-helpers.json
```

All seventeen snapshots match with output SHA-256
`d143cd195fb2f9d4a75d4361f02d48e4708dcbba2975a7d426aa8b5c27d91c48`.

The action-dialog selection dispatchers `0x0046B3DA` and `0x0046B671` are
differential-verified with eight native snapshots. The suite replaces the
selected-record resolver, receiver virtual gate, fixed sound and final
affordability/quantity boundaries, then compares the complete ordered call
stream. Vectors cover blocked and allowed gates, negative and high-bit indices,
sound-before-final-dispatch ordering, and exact selected-record forwarding. The
native trace also confirmed the `0x0046B671` virtual gate that Ghidra pseudocode
had made easy to overlook.

```powershell
python tools/run_action_dialog_selection_dispatch_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_selection_dispatch_probe.exe `
  --output verification/action-dialog-selection-dispatch.json
```

All eight snapshots match with output SHA-256
`9eae0bb6e5efd10882293be489e09104151b3fe7d3cac68ec0b8f2b63fd0ae31`.

The action-dialog selection visuals `0x0046BDAC` and `0x0046BE3B` are
differential-verified with nine native snapshots. The suite replaces the
`GetDlgItem`, `RedrawWindow`, `GetSysColor` and `GetDlgCtrlID` imports plus the
styled-control, detail and delta-record boundaries. It compares the complete
ordered redraw and paint traces. Vectors cover unchanged state, active-to-active,
active-to-inactive, inactive-to-active, high-byte wrapping to a byte state,
matching and mismatching control ids, and both system-colour paths.

```powershell
python tools/run_action_dialog_selection_visuals_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_selection_visuals_probe.exe `
  --output verification/action-dialog-selection-visuals.json
```

All nine snapshots match with output SHA-256
`f10d223f561e045bf0be37134eb18b729f369f892bb5d3b2b6599b3d74fba52c`.

The action-dialog mode toggle `0x0046B9DC` is differential-verified with eight
native snapshots. The suite replaces `IsWindowVisible`, `ShowWindow`, fixed
subobject field accessor `0x00472C90` and forced sound `0x004746AD`, then
compares the complete ordering of visibility checks, sound, field reads, window
show commands and final byte state. Vectors cover changed and unchanged modes,
visible and hidden owners, modes zero and one, high-byte wrapping and other
mode values. The native trace also corrected the recovered sound boundary from
the Ghidra symbolic call to the actual direct-sound function `0x004746AD`.

```powershell
python tools/run_action_dialog_mode_toggle_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_mode_toggle_probe.exe `
  --output verification/action-dialog-mode-toggle.json
```

All eight snapshots match with output SHA-256
`770c7f54f40bc3180dee89f7e540bc29f2b92ed952cf2d0afb95281d6023df20`.

The action-dialog value initialization `0x0046B931` is differential-verified
with four native snapshots. The suite replaces window attachment `0x004623A6`,
fixed-state accessor `0x0040E1D0`, subobject attachment `0x0046280A`, list
configuration `0x00472281`, and the `SetDlgItemInt`/`GetDlgItem` imports. It
compares the complete call order, receiver window and subobject arguments,
fixed table, control identifiers, state value and both returned list handles.
The traces also verify that control `0x56E` is resolved twice rather than
caching its first handle.

```powershell
python tools/run_action_dialog_value_initialization_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_value_initialization_probe.exe `
  --output verification/action-dialog-value-initialization.json
```

All four snapshots match with output SHA-256
`813603eec99f77a3bafd9fdf27c8464e241ef7f26a696bd038a540843d82d169`.

The action-dialog record refresh `0x0046BB6F` is differential-verified with four
native snapshots. The suite replaces the controller field getter
`0x00472F30`, validation predicate `0x00407907` and final window refresh
`0x0046403F`. It compares the complete traversal and call order for all 200
records, the exact skip behavior for `0xFF` action slots, every returned dword,
and an FNV-1a digest of the complete 1,600-byte record block.

```powershell
python tools/run_action_dialog_record_refresh_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_record_refresh_probe.exe `
  --output verification/action-dialog-record-refresh.json
```

All four snapshots match with output SHA-256
`a82e1a371dca2f4c16d1cb69982d047432a91a2e542db4788cb2212932086fdc`.

The action-dialog setup completion `0x0046BBE0` is differential-verified with
four native snapshots. The suite replaces action-list initialization
`0x00463CFB`, menu reset `0x004676EF`, record fill `0x0046677D`, current-role
selection `0x00464D2B`, layout `0x004640CD` and the `SendMessageA` import. It
compares the strict mode-zero and rebuild branch order, the six 32-bit action
order words, record pointer and filter arguments, both branch-only calls, the
final current-role write and an FNV-1a state digest. The native trace corrected
the order representation from seven bytes to six dwords and verified that only
the low byte of the dirty register argument is consumed.

```powershell
python tools/run_action_dialog_setup_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_setup_probe.exe `
  --output verification/action-dialog-setup.json
```

All four snapshots match with output SHA-256
`61d4f06d9802d700b9341bea9c71dfdb9f09d0390b895f18363d92b6ea7b2330`.

The action-dialog width query `0x0046C4B9` is differential-verified with six
native snapshots. The suite replaces the `SendMessageA` import and compares the
complete ordered measurement calls, fixed primary and alternate text pointers,
window handles, mode branch, signed threshold behavior at 51 pixels, repeated
query behavior and final 32-bit wrapped result. Vectors cover the exact boundary,
negative measurements, high-bit mode values and both text branches.

```powershell
python tools/run_action_dialog_width_query_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_width_query_probe.exe `
  --output verification/action-dialog-width-query.json
```

All six snapshots match with output SHA-256
`42ef03b824fe84768c30c2531ee1d4b82dfa35f0cd37566c01cfb4349496a978`.

The action-dialog list finalization `0x0046C43A` is differential-verified with
four native snapshots. The suite replaces `0x00472880`, `0x004728A0`,
`0x0044F960`, `0x00469C60`, `0x004623A6` and the `GetDlgItem` import, and uses
an executable object-method slot at `+0x28` for the primary callback. It
compares the complete ordered call sequence, relative subobject offsets,
control `0x5B1`, parent/secondary window identities and the primary callback's
this-field identity. The trace also corrected the primary dispatch as a direct
method pointer stored at object `+0x28`, not a second vtable dereference.

```powershell
python tools/run_action_dialog_list_finalize_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_list_finalize_probe.exe `
  --output verification/action-dialog-list-finalize.json
```

All four snapshots match with output SHA-256
`be09cfd0bc3ecb3ff938f84ff50760abc7036c84494c958d20d1fa65572bb8e4`.

The action-dialog constructor `0x0046BFA5` is differential-verified with four
native snapshots. The suite replaces both subobject initializers `0x004730B0`
and `0x004730D0` plus both cross-link stores `0x00472A30` and `0x00472FD0`. It
compares construction and store order, relative subobject offsets, receiver
zeroing, both bidirectional links, the returned receiver and a complete
seven-page state digest after normalizing the two process-relative pointers.

```powershell
python tools/run_action_dialog_constructor_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_constructor_probe.exe `
  --output verification/action-dialog-constructor.json
```

All four snapshots match with output SHA-256
`06564c32b288297f992f9f36de7409692d5b045d8c0c0dfda0b1f6f573589cad`.

The action-dialog record insertion `0x0046BA91` is differential-verified with
six native snapshots. The suite replaces slot lookup `0x00468448`, current-value
creation `0x0041C3C0` and submission `0x00463D83`. It compares the lookup input,
the strict 200-slot boundary, exact record-byte layout, current `-1` branch,
low-byte submission argument, restored sentinel, result byte and complete
receiver state digest.

```powershell
python tools/run_action_dialog_record_insert_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_record_insert_probe.exe `
  --output verification/action-dialog-record-insert.json
```

All six snapshots match with output SHA-256
`9ac036f53922f5c074a5c7b2e5020b4c5d4698e35ab7d92e20e4069ee9be61dd`.

The action-dialog action commit `0x0046BEFB` is differential-verified with nine
native snapshots. The suite replaces controller lookup `0x004065F0`, record
count `0x0040D6E0`, both fixed-state sound dispatches `0x004746AD`, removal
`0x00468CDC`, action notification `0x0046942A`, overview dispatch `0x004698AF`,
word masking `0x00409500`, toggle `0x00479A01` and list layout `0x004640CD`.
It compares the low-byte action gate, lookup rejection, the strict 199/200
record boundary, sound-before-removal ordering, removal failure, both
receiver-relative object dereferences and the complete successful-update call
order. The machine code also establishes that the two Ghidra
`CRichEditView::OnUpdateCharBold` labels are fixed-state direct-sound calls.

```powershell
python tools/run_action_dialog_action_commit_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_action_commit_probe.exe `
  --output verification/action-dialog-action-commit.json
```

All nine snapshots match with output SHA-256
`99fa22f795cf884e84ac94183c6187b5738f44a517131cf152b038fa108eb16a`.

The action-dialog unit detail refresh `0x0046942A` is differential-verified with
six native snapshots. The suite replaces controller lookup and both slot-state
getters, `GetDlgItem`, `SetWindowTextA`, text formatter `0x00461DDC`, progress
initializer `0x00461448`, rectangle query `0x00461B6A`, `InvalidateRect`,
`UpdateWindow`, unit-label formatter `0x00462174`, `ShowWindow`, image setter
`0x004633CF`, condition image `0x00472C70`, condition identity `0x0045F710` and
detail formatter `0x00462005`. It compares both present and absent slot branches,
all control IDs and text addresses, progress targets, rectangle erase ordering,
label and detail text, image object offsets, condition pointers, common format
selection and a receiver state digest.

The native trace corrected two Ghidra omissions: both slots always update the
common image object at `+0x90/+0xA4`, and the absent-slot common formatter passes
the fixed `0x00486CFC` argument while the present branch passes the condition
record identity. It also confirms that only the low byte of the detail-state
argument is consumed.

```powershell
python tools/run_action_dialog_unit_details_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_unit_details_probe.exe `
  --output verification/action-dialog-unit-details.json
```

All six snapshots match with output SHA-256
`9c70e18debdbaa7889e67d665f750295a03390bf2c7bf5fe1da7451ea51d1e16`.

The action-dialog enable-state routine `0x004698DD` is differential-verified
with six native snapshots. The suite replaces dialog lookup, window
enable/show, both rectangle refreshes, list messages and fixed-window lookup,
then compares the full 50-control call sequence, fixed window address, commands,
message order and signed count boundaries for disabled, first, interior, last
and out-of-range list states.

```powershell
python tools/run_action_dialog_enable_state_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_enable_state_probe.exe `
  --output verification/action-dialog-enable-state.json
```

All six snapshots match with output SHA-256
`569679e8e073116b97cdd7c7acc566da3363379be3b8baaf0060c48bb6006f3b`.

The action-dialog rectangle refresh `0x00469A5E` is differential-verified with
four native snapshots. The suite replaces `GetDlgItem`, `InvalidateRect`,
`UpdateWindow`, and the child-parent rectangle query `0x00461B6A`; it compares
dialog loads, fixed control order `0x58E/0x58F`, the reused stack rectangle,
erase flag zero, update ordering and unchanged receiver state. The readable
enable-state path now calls this implementation instead of jumping to the
native address.

```powershell
python tools/run_action_dialog_rectangle_refresh_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_rectangle_refresh_probe.exe `
  --output verification/action-dialog-rectangle-refresh.json
```

All four snapshots match with output SHA-256
`98b7ddaca6b5de93bf1e1674282b84d072a9b417c9e362ff2c3d4f2e3fa968ee`.

The action-dialog selection navigation `0x00469ADC` is differential-verified
with eight native snapshots. The suite replaces dialog/list lookup, list
messages and the `0x00469ECB` notification. It exercises unchanged positions,
negative movement, the final item, movement past the count, empty and already
negative lists, signed addition overflow and clamped no-op behavior.

```powershell
python tools/run_action_dialog_navigation_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_navigation_probe.exe `
  --output verification/action-dialog-navigation.json
```

All eight snapshots match with output SHA-256
`b6f36d3ba16711bbba73efb70811c4879fb8a15aeb0abbac0a4f4ba293dc8b3b`.

The action-dialog selection notification `0x00469ECB` is differential-verified
with twelve native snapshots. The suite covers code seven, code ten with and
without focus, empty and negative list counts, unchanged and rejected item
states, selections with and without an explicit owner window, every navigation
control boundary, fixed sound selection, overview artwork, surface operations,
all three detail slots and the secondary virtual method.

Native disassembly corrected three Ghidra misidentifications: the apparent
`CRichEditView::OnUpdateCharBold` calls are direct-sound dispatches through the
fixed object `0x004B69B0`, and the low byte of the detail slot is the only part
consumed by `0x0046942A`. The readable navigation path now calls this function
instead of jumping to the native address.

```powershell
python tools/run_action_dialog_selection_notification_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_selection_notification_probe.exe `
  --output verification/action-dialog-selection-notification.json
```

All twelve snapshots match with output SHA-256
`cb2525b080e0896866a309f670df14e5eed4074413856a90997c07ee4af9599d`.

The action-dialog control hit test `0x00469B7E` is differential-verified with
thirteen native snapshots. The suite replaces cursor lookup, point-to-window
resolution, extended-style query, parent traversal, dialog item lookup, enabled
state, rectangle query and point containment. It exercises disabled controls,
an unrelated top-level window, direct and one/two-level parent chains, all three
control outcomes, no hit, null and secondary window pointers, inclusive
left/top and exclusive right/bottom rectangle boundaries, and negative screen
coordinates.

```powershell
python tools/run_action_dialog_hit_test_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_hit_test_probe.exe `
  --output verification/action-dialog-hit-test.json
```

All thirteen snapshots match with output SHA-256
`8503a10fda913d9a4c31692cb95995e3ba79ed7e547e44549ee5e29c3cbf9d5a`.

The action-dialog mouse gate, begin and move handlers `0x0046A77F`,
`0x0046A7E8` and `0x0046A852` are differential-verified with fourteen native
snapshots. The suite replaces the extended-style and parent chain, dialog-owner
lookup, control hit test, virtual selection dispatch and capture operations. It
covers owner and local-state rejection, parent traversal, all hit results,
capture ownership and release ordering.

Native disassembly exposes an always-taken condition in `0x0046A7E8`: the final
argument is masked to 16 bits and then compared with the full 32-bit `-1`.
The readable path preserves this machine-code behavior rather than correcting
the apparent source-level mistake.

```powershell
python tools/run_action_dialog_mouse_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_mouse_probe.exe `
  --output verification/action-dialog-mouse.json
```

All fourteen snapshots match with output SHA-256
`ff0c4ece1e992cb2d06aac433b1f39ee44edc70cdef458c29a0b2905edaf507a`.

The action-dialog-paint suite verifies `0x0046A1A3` with sixteen snapshots.
Native execution keeps the shipped item painter in place while replacing only
its resource initialization, global-mode, exit-registration, list, cursor,
window, palette, tiling, brush, text and record boundaries. The vectors cover
one-time initialization and reuse, light and dark modes, hover before and after
the enabled gate, disabled items, window mismatch, tile failure fallback, list
height and record failure, positive and negative rectangles, qualified class
colors and item-window rejection. The trace compares event order, transformed
cursor coordinates, every rectangle, both tile resources, colors, pens, text
parameters and the region lifetime. Output SHA-256 is
`35c9e239f905acbb60fca8a848358729e3ab2c20ae556502c49ee33216be9630`.

```powershell
python tools\run_action_dialog_paint_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_paint_probe.exe `
  --output verification\action-dialog-paint.json
```

The action-dialog-finish suite verifies `0x00469C60` with twelve snapshots.
Native execution keeps the shipped completion routine while replacing only its
dialog, tracker, action-state, global-value, rectangle, list, selection and
device boundaries. The vectors cover no records, first and last records,
fixed-stride and complete record patterns, positive and negative centering,
odd dimensions, wrapped dimensions, wrapped signed rectangles, high handles,
negative device metrics and wrapped row heights. The trace compares every
window operation, all three holder attachments, fixed-state reads, predicate
order, inserted record addresses, selection notification and device release.
The native differential also corrected the original `SetParent` argument order
from the initial readable draft. Output SHA-256 is
`a2d4a01dc72a0f33c90b01256caac83f7225b3d7c53570f0523b92184bc38ce8`.

```powershell
python tools\run_action_dialog_finish_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_finish_probe.exe `
  --output verification\action-dialog-finish.json
```

The action-dialog-detail suite verifies `0x0046A6AE` with eight snapshots.
Native execution keeps the shipped detail painter in place while replacing
`GetDlgItem`, `IsWindowEnabled`, `GetClientRect`, and the styled-text renderer
`0x0046146F`. The vectors cover both controls, enabled and disabled states,
window mismatch, one handle shared by both controls, a null first or second
child, and negative rectangle coordinates crossing the sign boundary. The
trace compares control lookup order, enablement gating, every renderer target
offset, the reused client rectangle, null text and render mode five. Output
SHA-256 is
`27ff03f6736bfe20e105588a87cb85da80fd7b78c4bfbb5dd33568254b4d3a96`.

```powershell
python tools\run_action_dialog_detail_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_detail_probe.exe `
  --output verification\action-dialog-detail.json
```

The action-dialog selection commit `0x0046A89E` is differential-verified with
twelve native snapshots. The suite replaces controller lookup,
`0x004095E0/0x00409680` state reads and the row-dialog commit. It covers all
valid low-byte selections, high-byte masking, the `0xFF` short circuit,
high-bit handling, distinct repeated-lookup results, null controllers and
receiver-state preservation.

```powershell
python tools/run_action_dialog_action_selection_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_action_selection_probe.exe `
  --output verification/action-dialog-action-selection.json
```

All twelve snapshots match with output SHA-256
`e69e2b4388303b887a0d2b7e6c57e13b0478d133572e5fdfefc8a5191ad2d2e0`.

The action-dialog container constructor `0x0046A917` is differential-verified
with four native snapshots. The suite replaces four subobject constructors and
the two cross-link stores. It verifies initialization order, both zero writes,
the bidirectional `+0xC`/`+0x1B0` links at offsets `+0x50` and `+0x24`, and the
returned receiver.

```powershell
python tools/run_action_dialog_container_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_container_probe.exe `
  --output verification/action-dialog-container.json
```

All four snapshots match with output SHA-256
`bc0fb20801bfb88bea3a06026f25b1e573dd969c0b81ba968224e697f2a16a04`.

The complete action-dialog window procedure `0x0046AA02` is differential-verified
with twenty-five native snapshots. The suite replaces both child-window virtual
dispatches, initialization, close, action-panel mouse, reset, paint, sizing,
navigation, color, selection, capture, message-send and dialog-end boundaries.
It covers initialization and teardown, each child gate, every handled message,
capture ownership, command masking, notification payloads and native return
values.

Native disassembly corrected a Ghidra reading error: initialization sends
command `0x3EB` to receiver `+0xE0` first and command `0x5B1` to receiver `+0x0C`
second. Ordinary messages use the opposite order, `+0x0C` before `+0xE0`.
The mouse paths pass the full `wParam`, the low 16 bits of `lParam`, and a third
high-word argument; the low word is the only input consumed by `0x0046A7E8`
and `0x0046A852`.

The default action-dialog window path now executes the differential-verified
readable implementations for field storage `0x0044F960`, mouse gate and handlers
`0x0046A77F/0x0046A7E8/0x0046A852`, hit testing `0x00469B7E`, navigation
`0x00469ADC`, selection notification `0x00469ECB`, capture-count transitions
`0x0046A72E/0x0046A75C`, and Win32 `GetCapture`, `SendMessageA` and `EndDialog`
operations. It no longer jumps back to those native addresses. The only native
entries in this path now route through the differential-verified readable paint
helper `0x0046A1A3`, detail helper `0x0046A6AE`, and finalization helper
`0x00469C60` rather than jumping to their native addresses.

```powershell
python tools/run_action_dialog_window_procedure_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_window_procedure_probe.exe `
  --output verification/action-dialog-window-procedure.json
```

All twenty-five snapshots match with output SHA-256
`158f5065289153d911c4b48bba3522f00f45762d45dd5de884d611478058ff67`.

The action-dialog visibility mode `0x0046AF6E` is differential-verified with
nine native snapshots. The suite replaces visibility, forced sound, enabled
state, field access and window-show boundaries. It covers unchanged and changed
modes, visible and hidden owners, both operational modes, other modes, wrapped
high bytes and negative values. Native disassembly confirms the enabled-state
update precedes each pair of child-window operations and the mode byte is stored
even for unsupported values.

```powershell
python tools/run_action_dialog_visibility_mode_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_visibility_mode_probe.exe `
  --output verification/action-dialog-visibility-mode.json
```

All nine snapshots match with output SHA-256
`7bf6fe809c346b3b62c26a6aeaa9d69fbcf2060165d9e272be30252ee9f55d18`.

The action-dialog initialization `0x0046AEB8` is differential-verified with four
native snapshots. The suite replaces window centering, fixed-state access,
dialog-item lookup and integer publication, window tracking, column layout and
message delivery. It checks exact call order, both receiver handles, fixed state
and table addresses, the `0x56D` to `+0x27C` attachment, controls `0x5B1/0x3EB`
and the final `0x130C` message.

```powershell
python tools/run_action_dialog_initialization_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_initialization_probe.exe `
  --output verification/action-dialog-initialization.json
```

All four snapshots match with output SHA-256
`f615d2f737c60d0c51bd05b6f7a24ca1b13a3b66fb20c43de81593326e6419f5`.

The action-dialog list sizing function `0x0046A118` is differential-verified
with seven native snapshots. The suite replaces item lookup, client rectangle,
DC acquisition, device-capability query, `MulDiv` and DC release. It covers the
accepted and rejected selectors, zero dimensions, negative extents, 32-bit width
wraparound, an overflowing scaled-height result and negative device input.

```powershell
python tools/run_action_dialog_sizing_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_sizing_probe.exe `
  --output verification/action-dialog-sizing.json
```

All seven snapshots match with output SHA-256
`c57dd41b22487c5435bd8ed05d58dfabd857fef8265e92ee5e8fa6a440dcf4b8`.

The action-dialog teardown `0x00469E77` is differential-verified with four native
snapshots over distinct runtime overlay and game-window values. The suite
replaces visibility, surface selection, surface refresh, surface configuration
and parent assignment. It confirms the hide/select/refresh/configure/select/
reparent order and that both final Win32 operations use the loaded globals rather
than hard-coded handles.

```powershell
python tools/run_action_dialog_reset_differential.py `
  --exe C:/Users/40902/Desktop/caocaozhuan-remake/Ekd5.exe `
  --working-directory C:/Users/40902/Desktop/caocaozhuan-remake `
  --cxx-probe build-win32/Release/action_dialog_reset_probe.exe `
  --output verification/action-dialog-reset.json
```

All four snapshots match with output SHA-256
`5ce3dcccb2f82b89ed4a97af0f91ef62ef1f9107ed65ddf49c2e8b17c345c2d0`.

The action-dialog affordability path `0x0046B043` is differential-verified with
eight native snapshots. The suite covers primary-display failure, both label
format branches, the selected-slot `200` boundary, absent and mapped action
icons, registration and non-registration, signed condition values, wrapped high
bytes and complete receiver-state hashes. Native execution corrected two
Ghidra omissions: the condition call writes only `CL`, so the modifier retains
the receiver pointer's high 24 bits, and the conversion branch independently
reacquires the target then source identity addresses.

```powershell
python tools/run_action_dialog_affordability_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_affordability_probe.exe `
  --vectors tests\vectors\action_dialog_affordability.tsv `
  --output verification\action-dialog-affordability.json
```

All eight snapshots match with output SHA-256
`71fbe390989640278c7bd75861fc6f2524fdb74e2a7edc8887fb738862e1da5b`.

The action-dialog role reset `0x0046B32A` is differential-verified with four
native snapshots. The suite replaces the six helper boundaries plus the
`SendMessageA` and `SetFocus` imports. It covers zero, nonzero and wrapped mode
bytes, high-byte preservation and the full receiver-state hash. Native evidence
separates this function from `0x0046BBE0`: the action order ends in `9` rather
than `8`, records begin at `+0x54` rather than `+0x58`, and focus is assigned
after layout.

```powershell
python tools/run_action_dialog_role_reset_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_role_reset_probe.exe `
  --vectors tests\vectors\action_dialog_role_reset.tsv `
  --output verification\action-dialog-role-reset.json
```

All four snapshots match with output SHA-256
`3540412079427ab2a3911f74cac2015d4bc7f05f2287005739669f24ac9997e3`.

The action-dialog command reset `0x0046B5E0` is differential-verified with four
native snapshots. The suite replaces both initialization boundaries, the menu
refresh, command-record fill, send-message import and layout. It covers zero,
nonzero and wrapped mode bytes plus high-byte preservation. The trace confirms
the five-entry order `0/4/5/11/9`, command storage at `+0x50`, the `+0x1C` zero
write, and layout after command filling.

```powershell
python tools/run_action_dialog_command_reset_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_command_reset_probe.exe `
  --vectors tests\vectors\action_dialog_command_reset.tsv `
  --output verification\action-dialog-command-reset.json
```

All four snapshots match with output SHA-256
`f3488929cb454cc93ea3cace76243d428757558632ceddeca28de95563647b6e`.

The action-dialog quantity path `0x0046B479` is differential-verified with ten
native snapshots. The suite replaces the condition/current accessors, both
binding operations, temporary object lifecycle, capture scope, quantity dialog,
redraw/remove/update boundaries, clamped addition and `SetDlgItemInt`. It covers
the redraw and exhausted-removal branches, a binding changed during the modal,
zero and negative quantities, integer minimum, zero old binding and wrapped
32-bit subtraction and cost multiplication. The default `0x0046B671` dispatch
now calls this readable implementation.

```powershell
python tools/run_action_dialog_quantity_apply_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_quantity_apply_probe.exe `
  --vectors tests\vectors\action_dialog_quantity_apply.tsv `
  --output verification\action-dialog-quantity-apply.json
```

All ten snapshots match with output SHA-256
`74341e4091c23426da26eeedbe66e285c39f73e40c9a381faa0d7e363c46b664`.

The action-dialog window router `0x0046B7CE` is differential-verified with ten
native snapshots. The runner installs two synthetic dispatch vtables, replaces
the initializer, field store, mode toggle plus `SendMessageA` and `EndDialog`,
and compares normalized child offsets, dispatch order, short-circuit results,
device marker handling and receiver state. Initialization proves that child
results are ignored before both subobjects are linked. Native evidence also
confirms that the mode handoff is byte-wide: the high register residuals are
not part of `0x0046B9DC` behaviour.

```powershell
python tools/run_action_dialog_window_routing_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_window_routing_probe.exe `
  --vectors tests\vectors\action_dialog_window_routing.tsv `
  --output verification\action-dialog-window-routing.json
```

All ten snapshots match with output SHA-256
`84d79cac3363de6a0f41814fe65b1273a3b2947c6525e2873db42a599dc27bb6`.

The action-dialog selection commit `0x0046BC8D` is differential-verified with
ten native snapshots. The suite replaces record selection, controller source
lookup, action validation, condition-triplet clearing, sound, update scope,
both count queries, action-record commit, list-item removal, relayout and both
virtual slots. It covers negative indices, validation rejection, all three
count-order relations, signed boundary comparisons, record mutation and the
complete virtual-result handoff. The native image stores this entry in vtable
slot `0x004873D4`; no direct call site exists.

```powershell
python tools/run_action_dialog_selection_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_selection_commit_probe.exe `
  --vectors tests\vectors\action_dialog_selection_commit.tsv `
  --output verification\action-dialog-selection-commit.json
```

All ten snapshots match with output SHA-256
`fa7e133c2fcc97d9c3c39573a97faf63a1dd61a311738d2801e2732baf46f0fd`.

The list-control grade formatter `0x0046CC75` is differential-verified with ten
native snapshots. The suite replaces virtual slot `+0x54` and the `wsprintfA`
import, then compares the signed band selection, exact fixed literal address,
attribute id and complete output buffer. It covers every boundary plus a
negative value, signed maximum and a nonzero high byte above the cross cutoff.
The native image stores this entry in vtable slot `0x004874E0`.

```powershell
python tools/run_list_control_grade_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\list_control_grade_probe.exe `
  --vectors tests\vectors\list_control_grade.tsv `
  --output verification\list-control-grade.json
```

All ten snapshots match with output SHA-256
`29b5b1dd9548b0db9e61d5efeb33b89bd506624e532e2cd9069d6dbeb7559faf`.

The quantity-dialog initializer `0x0046DD57` is differential-verified with ten
native snapshots. The suite replaces `0x0046DC1C` and compares the normalized
receiver, command, window, text, flag, effective return value and complete
`0x50`-byte receiver state. It covers every decimal boundary, a high-byte-only
factor and signed-result values including `0x80000000` and `0xFFFFFFFF`.
Although Ghidra labels this function `void`, the native tail call leaves
`0x0046DC1C`'s result in EAX and the quantity callers consume it.

```powershell
python tools/run_quantity_dialog_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\quantity_dialog_initialization_probe.exe `
  --vectors tests\vectors\quantity_dialog_initialization.tsv `
  --output verification\quantity-dialog-initialization.json
```

All ten snapshots match with output SHA-256
`cf0974582e48b650e6897f3608b9a0586a50cdb6cdc75b75776a4615cafcde44`.

The quantity-dialog runtime `0x0046DC1C` is differential-verified with ten
native snapshots. The suite replaces the class-half accessor, table-field
accessor, child-dialog creation, fragment render, modal entry, message pump and
child destruction, then compares every call, normalized receiver, complete
`0x50`-byte receiver state and the preserved modal result. It covers null and
non-null text, zero and nonzero cleanup flags, high class bytes, full-width
resource values and signed results including `0x80000000` and `0xFFFFFFFF`.

```powershell
python tools/run_quantity_dialog_runtime_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\quantity_dialog_runtime_probe.exe `
  --vectors tests\vectors\quantity_dialog_runtime.tsv `
  --output verification\quantity-dialog-runtime.json
```

All ten snapshots match with output SHA-256
`dbff6d7fb34aa73c3ffdff9f5cb40209741275c0b1d4208a29ebab0f17ac431d`.

The list-control message pump `0x0046D4D7` is differential-verified with
thirteen native snapshots. The suite replaces `SetTimer`, `SetCursor`,
`GetMessageA`, `KillTimer`, `TranslateMessage` and `DispatchMessageA`, supplies
deterministic cursor-table entries and compares every callback in order, the
complete `0x48`-byte receiver, `+0x28` session state and the final EAX value.
It covers close, focus loss, mouse movement with each button mask, both button
downs and ups, `WM_SETCURSOR` ordinary and closing paths, same-window
`WM_SYSCOMMAND` toggling and a negative `GetMessageA` result.

Native execution exposed a Ghidra control-flow error: mouse movement and both
button-down handlers jump directly back to the pump loop after changing the
cursor, while the pseudocode showed them falling through to
`TranslateMessage`/`DispatchMessageA`. The readable implementation follows the
recovered jump table and assembler branches.

```powershell
python tools/run_list_control_message_pump_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\list_control_message_pump_probe.exe `
  --vectors tests\vectors\list_control_message_pump.tsv `
  --output verification\list_control_message_pump.json
```

All thirteen snapshots match with output SHA-256
`efab52aef1bf4e1a30a272cf5f819b82b33714e7c2a963422902798c039072f7`.

The list-control initializer `0x0046D749` is differential-verified with eight
native snapshots. The suite replaces its internal draw, decode, resource,
container, text, fill and window/NT-user boundaries, then compares every ordered
callback, the final return value and the complete `0x80`-byte receiver. It also
seeds the native `0x00486928` width and `0x0048692C` height before each call.
Vectors cover the normal `436x100` dialog, a `496x144` resize and wrapped
negative dimensions, preventing the reconstruction from silently hardcoding the
default geometry.

```powershell
python tools\run_list_control_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\list_control_initialization_probe.exe `
  --vectors tests\vectors\list_control_initialization.tsv `
  --output verification\list_control_initialization.json
```

All eight snapshots match with output SHA-256
`3b07522258c5b3399a392786e99f63772b9911047da1907f9f310f0858332891`.

The quantity-dialog chain `0x0046E1AC`, `0x0046DE9C` and `0x0046DFA0` is verified
with twenty-eight native snapshots. The suite replaces six dialog-control imports and the
fixed condition, scaled-byte, identity, formatting, purchase-message, caret,
integer, update and virtual-dispatch boundaries. It compares every ordered
callback, the complete `0x50`-byte update receiver, the final virtual result and
normalized notification/object addresses. Cases cover accepted and rejected
quantities, zero and negative signed remainders, failed translation, both price
modes, large multipliers, wrapped action indices, notification codes, matching
and non-matching command ids/notifications, scrolling, unrelated messages and
32-bit boundary values. Setup cases cover factor values zero, one, two and
`0xFF`, both price modes, binding values below/at/above `0x63`, high action dword
bits, low-byte-only condition lookup, null control handles, wrapped action
indices, the `+0x38` completion flag and the final EAX result.

```powershell
python tools\run_quantity_dialog_input_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\quantity_dialog_input_probe.exe `
  --setup-cxx-probe build-win32\Release\quantity_dialog_control_setup_probe.exe `
  --output verification\quantity_dialog_input.json
```

All twenty-eight snapshots match with output SHA-256
`9d15dff1c31f321a76df639863b173c1983ca9f4ca52277fb7affe0ee312e1b0`.

The progress-load dialog `0x0041AD06` is differential-verified with nine native
snapshots. The suite replaces the progress prompt formatter, fixed confirmation
and error dialogs, stage-name formatter, file open/read/cleanup boundaries,
status reset, save-source lookup, byte/string copies, action/config/status/action
record decoders, cursor update, scene load, editor predicate, ordinary window
state transition, action-text render, current-directory fallback, editor stream
read and the fixed `0x496F60` data buffer. Every row compares the full ordered
event stream, return value, record counts, scene/dialog/transition fields,
`0x00497738`, map resource state, configuration bytes, the three menu values and
an FNV-1a digest of the first `0x5000` data bytes.

The vectors cover signed slot rejection at `-1` and `10`, prompt cancellation,
initial open failure, empty and invalid headers, the ordinary success tail, the
editor success tail and the editor current-directory fallback. Native execution
proved that `0x0047FCFD` receives the loaded `0x496F60` buffer as its source and
the save-source container as its destination. The earlier draft had that copy
reversed.

```powershell
python tools/run_text_dialog_save_load_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\text_dialog_save_load_probe.exe `
  --vectors tests\vectors\text_dialog_save_load.tsv `
  --output verification\text-dialog-save-load.json
```

All nine snapshots match with output SHA-256
`3b0bb8f70cde4b7c5965f690728075fc35d89f8ad6464ebe8917b4ebf426716a`.

The progress-save dialog `0x0041B16A` is differential-verified with six native
snapshots. The suite replaces the prompt formatter, fixed confirmation and
completion dialogs, stage-name formatter, file open/write/close/release
boundaries, cursor updates, record/config/action-state readers, string copies,
unit/config/status/action encoders, scene save, editor predicate, current-path
fallback and scene-title lookup. Each row compares the ordered event stream,
return value, `0x0049773C` selected slot, `0x00497740` marker, record counts,
payload length and FNV-1a digest, and a digest of the complete `0x56DC` buffer.

The vectors cover cancellation, ordinary status/action packing, the
configuration `[2] == 3` editor-value branch, editor extra-stream output,
write-open failure with current-directory creation, and wrapped slot
`0xFFFFFFFF`, which also exercises the native one-based prompt wrap to zero.
Native execution corrected the earlier status cursor assumption: packing starts
immediately after the two-byte config field, the 128 status records land at
`0x14DC`, and only then does the action loop reset its cursor explicitly to
`0x14DC`. The final payload is `0x54DC` bytes.

```powershell
python tools\run_text_dialog_save_progress_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\text_dialog_save_progress_probe.exe `
  --vectors tests\vectors\text_dialog_save_progress.tsv `
  --output verification\text-dialog-save-progress.json
```

All six snapshots match with output SHA-256
`fda0064b1a48bd4d3b5d4621f1e29e7ed98b53ea8bb1c2ea4d49639e76832778`.

The progress-resource loader `0x0041B51E` is differential-verified with four
native snapshots. The suite replaces holder construction, LZSS open, indexed
decode, close and destruction, and compares ordered callbacks, the returned
boolean, signed index bit patterns, null and non-null output handling, and the
first output byte. Vectors cover failed open, zero decoded size, successful
decode and a negative high-bit index with null output. Native execution
confirmed that failed open destroys the holder without calling close, while a
successful open closes before destruction.

```powershell
python tools\run_progress_resource_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\progress_resource_loading_probe.exe `
  --vectors tests\vectors\progress_resource_loading.tsv `
  --output verification\progress-resource-loading.json
```

All four snapshots match with output SHA-256
`43cc3718717d2eb7c4fdf0c3cbabda481ad9d2fb278c2c0b1e46f085691b8e35`.

The configuration-block access pair `0x0041A1B0` and `0x0041A284` is
differential-verified with five native snapshots. The suite replaces holder
construction, `SVCMN.E5S` opening, current-directory path construction, create,
full-block write, indexed byte write/read, close and release. It compares the
ordered calls, selected low-byte offset, written length, block sum, read result
and final return byte. Native execution corrected the branch interpretation:
`0x00418F5C` returning zero means no existing handle was opened, which takes the
create-and-write-full-block path; an already-open file writes only one byte.

```powershell
python tools\run_configuration_block_access_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\configuration_block_access_probe.exe `
  --vectors tests\vectors\configuration_block_access.tsv `
  --output verification\configuration-block-access.json
```

All five snapshots match with output SHA-256
`3d55277b3d50ed4bb7e82b97918b5bd78640e3446648f5368548a3216c7687fc`.

The configuration-window procedure pair `0x0041BADD` and `0x0041BDB1` is
differential-verified with twelve native snapshots. The suite replaces control
lookup, message dispatch, state readers, resource-mode application, dialog
termination, parent invalidation, reparenting, repaint and all four native draw
helpers. It compares the ordered call stream and return value for initialization,
commands, owner draw, list draw, the three color paths, IME messages and unknown
messages. Native execution caught two implementation errors: the
`WM_CTLCOLOREDIT` and `WM_CTLCOLORBTN` branches were reversed, and `0x0041C3B0`
is re-queried on every list-loop condition, producing six calls for five items.

```powershell
python tools\run_configuration_window_procedure_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\configuration_window_procedure_probe.exe `
  --vectors tests\vectors\configuration_window_procedure.tsv `
  --output verification\configuration-window-procedure.json
```

All twelve snapshots match with output SHA-256
`51944a8ac75699b0e59312198a7004b3ecd298d5c5ad997d1cf6ea982601e268`.

The selection-dialog procedure `0x0041C069` extends this suite with twelve more
native snapshots. It verifies initialization, owner draw, all three
`WM_CTLCOLOR*` paths, both IME messages, the four command identifiers and an
unknown message. Every command is matched only through the low 16 bits of
`wParam`, ends the dialog before writing global `0x0049773C`, and only command
`0x423` returns one. The updated suite has twenty-four snapshots and output
SHA-256
`db777717893ce5d9428dc1a07f22f3385df7a25fdf0a8046445e44815fc8dc9a`.

The action-record submission entry `0x00468834` is differential-verified with
twenty native snapshots. The suite replaces record resolution `0x00463F9C`,
validation `0x004684CC`, and commit `0x00468D7E`, then compares the ordered call
stream and exact controller and record pointers. Vectors cover negative and
minimum negative indices, zero and `0x7FFFFFFF`, failed and successful
validation, arbitrary nonzero validation, a null resolved record, and exact
receiver `+0x50` loading. Negative indices produce no calls. The updated suite
also retains all `0x00468CDC` vectors and matches with output SHA-256
`37867409cd96607fd9c82298aeadefc3042786a992262ece793c4edfe2ed31bb`.

The action-record validation path `0x004684CC` is differential-verified with
sixteen native snapshots. The suite replaces the sound, measurement, state
queries, controller field, allocation lookup and count, item enumeration,
confirmation dialog, text formatter, integer control update, list selection,
redraw and capture release. It compares the complete ordered call stream and
return value across the zero record gate, missing controller entry, exact
200-record limit, 199-record continuation, cancellation, successful
confirmation, negative item counts, high action bytes, zero and wrapped display
results, and both affordability comparison boundaries. Native execution
corrected two pseudocode traps: `0x004065F0` receives the `0x0040C6EA` band, not
the action byte, and the full-table notice uses the `0x0045F670` secondary
record field instead of `0x0041A170`. All sixteen snapshots match with output
SHA-256 `bfe1462159c67e5e1c7017a76e8a9d5f5c77644103d96db73ac5b22924d3fdbb`.

The action-record condition refresh `0x0046871C` and affordability query
`0x00468877` are differential-verified with fifteen native snapshots. The suite
covers all-unavailable and fully populated slot tables, alternating available
slots, duplicate and high action bytes, controller identity, notification
ordering, negative and maximum indices, rejected selections, equal/less/greater
affordability boundaries, action zero, and a maximum action index. Native
execution confirms that unavailable slots retain their previous cached values,
the controller comes from receiver `+0x50`, the affordability comparison is
unsigned, and the selection predicate is consulted before either cost lookup.

```powershell
python tools\run_action_record_refresh_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_record_refresh_probe.exe `
  --vectors tests\vectors\action_record_refresh.tsv `
  --output verification\action-record-refresh.json
```

All fifteen snapshots match with output SHA-256
`c2e000e1c8b418731aa0d7dbb88267cf81ba40405e7737a6c853f373578c4840`.

The action-dialog record-order initializer `0x0046878A` is
differential-verified with four native snapshots. The suite replaces the list,
menu, action-record, current-role and layout boundaries; for this operation it
does not intercept `SetFocus`. It covers zero, nonzero and wrapped mode bytes,
high-byte preservation, the seven-entry order `0/3/8/5/11/7/6`, action storage
at `+0x54`, the `0x1009` rebuild branch and the full receiver-state hash.

```powershell
python tools\run_action_dialog_role_reset_differential.py `
  --operation record-order `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_dialog_record_order_probe.exe `
  --vectors tests\vectors\action_dialog_setup.tsv `
  --output verification\action-dialog-record-order.json
```

All four snapshots match with output SHA-256
`637963eed4794f2153fb3fba4eda4955a15c4b4cb42388acf246f1c2a11e2210`.

The action-slot locator `0x00468448` is differential-verified with six native
snapshots. The suite replaces request counting, insertion, fixed-table half
selection, unit identity lookup and text-dialog dispatch. It covers the empty
and below-limit paths, the last available slot, exactly full, wrapped and
high half-byte full-table states, source byte extraction, unit stride
`0x28`, receiver `+0x0C`, fixed notice text `0x0048E708`, all byte return
values and the complete receiver-state hash. WinMM and Koeicda imports are
muted before native execution.

```powershell
python tools\run_action_dialog_slot_locate_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_dialog_slot_locate_probe.exe `
  --vectors tests\vectors\action_dialog_slot_locate.tsv `
  --output verification\action-dialog-slot-locate.json
```

All six snapshots match with output SHA-256
`19f382792b346c4d0e96cd727507e943e26fe8aa10694b7ca77df1f0db6cde28`.

The settings-mode command dispatcher `0x0045BC23` is differential-verified with
eight native snapshots. The suite replaces the mode setter and virtual message
dispatch boundaries, then compares their ordered call stream, exact receiver
offset, complete message arguments and return value. Vectors cover all four
recognized command identifiers, an unrecognized neighboring identifier, a high
`wParam` half that must be ignored, another window message and a destroy message.
WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_settings_mode_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\settings_mode_command_probe.exe `
  --vectors tests\vectors\settings_mode_command.tsv `
  --output verification\settings-mode-command.json
```

All eight snapshots match with output SHA-256
`b9511b08e988612e153f527239973ed80e77078f6586894c0689e3e116c9cace`.

The settings-window positioner `0x0045B9BB` is differential-verified with nine
native snapshots. The suite replaces the four Win32 window/import boundaries,
sets the recovered viewport dimensions, and compares the ordered call stream,
screen conversion arguments, final placement and complete receiver buffer.
Vectors cover both horizontal half-screen branches, the exact half boundary,
bottom and top clamping, negative coordinates, odd and negative heights, and
32-bit wrapped framed widths. WinMM and Koeicda imports are muted before native
execution.

```powershell
python tools\run_settings_window_position_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\settings_window_position_probe.exe `
  --vectors tests\vectors\settings_window_position.tsv `
  --output verification\settings-window-position.json
```

All nine snapshots match with output SHA-256
`63902d36c684b7c3d6ac4a457b3757b21a44dd9be6f3466740af039c07a50027`.

The settings-window control binder `0x0045BADB` is differential-verified with six
native snapshots. It binds the supplied dialog handle into the embedded object,
runs the verified positioner, forces the fourth choice enabled, then resolves and
updates all four mode controls in native order. Vectors cover independent enable
bits, all-disabled and all-enabled states, bottom clamping and the horizontal
boundary. The suite compares every Win32 call, the complete receiver buffer and
the nested positioner calls; WinMM and Koeicda imports are muted.

```powershell
python tools\run_settings_mode_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\settings_mode_selection_probe.exe `
  --vectors tests\vectors\settings_mode_selection.tsv `
  --output verification\settings-mode-selection.json
```

All six snapshots match with output SHA-256
`c5790d0e3b3cd6974c36e3dd05154be3290e01b871d4161c315ec2cf230e7bce`.

The embedded settings-dialog origin calculation `0x0045B930` and control reset
`0x0045BBA0` are differential-verified with eight native snapshots. Vectors cover
the sentinel origin, grid-derived origins, high stack-byte masking, wrapping
arithmetic, and the reset path's handle and byte initialization. Both functions
are compared over complete receiver buffers; WinMM and Koeicda imports are muted
before native execution.

```powershell
python tools\run_settings_embedding_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\settings_embedding_probe.exe `
  --vectors tests\vectors\settings_embedding.tsv `
  --output verification\settings-embedding.json
```

All eight snapshots match with output SHA-256
`d0651ca2e8dfa6777fe560ba9ab315c5f5231e64474814aea45fe0740328e876`.

The settings mode-button painter `0x0045BD05` is differential-verified with five
native snapshots. The suite patches `GetDlgCtrlID` and the shared owner-draw
boundary, sets each fixed image-list value, and compares every control ID,
device context, control handle, draw mode, two-dword parameter block and null
rectangle. Vectors cover all four mode identifiers plus dialog default control
`2`; WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_settings_mode_button_draw_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\settings_mode_button_draw_probe.exe `
  --vectors tests\vectors\settings_mode_button_draw.tsv `
  --output verification\settings-mode-button-draw.json
```

All five snapshots match with output SHA-256
`4f2666d316fb0f2820529d87190e1f930583563af64341b53d310c154a0a2b6a`.

The action-unit configuration group `0x0045A6BF`, `0x0045A751` and `0x0045A7B7`
is differential-verified with thirteen native snapshots. The suite replaces
unit lookup, byte-bit updates, position configuration, byte read/store and the
state-reset sequence, then compares every call, argument and return value.
Vectors cover missing identities, coordinate values at and beyond both map
dimensions, unvalidated high coordinate bytes, and the exact
set-before-reset/clear-after-reset ordering. WinMM and Koeicda imports are muted
before native execution.

```powershell
python tools\run_action_unit_configuration_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_configuration_probe.exe `
  --vectors tests\vectors\action_unit_configuration.tsv `
  --output verification\action-unit-configuration.json
```

All thirteen snapshots match with output SHA-256
`c97927406bd1257b7e876174aa8089f8ef5edb3030b3be30d6407a09e08a58ed`.

The action-unit region reset `0x0045A80F` is differential-verified with thirteen
native snapshots. The suite replaces coordinate initialization, tile occupancy,
record configuration and state reads, identity resolution and the reset target,
then compares the complete row-major call stream. Vectors cover exact selectors
`0..3`, grouped selectors `4..6`, an invalid selector, empty and nonconfigured
tiles, clamped region ends, high start-byte truncation, and both unchanged reset
arguments. WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_action_unit_region_reset_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_region_reset_probe.exe `
  --vectors tests\vectors\action_unit_region_reset.tsv `
  --output verification\action-unit-region-reset.json
```

All thirteen snapshots match with output SHA-256
`aa619fb64ecdb515408b32cbf83e0c9024fac1eb3efda62a1f9b21ae967c5e09`.

The action-unit selection commit `0x00459D8B` is differential-verified with ten
native snapshots. The suite replaces unit lookup, the action-record clear test,
mask clearing, mode storage, configuration copying and position configuration,
while writing each selector's fixed table value into native memory. Vectors
cover selectors `0..6`, selector `7`, a missing unit, and a non-clear record.
WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_action_unit_selection_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_selection_commit_probe.exe `
  --vectors tests\vectors\action_unit_selection_commit.tsv `
  --output verification\action-unit-selection-commit.json
```

All ten snapshots match with output SHA-256
`8f78ba3ab50905d494dc47be97a593fd63392cb47e053d04c10478f8ad321f2f`.

The action-unit region commit `0x00459E79` is differential-verified with nine
native snapshots. The suite replaces coordinate initialization, tile occupancy,
configuration, state and identity reads, and the selection commit, then compares
the complete row-major call stream. Vectors cover exact selectors `0..3`, grouped
selectors `4..6`, empty and nonconfigured tiles, clamped region ends, and the
unchanged commit payload. WinMM and Koeicda imports are muted before native
execution.

```powershell
python tools\run_action_unit_region_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_region_commit_probe.exe `
  --vectors tests\vectors\action_unit_region_commit.tsv `
  --output verification\action-unit-region-commit.json
```

All nine snapshots match with output SHA-256
`e626289801ffd5be5e4ff2df9c30da38f56b36b85e2247b0ef4040de061c1669`.

The action-unit group assignment `0x0045A46E` is differential-verified with
eleven native snapshots. The suite replaces roster access, unit lookup, all
record byte readers and writers, record copying and initialization, availability
resolution, mode selection and both refresh gates. Vectors cover equal, missing
and configuration-three paths, empty low/high pools, copy paths in both pools,
source-record reuse, both availability-derived modes, and group-zero status.
WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_action_unit_group_assignment_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_group_assignment_probe.exe `
  --vectors tests\vectors\action_unit_group_assignment.tsv `
  --output verification\action-unit-group-assignment.json
```

All eleven snapshots match with output SHA-256
`8cf069e51f63a6cbd49365bac443785a693e3459d470bcada3c84c060bd381b9`.

The text-dialog chain `0x004664CB`, `0x0043DD2B` and `0x0043DCDC` is
differential-verified with nine native snapshots. The suite replaces both
temporary-object constructors, the nested text setter, both dialog entries,
both destructors, the composite prompt and the action-sound marker. It compares
the complete construction/set/open/destruction sequence, temporary-object and
parent identities, resource `0x11A` byte-return truncation, resource `0xF2` full
dword retention, object mask-bit-2 short circuiting, and every non-`0xFF` result
dispatched with the unchanged object. WinMM and Koeicda imports are muted before
native execution.

```powershell
python tools\run_action_option_dialogs_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_option_dialogs_probe.exe `
  --vectors tests\vectors\action_option_dialogs.tsv `
  --output verification\action-option-dialogs.json
```

All nine snapshots match with output SHA-256
`01e5a5bd674fa7ea9b3323eb2fcc716c31dffdd9d540728dcf151b3f15eebf22`.

The unit move-animation predicate `0x004573C1` is differential-verified with
twelve native snapshots. The suite replaces both record readers and compares
the complete identity-then-class call sequence. It covers ordinary identities,
the inclusive `0xA2/A9` bounds, adjacent misses, wrapping high bits, class
`0x31/0x32`, adjacent misses, and a vector that satisfies both branches.

```powershell
python tools\run_unit_move_animation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\unit_move_animation_probe.exe `
  --vectors tests\vectors\unit_move_animation.tsv `
  --output verification\unit-move-animation.json
```

All twelve snapshots match with output SHA-256
`e8aa0c0a660ea40ccf65b1f404ce9654a918bfb1bdd85dbb1f660584cfa1cfc2`.

The scene transition update `0x00429733` is differential-verified with eleven
native snapshots. The suite replaces the two possible sequence calls, writes the
two real global gates, and compares the exact read short circuit plus mode
dispatch. It covers advance, write, zero and `0xFFFF` values, unknown and
high-word modes, either blocked gate, a high complete-state value, and both
gates blocked together.

```powershell
python tools\run_scene_transition_update_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_transition_update_probe.exe `
  --vectors tests\vectors\scene_transition_update.tsv `
  --output verification\scene-transition-update.json
```

All eleven snapshots match with output SHA-256
`276e536a37c911c175f3b1c6413924853f5685b518e432e056e2f15a9c7d9458`.

The dialog sequence pair `0x00461CB0` and `0x00461D18` is
differential-verified with eight native snapshots. The suite replaces each
mode-specific constructor, dialog entry and destructor while leaving both
launcher functions at their shipped addresses. It compares temporary-object
identity, the global instance and game parent, resources `0x148`, `0x147` and
`0x149`, construction/open/destruction order, full-dword mode dispatch, and the
no-op paths for mode two, negative and high-bit values. WinMM and Koeicda
imports are muted before native execution.

```powershell
python tools\run_dialog_sequence_launchers_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_sequence_launchers_probe.exe `
  --vectors tests\vectors\dialog_sequence_launchers.tsv `
  --output verification\dialog-sequence-launchers.json
```

All eight snapshots match with output SHA-256
`767ced54fcf4eaf6706de8e87189e656745e7d5dcb411f41940f1aa9e00d00f0`.

The tracked-window message router `0x00462934` is differential-verified with
seven native snapshots. The suite replaces the global-map lookup and unregister
boundaries while supplying a real virtual handler through the tracker's first
vtable slot. It compares the lookup key, unchanged `message`, `WPARAM` and
`LPARAM`, full signed handler return propagation, exact `WM_DESTROY` equality,
unregister-before-field-clear ordering, and clearing of tracker `+8` only on
message two. WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_tracked_window_routing_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\tracked_window_routing_probe.exe `
  --vectors tests\vectors\tracked_window_routing.tsv `
  --output verification\tracked-window-routing.json
```

All seven snapshots match with output SHA-256
`87ce2d410a0b6aa10b9eb460b6159b618c53c289776b4841e80fc0e74eba899a`.

The item-detail formatter pair `0x00462005` and `0x004620FF` is
differential-verified with fourteen native snapshots. The native worker leaves
both formatter bodies at their shipped addresses and replaces the category,
band, scaled-count, quantity-label, item-label and formatting boundaries. It
covers missing details and effects, all three category-prefixed detail paths,
the generic label fallback, both effect branches, low-byte category and count
truncation, wide and negative item indices, and exact dependency ordering.
WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_item_detail_format_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\item_detail_format_probe.exe `
  --vectors tests\vectors\item_detail_format.tsv `
  --output verification\item-detail-format.json
```

All fourteen snapshots match with output SHA-256
`4f5583a9d9e29ee730f11f3fe9b3f4031564aead1238993d0324bd579c5104e3`.

The map-drag finish routine `0x00461157` is differential-verified with seven
native snapshots. The worker leaves the routine at its shipped address and
replaces the fixed camera preparation, pane-border, packed-dimension,
camera-origin, object reset, capture release and surface selection boundaries.
It covers inactive capture, exact rectangle forwarding, two independent
dimension lookups, negative origins, truncating division, 32-bit multiply wrap
and wide packed dimensions. WinMM and Koeicda imports are muted before native
execution.

```powershell
python tools\run_map_drag_finish_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\map_drag_finish_probe.exe `
  --vectors tests\vectors\map_drag_finish.tsv `
  --output verification\map-drag-finish.json
```

All seven snapshots match with output SHA-256
`e48a7d90b67971b8f8d9c51403677b92b8bce62be043b87fc92ee45e3cd7cba7`.

The shared dialog surface blits `0x00443AED` and `0x00443C1D` are
differential-verified with sixteen native snapshots. The worker leaves both
routines at their shipped addresses and replaces the surface configuration,
image-container lookup, bitmap draw and byte-copy boundaries. Coverage includes
the optional fixed backdrop, absent and `0xFF` bitmaps, compact and standard
insets, both resource-buffer selections, unsigned lower/upper clamping with
32-bit wrap, bitmap-header width publication, exact `0x4000`-byte copying and
the final caller-pixel draw. Native execution corrected the split ABI for the
clamped routine: the pixel buffer and bitmap header are separate arguments.
WinMM and Koeicda imports are muted before native execution.

```powershell
python tools\run_dialog_surface_blit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_surface_blit_probe.exe `
  --vectors tests\vectors\dialog_surface_blit.tsv `
  --output verification\dialog-surface-blit.json
```

All sixteen snapshots match with output SHA-256
`124f2ed5e16b0979fac5676ee4381a848be80bb3f66f8a90ff97cc366bc6a481`.

The dialog-icon dispatcher `0x00448524`, eight renderers and eight adjacent
action branches are differential-verified with forty-one native
snapshots. The worker leaves native routines at their shipped addresses and
replaces the image lookup, buffer clear, palette magnification, sound,
frame-counter, action-image refresh, action-class and action-sound, timing,
surface configuration, surface draw and byte-copy boundaries. Coverage includes
front/back state-record exchange, low-byte action selection and invalid action
return, alternating frames, both eight-pixel direction rules, `0x18`-pixel
steps, linked action-class sound ordering, state byte `0x0E` toggling, resource
bases `0x2400/0x4800/0x5100`, `UNIT_SPC.E5` and `UNIT_ATK.E5`, the `0x6300`
unit stride, exact 48-to-96 and 64-to-128 pixel magnification, four-frame
`0x1000/0x4000` strides, repeated attack passes with two-tick waits, CD track
`0x15`, 16-bit row reversal, the detailed 17-frame alternation and all
`9/9`, `8/4`, and `20/18` motion passes with waits `2/4/8/0x14/0x28`, the
mixed sequence's CD track `0x14`, four `0x900`-stride unit frames, six
alternating six-frame display groups, and native `4/8/10` waits, sounds
`6/7/8` with restart `1`, ordered frame retention and release, and the
96/128-square caller-buffer blits. WinMM and
Koeicda imports are muted before native execution.

```powershell
python tools\run_dialog_icon_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\dialog_icon_render_probe.exe `
  --vectors tests\vectors\dialog_icon_render.tsv `
  --output verification\dialog-icon-render.json
```

All forty-one snapshots match with output SHA-256
`4cf6924d9f3f19469646c8a4e2579150979cbd369e1c780fd3cf7ee2c768dd71`.

The dialog-pause command `0x00417535` is differential-verified with eight
native snapshots. The shipped command body remains in place while the fixed
pair builder `0x0044999F` is intercepted. Coverage includes both low-word
`0x8000` sentinels, the `0x1FF` accepted and `0x200` rejected boundaries, an
oversized second operand, equal operands, exact parse ordering and pair
arguments. The focused C++ test additionally verifies that differing high
dwords do not affect the native low-word comparison.

```powershell
python tools\run_sequence_runtime_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\sequence_runtime_probe.exe `
  --vectors tests\vectors\sequence_runtime_417535.tsv `
  --suite sequence-runtime-417535 `
  --output verification\sequence-runtime-417535.json
```

All eight snapshots match with output SHA-256
`d321160d7685ea3bedd262be916288b323ca8029a5ce61f79dd74c3ad5d96f9f`.

The complete dialog-pause transition `0x004486F4` is differential-verified
with three native snapshots. The shipped routine remains at its original
address while the temporary-resource lifecycle, frame retention, background,
surface configuration, line, audio, timing, record, panel, centered-label,
resource-load, container-lookup, decode, bitmap and capture boundaries are
replaced. Coverage includes normal, negative and 32-bit-wrapped rectangles,
all 40 outline passes and colors, the two native captures, the secondary strip
at `y-0x10`, the exact `0x14/0x14/0x4B` waits, both panel states, the final
global-byte copy and complete resource teardown ordering. Native execution
corrected the strip from a bitmap draw to the original `0x0047E251` surface
capture and exposed the final-pass inner-outline color boundary.

```powershell
python tools\run_dialog_pause_transition_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\dialog_pause_transition_probe.exe `
  --output verification\dialog_pause_transition.json
```

All three snapshots match with output SHA-256
`2b434251557507b7b094da2c242385ea571a873070b08a8747a5408a07444347`.

The pause reveal `0x00449480` is differential-verified with four native
snapshots. The worker keeps the shipped routine in place and replaces the
container lookup, palette magnification, surface configuration, byte copy,
tint, clamped blit, timing, icon-action dispatch and final transition
boundaries. Coverage includes the inactive early return, front and back records,
action zero and maximum action `0x0F`, all sixteen tint levels from `0x10`
through `1`, the five-tick tail wait, `0xFF` icon-index wrapping, a negative
record X coordinate and a wrapped bitmap Y coordinate.

```powershell
python tools\run_dialog_pause_reveal_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\dialog_pause_reveal_probe.exe `
  --output verification\dialog_pause_reveal.json
```

All four snapshots match with output SHA-256
`196247389f9aab635197f9dfb3ae88fb318bf23dd766308870053d2e66308f1f`.

The pause text panel `0x004431AF` is differential-verified with six native
snapshots. The worker keeps the original routine at its shipped address and
replaces the pause/container lookup, bitmap draw, surface configuration, frame
retention, rectangle, `SendMessageA`, text surface/color, dialog render,
cursor-tracker, delay and global action-mode boundaries. Coverage includes both
empty-strip branches, front and back records, one and two text rows, single and
double-byte glyph advancement, mode-selected delays `5/12/20`, and suppression
of the delay for modes outside `0/1/2`.

```powershell
python tools\run_dialog_pause_text_panel_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\dialog_pause_text_panel_probe.exe `
  --output verification\dialog_pause_text_panel.json
```

All six snapshots match with output SHA-256
`48c7c44aafc27bc5e169bf4993fab52f770ffd833637a60c2580f69146bdec49`.

The pause position marker `0x00443534` and side-selection panel `0x00443773`
are differential-verified together with eight native snapshots. The worker
keeps both shipped routines in place and replaces frame retention, offset text,
surface configuration, text drawing, non-digit name extraction, string length,
text surface properties, cursor movement and action-status rendering. Coverage
includes positive, negative and high-bit marker rectangles; front/back state
zero panels; front/back live-state action rows; zero-width names; exact
side-specific outline and surface colors; and the native packed X/Y placement.
Native execution corrected the zero-state side-zero path to one width lookup
and exposed the side-one color masks as `0x2A/0x2A/0x28`, rather than the values
suggested by a direct high-level reading of the decompilation.

```powershell
python tools\run_dialog_pause_selection_panel_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\dialog_pause_selection_panel_probe.exe `
  --output verification\dialog_pause_selection_panel.json
```

All eight snapshots match with output SHA-256
`62128cfab622243136137d457cfdadec8b7c31a1a79615e5e74af4cbadc70927`.

The unit occupancy marker `0x00435900` is differential-verified with five
native snapshots. The worker keeps the shipped routine in place and replaces
the configuration-byte lookup and fixed container lookup while setting the
native `0x004B422C` map width for each case. Coverage includes unit-zero,
state-three at the `0x72` boundary, values above `0x72` bypassing state lookup,
the `0xFF` sentinel, full-byte coordinates and a non-power-of-two map width.

```powershell
python tools\run_unit_occupancy_marker_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\unit_occupancy_marker_probe.exe `
  --output verification\unit_occupancy_marker.json
```

All five snapshots match with output SHA-256
`2db5eff58128408eb5090a3cb3258a0ea0c06c52ab3d458154ce4b73e60ece85`.

The popup text body `0x00460BCB` is differential-verified with seven native
snapshots. The worker keeps the shipped routine in place and replaces the
surface selection/mode, frame retention/release, cursor movement, primary and
tail colors, formatted-text rendering and rectangle fill boundaries. Coverage
includes non-empty and empty text, percent formatting bytes, signed frame
coordinates, negative and minimum signed lengths, and two independent 32-bit
text-length multiplication wraps.

```powershell
python tools\run_popup_text_body_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\popup_text_body_probe.exe `
  --output verification\popup_text_body.json
```

All seven snapshots match with output SHA-256
`d660ed87578737c85fa748e5b4c4a003995e6a86e77ab7f6565b1699235d8550`.

The map hover popup `0x00460936` is differential-verified with seventeen
native snapshots. The worker executes the shipped positioning routine while
isolating its already verified record lookup, coordinate transform, action
state, popup frame/body, interaction, text comparison, map-width, ShowWindow,
MoveWindow and UpdateWindow boundaries. Coverage includes empty text, inactive
action state, all four client or top/bottom rejection paths, interaction stop,
unchanged anchor and text, changed text, ordinary movement, independent right
and top clamping, combined clamping, inclusive client edges, both popup markers
and 16-bit coordinate plus signed-width wrapping. Every call order, argument,
object word and popup byte string matches the native routine.
The default C++ wiring also resolves the MoveWindow height from the shared
window-frame accessor. A focused test proves that the shipped `.data` defaults
produce `0x14` at `0x0048687C` and that subsequent frame-height changes become
visible to the popup path, so vector substitution cannot mask a zero-height
production value.

```powershell
python tools\run_map_hover_popup_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\map_hover_popup_probe.exe `
  --output verification\map-hover-popup.json
```

All seventeen snapshots match with output SHA-256
`730aab12d2d388a20c58c2137219185d8be06b33da81e897dc5d3580f6508bc2`.

The unit coordinate placement `0x0044268C` is differential-verified with seven
native snapshots. Native execution retains the shipped packed-pair writer and
replaces only target availability, while seeding the map width and height used
by the inline bounds check. Coverage includes available coordinates inside and
outside the map, unavailable in-range coordinates, both exact map edges, zero
width, and byte extremes.

```powershell
python tools\run_unit_coordinate_placement_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\unit_coordinate_placement_probe.exe `
  --output verification\unit_coordinate_placement.json
```

All seven snapshots match with output SHA-256
`b11cc72733486616c9672d64c89a46829d6f94150d5a667228b8f60ae213f4b3`.

The scene-control command merge `0x00416FD8` is differential-verified with
eight native snapshots. The worker keeps the shipped command-byte getter and
setter plus fixed state mutation, replacing only the packed command reader.
Coverage includes zero, low-nibble values, the special `0xFF` clear path,
commands with nonzero high bytes, the exact `0x8000` sentinel, the adjacent
`0x8001` non-sentinel, and all bits set.

```powershell
python tools\run_scene_control_flags_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\scene_control_flags_probe.exe `
  --output verification\scene_control_flags.json
```

All eight snapshots match with output SHA-256
`8af6202c4d317eebca5dfc98bca11d1c5a80be39e507326bfc4b104700d7a6d5`.

The sequence candidate table loader `0x00415D92` is differential-verified with
four native snapshots. The worker keeps the shipped loop and table arithmetic,
replacing only the packed selector reader and candidate collector with traced
boundaries. Coverage includes a zero gate, a nonzero gate, the exact
`0x80000000` early-return sentinel, and isolated sentinel-looking table words
that must be stored unchanged.

```powershell
python tools\run_sequence_candidate_tables_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\sequence_candidate_tables_probe.exe `
  --output verification\sequence_candidate_tables.json
```

All four snapshots match with output SHA-256
`d5defecbfb9ae20f65d1c2cef28832fdbb405412a034d8a6a68d13130cdf91ef`.

The sequence candidate preference loader `0x00415B45` is
differential-verified with eight native snapshots. The worker keeps the
shipped selector reads, table stores, limit normalization and status-window
dispatch, replacing only those external boundaries with traced hooks. Coverage
includes both distinct sentinels, zero-limit promotion, low-word-only gate
dispatch, byte truncation, high gate bits, and sentinel-looking table words
that must be stored unchanged.

```powershell
python tools\run_sequence_candidate_preferences_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\sequence_candidate_preferences_probe.exe `
  --output verification\sequence_candidate_preferences.json
```

All eight snapshots match with output SHA-256
`19374659208c2965d4cd4de3fa065b340601ccc2cc987f2ab272fa460193edfc`.

The action candidate-state initializer `0x00412230` is differential-verified
with five native snapshots. Native execution keeps the shipped clearing loops,
fixed-state record arithmetic and candidate-copy loop, replacing only the
indexed store, status reset and nested-record resolution boundaries. Coverage
includes an empty candidate list, sequential and duplicate candidates, the last
record index `0x72`, and index zero while comparing every one of the `0x100`
cleared dwords plus both observed fields of all `0x73` records.

```powershell
python tools\run_action_candidate_state_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_candidate_state_probe.exe `
  --output verification\action_candidate_state.json
```

All five snapshots match with output SHA-256
`f2709428aa75184caf39661d970f7456d33e50525581904d54adcc54718e8a0c`.

The action candidate-record update `0x00415E31` is differential-verified with
fourteen native snapshots. Native execution keeps the shipped selector order,
record predicates and three-field mutation, replacing only the packed selector,
nested-record resolver and kind classifier with traced boundaries. Coverage
includes all four kind classes, the candidate `0xFFFF` clear-bit path, every
distinct sentinel, occupied records with either low state bit set, a record
with only high state bits set, full selector high bytes, and the last record
index `0x72`.

```powershell
python tools\run_action_candidate_update_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_candidate_update_probe.exe `
  --output verification\action_candidate_update.json
```

All fourteen snapshots match with output SHA-256
`3412015e80a4619bc445723835db21ca0ea36a6379ce6f2a4347a7ef00d746c7`.

The dialog configuration value command `0x00417068` is differential-verified
with twelve native snapshots. Native execution keeps the shipped selector
order, mode gates, byte comparisons, byte addition and fixed-state dispatch,
replacing only the selector, mode and dispatch boundaries. Coverage includes
the mode gate, both selector sentinels, selector words `0xFFFF` and `2`, the
exact set boundary, a rejected set, high selector bits, byte truncation,
wrapping addition, the no-op selector-three dispatch path, and high-word-zero
selector handling.

```powershell
python tools\run_dialog_configuration_value_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\dialog_configuration_value_probe.exe `
  --output verification\dialog_configuration_value.json
```

All twelve snapshots match with output SHA-256
`2882e881b4faa0e699d4953c1fa1f64a39f958eaf39fb7101ef454b3b0d8453d`.

The action-to-unit identity update `0x00413C56` is differential-verified with
nine native snapshots. Native execution keeps the shipped selector reads,
mode gate, action lookup and conditional unit-field store, replacing only those
external boundaries. Coverage includes the mode gate, both low-word sentinels,
a missing lookup, zero and nonzero selector values, high action bits, a
nonzero low word with high bits that must not affect the stored Boolean, and
the last unit index `0x72`.

```powershell
python tools\run_action_unit_identity_update_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_identity_update_probe.exe `
  --output verification\action_unit_identity_update.json
```

All nine snapshots match with output SHA-256
`caefd8578545ab44f13e975c7cca86343f588453e54c853216c83f122db2bb8e`.

The sequence text panel commands `0x004175FC` and `0x00417701` are
differential-verified with ten native snapshots. The worker keeps both shipped
orchestration functions and replaces only the verified selector, text-copy,
reveal-panel and draw-panel boundaries. Coverage includes both normal entries,
each of the three distinct sentinel checks, full-high-byte selector values,
low-byte action truncation, low-word mode truncation, control-byte copying,
the `0x0A 0x26` terminator and high-byte text.

```powershell
python tools\run_sequence_text_panel_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\sequence_text_panel_dispatch_probe.exe `
  --output verification\sequence_text_panel_dispatch.json
```

All ten snapshots match with output SHA-256
`0fca3cd7db1e45d529d566f1d7f485ad53ed5316983a2fdb5cf0248ec64e3bf5`.

The unit-frame command dispatchers `0x00417143` and `0x004171FF` are
differential-verified with eleven native snapshots. Native execution retains
both shipped orchestration functions and replaces only the verified selector,
show-frame and move-frame boundaries. Coverage includes normal show and move,
each selector sentinel, the last valid index `0x1FF`, the first rejected index
`0x200`, full high bytes and zero-extended coordinate truncation.

```powershell
python tools\run_unit_frame_command_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\unit_frame_command_dispatch_probe.exe `
  --output verification\unit_frame_command_dispatch.json
```

All eleven snapshots match with output SHA-256
`77df670ea0345b6918030113cbaec597bcc55f29555babb3acc1b7a7cfba9717`.

The startup action text command `0x00413B3D` is differential-verified with
eight native snapshots. The worker keeps the shipped orchestration function and
replaces only the verified selector, copied text, saturating subtraction,
configuration-byte store and startup-splash boundaries. Coverage includes
selectors zero through four, both early-return sentinels, high selector bits,
control bytes, high-byte text and the native line-marker terminator.

```powershell
python tools\run_startup_action_text_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\startup_action_text_probe.exe `
  --output verification\startup_action_text.json
```

All eight snapshots match with output SHA-256
`1c604d7b2cd820d8e1b164a8a4836a9d5fa91ecb33446861dd881525561de335`.

The action status text command `0x00413911` is differential-verified with eight
native snapshots. The worker keeps the shipped selector order, mode gate,
line-marker copy and final status dispatch, replacing only those external
boundaries. Coverage includes normal mode-three dispatch, the non-mode return,
both low-word `0x8000` selectors, the source pointer sentinel, the `0xFFFF`
second-word rejection, control-byte copying, the `0x0A 0x26` terminator and
high-byte text.

```powershell
python tools\run_action_status_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_status_dispatch_probe.exe `
  --output verification\action_status_dispatch.json
```

All eight snapshots match with output SHA-256
`6d04a98688feff900c0baeadce4a842cbbde91519092231f2d9d1ad18c29e94a`.

The action status selection command `0x00413D13` is differential-verified with
fifteen native snapshots. Native execution keeps the shipped five-selector
order, sentinel gates, switch behavior, conditional `0xFFFF` replacement,
case-three fixed-state store and transition-bit update, replacing only the
selector and `0x0040BBD0` boundaries. Coverage includes all four dispatch cases,
the default case, all five sentinel positions, `0xFFFF` replacement in the
first three cases, the case-three `0xFFFF` byte, full high selector bytes,
already-set transition bits and nonvolatile fixed state on early returns.

```powershell
python tools\run_action_status_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_status_selection_probe.exe `
  --output verification\action_status_selection.json
```

All fifteen snapshots match with output SHA-256
`8ca142367d0550afdd021088312b5c5bbb332fcb9c2ef053434c951107ec9f0f`.

The action status placement command `0x00413EFB` is differential-verified with
twelve native snapshots. Native execution keeps the shipped selector order,
dual sentinel gates, side normalization, mode gate and both placement
dispatches, replacing only the selector, mode and destination boundaries.
Coverage includes both placement calls, mode rejection, an unknown kind, both
string sentinels, all three low-word selector sentinels, `0xFFFF` side
normalization, full high words and low-byte coordinate truncation.

```powershell
python tools\run_action_status_placement_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_status_placement_probe.exe `
  --output verification\action_status_placement.json
```

All twelve snapshots match with output SHA-256
`3fb309ee903deae9b56d3a9cadb5d8a16a9e108b4b07268c8818ac239c533428`.

The sequence effect commands `0x00417826` and `0x004178C6` are
differential-verified with ten native snapshots. Native execution keeps both
shipped selector orders, three sentinel gates, fixed receiver `0x004B3C80` and
byte truncation, replacing only the selector and effect-application boundaries.
Coverage includes both command entries, full high selector bytes, each of the
three sentinel positions for both entries, and low-byte action truncation.

```powershell
python tools\run_sequence_effect_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\sequence_effect_command_probe.exe `
  --output verification\sequence_effect_command.json
```

All ten snapshots match with output SHA-256
`fd42984f1c4f063acd3685232f2bed9e35ea0fcda184f6a9299cf9f476928bed`.

The positioned sequence text command `0x00417315` is differential-verified with
eleven native snapshots. Native execution keeps the source sentinel, three side
selectors, `0xFFFF` normalization, shipped line-marker copy and fixed receiver
draw, replacing only the selector, copy and draw boundaries. Coverage includes
normal positioning, every side sentinel and `0xFFFF` replacement, all three
`0xFFFF` values together, the source sentinel, control-byte copying, high-byte
text and the `0x0A 0x26` terminator.

```powershell
python tools\run_positioned_sequence_text_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\positioned_sequence_text_probe.exe `
  --output verification\positioned_sequence_text.json
```

All eleven snapshots match with output SHA-256
`b7ea3347ea475b69a228179265a0ee62f35bb7f2144c0f2c4af4b6227b50d45d`.

The positioned sequence text renderer `draw_positioned_sequence_text` is
differential-verified with eleven native snapshots that execute the shipped
renderer and replace only its external dependency boundaries. Coverage includes
the empty path, byte advancement, an optional second line, zero-first and
past-last-line resets, all five transition frames, action modes zero/one/two,
hover mode and multi-byte renderer consumption. Native execution established
that the last-line reset draws the bitmap rather than capturing it, and that
every transition frame performs a fresh pixel lookup after tinting before its
draw. Both call-order errors were corrected in the readable implementation.

```powershell
python tools\run_positioned_sequence_text_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\positioned_sequence_text_render_probe.exe `
  --output verification\positioned-sequence-text-render.json
```

All eleven snapshots match with output SHA-256
`ce191169abe81cb3136dd456caddc6b4c1e2ad7e8e7cc030dce57d7267b051de`.

The renderer-finalization entry `0x00480538` is differential-verified with six
native snapshots. Native execution keeps the empty prelude, handoff exchange,
both flag-4/flag-8 branches, the full-dword surface-release argument test and
the first-argument termination call, replacing only the dependency boundaries.
Coverage includes no flags, each branch separately, both branches together,
unrelated bits and high-bit argument values.

```powershell
python tools\run_finalize_renderer_state_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\finalize_renderer_state_probe.exe `
  --output verification\finalize-renderer-state.json
```

All six snapshots match with output SHA-256
`404ab31ce9c9a7af4bdf6a513ce7f2f86b50c8175e1f29b3d66101a1cb3c5c6b`.

Public reconstruction APIs use behavioural names. Native addresses remain in
this ledger and in native harnesses for traceability; an implementation such as
`refresh_action_record_condition_values` must not expose its original address in
the C++ identifier.

The action-dialog record builders `0x0046677D`, `0x004668E1` and `0x00466B2D`
are differential-verified with fifteen native snapshots. The suite replaces the
fixed record accessors, predicate evaluator, condition-band reader, window
notification and record insertion boundaries while leaving all three native
control flows intact. It covers the 200 eight-byte general records, 200
twelve-byte selection records with their trailing -1 marker and 16 eight-byte
current-class records. It compares complete record-buffer digests, dependency
call counts, notification/insertion event digests and wrapped return counts.

```powershell
python tools/run_action_dialog_record_fill_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_dialog_record_fill_probe.exe `
  --output verification\action-dialog-record-fill.json
```

All fifteen snapshots match with output SHA-256
`69492c75543b5b68fa3b17ad1e2b712a1c44111d8ad62b4a1da2ec24ab5e2544`.

The action-dialog list window procedure `0x0046C065` is differential-verified
with twenty native snapshots. The suite replaces the primary and list dispatch
dependencies, selection navigation and notification, painting and sizing,
capture tracking, hit testing and both virtual selection slots while leaving the
native message gates and return values intact. Coverage includes initialization,
destroy, default and primary-handled messages, color, paint, sizing, all command
branches, mouse-down and mouse-move, and left/right release with matching and
non-matching capture.

```powershell
python tools\run_action_dialog_list_window_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_dialog_list_window_probe.exe `
  --output verification\action-dialog-list-window.json
```

All twenty snapshots match with output SHA-256
`739b02e2e61ffe0186a70ee692b872ad46bfeb83cbd7973f1e4a69902e5b2268`.

The rich-edit container window procedure `0x004680E7` is differential-verified
with eleven native snapshots. The suite keeps the native initialization,
primary-before-secondary dispatch order, notify-object field reads, command
masking and return paths while replacing the receiver initializer, both child
message methods, rich-edit mode switch, target-window send and modal close.
Coverage includes initialization, either child consuming the message, generic
fallthrough, both send-result mode bytes, notification-code mismatch, close
with high command bits and an unrelated command.

```powershell
python tools\run_rich_edit_container_message_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\rich_edit_container_message_probe.exe `
  --output verification\rich-edit-container-message.json
```

All eleven snapshots match with output SHA-256
`06faa85d8531c7aae074581acc2c5791e60622695309f7055802ede6a8f25d72`.

The action-status text display `0x00459777` is differential-verified with
twelve native snapshots. The suite keeps the native `ECX` receiver and three
stack arguments, both complete record scans, the retained first match after a
failed second scan, two state checks on a valid first match, packed-coordinate
byte order, fixed map receiver and clear/restore order while replacing the
record readers and rendering boundaries. Coverage includes first and second
identity hits, both miss paths, only bit two, only bit four, both mask bits,
high coordinate bytes, signed first identities, full-width identity comparison
and the requested-second fallback.

```powershell
python tools\run_action_status_text_display_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_status_text_display_probe.exe `
  --output verification\action-status-text-display.json
```

All twelve snapshots match with output SHA-256
`b630ce5997468a4a4ff95a819aa64bc9e9f0d266a0034ffd6780bbfc693aac0f`.

The action-facing update `0x00457428` is differential-verified with seventeen
native snapshots. The suite preserves two complete record scans, sentinel and
second-record modes, relative direction inputs, action-image reselection,
the second facing read before rotation, sound six, optional map centering and
eight-tick waits, packed coordinate byte order, mask gates and bit-six
restoration. Coverage includes out-of-range and missing records, inactive
first and second records, unchanged facing, all four rotation cases and the
default case, sentinel and relative branches, partial flag masks and both wait
positions.

```powershell
python tools\run_action_unit_facing_update_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_facing_update_probe.exe `
  --output verification\action-unit-facing-update.json
```

All seventeen snapshots match with output SHA-256
`c123e1d44aa4f392de29558f49a8683e57b46277e95569bc8a1ab9133a60deff`.

The unit map-position path `0x00442B03` is differential-verified with eight
native snapshots. The suite preserves the first state read, the second state
read for every non-one result, state-one image refresh and nearest-tile search,
state-two old-marker clearing, packed pair byte order, final visible-cell and
occupancy writes, both action-map refreshes and the early return that ignores
all input when the final flag is nonzero. Coverage includes states zero through
three, zero and maximum unit indices, maximum image/class values, candidate
byte wraparound and both skipped-update paths.

```powershell
python tools\run_unit_map_position_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\unit_map_position_probe.exe `
  --output verification\unit-map-position.json
```

All eight snapshots match with output SHA-256
`635231f17a5f5b10bf4743d4e780f89840a72446db05ba5bb44fc07bd40c2dd9`.

The action unit-image effect `0x0041C762` is differential-verified with four
native snapshots. The suite preserves both resource decodes, the item workspace
and mask copies, independent coordinate reads before each origin and
relative-tile conversion, the first record's sprite and item-overlay blink,
sound `0x29`, five/ten-tick waits, sixteen second-record capture/blend frames,
optional `MEFF.E5` loading and append/present gates, scene destruction, the
`+0x1C` marker and temporary-resource reset. Coverage includes the sentinel
effect, effect zero, effect `0x1D`, different unit/item/action bytes, high
signed coordinates and high render values. Native execution corrected the
second and third render source to container offset zero and the
record-prefix-copy ABI to a receiver plus one stack argument.

```powershell
python tools\run_action_unit_image_effect_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_image_effect_probe.exe `
  --output verification\action-unit-image-effect.json
```

All four snapshots match with output SHA-256
`712d388427740068a109fc0e32a31bc56c21ed9e3c946468b8b70f565b699568`.

The marker-resource loader `0x0042BA29` is differential-verified with four
native snapshots. The suite replaces only the atomic initialization, open,
container probe, read, and close entries so the original function still drives
its own two record initializers and three cleanup wrappers. Coverage includes a
successful open and read, open failure followed by an unconditional read,
the first close failing while the second succeeds, and all close calls failing.
The recovered C++ preserves the helper results as native EAX without branching
and returns the final runtime-record close result.

```powershell
python tools\run_mark_resource_load_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\mark_resource_load_probe.exe `
  --output verification\mark-resource-load.json
```

All four snapshots match with output SHA-256
`d1ddec974efdc142649193d357139bdb3063cf93dd67fcd8288b5bd21dcd30fb`.

The action-candidate filter is differential-verified with fourteen native
snapshots. The suite replaces only the candidate generator and action predicate
so the original function still performs its own field copy, receiver load,
generation call, in-place compaction and tail clearing. It verifies the exact
generator receiver, byte arguments, output address, fixed limits, predicate
call order and nonzero acceptance rule. Coverage includes full retention,
first/middle/all rejection, empty generation, duplicate values, arbitrary
nonzero predicate results, a source-unit sentinel, early generated sentinels,
high input bits, and long retained and rejected lists.

```powershell
python tools\run_action_candidate_filter_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_candidate_filter_probe.exe `
  --output verification\action-candidate-filter.json
```

All fourteen snapshots match with output SHA-256
`c1d750fe56e805f9d512979bc2a179605af89d0e4643c54a4eea2b58784042e3`.

The sequence effect command and clear-command bodies are differential-verified
with seventeen native snapshots. The harness replaces only their child
operations, so the original functions still select both receiver slots, mask
the action byte, reset first where required, and issue child calls in native
order. Coverage includes zero and nonzero sides, high side bits, all five normal
modes, all three clear modes, invalid actions `5` and `0xFF`, full-width values,
and the clear-mode-two path that deliberately omits the reset. All snapshots
match with output SHA-256
`17e556fb5ea3ea6bce82602df2607f7b7e7d6ba92a5fd87189d65ddeba4e4fd7`.

The action-unit attack resolver `resolve_action_unit_attack` is differential-verified with
seven native snapshots. It preserves mode-zero record aliasing, exact
four-argument unit selection, `0xFF` rejection, selected-unit and action-class
publication, availability gating, the unit-image effect, coordinate copying,
camera following, the delayed action card and the class-five attack cap.
Native execution corrected two recovery errors: selection order is unit,
interaction, range four and class; and the common display path reads the
selected unit record at receiver `+8`, not the action-class record at `+0x10`.

```powershell
python tools\run_action_unit_attack_sequence_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_attack_sequence_probe.exe `
  --output verification\action-unit-attack-sequence.json
```

All seven snapshots match with output SHA-256
`4aefa37f51cb734fde6f2d1bff4601da81bddfa8b1da55e9b2a45e226b454868`.

The action-unit movement resolver `resolve_action_unit_movement` is
differential-verified with six native snapshots against `Ekd5.exe`. The harness
replaces every exercised child operation while the original function still
selects the range-four movement action, publishes the unit record, gates
availability, copies coordinates and updates the movement cap. Coverage
includes the `0xFF` selection sentinel, unavailable upgrades, success, zero
delta, a full-width high delta and a wrapping movement total. Native execution
corrected a recovery error: the resolver uses only the low byte returned by
the display-delta operation for the card and movement cap, while preserving
the full-width current movement value.

```powershell
python tools\run_action_unit_movement_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_unit_movement_sequence_probe.exe `
  --output verification\native-action-unit-movement-sequence.json
```

All six snapshots match with output SHA-256
`85057dfca25d7379d5456b352729574554c9438196b9bdfd7b05054dce9eebb5`.

The configured unit-action refresh `refresh_configured_unit_actions_and_map`
is differential-verified with six native snapshots. The harness replaces the
eight dependency entries while the original function still scans all 115 unit
records and issues both fixed map refreshes. Coverage includes no matching
records, one and multiple matches, indices `0x72` and `0x73`, exact clear masks,
action-index forwarding, score-cap publication, untouched neighboring bits,
and map refresh order. Output SHA-256 is
`a57d9a01dadf0ee7a78834c97339ddfeee0c2761432544a0ed9253a0113c7ddf`.

The exception-context capture pair
`capture_exception_context_from_selected_register` and
`capture_exception_context_from_caller_frame` is differential-verified with
eight native snapshots. A dedicated x86 call stub seeds EAX, EBX, ECX and EBP,
supplies the ignored stack argument consumed by `ret 4`, and executes the
shipped routines directly. Coverage includes zero and extreme values, signed
word boundaries, both selected-value sources, full EBX/ECX/EAX/EBP preservation,
and exact writes to the accumulator, selected-value and frame-pointer slots.

```powershell
python tools\run_exception_context_capture_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\exception_context_capture_probe.exe `
  --output verification\exception-context-capture.json
```

All eight snapshots match with output SHA-256
`465967451857b18dc298ac54ddd184a1b260b17b979fd3ad5f16429d442c9451`.

The class-change action preparation routine
`prepare_unit_class_change_action` is differential-verified with ten native
snapshots. The harness executes the shipped function and replaces only the
dependency boundaries needed to expose unit selection, availability, record
reads, selector access, stores, rendering, saturation and direction state.
The real item and action-index readers remain installed so their incidental
register effects are preserved. Coverage includes cancellation, failed
availability, all five command selectors, an unknown command, action
saturation, selector caps and the discarded direction read.

Native disassembly corrected two Ghidra-level register assumptions. The `cdq`
instruction before target selection destroys the caller's `EDX`, so the class
argument is exactly the zero-extended object byte rather than a caller-EDX
high-bit composite. The selected-unit and range arguments retain the object
pointer's upper 24 bits, while the availability unit argument retains the unit
record pointer's upper bits because the shipped action-index reader leaves
`ECX` unchanged. The probe now compares these pointer-high relationships in
addition to all low-byte values. All ten snapshots match with output SHA-256
`24e8920c7e550c597a1c5a91f40bcba2c45d21d3b05b7c6bc292ec4dc6c315fc`.

```powershell
python tools\run_unit_class_change_action_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\unit_class_change_action_probe.exe `
  --output verification\native-unit-class-change-action.json
```

The item action preparation routine `prepare_unit_item_action` is
differential-verified with eight native snapshots. The harness executes the
shipped function and replaces its dependency boundaries, allowing the complete
control flow to be observed without opening real game resources. Coverage
includes cancellation, unavailable actions, normal execution, the 500/250 caps,
class-byte shift wrap, the first and last conditional-table rows and resource
open failure. The snapshots compare unit and action records, class lookup order,
requirement reads, render progress, two sixteen-frame animation passes, tint
sequences, movement preparation, map refresh and every cleanup boundary.

Disassembly corrected two implementation-level mistakes that a compile-only
check would miss. The first row reads a unit-action class through the unit's
action index rather than reading the unit record directly, and the native
sixteen-frame loops each perform one deadline-and-pump operation rather than a
separate wait followed by a pump. The shared object load helper also had its
copy direction reversed, which silently zeroed object bytes while reading them.

```powershell
python tools\run_unit_item_action_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\unit_item_action_probe.exe `
  --output verification\unit-item-action.json
```

All eight snapshots match with output SHA-256
`61d6893d2c2af4b37be3cd5978b9a164617fc652e0825b9eedf5af6614d36e03`.

The icon image-list constructor `construct_icon_image_list` is
differential-verified with twelve native snapshots. The harness drives the
shipped thiscall routine directly and replaces only the bitmap loader, mask
initializer, colour refresh, image-list add and cleanup boundaries. Coverage
includes replacement of an existing handle, zero-item lists, 16-, 32- and
custom-size lists, masked and unmasked flags, one- and two-item resource
ranges, a signed wrapping negative count, a first-resource value below 100,
allocation failure, bitmap-load failure that still reaches add, and the
minimum signed first-resource boundary. The recovered C++ preserves 32-bit
arithmetic, signed loop termination, mask-before-colour ordering, resource-ID
selection, old-list destruction before create, every temporary cleanup, the
final container cleanup and the stored handle result.

```powershell
python tools\run_icon_image_list_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\icon_image_list_probe.exe `
  --output verification\icon-image-list-differential.json
```

All twelve snapshots match with output SHA-256
`25538356d0b2ebe259795133df9e1e24cd4c92541d053a5b5c1d1c31e5c10d18`.

The session status-panel pair `draw_session_status_row` and
`paint_session_status_panel` is differential-verified together with the
surrounding session dialog UI suite. The harness traces allocation and release
order, heap-retry exchange, panel and row extents, the two surface-seven panel
resolves, every capture and blit, text state and colour changes, formatted
caption output, and both hover paths. All fifty-three session dialog UI
snapshots match with output SHA-256
`8cb4bd3663c1b4659512bcf0c25edc3eeeeefcf2ba921478dd6d242dc886420d`.

The session detail background dispatcher `paint_session_detail_background` is
differential-verified with ten native snapshots. The harness supplies the
client rectangle and control identifier through the shipped imports and
replaces only the common styled-text renderer. Coverage includes all eight
supported controls, signed rectangle extremes, distinct device contexts, and
two unsupported identifiers. Every render-block offset, caption, style mode and
empty dispatch matches the native function with output SHA-256
`acb6bd1ad681c49d81c33a3afe2c4460c4eefc154fa3f2090721c9d5c535deb8`.

The session surface restoration sequence `restore_session_dialog_surfaces` is
differential-verified with seven native snapshots. The harness replaces the
three `ShowWindow`/`SetParent` imports and all six common surface dependencies
while the original function still reads the three fixed globals. Coverage
includes zero dimensions, both sides of the 48-pixel grid boundary, larger map
extents, signed wraparound and the fixed 40-pixel height inset. All call and
surface orders match with output SHA-256
`016c0a0f359421f433c5c228862b2c76815e03c32a0267819f9220a638d5f2a0`.

The action-row background painter `paint_action_row_background` is
differential-verified with ten native snapshots. The harness replaces the
four resource initializers, cleanup registration, rectangle and item-count
queries, tiled-background primitive, window-coordinate imports, GDI brushes,
pens, selection, line operations and column-width message while the shipped
function still owns every branch, ordering and stack-local mutation. Coverage
includes ordinary rows that intentionally skip tiling, extra rows translated
through one and two child-owner levels, all four fixed resources, equal
first/second colour precedence, zero through three columns, selected-grey and
ordinary separator pens, tiled success and solid-fallback paths, negative
coordinates, a wrapping 32-bit row-height subtraction and delta
multiplication, and a wrapping column-width addition. Native execution
corrected the recovery by proving that tiling and fallback fill are restricted
to rows at or beyond the item count; existing laid-out rows draw only the
separator lines. All snapshots match with output SHA-256
`c1555dc5165d855d2a30965f90098f7477c055442f22cfb5973d0ab7fa54bd3e`.

```powershell
python tools\run_action_row_paint_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\action_row_paint_probe.exe `
  --output verification\native-action-row-paint.json
```

The unit-record effect command `apply_unit_record_effect` is
differential-verified with eighteen native snapshots. The harness executes the
shipped function while replacing the coordinate accessor, direction reset,
gauge update, progress reader, clamping helpers, image and text boundaries,
record mutations and growth-availability calls. Coverage includes the invalid
record boundary, both close sentinels, open and closed records, zero and
nonzero operations, the one-value floor, the 15 and 30 progress bands, class
38/39 boundaries and byte 0xFF, wrapped subtract arguments, the maximum valid
record, and out-of-range records. Native execution proved that the coordinate
accessor must return its destination in `EAX`; dropping that return value
causes the original to read the subsequent gauge coordinates through a stale
pointer even though the visible bytes appear correct. All snapshots match with
output SHA-256
`13977390f4fab2b8a734ed96db2f15d8fb6901b9a08caaa4e22f83259309109e`.

```powershell
python tools\run_unit_record_effect_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Debug\unit_record_effect_probe.exe `
  --output verification\native-unit-record-effect.json
```

The sequence-effect target reset `reset_sequence_effect_target` is
differential-verified with six native snapshots. The harness executes the
shipped thiscall routine and replaces its icon resolver, resource-state
initialization, `UNIT_ATK.E5` open/decode/close calls, four container extents,
row reversal, frame magnification and final release. Coverage includes both
facings, open success and failure, selector 0, 0x7F and 0xFF, icon 0 and 0xFF,
and all four source/destination frame pairs. Native execution corrected the
resource name from the decompiler-derived `UNIT_ATK_E5` spelling to the actual
`UNIT_ATK.E5`, and confirmed that the icon selector is target byte 0x0D while
the one-versus-three resource-handle cleanup is outside this routine. All
snapshots match with output SHA-256
`5e0e6d01d53fd6cee5734b3e307913c85c483911a585918902031863f0435b80`.

```powershell
python tools\run_sequence_effect_target_reset_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\sequence_effect_target_reset_probe.exe `
  --output verification\sequence-effect-target-reset.json
```

The sequence-effect target prelude, all five effect playback modes and all
three clear-animation modes
`prepare_sequence_effect_targets`, `apply_sequence_effect_explosion_mode`,
`apply_sequence_effect_movement_mode_two`,
`apply_sequence_effect_movement_mode_three` and
`apply_sequence_effect_movement_mode_four`,
`apply_sequence_effect_clear_mode_zero`,
`apply_sequence_effect_clear_mode_one` and
`apply_sequence_effect_clear_mode_two` are differential-verified with
twenty-five native snapshots. The harness executes the shipped `thiscall`
routines while replacing their frame, resource, sound, timing, container,
image-refresh and drawing dependencies. Coverage includes both source facings,
the zero and nonzero prelude and clear values, both action-class branches for
each target side, modes zero and one of the explosion playback, the three
movement-impact modes, the six-frame and eight-frame clear animations, the
paired approached-frame animation, the facing-dependent vertical, lateral and
horizontal displacement schedules, optional row reversal through the `0x43800`
workspace, frame retain/release ordering, container lookup order and every
resource-state release. Native execution confirmed that both target iterations
resolve their class from the first linked action record, that mode one must
allocate the `0x43800` container even when the reversal branch is not taken,
and that both clear value modes allocate it before deciding whether to reverse.
All snapshots match with output SHA-256
`f2b8382176ceb1e13b8d7476b18285934c2b05c8d29bb782f0923a80a08d9eec`.

```powershell
python tools\run_sequence_effect_playback_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\sequence_effect_playback_probe.exe `
  --output verification\sequence-effect-playback.json
```

The action-dispatch initialization routine
`initialize_action_dispatch_state` (`0x004251E1`) is differential-verified with
four native snapshots. The harness executes the shipped thiscall routine after
seeding one fixed unit record and one action-type record, then compares the
unit and action-record bindings, status/class gate, result and two auxiliary
dwords, all four cleared buffers, and the dispatch-link global. Coverage
includes acted and zero actions, zero and nonzero class selectors, status 7
and status 6, and the maximum byte unit index. Native execution corrected the
recovery from an all-of gate to the original status-seven **or**
zero-selector gate. All snapshots match with output SHA-256
`f85b5c121ac49777b19932620b1c178165e11fe6e58fe0529b6a9ceb221166e7`.

```powershell
python tools\run_action_dispatch_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dispatch_initialization_probe.exe `
  --output verification\native-action-dispatch-initialization.json
```

The action effect sequence `play_action_effect_sequence` (`0x00421CE5`) is
differential-verified with four native snapshots. The harness executes the
shipped routine while replacing only the container-extent, resource-load,
single-record-add, render-loop and scene-destroy boundaries. Coverage includes
all eight fixed effect classes, a failed append, duplicate classes, an early
0xFF receiver terminator, the exact MEFF.E5 scene indices, the 0x74 scan limit,
the once-per-nonempty-group presentation gate and unconditional cleanup.
Native execution confirmed that the resource index enters the callee as a
byte value; its undefined upper register bits are not part of the routine's
contract and are therefore modelled by a `uint8_t` parameter. All snapshots
match with output SHA-256
`be8a14b5eb06aedffb6ae080547a64fff432f3fae498656c0888cc261f562037`.

```powershell
python tools\run_action_effect_sequence_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_effect_sequence_probe.exe `
  --output verification\native-action-effect-sequence.json
```

The action effect score `calculate_action_effect_score` (`0x00420EFB`) is
differential-verified with sixteen native snapshots. The harness executes the
shipped `thiscall` routine while replacing the class byte, two record-byte
reads, unit identity, action-kind predicate, unit attack, action score, fixed
state word and saturating subtraction boundaries. Coverage includes the zero
gate, classes zero through three, both action-type class branches, ordinary and
strong score schedules, lower and upper caps, both high-delta floors, the
availability comparison, the special identity doubling rule, action `0x16`,
the selector low byte and high gate dword. Native execution confirmed that the
high-delta paths call the saturating subtraction a second time after the floor
test even though the helper is pure. All snapshots match with output SHA-256
`042bf028525624201efe70624e816b4321d8bbea2da2828bd68d1660f4c874b4`.

```powershell
python tools\run_action_effect_score_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_effect_score_probe.exe `
  --output verification\native-action-effect-score.json
```

The action-query modal `query_dialog_action` (`0x0042DE12`) is
differential-verified with four native snapshots. The harness calls the shipped
modal after replacing its map-extent, screen-surface, text-layout, container,
portrait-resource, palette-blend, capture, cursor, timing and top-layer
boundaries. It records every dependency call, all integer and pointer
arguments, the first rejected cursor position, the accepted row draw and the
combined return value. Coverage includes one to three rows, every selected-row
position, a reduced small window and a high-coordinate window. Native execution
corrected the extent accessor order, changed the 0x120-by-0x40 panel operation
from a draw to a capture, and required a second pixel-container lookup before
each row palette transform. All snapshots match with output SHA-256
`2d8c0e5084a34de0bcc5eb2a67b0ee8d5e4649d617d77cccfd678b3fc77890d6`.

```powershell
python tools\run_dialog_action_query_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\dialog_action_query_probe.exe `
  --vectors tests\vectors\dialog_action_query.tsv `
  --output verification\dialog-action-query.json
```

The item-card text metric `measure_item_card_text_width` is
differential-verified with twelve native snapshots. The harness invokes the
shipped routine after replacing its control text-length boundary and records
the window, message, WPARAM, fixed type-specific text pointer and wrapping
result. Coverage includes every supported type, the shared type-9 text,
indexed type-table selection, unsupported values above `0x0C`, and a signed
text length that wraps in the returned 32-bit value. All snapshots match with
output SHA-256
`244d60fd028d09214862924793bb78b997a9338e7fe40d9d42280d4b5440b5b7`.

```powershell
python tools\run_item_card_text_metric_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\item_card_text_metric_probe.exe `
  --output verification\item-card-text-metric.json
```

The session unit-detail refresh `refresh_session_unit_details` (`0x0045C697`)
is differential-verified with six native snapshots. The harness executes the
shipped routine with a 256-entry record table, distinct unit records and
replacements for resource placement, decompression, surface selection and
drawing, record fields, selectors, portrait metrics, eight progress-block
initializers, five unit statistics, the final score and control invalidation.
Coverage includes null and non-null dialog handles, the unselected `0xFF`
record byte, selected indices zero, three and `0xFE`, the unavailable-level
text path, and maximum byte values. The trace records every repeated read and
the complete platform-call order. Native execution corrected the selected
record byte from offset two to offset eight, established that control `0x561`
uses selector one before control `0x3F1` uses selector two, and showed that the
eight progress blocks begin at object offsets `0x114`, `0x134`, `0x154`,
`0x174`, `0x194`, `0x1B4`, `0x1D4` and `0x1F4`, not the Ghidra
`int *` arithmetic values written as byte offsets. All snapshots match with
output SHA-256
`eda1d44bb8915d78691ecbe30424841972f293a3783daaa953ce5eba5fd5bbf2`.

```powershell
python tools\run_session_unit_detail_refresh_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\session_unit_detail_refresh_probe.exe `
  --output verification\session-unit-detail-refresh.json
```

The unit-session dialog procedure `session_dialog_procedure`
(`0x0045E87D`) is differential-verified with thirteen native snapshots. The
harness executes the shipped dialog procedure while replacing every called
session routine, timing/sound boundary, drawing boundary, dialog teardown and
the fixed session/game globals. It records each pointer and argument in native
order across initialization, list draw, owner draw, confirmation, cancellation,
reparenting, ordinary and styled colour handling, reflected-colour repaint, an
unrelated command and unknown messages. Native execution corrected the colour
dispatch to message `0x136`, removed a non-native cursor wait from confirmation,
and confirmed the two distinct teardown sequences. All snapshots match with
output SHA-256
`5c84adfff4ad010f4fd83d280651251fe6c9eac10f6716c24f5d58cee038c7cd`.

```powershell
python tools\run_session_dialog_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\session_dialog_dispatch_probe.exe `
  --output verification\session-dialog-dispatch.json
```

The session dialog layout initializer `initialize_session_dialog_layout`
(`0x0045EA9F`) is differential-verified with five native snapshots. The harness
executes the shipped routine while replacing the fixed session windows, sizes
and object slot, all seven Win32 imports, the parent-rectangle helper, the
surface operations, resource lifetime functions, pixel-container lookup,
decompression and bitmap drawing. It records the complete call order and every
argument, including all repeated control and container lookups. Coverage spans
normal and negative-height layouts, zero items, all-selected and mixed-selected
tile ranges, a failed resource open and both `SetParent` failure messages.
Native execution restored the second list rectangle read, the secondary-control
rectangle read, three separate tertiary-parent reads, a second container lookup
before each of the two panel draws, the `0x04/0x1F/0` item-surface configuration
and the exact `0x0C` position flags. It also proved that the extra surface
selection present in the earlier C++ does not exist in the shipped function.
All snapshots match with output SHA-256
`83ea7d281b95f6f2cbee6ec766d80341170bb9cb7125edcdc56fea9081980685`.

```powershell
python tools\run_session_dialog_layout_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\session_dialog_layout_initialization_probe.exe `
  --output verification\session-dialog-layout-initialization.json
```

The action-unit tile transition `advance_action_unit_tile` (`0x0044201B`) is
differential-verified with eleven native snapshots. The harness executes the
shipped routine while replacing both camera field reads, viewport extents,
neighbor and occupancy lookup, action-image refresh, texture and surface
containers, capture, camera movement, timing, tile and unit drawing, sprite
composition, frame selection, action class and tile sound. Coverage spans all
four directions, local and camera-scrolling movement, source and destination
occupants, and both frame-step tables.

Native execution corrected four substantive discrepancies in the C++ draft:
the camera origins are read twice and the second reads establish unit-relative
cells; the destination cell is captured once before the frame loop rather than
inside it; the captured destination bitmap is restored at the destination while
the moving sprite interpolates from the source; and the frame selector was not
being supplied by the native fixed state object. The source and destination
occupant restoration order and the final packed-coordinate sound dispatch now
match the shipped routine exactly. All snapshots match with output SHA-256
`6b70de661a05a4b0910180f050dc306cc582a57410669c29cfd7f4fdde3542a5`.

```powershell
python tools\run_action_unit_tile_advance_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_unit_tile_advance_probe.exe `
  --output verification\action-unit-tile-advance.json
```

The startup LOGO text renderer `render_startup_logo_text` (`0x00431504`) is
differential-verified with fourteen native snapshots. The harness executes the
shipped routine while replacing record loading, the bitmap container and draw,
secondary-surface configuration, string length, oriented text drawing, frame
retain and release. It compares the complete ordered trace and the final mutable
cursor after each block.

Coverage spans an empty block, one and multiple ordinary records, one and
multiple prefixed records, comments, mixed ordinary/prefixed spacing, a nonzero
initial cursor, high-byte text, a zero-length record, and `0x08000001` and
`0x7FFFFFFF` text lengths that exercise 32-bit width wrapping. Native execution
corrected two substantive discrepancies in the C++ draft: the rendering loop
omitted the native `+800` record bias, and ordinary lines incorrectly accumulated
an `0x10` gap after every prior ordinary line. All snapshots match with output
SHA-256
`37ac918f0c2ebf2c1be6314b96bd3a3d70ef5b40323224207bb4eb8edbb2f220`.

```powershell
python tools\run_startup_logo_text_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\startup_logo_text_probe.exe `
  --output verification\startup-logo-text.json
```

The final startup frame `render_startup_logo_frame` (`0x00431A3E`) is
differential-verified with eight native snapshots. The harness executes the
shipped routine while replacing resource loading and decode, image containers,
bitmap and text drawing, surface configuration, string length, palette
transitions, frame retain/release and timing. It compares the complete ordered
trace for pages zero through three and high page bytes, including resource-open
failure and wrapped title and author lengths.

Native execution corrected the author shadow bottom from `0x110` to `0x111` and
the outline rectangle from `(0x7F,0xD1,width+0x7F,0x111)` to
`(0x7F,0xD0,width+0x7F,0x110)`. All snapshots match with output SHA-256
`2c9d5d183d34993d71ef5f2bb3906fea5a247ddff697f7c243771098df51032d`.

```powershell
python tools\run_startup_logo_frame_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\startup_logo_frame_probe.exe `
  --output verification\startup-logo-frame.json
```

The startup LOGO portrait page `render_startup_logo_page` (`0x00431E13`) is
differential-verified with eight native snapshots. The harness executes the
shipped routine with controlled action records and sorted order, while replacing
the configuration probe, record width, non-digit title extraction, image and
avatar resource access, bitmap capture and drawing, grayscale/fill, text-layout,
formatted text, pixel copy, palette blend, frame and timing boundaries. Container
lookups return a distinct address on every call so repeated native acquisitions
cannot be hidden by a stable container address.

Coverage includes an ordinary page, grayscale and non-grayscale configuration
states, the special record-order-three page, a zero width, wrapped high title
lengths, page `0x19`, rejected page `0x1A`, page `0xFF`, a long title carrying
digits, high byte statistics and class selection. Native execution corrected the
configuration branch polarity, restored the per-scroll-frame background lookup,
split the blend loop into the three independent container reads present in the
machine code, fixed the source-first pixel-copy argument order, restored the
second non-special title extraction, and replaced the draft battle-result text
with the native `战果点数` string. All snapshots match with output SHA-256
`9fdf6d555fa2949238dd0b9468a4b0f7525854e7654e1100362dc806a6cbcec2`.

```powershell
python tools\run_startup_logo_page_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\startup_logo_page_probe.exe `
  --output verification\startup-logo-page.json
```

The complete startup LOGO sequence `initialize_startup_logo_layout`
(`0x00431290`) is differential-verified with six native snapshots. The harness
executes the shipped orchestration while replacing both holder lifetimes,
audio and CD control, record sorting, palette loading, surface management,
resource opening, decoding and release, image-container acquisition, every
child startup renderer, timing waits, frame retention, cursor hold and bitmap
drawing. It compares the complete ordered trace.

Coverage includes pages zero, two, three, `0x80` and `0xFF`, plus a resource
open failure. Native execution corrected two substantive discrepancies in the
C++ draft: both LOGO decodes must reuse one resource-holder object constructed
before the first open, and the native sequence acquires the `0x4AAB68` image
container again after the final refresh rather than reusing the decoded
address. It also confirmed the exact audio-holder and resource-holder
construction and destruction order. All snapshots match with output SHA-256
`392cfd6b840496f79cad90bc4bf806f185260ee0a2f3d91dd1d2cfb34bdce541`.

```powershell
python tools\run_startup_logo_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\startup_logo_layout_probe.exe `
  --output verification\startup-logo-layout.json
```

The action-transition initializer `initialize_action_transition_state`
(`0x00423CC0`) is differential-verified with three native snapshots. The
harness executes the shipped routine while replacing transition refresh,
action validation, visual preparation, unit-sequence preparation and the two
score calculators. It compares the complete ordered trace and the resulting
destination, previous-destination, previous-duration, delay-score,
selection-score and completion-flag fields.

Coverage includes an accepted transition with distinct inputs, a rejected
transition that must leave the duration and scores untouched, and all-zero
accepted values. Native execution confirmed that the source record is copied
first into both the destination and previous-destination bytes and that this
copied destination, not the caller's prior destination input, is what the
validator receives. All snapshots match with output SHA-256
`801cbbeba0516797d91245d14ab99d03108647e11b5e0b87c898fe7883e096cf`.

```powershell
python tools\run_action_transition_initialization_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\action_transition_initialization_probe.exe `
  --output verification\action-transition-initialization.json
```

The field-action start path `start_field_action` (`0x0043DC99`) is
differential-verified with three native snapshots. The harness executes the
shipped routine while replacing the fixed transition dispatcher, object-bit
setter and global-event refresh. It compares the ordered call trace, forwarded
action and source-mode bytes, and the surviving object byte after each case.

Coverage includes an accepted transition, a rejected transition and high byte
values with a nonzero transition result. All snapshots match with output
SHA-256
`c50b0d0dda0df5dd1603e67f4343a756bca7724a5f387c9143d995d2e4d10eb9`.

```powershell
python tools\run_field_action_start_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\RelWithDebInfo\field_action_start_probe.exe `
  --output verification\field-action-start.json
```

The field-action dispatcher `dispatch_field_actions` (`0x0043DC21`) is
differential-verified with six native snapshots. The harness replaces the
mask queries, action reader, field-action starter, direct-sound close and
title-scene selector at their original call boundaries. It compares the full
ordered trace and the surviving completion and block bytes.

Coverage includes the blocked early return, completion before any read,
multiple actions followed by the `0xFF` sentinel, completion becoming set
after one action, an irrelevant block bit, and full-byte mask values. All
snapshots match with output SHA-256
`ce2bd2837a5c2cf7d6da0e6976b97364fbb018a3b05e2bb5e2926ab21ef6f4e2`.

```powershell
python tools\run_field_action_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\field_action_dispatch_probe.exe `
  --output verification\field-action-dispatch.json
```

The hex-map surface initializer `initialize_hex_map_surface` (`0x0044C188`)
is differential-verified with four native snapshots. The harness replaces the
map rebuild, fixed-object allocator, byte filler and final refresh, checking
the exact receiver forwarding, allocation arguments 8000/zero/four, and the
`0x640`-byte fill with value `0xFF`.

Coverage includes three distinct receiver bytes, successful allocations and a
null allocation path that must still call the filler before refreshing. All
snapshots match with output SHA-256
`c6d0022d857b72819ec931fa6de7cf5473455d49294353acc88f861e27f4902a`.

```powershell
python tools\run_hex_map_surface_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\hex_map_surface_probe.exe `
  --output verification\hex-map-surface.json
```

The hex-map resource initializer `initialize_hex_map_resource`
(`0x0044C1CB`) is differential-verified with eleven native snapshots. The
harness replaces the resource holder constructor and destructor, `HEXZMAP.E5`
open, fixed-image lookup, indexed decode, owned-handle close, fixed-container
lookup and byte copy. It compares the complete ordered trace, the object passed
to every resource operation, the decoded entry index and output image, all four
container lookup arguments, the copied payload checksum, and the two resulting
map dimension bytes.

Coverage includes zero and one-cell products, full-byte dimensions, remainder
truncation at several boundaries, a 12-cell copy, and both 255-byte edge cases
that produce an 85-by-85 product of 7225 bytes. Native execution confirmed two
details that are easy to misread from the decompiler: the destination and
source container queries keep their final argument at four and do not forward
the copy size, while the copy call receives the retained size as a separate
third argument after source and destination. All snapshots match with output
SHA-256
`562c47e337dc642751a95629a60e67ea9cb1cc737531ff8991a0a5dcbea3b908`.

```powershell
python tools\run_hex_map_resource_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\hex_map_resource_probe.exe `
  --output verification\hex-map-resource.json
```

The cached camera-relative viewport coordinate routine
`camera_relative_viewport_coordinate` (`0x00453EE3`) is
differential-verified with fourteen native snapshots. The harness replaces the
identity forwarder, one-time exit registration, two-byte comparison and
two-byte copy. It compares the ordered calls, the fixed cache and local buffers
passed to each dependency, the returned cache pointer, the cached coordinate,
and the surviving registration flags.

Coverage includes the viewport origin, positive remainders, the last inside
cell on the right, all four rejection edges, a cache hit that suppresses the
copy, an already-set guard with an unrelated high bit, forced cache-byte reset,
negative origins, and signed high-byte positions. All snapshots match with
output SHA-256
`7faec4893777679e6d2ba471414d88c31483e41046a2f087f4035490efa1b742`.

```powershell
python tools\run_viewport_coordinate_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\viewport_coordinate_probe.exe `
  --output verification\viewport-coordinate.json
```

The global unwind wrapper `global_unwind` (`0x00480EF0`) is
differential-verified with four native snapshots. The harness replaces the
recovered `RtlUnwind` entry, checks the caller frame is forwarded unchanged,
and verifies the fixed continuation plus both null arguments without invoking
a real stack unwind.

Coverage includes the null frame, low and aligned frame values, and the
all-ones pointer value. All snapshots match with output SHA-256
`5b79a003209d6981cb3228a2bf415c909977cfedd7eca85428b1685d6d8ca076`.

```powershell
python tools\run_global_unwind_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\global_unwind_probe.exe `
  --output verification\global-unwind.json
```

The exception-frame handler bridge `exception_frame_handler_bridge`
(`0x00480CE0`) is differential-verified with nine native snapshots. The
harness replaces dispatcher entry `0x00481D20`, materializes the three frame
fields used by the wrapper, and records all eight cdecl arguments in order. It
checks the exception-record and frame identities, the separate target pointer
loaded from `frame + 0x0C`, caller context, both fixed zero words, dispatcher
data from `frame + 0x08`, the object pointer from `frame + 0x10`, and the frame
itself without invoking a real exception dispatch.

Coverage includes all-zero input, distinct pointer values, all-ones wraparound,
low addresses, a high-bit caller context, and vectors that isolate each frame
field. All snapshots match with output SHA-256
`6b733f299b03a60f3f2e1689e2810ed8a4cad871b18473e4c640c0febc8cf63a`.

```powershell
python tools\run_exception_frame_bridge_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\exception_frame_bridge_probe.exe `
  --output verification\exception-frame-bridge.json
```

The register-based exception bridge `dispatch_register_exception_frame`
(`0x00480C40`) is differential-verified with six native snapshots. The harness
sets the incoming EAX value before entering the original cdecl function,
replaces dispatcher entry `0x00481D20`, and records all eight forwarded
arguments plus the returned EAX value. This checks that the four stack
arguments, implicit incoming register, two null slots, zero state, and complete
32-bit dispatcher result retain their native positions and widths.

Coverage includes all-zero input, distinct values, all-ones wraparound, low
pointers, a high-bit context, and a vector that isolates the incoming register.
All snapshots match with output SHA-256
`c4f80d3fefb6bea7685bf33b580ce14de783c98af0e43a041e9cd55ab4003f52`.

```powershell
python tools\run_exception_register_bridge_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\exception_register_bridge_probe.exe `
  --output verification\exception-register-bridge.json
```

The C++ catch-object pointer adjustment primitive `indexed_member_address`
(`0x004826F0`) is differential-verified
with eight native snapshots. Both probes construct a 32-bit object whose
selected dword points into a controlled virtual-base table, then compare only
the pointer delta so process-local absolute addresses cannot create false
differences.

Coverage includes negative virtual-base indices, zero and positive base
offsets, zero and positive table displacements, signed negative displacements,
32-bit address wrapping and all-ones values. All snapshots match with output
SHA-256
`541a13f26e111f5bb6bec45ec970961c21316f549aa1619976b3283a6577a785`.

```powershell
python tools\run_adjust_cpp_exception_object_pointer_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\adjust_cpp_exception_object_pointer_probe.exe `
  --output verification\adjust-cpp-exception-object-pointer.json
```

The C++ exception-object destructor primitive `destruct_cpp_exception_object`
(`0x00482670`) is differential-verified with eight native snapshots. The
harness builds a synthetic exception record and type descriptor, installs a
small destructor thunk that records its ECX object value and returns a selected
EAX value, then checks the active `FS:[0]` registration after every call.

Coverage includes a null record, a null destructor slot, zero and high-bit
object values, all-ones values and distinct callback results. Native execution
showed that a null record returns the incoming exception-list registration
rather than zero; both probes classify that process-local pointer as
`PREVIOUS`. All snapshots match with output SHA-256
`f945a954ab8bfc27e4d472ad15615dda55bf961bb96520b44442570bad9b23ec`.

```powershell
python tools\run_destruct_cpp_exception_object_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\destruct_cpp_exception_object_probe.exe `
  --output verification\destruct-cpp-exception-object.json
```

The exception call-frame wrapper `call_frame_with_exception_handler`
(`0x00480C80`) is differential-verified with six native snapshots. The harness
replaces recovered `__CallSettingFrame@12` entry `0x00482720`, reads the active
thread exception list from `FS:[0]`, and records the callback, frame object and
call type together with all five registration dwords. It also verifies the
state seed is incremented with 32-bit wraparound and that the previous
exception-list link is restored after the call.

Coverage includes all-zero input, distinct values, all-ones wraparound, low
pointers, state `0xFF`, and call types zero, `0xFF`, `0x100` and all ones. All
snapshots match with output SHA-256
`ab4376c6ccf7249afe75fad3bb2633ec9671f6c3dad3cdb3ac7bfe6d67429721`.

```powershell
python tools\run_exception_call_frame_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\exception_call_frame_probe.exe `
  --output verification\exception-call-frame.json
```

The exception unwind/restoration primitive `unwind_exception_frame`
(`0x00480BE0`) is differential-verified with seven native snapshots. The
harness replaces `RtlUnwind` entry `0x00484ED0` without performing a real
unwind, records all four forwarded arguments, advances the simulated thread
exception-list head to its next node, and then checks that the wrapper clears
only exception-record bit one and restores the original registration node and
its original successor.

Coverage includes flags zero through three, the `0x66` exceptional mask, the
all-ones flags value, and a high-bit-only mask. All snapshots match with output
SHA-256
`91ab854fad476997ef437cba6fb8b8bac1793cacc77864b88e649bf66487323f`.

```powershell
python tools\run_exception_unwind_restore_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\exception_unwind_restore_probe.exe `
  --output verification\exception-unwind-restore.json
```

The exception-frame handler `handle_exception_frame` (`0x00480DE0`) is
differential-verified with nine native snapshots. The harness replaces the
native exception dispatcher and `RtlUnwind` entry, supplies a synthetic
exception registration, and materializes the dispatcher-state and tail-jump
frame fields. It verifies the early exceptional-flag return, all eight
dispatcher arguments, conditional unwind, restored global exception-list
head, continuation result, and the exact `EBX`, `ESP` and `EBP` values seen
after the native tail jump.

Coverage includes normal dispatch and unwind, dispatcher-suppressed unwind,
high-bit pointer and context values, each exceptional mask bit, the complete
`0x66` mask, and a non-masked flag byte. All snapshots match with output
SHA-256
`708f0a11fc52a0af845399df8bf31a286bf126e46eeb074a38113c6a54c86dd4`.

```powershell
python tools\run_exception_frame_handler_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\exception_frame_handler_probe.exe `
  --output verification\exception-frame-handler.json
```

The ranged-record lookup `find_ranged_record` (`0x00480E70`) is
differential-verified with nine native snapshots. The harness uses 20-byte
records with signed lower and upper bounds, materializes the native table
header, replaces the CRT invalid-parameter entry, and records both output
indices plus the returned record identity.

Coverage includes negative remaining count, the last and middle records,
multiple reverse boundaries, both excluded lower and included upper
endpoints, a missing value, zero count, and the negative-index sentinel path
that invokes the invalid-parameter hook twice. All snapshots match with output
SHA-256
`ce3eab3b2dd4f58efaa95fd6380cbc951352e3c647461eb5f5829375340d7825`.

```powershell
python tools\run_ranged_record_lookup_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\ranged_record_lookup_probe.exe `
  --output verification\ranged-record-lookup.json
```

The local-unwind chain walker `local_unwind2` (`0x00480F32`) is
differential-verified with nine native snapshots. The harness exercises a
six-entry registration table and records the cleanup call mask, capture and
cleanup counts, final registration index, exception-list restoration and
sequence violations. It verifies that the next index is published before the
skip flag is read, that enabled entries notify the exception-context capture
primitive with token `0x101` and the selected parameterless cleanup, and that
the stop-index and sentinel exits do not invoke later cleanups.

Coverage includes an already-sentinel index, a matching stop index, the final
entry only, tail and middle ranges, skipping the first entry, and full-chain
idioms from both zero and a nonzero starting index. All snapshots match with
output SHA-256
`e058f199c9a646915eee8fb54e7ed9a5e8a6e0cd1b69e4ccfae244e741c9d8cc`.

The Koeicda twin `local_unwind2_koeicda` (`0x100041C2`) is differential-verified
with five native snapshots. It preserves the build-specific temporary handler
label `0x100041A0`, records the cleanup call mask, capture and cleanup counts,
final registration index, exception-list restoration and sequence violations,
and checks the temporary registration node during every capture and cleanup.
The native assembly proves that the node's third word is not fixed at
`0xFFFFFFFE`: each iteration first writes the selected handler's next index,
including the final `0xFFFFFFFF`, before reading the skip flag. Coverage includes
an already-sentinel start, an immediate matching stop, skipped-entry traversal,
a middle stop, and a matching stop after one or more entries. All snapshots match
with output SHA-256
`e83ee9ab7f91c86c3cff6482d16862a06e45b41c76a385484df0c73d7b85c112`.

```powershell
python tools\run_local_unwind_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\local_unwind_probe.exe `
  --output verification\local-unwind.json
```

```powershell
python tools/run_koeicda_runtime_differential.py `
  --dll C:/Users/40902/Desktop/sanguozhi/Koeicda.dll `
  --host build-win32/Release/dll_module_host.exe `
  --cxx-probe build-win32/Release/koeicda_runtime_probe.exe `
  --only local_unwind_koeicda_sentinel,local_unwind_koeicda_full,local_unwind_koeicda_skip,local_unwind_koeicda_stop,local_unwind_koeicda_match
```

The Koeicda CRT message-box wrapper `crt_message_box_koeicda`
(`0x10004497`) is differential-verified with ten native snapshots. The native
worker replaces the loaded module's `LoadLibraryA` and `GetProcAddress` import
slots with stdcall recorders and exercises both the lazy-resolution and
preloaded-cache paths. The vectors cover missing `user32.dll`, missing
`MessageBoxA`, missing station procedures, visible and invisible window
stations, runtime versions on both sides of four, and caller type values with
lower and higher bits set.

The recovered instructions establish that the invisible-station path modifies
byte three of the message-box type: it ORs `0x00040000` before version four and
`0x00200000` from version four onward. All remaining type bits are retained.
The visible path instead obtains the active window and, when possible, its last
active popup as the owner. Native capture also corrected the earlier low-byte
reading, and both the C++ implementation and fixture now preserve this exact
assembly behaviour. All snapshots match with output SHA-256
`74b541a7d9451c327c42bf1ade7cd7178c5206c6f81aad3e6fe9902096116780`.

```powershell
python tools\run_koeicda_crt_message_box_differential.py `
  --dll C:/Users/40902/Desktop/caocaozhuan-remake/Koeicda.dll `
  --host build-win32/Release/dll_module_host.exe `
  --cxx-probe build-win32/Release/koeicda_crt_message_box_probe.exe `
  --output reference/manifests/koeicda-crt-message-box-differential.json
```

The Koeicda CRT reallocation entry `reallocate_memory` (`0x100046FC`) is
differential-verified with fifteen native snapshots. The worker replaces the
malloc, free, heap, CRT-lock, small-block, copy and new-handler dependency
boundaries and exercises null and zero requests, direct mode, heap mode three,
the small-block resize and copy paths, the normalized ordinary-heap fallback,
region re-resolution, allocation and copy failures, and new-handler rejection
and retry.

Native execution corrected two implementation details. A mode-three request
without a small-block region releases CRT lock four before calling
`HeapReAlloc`, and the normalized request survives into the new-handler call and
the following retry. The earlier draft called `HeapReAlloc` while the lock was
still held and reported the unaligned request to the handler. All snapshots
match with output SHA-256
`816dbf3fd5dc07b97d96729647160c2cce1389ce86bd6b5aa55a275e368d792d`.

```powershell
python tools\run_koeicda_realloc_differential.py `
  --dll C:/Users/40902/Desktop/caocaozhuan-remake/Koeicda.dll `
  --host build-win32/Release/dll_module_host.exe `
  --cxx-probe build-win32/Release/koeicda_realloc_probe.exe `
  --output reference/manifests/koeicda-realloc-differential.json
```

The Koeicda stack-probe entry `run_koeicda_stack_probe` (`0x100021C0`) is
differential-verified with eight native snapshots. The native worker calls the
loaded module through an in-memory wrapper whose sole argument initializes
`EAX`, then records the resulting `ESP` displacement. Coverage includes zero,
one, the page-minus-one boundary, exact pages, one-byte and multi-page values,
and an eight-page request. Both the short sub-page path and the guarded full-page
descent match with output SHA-256
`422241701e269d7454461110d513851cb87bb184cb404b6a76319df7c123583d`.

```powershell
python tools\run_koeicda_stack_probe_differential.py `
  --dll C:/Users/40902/Desktop/caocaozhuan-remake/Koeicda.dll `
  --host build-win32/Release/dll_module_host.exe `
  --cxx-probe build-win32/Release/koeicda_stack_probe_probe.exe `
  --output reference/manifests/koeicda-stack-probe-differential.json
```

The Koeicda thread-record teardown entry `release_thread_record`
(`0x1000166F`) is differential-verified with eight native snapshots. The worker
redirects the module's CRT free, lock, unlock and locale-release boundaries,
constructs records and locale records in isolated buffers, and records both the
dependency order and every decremented reference field.

Coverage includes a null record, all six owned blocks plus an owned initializer,
the default initializer sentinel, a null initializer, a zero-count temporary
reference, an owned locale reaching zero, a dynamic default locale and the
static locale. Native execution corrected an earlier readable draft by proving
that every non-null locale unconditionally reads its time-reference pointer and
decrements the marker at offset `0xB4`. All snapshots match with output SHA-256
`1e2f7d54ecbda720057168a664b513f244368013d4acb387afa11b75f5cee0e7`.

```powershell
python tools\run_koeicda_thread_record_differential.py `
  --dll C:/Users/40902/Desktop/caocaozhuan-remake/Koeicda.dll `
  --host build-win32/Release/dll_module_host.exe `
  --cxx-probe build-win32/Release/koeicda_thread_record_probe.exe `
  --output reference/manifests/koeicda-thread-record-differential.json
```

The runtime-message termination entry `terminate_with_runtime_message`
(`0x00481980`) is differential-verified with nine native snapshots. The
harness replaces the shutdown and message-report entries, redirects the native
cdecl process-exit slot to a recording callback, and checks the recorded call
count, message argument, fixed exit code and unchanged shutdown mode.

Coverage includes shutdown modes zero, one, two and all ones; message values
from zero through the byte boundary, ASCII and high-bit values, and the
all-ones dword. All snapshots match with output SHA-256
`5d5a083d629c1f78d66da99f4979032d696cf4545e95fdf3fe945574a85f2658`.

```powershell
python tools\run_runtime_message_exit_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\runtime_message_exit_probe.exe `
  --output verification\runtime-message-exit.json
```

The system-exit variant `terminate_with_system_message` (`0x004819B0`) is
differential-verified with the same nine snapshots. This harness redirects the
native `ExitProcess` import slot to a stdcall recorder and confirms the shared
shutdown and message-hook order before the fixed `0xFF` system exit code.

All snapshots match with output SHA-256
`5d5a083d629c1f78d66da99f4979032d696cf4545e95fdf3fe945574a85f2658`.

```powershell
python tools\run_system_message_exit_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\system_message_exit_probe.exe `
  --output verification\system-message-exit.json
```

The runtime-exit notice gate `publish_runtime_exit_notices` (`0x00483C00`) is
differential-verified with nine native snapshots. The harness records both
native notice values and the optional callback count, and checks that the exit
and diagnostic mode globals remain unchanged.

Coverage includes exit modes zero, one, two and all ones; diagnostic modes
zero, one, two and all ones; both enabled; and enabled exits with and without a
registered callback. All snapshots match with output SHA-256
`5641ca96d212d275d52254cb6afc0502cb6515ac46685477f1662853a4c99c90`.

```powershell
python tools\run_runtime_exit_notice_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\runtime_exit_notice_probe.exe `
  --output verification\runtime-exit-notice.json
```

The scene-state dispatcher `dispatch_scene_state` (`0x004298B6`) is
differential-verified with nine native snapshots. The harness replaces the
mode query, scene preparation, scene update and window APIs, then records call
counts together with the complete returned EAX value.

Coverage includes the alternate path with zero and nonzero high words, the
primary path with bit three clear and set, all-ones update bits, high `ShowWindow`
EAX values, and modes whose full dword differs from their low byte. All
snapshots match with output SHA-256
`412de4b29c585ff7fcb7f1ee66e7cb60db8c6d6c5cb8546ef2a671593e2099fd`.

```powershell
python tools\run_scene_state_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\scene_state_dispatch_probe.exe `
  --output verification\scene-state-dispatch.json
```

The scene-resource refresh `refresh_scene_resource` (`0x00429F30`) is
differential-verified with twelve native snapshots. The harness replaces the
frame retain/release entries, resource load and unload entries, status query and
menu selection entry, then records the exact call order and argument widths.

Coverage includes the missing-word early exit, null and non-null sources,
selected-word suppression, zero and nonzero status results, the fifteen-bit
mask, mutations performed by every resource entry, and re-reading the cursor
word after each call. All snapshots match with output SHA-256
`6dca9d4e8ace0e01087dbb0e4130effa7a83ccfee0ef6642faf12bec7170e796`.

```powershell
python tools\run_scene_resource_refresh_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\scene_resource_refresh_probe.exe `
  --output verification\scene-resource-refresh.json
```

The scene main loop `run_scene_main_loop` (`0x00429908`) is
differential-verified with eight native snapshots. The harness replaces every
scene, input, status, render and timing entry, records the complete call order,
and checks the stored mode dword together with the transition dword.

Coverage includes update-side and environment-side exits, two complete passes,
values outside the `0x6E` exit mask, byte inputs zero and `0xFF`, high words in
the update return, and preservation of the queried mode dword across the loop.
All snapshots match with output SHA-256
`7a829bc3e30a14001d0895c7f24f9b59bfd81a8e7fe9b8b6186450b97c801f3f`.

```powershell
python tools\run_scene_main_loop_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\scene_main_loop_probe.exe `
  --output verification\scene-main-loop.json
```

The scene-resource selection update `update_scene_resource_selection`
(`0x00429B81`) is differential-verified with eighteen native snapshots. The
harness replaces the complete status query, menu update, 0x40-byte record lookup,
thiscall record-field read, native field mask and action selector. It records
the exact call order and argument values, the selection-flag write, the full
returned EAX, and the mode/resource/selected-word globals.

Coverage includes an exact-zero query, a low-zero query with a nonzero high
word, changed/sentinel/already-selected mode-one resources, complete-dword mode
comparisons, the low-word two and preserved-high-word menu update return, mode
two's 0x7F/0x80 index boundary, the high resource bit, null and non-null record
lookup, field 0x3A masking at 0xFE/0xFF, ignored record high words, the action
selector's high return word, and mode-zero/mode-three query-high preservation.
All snapshots match with output SHA-256
`60cbf15bb720aee87b6e1cbf998ad888af84e0e0aa5d2431955fb1f27c9f8f0a`.

```powershell
python tools\run_scene_resource_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\scene_resource_selection_probe.exe `
  --output verification\scene-resource-selection.json
```

The runtime status placement `place_status_record_at_runtime_location`
(`0x00429159`) is differential-verified with fifteen native snapshots. The
harness replaces the identifier and 0x40-byte record lookup, all five record-word
readers, the placement routine, payload initialization and all four final record
writes. It records the exact call and argument order together with complete EAX
values.

Coverage includes missing index, discarded lookup high word, the 0x7F/0x80
boundary, state four versus three, path results zero/one and one with a nonzero
high word, payload low-word failure and high-word success, selector threshold
3/4, zero-extended 0x7FFF/0x8000/0xFFFF behavior, a forwarded null record,
full-word versus word-width placement arguments, and distinct destination and
record fields. All snapshots match with output SHA-256
`b0e53f9711d878ffb541c0a37f62338640809596655bd81417a682a1daf69dbb`.

```powershell
python tools\run_status_record_runtime_placement_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\status_record_runtime_placement_probe.exe `
  --output verification\status-record-runtime-placement.json
```

The action-range cost map `build_action_range_cost_map` (`0x00429266`) is
differential-verified with fourteen native snapshots. The harness replaces the
thiscall grid allocator, word fill, dimension query, neighbor callback and
occupancy probe, then compares the exact call trace, the two published start
words, the complete returned EAX and an FNV-1a digest over the entire
20,000-word cost grid plus 10,000-word circular queue workspace.

Coverage includes immediate and flag-disabled targets, target reached through a
mutated neighbor, a neighbor result with a nonzero high word, empty expansion,
occupancy rejection and increment, low-word occupancy cost with an ignored high
word, the 0xFFFF low-word sentinel, duplicate neighbor suppression, four-cost
priority insertion and queue drain order, row-boundary coordinates, target high
words, word-width range arguments and a full occupancy-context dword. All
snapshots match with output SHA-256
`919c665ca7a10faa98c86c00c1e7b779032a4ed97199bf2d43a494aceb7a4b30`.

```powershell
python tools\run_action_range_cost_map_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_range_cost_map_probe.exe `
  --output verification\action-range-cost-map.json
```

The status-record word accessors (`0x00418E70`, `0x0042AA20`, `0x0042ADD0`,
`0x0042ACF0`, `0x0042AD10`, `0x0040E180`, `0x0042AF30` and `0x0042AF90`) are
differential-verified with six native snapshots. The harness exercises all five
word readers and all three word writers against records whose adjacent bytes,
full EAX register state and `this` pointer high word are independently visible.

Coverage includes pointer high-word preservation for every reader, ignored
reader arguments, exact offset selection, word-width writes that leave every
adjacent byte unchanged, and distinct state, coordinate and value words. All
snapshots match with output SHA-256
`3104f47e78bf7739413ab2ff6c13fe5ad302d8fcb20a46fb368b597893b15904`.

```powershell
python tools\run_status_record_word_accessors_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\status_record_word_accessors_probe.exe `
  --output verification\status-record-word-accessors.json
```

The three command-oriented action-dialog finalizers (`0x00467E57`,
`0x00468028` and `0x00468B3E`) and the role-editor visibility switch
(`0x004682D6`) are differential-verified with twelve native snapshots. The
harness replaces menu initialization, menu reset, command population,
current-command dispatch, action-panel layout, line layout, visibility queries,
window lookup, window show/hide and direct sound. It compares the complete call
trace and an FNV-1a digest of the receiver state.

Coverage includes low-byte mode dispatch with preserved high bytes, initial and
rebuild branches, the distinct +0x54 and +0x50 record buffers, the +0x1C clear,
the five-command current-class population path, unchanged and changed visibility
modes, hidden and visible owner windows, argument high-byte masking, both child
window orders and the no-operation mode. All snapshots match with output SHA-256
`34c27185df320e7a8f0e51d19e7b5b9823f981c05e3225ecfab8f73538c9cf19`.

```powershell
python tools\run_action_dialog_command_finish_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\action_dialog_command_finish_probe.exe `
  --output verification\action-dialog-command-finish.json
```

The current-class command population `populate_current_class_command_records`
(`0x00466C87`) is differential-verified with six native snapshots. The harness
replaces the class-index reader, indexed action-table byte reader, action-window
notification and record submission, then compares the complete call trace,
returned inserted count and an FNV-1a digest over all sixteen command records.

Coverage includes sixteen valid actions, an empty table, alternating valid and
0xFF entries, selected valid entries, zero and nonzero class indices, the class
mask above 0xFF, and the native high-register garbage passed with a byte-only
index into the table reader. All snapshots match with output SHA-256
`25863173735b289b01382269255cb9098c1856446285e61a31a179391b4ceb7e`.

```powershell
python tools\run_current_class_command_fill_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\RelWithDebInfo\current_class_command_fill_probe.exe `
  --output verification\current-class-command-fill.json
```

The action-growth request dispatcher `apply_action_growth_request`
(`0x004429F9`) is differential-verified with seventeen native snapshots. The
harness replaces the configuration-byte reader, row preparation, three-byte
lane fill, growth selection and selected-action refresh. It compares the
32-bit return value, complete child-call trace, fixed action-record address,
controller preservation and every accepted or rejected branch.

Coverage includes all three lanes, selector high-bit masking, indices `0x00`,
`0x01`, `0x02`, `0x67`, `0x68`, `0xFF` and a wide rejected value, selector
values three and `0x103`, zero and nonzero configuration bytes, action index
`0xFFFF`, and a high action index that must reach the refresh without
truncation. Native execution confirmed that the low selector byte is the child
argument's semantic value while child ABI padding may contain register residue.
All snapshots match with output SHA-256
`061102f85eb1cc4fc79e699419e964be2dd55288074b80409198e0e9852524d1`.

```powershell
python tools\run_action_growth_request_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_growth_request_probe.exe `
  --output verification\action-growth-request.json
```

The startup logo mode selector `select_logo_resource_mode` (`0x0040AF77`) is
differential-verified with seventeen native snapshots. The harness replaces the
holder clear, LOGO.E5 read, block lookup, resource decode, close/destroy pair and
configuration byte access. It compares the low-byte result, the complete
12-byte receiver container and the exact child-call trace.

Coverage includes an unchanged zero mode, a mismatching high dword, all four
reload modes, the non-reloading four boundary, equal `0xFF`, a `0x104` request
whose low byte matches, configuration equal/different/no-update paths, a failed
resource read that must still continue, a zero block pointer that must still be
decoded, request high-byte masking, an old-byte return with high receiver bytes,
and a negative update flag. Native execution confirmed failed reads do not
short-circuit, the null block is still passed to decode, and only AL belongs to
the return contract. All snapshots match with output SHA-256
`42a4b697d234d87069c0f98579a6175316f73ccb7fbff09341e8b4af835fcab7`.

```powershell
python tools\run_logo_resource_mode_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\logo_resource_mode_probe.exe `
  --output verification\logo-resource-mode.json
```

The packed unit-transition event dispatcher
`dispatch_packed_transition_event` (`0x00416129`) is differential-verified with
twelve native snapshots. The harness replaces the packed selector reader and
the fixed-receiver event routine, then compares every selector request, the
return value and the complete event-call arguments.

Coverage includes each low-word `0x8000` rejection point, the selector-`0x46`
`0xFFFF` shortcut after all four reads, normal and zero fields, values that are
not sentinels, `0xFFFF` flag normalization, high-word truncation and the
equality-to-one flag conversion. Native execution exposed a non-obvious ABI
detail: the event-code stack argument replaces only the low byte of the fourth
selector word still in EAX, so a finish word of `0xFFFF` produces `0xFF01`.
All snapshots match with output SHA-256
`58bac0ad690ed22596df9d613a6873c602e8d36d32b5dfdf68a8571b635f1999`.

```powershell
python tools\run_packed_transition_event_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\packed_transition_event_probe.exe `
  --output verification\packed-transition-event.json
```

The byte-string comparison routine `compare_native_strings` (`0x00481330`) is
differential-verified with fifteen native snapshots. The vectors cover empty
and equal strings, first-byte and later-byte differences in both directions,
prefix termination, unsigned values above ASCII, embedded `0xFF`, and aligned
and unaligned source addresses. All snapshots match with output SHA-256
`88b7594df33d696459b19aa4cc3115d280cfd5d1e899679b4837587937814d2c`.

```powershell
python tools\run_native_string_compare_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\native_string_compare_probe.exe `
  --output verification\native-string-compare.json
```

The session hover-release handler `release_session_hover_selection`
(`0x0045E063`) is differential-verified with twelve native snapshots. The
harness replaces capture acquisition/release, region resolution, ordering,
item rendering and status painting, then compares the returned byte, object
hover state, both ordering globals and the complete callback order. Native
execution exposed that the second order-table entry aliases the build-order
global, so a region-one increment changes both values. All snapshots match
with output SHA-256
`22178f7703c237e4cbe97a4c833dd1cb40265152045b81006995265fef39d225`.

```powershell
python tools\run_session_hover_release_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_hover_release_probe.exe `
  --output verification\session-hover-release.json
```

The packed map-region event dispatcher `dispatch_packed_map_region_event`
(`0x00416CBB`) is differential-verified with eight native snapshots. The suite
checks every selector rejection point, configuration gating, low-byte
truncation, `0xFFFF` force normalization, the fixed receiver, four region
globals and the inverted forced-flag predicate. All snapshots match with
output SHA-256
`35c5abae32992a599818450c3d23af95f79a80238d8bc2f571acd1422be9c99e`.

```powershell
python tools\run_packed_map_region_event_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\packed_map_region_event_probe.exe `
  --output verification\packed-map-region-event.json
```

The packed effect-event dispatcher `dispatch_packed_effect_event`
(`0x00415F65`) is differential-verified with fifteen native snapshots. The
suite checks all six ordered selector reads, every low-word `0x8000` rejection,
word truncation, `0xFFFF` flag normalization, the unchanged `0xFFFF` target,
the selector-`0x2B` low-byte direction, the fixed receiver and all six facing
arguments. Native execution corrected the Ghidra interpretation: the
instruction at `0x0041605D` tests an immediate address and is unconditionally
true, so there is no configuration read or early return at that point. All
snapshots match with output SHA-256
`bdda47a8a150da9e9bc21087a55fe9be563f5bbf7a02b7fc71754798ef8d592b`.

```powershell
python tools\run_packed_effect_event_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\packed_effect_event_probe.exe `
  --output verification\packed-effect-event.json
```

The SmallMap window router `route_small_map_window_message`
(`0x004603C1`) is differential-verified with fifteen native snapshots. The
suite checks close and destroy hiding, the conditional command hiding path,
minimap drag movement and capture, right-button drag completion, timer repaint,
and complete default-procedure return-value forwarding. Native execution
corrected two ABI details: both drag entry points are thiscall functions with
two stack arguments and `ret 8`, and mouse movement tests the SmallMap object
marker rather than the global map-drag state. The button-down path alone checks
both the active drag state and the object marker. All snapshots match with
output SHA-256
`bd1c20fa19486d48e324cce87c38277e76c340a3a68440333f4ccc06c787ba32`.

```powershell
python tools\run_small_map_window_procedure_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\small_map_window_procedure_probe.exe `
  --output verification\small-map-window-procedure.json
```

The native command-line tokenizer `tokenize_native_command_line`
(`0x00483160`) is differential-verified with twenty-seven snapshots. The suite
compares argument and character counts, every argv offset or null entry, and
the complete output buffer across empty input, ordinary and quoted arguments,
embedded and doubled quotes, backslash runs, unmatched quotes, whitespace,
tab separators, omitted argv or output buffers, and double-byte characters.
All snapshots match with output SHA-256
`99420d82b84e90ff9cf2c6994aadcc6c22a47fac13fef01cb75ca495a69c4436`.

```powershell
python tools\run_command_line_tokenizer_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\command_line_tokenizer_probe.exe `
  --output verification\command-line-tokenizer.json
```

The packed configuration override `apply_packed_configuration_override`
(`0x00412DD6`) is differential-verified with sixteen native snapshots. The
suite compares all six ordered selector reads, early sentinel returns, high-word
truncation, selector range limits, `0xFFFF` normalization, the identifier scan
from record `0x0F` through `0x72`, the exact configuration base and match index,
and all five record writes. All snapshots match with output SHA-256
`41673fc82c5d85444e940c2d4d991f4a38f333dd65022a8c9c23f1f145b1de75`.

```powershell
python tools\run_packed_configuration_override_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\packed_configuration_override_probe.exe `
  --output verification\packed-configuration-override.json
```

The unit-order position sort `sort_unit_order_by_position` (`0x00425452`) is
differential-verified with nine native snapshots. The suite checks two-unit and
pre-sorted input, reversed Y and X orders, equal-coordinate stability, mixed
ties, the untouched receiver `+0x0C` byte, and the sixteen-unit boundary. It
compares the complete order bytes, auxiliary bytes, and both parallel dword
arrays after every call. All snapshots match with output SHA-256
`13609324f71bad77924a784f06490e104d675ce79ad3062c6ab152d94db5021f`.

```powershell
python tools\run_unit_order_sort_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\unit_order_sort_probe.exe `
  --output verification\unit-order-sort.json
```

The campaign configuration publisher `apply_campaign_configuration`
(`0x004122F1`) is differential-verified with twenty-four native snapshots. The
suite compares the ten-selector read order, all `0x8000` early-return prefixes,
the complete selector-four sentinel, high-word noise, progression values around
`0x32` and their byte-wrapped results, both selector-two value markers, and the
optional-byte sentinels. Native execution corrected two Ghidra ambiguities: only
the complete low words of selectors `0x47` and `0x22` trigger their default
values, and the presence words consume the selector-two value words rather than
the preceding selector-`0x32` results. All snapshots match with output SHA-256
`7a8881f5b26ce79d2f4494e61d973a13bd0aa4eab0a01b441baeb6dfa2b6e13c`.

```powershell
python tools\run_campaign_configuration_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\campaign_configuration_probe.exe `
  --output verification\campaign-configuration.json
```

The selected-action dialog opener `open_selected_action_dialog`
(`0x00465839`) is differential-verified with nine native snapshots. It checks
both signed-negative forms before any constructor call, then verifies the native
0x2048-byte temporary-object lifecycle, full selection value, receiver action
window, receiver parent field, complete action value, the resource-`0x11D`
opening call and destructor order. The vectors include zero and maximum signed
selections, action values on both sides of the resource selector boundary and a
null parent. All snapshots match with output SHA-256
`0dc2a33d49e9d6db1e11513c502c056bed30e250163911ceeff2bda65c703ea1`.

```powershell
python tools\run_selected_action_dialog_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\selected_action_dialog_probe.exe `
  --output verification\selected-action-dialog.json
```

The class-selection record filler `fill_action_class_selection_records`
(`0x00466D5D`) is differential-verified with sixteen native snapshots. The
suite compares the return value, all 4096 output bytes, all 174 availability
calls, source addresses, normalized low-byte filters, predicate reads and
dwords, complete 32-bit notification values, insertion offsets and ignored
insertion results. It covers an entirely unavailable table, every source
available, noncontiguous and single-record availability, both source-table
boundaries, high filter-bit noise, null predicates, zero and maximum predicate
values, `0xFF` overwrite behavior, and wrapping notification arithmetic.
Native execution corrected the transfer logic: when a compacted output index
differs from its source index, the original predicate byte and result dword use
the source index times twelve rather than the compacted output record. All
snapshots match with output SHA-256
`259c18d110c5e33e2936cb9e7dbc5ec5cc804585c026c2fdd81f1ff4703d7f91`.

```powershell
python tools\run_action_dialog_class_selection_fill_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_dialog_class_selection_fill_probe.exe `
  --output verification\action-dialog-class-selection-fill.json
```

The class-action dialog initializer `initialize_class_action_dialog_records`
(`0x00467F2E`) is differential-verified with eight native snapshots. The suite
compares the mode-zero seven-entry order and menu reset, the nonzero-mode
`0x1009` message, all arguments and ignored returns of the general 200-record
fill and current-role clear, all three cumulative class-filter offsets, full
32-bit class insertion results and receiver state, and the final relayout. It
covers zero, one and `0xFF` modes, null and dense receiver fields, wrapping
selection and class results, maximum record results and low 16-bit receiver
noise. Native execution exposed that both count and filter call sites push
partial `AL` writes without clearing EAX; the callees consume only the low
byte, so the C++ path retains that width-sensitive contract. All snapshots
match with output SHA-256
`969cb3efa7530da2e958fbff4d2181e29dce3c05db52efa15b99d49b18c95b57`.

```powershell
python tools\run_class_action_dialog_initialization_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\class_action_dialog_initialization_probe.exe `
  --output verification\class-action-dialog-initialization.json
```

The application event dispatcher `dispatch_application_event`
(`0x00474C59`) is differential-verified with twenty-two native snapshots. The
suite compares all command IDs from `0x65` through `0x6E`, the two unknown-ID
gap paths, the `0x14` no-op, values around and outside the two switch
boundaries, the application close message, all child-call ordering and
arguments, and every return value. It also compares the application instance
and window globals plus the temporary-object identity across construction,
resource opening and destruction for the `0x9C89`, `0x9CD3`, `0x9CD6` and
`0x9CD7` paths. Native execution confirmed that resource-`0x14F` and
resource-`0x14D` helpers retain their no-stack-argument `thiscall` contracts;
the event window is not forwarded to either helper. All snapshots match with
output SHA-256
`aec752d9341f6cfcc907a6f0363e058a6ec578678a3d43e583e6f2e2b8734b44`.

```powershell
python tools\run_application_event_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\application_event_dispatch_probe.exe `
  --output verification\application-event-dispatch.json
```

The formatted three-line option chooser
`choose_formatted_option_from_three_lines` (`0x00411DB9`) is
differential-verified with fifteen native snapshots. The suite compares both
selector calls and sentinels, low-word `0xFFFF` normalization, copied descriptor
identity, empty and one-to-four-line text, prefix construction and three-line
truncation, control bytes, configuration checks in their exact positions, popup
visibility preservation and restoration, application-window activation, the
query relation word and constructed text, low-byte result wrapping, the
receiver-relative store, and the complete 0x2040-byte receiver. Native assembly
corrected the Ghidra signature: the function consumes one stack argument as
`cdecl`, and its caller performs `add esp,4` after return. All snapshots match
with output SHA-256
`34d03108e3d1d8aa7e104dfd4b381fa2661a84a72de84965c697a858ab4ec919`.

```powershell
python tools\run_formatted_option_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\formatted_option_selection_probe.exe `
  --output verification\formatted-option-selection.json
```

The selected-action parameter editor `apply_selected_action_parameter`
(`0x00412006`) is differential-verified with twenty-eight native snapshots. The
suite compares selector order `2`, `0x23`, `0x34`, `4`; all three word
sentinels and the full dword sentinel; early-return traces; mode-three identity
resolution at `0x3FF`, `0x400`, `0x402` and `0x403`; resolved and invalid
identities; index boundaries `0x200`, `0x201` and `0xFFFF`; field boundaries
six and seven; operations zero through three and `0xFFFF`; unsigned subtraction
including zero clamping; selector high-bit noise; record-relative pointers at
the exact `0x48` stride; store, increment and read arguments; selection refresh;
and the complete unchanged 0x2040-byte command receiver. Native execution
showed that several `AL`/`CL`/`DL` pushes retain prior register bits above the
low byte; the receiving parameter helpers consume only that byte, so the
snapshot normalizes those explicitly unused high bits while retaining every
semantic bit. All snapshots match with output SHA-256
`f8bd28be3c02215d86648f70947da7d18fcc20c4430c6718b5794cae136b573b`.

```powershell
python tools\run_action_parameter_edit_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_parameter_edit_probe.exe `
  --output verification\action-parameter-edit.json
```

The action-unit reset command dispatcher
`dispatch_action_unit_reset_command` (`0x0041311C`) is differential-verified
with twenty-one native snapshots. The suite checks selector order `0x2C`, `2`,
four selector-four reads and `3`; every word and dword sentinel; the
non-mode-three status clear with its `0x1000` bias; mode-three single reset
below, inside and above the synthetic identity range; valid and invalid resolved
identities; rectangle resets with high selector noise, zero coordinates and the
`0xFFFF` state fallback; fixed receiver identity; every helper argument and
ignored helper return; both return statuses; and the unchanged 80-byte command.
Native execution confirmed that the coordinate and state push sites leave
unrelated high register bits, while `0x0045A80F` consumes those arguments as
bytes. All snapshots match with output SHA-256
`845e8df9d11ecc17c9a853aabad67b88f9d7e43ca4076c4ec9956245dbee4ea0`.

```powershell
python tools\run_action_unit_reset_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_reset_command_probe.exe `
  --output verification\action-unit-reset-command.json
```

The action-unit placement command dispatcher
`dispatch_action_unit_placement_command` (`0x004132D4`) is
differential-verified with twenty native snapshots. The suite checks selector
order `0x40`, `2`, three selector-four dwords and `0x2B`; every early word and
dword sentinel; the `0xFFFF` mode normalization before configuration and
business calls; both mode-three restore paths; type-two lookup below the
fifteen-record boundary; configuration, nested and packed-record call order;
byte versus word argument truncation; the `0x1000` status identity bias; the
fixed status-record `0x32` result gate; the dialog action write; all three
public return values; and the unchanged 80-byte command. The same pass corrected
the previously underspecified dependency `read_first_packed_word`
(`0x00418C00`): its native EAX result is the index-zero packed 16-bit word and
is consumed by this dispatcher, so the old void translation was incorrect. A
separate address-filtered native snapshot confirms that return-width correction.
All twenty placement snapshots match with output SHA-256
`d832857daf4bcc0de41bb50d7f150a027cf53585facc06f7e3d347acdb0d6d87`;
the focused `0x00418C00` snapshot has output SHA-256
`ae20cf79a7aff7c4894f5726168d632b225fbb4f9271b773f7368b9973147d80`.

```powershell
python tools\run_action_unit_placement_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_placement_command_probe.exe `
  --output verification\action-unit-placement-command.json
```

The action-unit progress command dispatcher
`dispatch_action_unit_progress_command` (`0x00414B62`) is
differential-verified with eighteen native snapshots. The suite checks selector
order `2`, `4`; both sentinels and their early-return traces; the separate
mode-three reads before identity resolution, class lookup and post-growth
publication; synthetic identities `0x400`, `0x402`, invalid resolution and
`0x403`; unit-index values through `0xFE` and missing `0xFF`; full-width class
versus action-X comparison; byte-truncated amounts; the exact growth call before
coordinate publication; X then Y cap ordering; final selection refresh; and the
unchanged 80-byte command. All eighteen snapshots match with output SHA-256
`edbc800ec2770c954964a9d32a3ba9a811b508561bea0fb98c5378bd3f2ca1e4`.

```powershell
python tools\run_action_unit_progress_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_progress_command_probe.exe `
  --output verification\action-unit-progress-command.json
```

The action-unit condition command dispatcher
`dispatch_action_unit_condition_command` (`0x00414D15`) is
differential-verified with twenty-one native snapshots. The suite checks
selector order `2`, `3`; both low-word `0x8000` sentinels; the first and second
mode-three reads; synthetic identities `0x400`, `0x402`, an unresolved `0x403`
and identities that resolve to `0x200` or `0xFFFF`; the `0x1FF` direct-record
boundary and the `0x200` bypass that performs no record access or final
selection refresh; selector-three byte truncation; all three condition copies,
condition-byte forwarding, mixed success/failure clearing, and condition byte
`0xFF`; missing unit `0xFF`, full-width unit indices, and exact
prepare-then-map-refresh ordering for configuration record `0x004B2C50`; and
the unchanged 80-byte command. All twenty-one snapshots match with output
SHA-256
`ba9af15f111df7c5df44a739c557a3d6f7058ed4798f27ce333a5c96381ae376`.

```powershell
python tools\run_action_unit_condition_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_condition_command_probe.exe `
  --output verification\action-unit-condition-command.json
```

The action-unit map-entry command dispatcher
`dispatch_action_unit_map_entry_command` (`0x00414F42`) is
differential-verified with twenty-one native snapshots. The suite checks the
selector order `0x40`, `2`, `4`; both word sentinels and the complete dword
sentinel with high-byte noise; `0xFFFF` mode normalization; the separate
full-width mode-three predicate and its zero, low-byte and high-only results;
mode-zero identity placement through the fixed holder and three stack
arguments; modes one and two; configuration indices zero, fourteen, fifteen
and `0xFFFFFFFF`; the type-one gate; the fixed map-entry base and fixed sound,
camera, map and timing receivers; the exact configuration stride and record
offset; byte-truncated coordinates; the bit-three image mask; and the complete
placement, sound, origin, map refresh, map initialization, deadline and timing
pump order. Native assembly uses partial `AL`/`CL`/`DL` stores before three
byte-consuming camera arguments, leaving unrelated high register bits; the
trace intentionally compares those low argument bytes while retaining every
semantic byte and every other complete argument. All snapshots match with
output SHA-256
`0b2ec2d9b57c6b4c664d6c96435bdce7a2c561f8271de353414cd3b1a117a9da`.

```powershell
python tools\run_action_unit_map_entry_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_map_entry_command_probe.exe `
  --output verification\action-unit-map-entry-command.json
```

The identity-placement path `place_action_unit_identity`
(`0x004570EE`) is differential-verified with fourteen native snapshots. The
suite covers unresolved identities, configuration types zero and two, an
exhaustive 115-entry map miss, first and last matching entries, the bit-three
image mask, byte coordinate wrapping, and ignored stack arguments. It verifies
the fixed unit and map bases, fixture-resident record and return pointers, the
fixed sound, camera, image-container, map and timing receivers, and the direct
and extended call orders. The extended snapshots cover the pre-move camera
center, frame retention, map position, two-byte coordinate copy, independent
64-bit tile origin and 16-bit camera-relative tile, unit-image selection, sound
`0x2A`, all twelve four-pixel slices from four through forty-eight, the extra
first-frame release, each one-tick wait, and the final map initialization and
four-tick wait. The `0x900` image buffer is reset per vector and hashed after
execution, so copy order, slice widths, destinations and final image contents
are part of every snapshot. The two stack pushes before the no-argument image
selector are cleanup debris consumed by the following call; the differential
does not misrepresent them as selector parameters. All fourteen snapshots match
with output SHA-256
`d9f7f1d6ca113837ee8522d91e32a8b9b7ddb63b631528198579e362d0e20e0f`.

```powershell
python tools\run_action_unit_identity_placement_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_identity_placement_probe.exe `
  --output verification\action-unit-identity-placement.json
```

The application-runtime entry `run_game_application` (`0x004755B4`) is
differential-verified with six native snapshots. The suite covers stable zero
returns after failed main-window creation, high-bit instance and show-command
values, nonzero creation results including `0x80000001`, and two pairs of
unused third/fourth stack arguments. It checks the original `ret 0x10` ABI and
the exact success order: fixed `0x00474BA7` exit-handler registration through
`0x0047EABA`, startup scene through `0x0042B941`, then cursor cleanup through
`0x00425FA8` with fixed thiscall receiver `0x00497FB0`. Disassembly shows that
the success path reloads the never-initialized local at `EBP-0x14`; only the
failure EAX is stable. The worker therefore canonicalizes the successful return
while comparing every defined argument and side effect. All six snapshots match
with output SHA-256
`2efd1f1e4655da9ea9211be8f186b187563a853ee108933bc2be34cb62f555a5`.

```powershell
python tools\run_application_runtime_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\application_runtime_probe.exe `
  --output verification\application-runtime.json
```

The application-window constructor `create_main_window` (`0x00475264`) is
differential-verified with fourteen native snapshots. The worker invokes the
shipped `__stdcall` entry directly and replaces every external Win32 import and
internal dependency boundary. It compares the existing-window restoration
path, main/popup activation order, already-running error, screen DC release,
eight-bit colour gate, optional class registration, exact `WNDCLASSA` fields,
work-area rejection, 16-pixel rounding, minimum dimensions, `CreateWindowExA`
arguments, raw and gridded work-area use, surface registration and selection,
maximum-height clamping, cursor and resource failures, session-result polarity,
the `500`-millisecond timer `999`, both fixed globals, and all return values.

The fixture controls the registration argument independently from whether a
window is found, so both the registration and bypass branches are exercised.
Success and failure vectors cover null and valid device contexts, low and valid
bit depth, different popup handles, small and normal work areas, both maximum
size limits, and every downstream failure point. All fourteen snapshots match
with output SHA-256
`81a131e96044bedcece46e9c947492a42c5c5778835d7e54cbd67e1612ede90b`.

```powershell
python tools\run_main_window_creation_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\main_window_creation_probe.exe `
  --output verification\main-window-creation.json
```

The child-window resource initializer `initialize_window_resources`
(`0x0045F8CE`) is differential-verified with forty-one native snapshots. The
worker invokes the shipped `__cdecl` entry directly, replaces all seventeen
class-registration entries, and hooks `CreateWindowExA`, `ClientToScreen`, the
renderer-surface registration and draw-surface selection. WINMM and KOEICDA
imports remain muted while the original executable is running. Three success
vectors cover positive, negative and high-bit offsets together with `INT_MIN`
and maximum-height geometry; seventeen vectors fail each class registration in
turn and twenty-one vectors fail each child creation in turn.

Each snapshot compares the exact registration order, failure short circuit,
all twenty-one class names, the fixed GB2312 SmallMap title bytes, the unique
SmallMap style, every parent/menu/instance/parameter and wrapped coordinate,
each fixed surface width and height, each retained global handle, and the
presence or absence of the final surface-zero selection. All forty-one
snapshots match with output SHA-256
`e8f176f33417be7256f098e3ea48d5154237f0e404d893b541e4142249436596`.

```powershell
python tools\run_window_resource_setup_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\window_resource_setup_probe.exe `
  --output verification\window-resource-setup.json
```

The narrow-character lowercase mapping `lowercase_narrow_character`
(`0x00482CE0`) is differential-verified with twenty native snapshots. The
worker invokes the shipped `__cdecl` entry and replaces the locale flag lookup,
higher-version character classifier, and case mapper with controlled native
fixtures. Coverage includes the signed C-locale ASCII range, punctuation,
high-bit and full-dword inputs, table and classifier alpha gates, zero and
multi-byte map results, the `0x8000` lead-byte flag, one- and two-byte inputs,
and signed code-page-version comparison. Every snapshot checks the exact return
dword and every dependency call, including mapper flags, byte buffer, lengths,
capacity, code page, and conversion flags. The mapping is also connected to the
verified case-insensitive comparison path, whose five affected snapshots still
match after integration. All twenty mapping snapshots match with output
SHA-256
`7deafe953a93a2d7f6320054b47db3beaa8f92d7c75b751b3ba3f9e0f6565dc6`.

```powershell
python tools\run_character_case_mapping_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\character_case_mapping_probe.exe `
  --output verification\character-case-mapping.json
```

The ANSI character-flag lookup `lookup_ansi_character_flags` (`0x004848F0`)
is differential-verified with twenty native snapshots. The worker calls the
shipped function directly and replaces its native character-type dependency.
Coverage includes the complete byte-table path, the wrapped unsigned range
test, single-byte high-byte inputs, two-byte lead characters, zero and nonzero
high dword bytes, the `0x8000` lead flag in isolation and combined with the low
table byte, character-type failure, and selected or dropped mask bits.

Every snapshot compares the exact return dword and the complete dependency
call: character-type selector one, the emitted one- or two-byte input, its
length, output pointer, code page zero, null locale, and conversion flag one.
The mapping is connected to the verified narrow lowercase path, whose twenty
snapshots and five case-insensitive comparison snapshots still match after
integration. All twenty ANSI character-flag snapshots match with output
SHA-256
`d631a652f0f5bbcd4476e1133c88ede2cd14dc74653d1139c3a53c637c4c2819`.

```powershell
python tools\run_ansi_character_flags_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\ansi_character_flags_probe.exe `
  --output verification\ansi-character-flags.json
```

The ANSI character-type mapper `map_ansi_character_type` (`0x00484990`) is
differential-verified with twenty native snapshots. The worker replaces the
wide and ANSI classifier entries, the multibyte conversion entry, the native
buffer allocator, and its release routine while keeping the shipped routine in
control. Coverage includes first-call wide and ANSI mode probing, both probes
failing, cached ANSI and wide modes, unknown cached modes, explicit and default
locales and code pages, zero-length input, both conversion calls, allocation
failure, final classifier failure, negative classifier results, and conversion
flags with high bits set.

Every snapshot compares the exact return value, output word, wide and ANSI
classifier arguments, input encodings, conversion code page and flags, capacity
and returned lengths, allocation size and count, wide text, and every release
with a null or allocated buffer. The recovered dependency now replaces the
earlier approximate default behind the verified ANSI flag lookup. All twenty
character-type snapshots match with output SHA-256
`8265383551330e2384b6a965ccc16c67bdfbfbd63982d89d9d1871fcda851a6c`.

```powershell
python tools\run_ansi_character_type_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\ansi_character_type_probe.exe `
  --output verification\ansi-character-type.json
```

The cached ANSI string-case mapper `map_ansi_string_case` (`0x00484690`) is
differential-verified with twenty-eight native snapshots. The worker invokes
the shipped `__cdecl` entry directly, replaces both case-mapping APIs, both
multibyte conversion APIs, the native buffer allocator, and its release
routine, while muting every WINMM and KOEICDA import. Coverage includes first
call wide and ANSI mode probing, both probes failing, cached ANSI and wide
modes, unknown cached modes, explicit and default code pages, both conversion
flag modes, first-NUL length bounding, zero-length input, all allocation and
conversion failures, direct-map query and capacity branches, the mapped wide
buffer path, zero and negative conversion results, and every release with an
allocated or null buffer.

Every snapshot compares the exact return dword, output bytes, API order,
locale, flags, code page, input bytes, input and output capacities, query
versus destination pointers, allocation sizes, wide text, conversion text,
and both release calls. The recovered function now backs the verified narrow
lowercase path and the verified text-conversion table rebuild. Their twenty
lowercase snapshots, five case-insensitive comparison snapshots, and two
table-rebuild snapshots still match. All twenty-eight direct mapper snapshots
match with output SHA-256
`eb1923069dce1fee3136072c4087fcc8aaf319736bf0097e538c8648c17007d3`.

```powershell
python tools\run_ansi_string_case_mapping_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\ansi_string_case_mapping_probe.exe `
  --output verification\ansi-string-case-mapping.json
```

The zeroed element allocator `allocate_zeroed_block` (`0x00484E30`) is
differential-verified in the startup-heap suite. The worker calls the shipped
allocator directly after the original private heap is initialized and exercises
eighteen allocation products: zero and unit products, every small-block class
through the `0x1E0` boundary, HeapAlloc products above it, a 10,000-byte
external block, zero and nonzero 32-bit multiplication wrap, and four products
at or above `0xFFFFFFE1`. It also drives the native retry callback with a
successful retry followed by failure and with immediate failure, proving the
repeat order for oversized products.

Each snapshot compares null versus allocated, page versus external placement,
the page-relative payload offset, the reported block size, an FNV-1a hash over
the complete aligned destination, the retry count, reclamation count, and the
subsequent heap snapshot. Small blocks are explicitly cleared, external blocks
use `HEAP_ZERO_MEMORY`, and oversized products reach no allocator before the
global retry gate. All snapshots match with output SHA-256
`f7f49379ab529254a0c07db2f58ac35bc93f02dbb5e560404463085de042b867`.
The recovered default now backs the verified ANSI character-type allocation
and release boundaries instead of the earlier C runtime approximation.

The CRT signal dispatcher `dispatch_signal_handler` (`0x00484C60`) is
differential-verified with twelve native snapshots. The worker calls the
shipped function directly, seeds both the fixed handler slots and the complete
ten-record secondary-key lookup table, and mutes every WINMM and KOEICDA
import. Coverage includes out-of-range signals, the ignored-handler value one,
fixed handlers for signals 2, 15, 21 and 22, registered handlers for signals 4,
8 and 11, signal-8 context installation, active-signal suspension and
restoration, and both the full and single-record SIGFPE clear ranges.

Every snapshot compares the exact return dword, ordered handler arguments, all
four fixed handler slots, the complete three-dword record table, the active
signal, signal context, range cursor and count, and the registered lookup
count. The native run also resolves the jump-table boundary that the Ghidra
pseudocode obscured: signal 22 is a valid fixed-handler case, while signal 11
uses the registered callback table. All twelve snapshots match with output
SHA-256
`2f7731c7a6d8036bb75d807b88e05b4550af51ffe5866dd22286b673a4ce120e`.

```powershell
python tools\run_signal_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\signal_dispatch_probe.exe `
  --output verification\signal-dispatch.json
```

The CRT process-exit dispatcher `exit_process_dispatch` (`0x00481670`) is
differential-verified with nine native snapshots. The worker calls the shipped
function directly, replaces the Kernel32 termination and exit imports with
recording callbacks, seeds the fixed callback ranges and dynamic callback
storage, and mutes every WINMM and KOEICDA import. Coverage includes the
initialized termination path, the ignored termination path, shutdown mode
truncation, second-argument gating, reverse dynamic invocation, null callbacks,
empty ranges, nonzero range starts, a null dynamic storage base, both fixed
ranges, the final exit flag and the complete exit code.

The assembly corrected two boundary details in the drafted C++ model. The
nonzero test belongs to storage base `0x004BD890`, not current end
`0x004BD88C`. After every non-null dynamic callback, the native loop reloads
that base from the global before decrementing the cursor and repeating the
unsigned comparison. Every snapshot compares ordered side effects, exit codes,
shutdown flags, all dynamic and fixed callbacks, and all post-call state. All
nine snapshots match with output SHA-256
`8a8173c98175db864bcb7a05ef606a1bee018ee8d4826064da2f57542952a255`.

```powershell
python tools\run_exit_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\exit_dispatch_probe.exe `
  --output verification\exit-dispatch.json
```

The map-configuration command `configure_map_from_selector_stream`
(`0x00413010`) is differential-verified with ten native snapshots. The worker
calls the shipped function directly, replaces all four helper edges with
ordered recording callbacks, verifies the fixed receiver, and mutes every
WINMM and KOEICDA import. Coverage includes all five selector reads, the exact
short-circuit point for each word and dword sentinel, sentinel-adjacent values,
high-bit noise, low-word and low-byte truncation, complete-dword versus low-word
comparison, both configuration branches, ignored helper results, and the
ordered creation or identity-placement side effects.

All ten snapshots match with output SHA-256
`171d01d5a45c4de77b543a5254c05950d50646dd4583d7d07cf0c4564765cd03`.

```powershell
python tools\run_map_configuration_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_configuration_command_probe.exe `
  --output verification\map-configuration-command.json
```

The action-text command dispatcher `dispatch_action_text_commands`
(`0x00413661`) is differential-verified with fourteen native snapshots. The
worker calls the shipped function directly, replaces its selector, mode,
identity, parser, unit-record, action-name, text-copy, narration and restored-
action edges with ordered callbacks, verifies the fixed receiver, and mutes
every WINMM and KOEICDA import. Coverage includes the source sentinel,
untagged and multiple line-marker segments, anchored identity commands, one-
and two-digit tags, parsed-byte record addressing, class rejection, action-name
success and failure, non-mode-three branches, control bytes and two-byte text.

Every snapshot compares the exact return dword, selector kind, ordered mode and
tag branches, copied tag and display bytes, low-word identity stores, record
labels and class results, fixed receiver, narration flags and every helper
argument. All fourteen snapshots match with output SHA-256
`5b9eca87341fafcb5b5ea53ed8691ce10a836f7c24fb1fe8523076dce9d6d7a1`.

```powershell
python tools\run_action_text_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_text_command_probe.exe `
  --output verification\action-text-command.json
```

The action-unit commit command `dispatch_action_unit_commit_command`
(`0x004146D4`) is differential-verified with seventeen native snapshots. The
worker calls the shipped function directly, replaces its selector, mode,
single-unit commit and rectangular commit edges with ordered callbacks,
verifies the fixed receiver, and mutes every WINMM and KOEICDA import.
Coverage includes all eleven selector values in order, every word and dword
sentinel, sentinel-adjacent values, high selector noise, `0xFFFF` normalization,
non-mode-three return, both commit forms, the ignored single-commit return and
all payload bytes.

The assembly-established rectangle order is X start, Y start, X end and Y end
from the first four selector-four dwords. Partial-register byte pushes contain
non-contractual high register bits, so both snapshots compare the low byte that
the commit helper consumes while retaining every meaningful argument. All
seventeen snapshots match with output SHA-256
`c23d3c6cd98da3ebf20420c2f295495444f6ce8569e1027558394406cb330a21`.

```powershell
python tools\run_action_unit_commit_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_unit_commit_command_probe.exe `
  --output verification\action-unit-commit-command.json
```

The action-region reset command `dispatch_action_region_reset_command`
(`0x0041557B`) is differential-verified with thirty-one native snapshots. The
worker calls the shipped function directly, replaces its selector, mode,
identity-validation, single-unit reset and rectangular-reset edges with ordered
recording callbacks, verifies the fixed `0x004B5DF0` receiver, and mutes every
WINMM and KOEICDA import. Coverage includes all seven selector reads in native
order, each short-circuiting word and dword sentinel, sentinel-adjacent values,
high selector noise, `0xFFFF` side normalization, the separate configuration
predicate, both synthetic identity boundaries, low-word truncation of a resolved
identity, byte-coordinate truncation, the state `0xFFFF` to six fallback, and
both reset forms.

Every snapshot compares the exact return dword, the unchanged command buffer,
selector receiver kind, configuration and identity branches, and every ordered
reset call argument that native code consumes. Both helper return values are
ignored by the shipped routine and are verified as such. All thirty-one
snapshots match with output SHA-256
`68568d17d2aa64f930c00861e12e6eb9558078629db5ecce61e3e938bbc4ea30`.

```powershell
python tools\run_action_region_reset_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_region_reset_command_probe.exe `
  --output verification\action-region-reset-command.json
```

The unit action-record initializer `initialize_unit_action_record`
(`0x0044274C`) is differential-verified with thirty-one native snapshots. The
worker calls the shipped four-stack-argument thiscall directly, replaces all
fourteen dependency edges with ordered recording callbacks, and mutes every
WINMM and KOEICDA import. Coverage includes every packed mode and priority
branch, all relevant coordinate-placement bits, high flag noise, byte
truncation, normal odd and wrapped table indices, complete score dwords, the
fixed initialization bytes, Boolean results that differ outside the consumed
low byte, both configuration branches, and order-byte saturation at zero, the
near-limit boundary and `0xFF`.

Every snapshot compares the complete pre-patterned `0x80`-byte record and the
exact helper order, receiver kinds, mode, priority, position flags, table
pointer, injected scores and ordering arguments. The position helper return is
never consulted by the shipped routine and is verified as such. All thirty-one
snapshots match with output SHA-256
`139fbf7ed5cefa5e05fac171c8448aff272b8262f8118848a1c6824de918dafb`.

```powershell
python tools\run_unit_action_record_initialization_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_action_record_initialization_probe.exe `
  --output verification\unit-action-record-initialization.json
```

The unit action-growth update `update_unit_action_growth` (`0x00442890`) is
differential-verified with twenty-seven native snapshots. The worker calls the
shipped two-stack-argument thiscall directly, replaces its class-row, global
mode, byte-store, growth calculation and signed increment edges with ordered
recording callbacks, and mutes every WINMM and KOEICDA import. Coverage
includes the unsigned `0xAD`/`0xAE` mode-override boundary, every configured
mode case, both class-row limits, all growth-count thresholds, high input noise,
low-byte truncation, signed and sentinel growth results, and wrapped action
indices.

Every snapshot compares the complete pre-patterned unit record and the exact
helper order, fixed receivers, class-row store decision, all seven growth
lanes, and every complete signed amount passed to the increment helper. All
twenty-seven snapshots match with output SHA-256
`3245bf937f3c0acf83a4b9c100225450a5eac2123387dea0b0fbfd42d1c2135c`.

```powershell
python tools\run_unit_action_growth_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_action_growth_probe.exe `
  --output verification\unit-action-growth.json
```

The unit position-marker pair `refresh_unit_position_marker` (`0x00442ABB`) and
`clear_unit_position_marker` (`0x00442AE4`) is differential-verified with twelve
native snapshots. The worker calls both shipped no-stack-argument thiscall
functions directly, replaces the cdecl occupancy writer and thiscall action-map
refresh edges with ordered recording callbacks, and mutes every WINMM and
KOEICDA import. Coverage includes unit indices zero and `0x72`, first-absent
`0x73`, the `0xFF` sentinel, high unit-index noise, normal and high-bit
coordinates, and both normal and wrapped coordinate values.

Every snapshot compares the complete pre-patterned `0x80`-byte record, the
coordinate pointer and its two bytes, the native byte-truncated unit index, the
original record receiver for action-map refresh, and the exact side-effect
sequence. Refresh must issue occupancy-write followed by action-map refresh;
clear must issue only the occupancy write with `0xFF`. All twelve snapshots
match with output SHA-256
`78ebdfe8afdfe1bebbc791683e9b3fc04b306d261bad36916513bb63c5ddbea1`.

```powershell
python tools\run_unit_position_marker_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_position_marker_probe.exe `
  --output verification\unit-position-marker.json
```

The battle-phase cycle `execute_battle_phase_cycle` (`0x0044ED93`) is
differential-verified with eleven native snapshots. The worker calls the shipped
one-stack-argument thiscall function directly, replaces all ten transition,
selection, status and round-body edges with ordered recording callbacks, and
mutes every WINMM and KOEICDA import. Coverage includes zero and nonzero phase
arguments, the full 32-bit argument test, stage byte `0xFF` producing argument
256, terminated and active states, and both friendly and enemy paths.

Every snapshot compares the complete pre-patterned `0x524`-byte battle state,
the two status dword stores and the exact call sequence. For a zero phase
argument the worker verifies the `0x10` byte store, scene polling, early return,
35 action-availability calls followed by 35 matching advance calls, the prepare
call and 35 finalization calls. Both paths verify status UI on/off around the
round body and conditional completion. All eleven snapshots match with output
SHA-256
`1ca090539c940f06560375e82f7f2090f068ab16f897b32a29c90e6949b417e9`.

```powershell
python tools\run_battle_phase_cycle_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\battle_phase_cycle_probe.exe `
  --output verification\battle-phase-cycle.json
```

The session-dialog window dispatcher `dispatch_session_dialog_message`
(`0x0045F427`) is differential-verified with fourteen native snapshots. The
worker calls the shipped stdcall window procedure directly, replaces the
imported DefWindowProcA, common default procedure and five dialog edges with
ordered recording callbacks, and mutes every WINMM and KOEICDA import.
Coverage includes WM_COMMAND passthrough, absent and present dialogs, packed
mouse-coordinate extraction, all three handled mouse messages, the 0xFF selected
index boundary, the deliberately repeated selected-index read, and messages
outside the handled range.

Every snapshot compares the complete pre-patterned `0x120`-byte dialog object,
the exact callback receiver and argument order, and the complete 32-bit return
value. All fourteen snapshots match with output SHA-256
`461d3240980f36205d87b0f7a3eae7938ac59f18596930e0fcf370e4ac83285e`.

```powershell
python tools\run_session_dialog_message_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_dialog_message_probe.exe `
  --output verification\session-dialog-message.json
```

The session-dialog selection pair `apply_session_dialog_selection`
(`0x0045CAE9`) and `toggle_session_dialog_selection` (`0x0045D85D`) is
native-differential verified with twenty snapshots. The worker executes both
shipped methods directly, mutes every WINMM and KOEICDA import, replaces the
drawing, sound, indexed-selection, hit-test, cursor, rectangle and dialog-control
edges with ordered recording callbacks, and handles the toggle method's
internal call back into the apply method without recursion.

Coverage includes replacing, retaining and clearing the current item; the 0xFF
sentinel and high-bit argument truncation; out-of-range action records; add,
full-list, remove-first, remove-last and missing-entry toggle paths; the early
return after a missing array entry; native inside/outside cursor branches; the
two-thirds confirmation gate; and control-one enablement. Every snapshot
compares the selected byte, selected count, sixteen-byte selection array and
complete callback order. Native execution corrected two C++ assumptions: the
shipped apply routine moves the record text before applying its five text-state
settings, and the toggle routine calls hit-test `0x0045C57A` inside the dialog
rectangle while calling `0x0045C614` outside it. All twenty snapshots match with
output SHA-256
`f924275bd6154431acbf858cc748cd41dbf943c7cf152d05e6f9888e336372e1`.

```powershell
python tools\run_session_dialog_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_dialog_selection_probe.exe `
  --output verification\session-dialog-selection.json
```

The ButaiSlct input window procedure `dispatch_session_input_message`
(`0x0045F201`) is native-differential verified with sixteen snapshots. The
worker calls the shipped stdcall procedure directly, replaces its command and
default procedures, capture query, hover entry/tracking/release, hit test,
selection apply/toggle, preparation, repeated index reads, right-button
finalization and fixed session global with ordered recording edges.

Coverage includes the immediate WM_COMMAND return, absent and present sessions,
capture-owned and unowned mouse movement, left-button down, capture-owned and
ordinary left-button up, the absent-index early branch, the deliberately
repeated selected-index read, right-button finalization, unconditional capture
change release with point -1,-1, other messages and a maximum-width message.
Every snapshot compares the complete pre-patterned `0x120`-byte session object,
the exact callback receiver and arguments, and the complete 32-bit return value.
All sixteen snapshots match with output SHA-256
`9e5cc85c0819c4e7ff992a7411fd0f9f5c1a664136ab5240fde11cfc51444385`.

```powershell
python tools\run_session_input_message_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_input_message_probe.exe `
  --output verification\session-input-message.json
```

The campaign-transition action restore `0x00459487` passes eight native
snapshots. The vectors cover a missing unit, type-three direct placement, both
out-of-bounds axes, empty and zero targets, occupied-cell nearest placement,
and an out-of-range saved status. Each snapshot compares the complete helper
call sequence, return value and eleven affected unit bytes against the C++
probe. Output SHA-256 is
`63acf1c97709bace950f71ad7056eadf4af528b1262b37bee5fb3a708140c3ec`.

```powershell
python tools\run_campaign_transition_action_restore_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\campaign_transition_action_restore_probe.exe `
  --output verification\campaign-transition-action-restore.json
```

The special-action selection flow `run_special_action_selection`
(`0x0043DADA`) passes seven native snapshots. The worker calls the shipped
routine directly, replaces its twelve dependent routines with ordered recording
callbacks, verifies fixed map/table/container receivers, and mutes every WINMM
and KOEICDA import. Coverage includes the first range miss, an immediately
available target, a missing period marker, both second-click outcomes, a
32-bit action-index wrap, and the maximum byte selection. Every snapshot
compares the full helper order, byte-truncated arguments, fixed record offsets,
final branch byte and mask update. Output SHA-256 is
`108ce5b2981edc8985033a7c673072116c86505341c2b2bac20b04349a09d63b`.

```powershell
python tools\run_special_action_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\special_action_selection_probe.exe `
  --output verification\special-action-selection.json
```

The special-terrain assembler `assemble_special_terrain_records`
(`0x00456DE6`) passes seven native snapshots. The worker executes the shipped
250-record loop, replaces its coordinate, buffer, loader and copy dependencies,
and verifies the GATE.E5 loader sequence and exact map/container receivers.
Coverage includes an empty map, markers below four, edge and interior nine-cell
gate expansions, byte-coordinate 0xFF, asset 0xFE, and repeated writes to one
cell. Every snapshot compares coordinate count, record order, nine-slot copy
destinations, loader order, and FNV-1a digests of both resulting map buffers.
Output SHA-256 is
`7887498df46a71d2216caf78fc00f391e79800806f584216e42caae06682b7f2`.

```powershell
python tools\run_special_terrain_assembly_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\special_terrain_assembly_probe.exe `
  --output verification\special-terrain-assembly.json
```

The status-marker command suite verifies `0x00456140` and `0x004567C1` across
33 native snapshots. It covers low-layer placement and removal, flags, GATE.E5
nine-cell decoding, adjacent `0x11` marker timing, coordinate wrapping,
record replacement, all 250 records including the final slot, misses, repeated
records, and the exact clear/open/decode/close/copy/refresh/wait/destroy order.
The native trace corrected two translation errors: ownership is closed at
`0x004192C5` before the tile copy, while the decompressor is destroyed only
after the refresh and optional wait; and the copy wrapper's first argument is
the source, not the destination. The resulting report also includes eight
end-to-end terrain-edit command snapshots. Those snapshots start at
`0x004166EB`, use its real packed selector decoder and real marker commands,
compare all map layers, records, effect tiles and ordered side effects, and
verify that all 32 command bytes are consumed. Output SHA-256 is
`fc7520c38dda1361af756bab57b04441308e50365775b0ee6b8b04661f7a90d4`.

```powershell
python tools\run_status_marker_commands_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_marker_command_probe.exe `
  --output verification\status-marker-commands.json
```

The battle-phase state machine `run_battle_phase_state_machine`
(`0x0044EEC5`) passes ten native snapshots. The worker executes the shipped
one-stack-argument thiscall routine, replaces every weather, phase, cleanup,
title, action-menu and action-record edge with ordered recording callbacks,
and mutes every WINMM and KOEICDA import. Coverage includes immediate processor
entry, both limit branches, configured and zero-valued record scans,
multi-iteration weather updates, phase-five cleanup on the first and later
phase calls, and nonterminal phase results flowing into the tail processor.

Every snapshot compares the returned byte, state bytes zero through three, the
cleared dword at `+0x14`, the round-trigger byte, all 35 record reads, the reset
order and the complete callback trace. The shipped code preserves the trigger
byte on the limit branch and clears it only inside the iterative branch; the C++
implementation follows that behavior. Output SHA-256 is
`b262924e77718a224dd784896887bad6d4b88d62067766345f464eff527190bc`.

```powershell
python tools\run_battle_phase_state_machine_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_phase_state_machine_probe.exe `
  --output verification\battle-phase-state-machine.json
```

The available-unit selector `rotate_available_unit_selection`
(`0x0044E706`) passes ten native snapshots. The worker executes the shipped
no-argument function and replaces all record predicates, the round trigger,
title action, map refresh and unit focus with ordered recording callbacks.
Coverage includes no candidates, first and last records, every short-circuit
filter, a non-zero starting trigger, byte wrap and a 35-record traversal.
Every snapshot compares the result, selected candidate, trigger byte and the
complete ordered callback trace. Native execution corrected the no-candidate
path to supply title action mode zero without an extra pointer argument. Output
SHA-256 is
`f33c9aa7df8fabc44914794e98381c8c2946698c68126c8e8ea88848a4dee4ed`.

```powershell
python tools\run_battle_unit_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_unit_selection_probe.exe `
  --output verification\battle-unit-selection.json
```

The side damage settlement `apply_side_unit_damage_records`
(`0x0044DF61`) passes ten native snapshots. Coverage includes both friendly and
enemy scan boundaries, empty and gapped record ranges, the score-to-damage
floor, repeated health reads at the cap boundary, and zero-health 32-bit
wraparound. Every snapshot compares the complete ordered predicate, identity,
score, health, coordinate, map-origin, card, cap and selection trace. Native
execution also confirms that the byte-valued map coordinates discard stale high
bits in their argument registers. Output SHA-256 is
`f3f0d54a3519665d5452c6e96938fb393e53b2f0c8985b6c67dc14997d97c261`.

```powershell
python tools\run_side_unit_damage_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\side_unit_damage_probe.exe `
  --output verification\side-unit-damage.json
```

The display-format initializer `initialize_display_format_state`
(`0x00480638`) passes eight native snapshots. The worker executes the shipped
no-argument routine, replaces surface initialization, selected-dimension
resolution, pair initialization and surface-mode selection with ordered
recording callbacks, and snapshots all thirteen fixed state addresses.
Coverage includes standard and compact geometry, a non-zero pair value, maximum
pair and dimension values, all-zero geometry, and width-only and height-only
variants. Every snapshot compares the complete helper order and final state.
Output SHA-256 is
`001dd1514559b31769043a6588bad966750d40190d4a9efe8e8a66aa764f635c`.

```powershell
python tools\run_display_format_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\display_format_state_probe.exe `
  --output verification\display-format-state.json
```

The display-capability initializer `initialize_display_capabilities`
(`0x0048044D`) passes ten native snapshots. The worker invokes the shipped
routine while redirecting each of its nine dependent call sites to ordered
recording callbacks and mutes every WINMM and KOEICDA import. Coverage includes
both surface-rebuild outcomes, all four support probes, exact and partial
primary-mask returns, no zero format candidate, late and duplicate zero
candidates, non-zero source selectors, 32-bit-to-byte format truncation, both
callback registrations and all fixed output dwords. The format-result byte read
when selector zero is used is seeded to a fixed pre-state in both traces.
Output SHA-256 is
`1c4aba208f7a1636c0dd714ecca50fcdb0272f6bbc1777f9cedf7b0076e47e35`.

```powershell
python tools\run_display_capability_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\display_capability_state_probe.exe `
  --output verification\display-capability-state.json
```

The character-glyph renderer `draw_character_glyph` (`0x004806E4`) passes
102 native snapshots. The worker mutes all WINMM and KOEICDA imports,
executes the original thiscall entry through an ABI-preserving stub, and
redirects glyph dispatch, secondary-surface configuration and guarded drawing
to ordered recording callbacks. Coverage includes every printable ASCII row,
the 0x80 and 0xFE lead-byte boundaries, both paired-byte stretch modes, signed
coordinates, unsupported low bytes, an 0xFF high byte and the original
full-width glyph buffer. Every rendered byte, surface argument, width and event
order matches. Output SHA-256 is
`d1c4b0dfa6661c7472e6a13472c62a01fbb7f380cc06879b822fc3c1478293e0`.

```powershell
python tools\run_draw_character_glyph_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\draw_character_glyph_probe.exe `
  --output verification\draw-character-glyph.json
```

The scene status-selection update `refresh_scene_status_selection`
(`0x004299BD`) passes nine native snapshots. The worker executes the shipped
no-argument routine, replaces all thirteen dependent entries with ordered
recording callbacks, seeds every fixed status/selection word, and mutes all
WINMM and KOEICDA imports. Coverage includes zero and high-only query results,
unchanged and changed scene status, resource results whose low word is not one
and exactly one, consumed and clear triggers, an index exactly at 0x80, a
zero-extended 0xFFFF index, a normal selected record and the 0xFFFF sentinel
that substitutes record zero. Every snapshot compares the complete ordered
trace together with the final status, predecessor, trigger, index, selected
record and restored pair word. Native execution also confirms that the
pair-classification routine's low return word is observable by this caller even
though the routine was previously declared void. Output SHA-256 is
`3e779e9fb06f67e9678a860e6db5b801800ee22c5879864e1d547ec8af0f65e2`.

```powershell
python tools\run_scene_status_selection_update_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_status_selection_update_probe.exe `
  --output verification\scene-status-selection-update.json
```

The cursor status selection `refresh_status_record_under_cursor`
(`0x00429D71`) passes fourteen native snapshots. The quiet worker executes the
shipped no-argument routine, redirects all external selection helpers to
ordered callbacks, seeds the fixed count and inverse pointer table, records the
three final globals and leaves WINMM/KOEICDA muted. Coverage includes both
immediate exits, reverse scan order, class `0x3000`, the paired coordinate
sentinel, a single-sentinel coordinate, signed negative coordinates with
word-wrapped edges, inclusive right/bottom bounds, misses immediately outside
each maximum, lookup failure and source/cursor publication. Output SHA-256 is
`ebc4e5855597532dd1f51951eb4d73c2ec93252a3940c14e82da88407456d7ae`.

```powershell
python tools\run_status_record_cursor_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_record_cursor_selection_probe.exe `
  --output verification\status-record-cursor-selection.json
```

The active-owner MessageBox wrapper `show_owner_relative_message_box`
(`0x00484AD0`) passes ten native snapshots, with the function invoked twice per
vector. The worker patches only LoadLibraryA and GetProcAddress in the import
table, redirects the resolved MessageBoxA/GetActiveWindow/GetLastActivePopup
addresses to recording callbacks, seeds the three native cache globals and
mutes WINMM/KOEICDA. Coverage includes successful lazy resolution and reuse,
failed library and MessageBoxA resolution, missing active or popup procedures,
zero active/popup handles, preloaded caches, high handles and a negative signed
MessageBox result. Output SHA-256 is
`e614c965aeeef03d1000a01e0ee49561f28ccba790df3e9e35e0c669f1e44f68`.

```powershell
python tools\run_owner_message_box_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\owner_message_box_probe.exe `
  --output verification\owner-message-box.json
```

The candidate action command `dispatch_action_candidate_choice_command`
(`0x0041591C`) passes 21 native snapshots. The worker calls the shipped
command at its native entry, redirects the selector reader, mode query,
configuration byte, nested-value resolver and final candidate commit to
ordered recording callbacks, and mutes WINMM/KOEICDA. Coverage includes every
early sentinel, mode and payload `0xFFFF` normalization, the mode-three gate,
configuration type-three lookup, the index-fifteen boundary, mode-zero
identity fallback, nested sentinel handling, unsupported modes and byte
truncation of all commit fields. Output SHA-256 is
`c05f0f8ef343c3b5254665365c734441d6a95065c8eeabbab359fb7196c5ebdb`.

```powershell
python tools\run_action_candidate_choice_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_choice_command_probe.exe `
  --output verification\action-candidate-choice-command.json
```

The terrain-edit action command `dispatch_action_terrain_edit_command`
(`0x004166EB`) passes 16 native snapshots. The quiet worker executes the
shipped command, redirects the selector reader and both thiscall terrain
operations to ordered recording callbacks, and verifies the fixed receiver.
Coverage includes both selector-`0x26` sentinels, every earlier short circuit,
both `0xFFFF` normalizations, add/remove selection from only the low mode word,
high mode bits, coordinate and terrain byte truncation, and both commit paths.
Output SHA-256 is
`8edd9792d0906afe8cd801a09924005d8c0d3afdf9eeb205d5037266cd7b9891`.

```powershell
python tools\run_action_terrain_edit_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_terrain_edit_command_probe.exe `
  --output verification\action-terrain-edit-command.json
```

The unit-blink action command `dispatch_action_unit_blink_command`
(`0x00416E17`) passes 11 native snapshots. The quiet worker executes the
shipped command while redirecting the selector reader, mode predicate, fixed
record identity and type readers, record position, map focus/preparation,
alternating unit selection and drawing, fixed timing wait and map finish to
ordered recording callbacks. Coverage includes the selector sentinel and mode
gate, `0xFFFF`, `0x1FF` and `0x200` identity boundaries, ignored high identity
bits, exhaustive no-match and type-mismatch scans, record indices zero and
`0x72`, packed coordinates, both fixed receivers and all six blink half-cycles.
Output SHA-256 is
`0dcd60c93a10aae77f7a4c512e6e69e39ec2d42eacbc6296b6da85c0f2ba3946`.

```powershell
python tools\run_action_unit_blink_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_unit_blink_command_probe.exe `
  --output verification\action-unit-blink-command.json
```

The three-slot action command `dispatch_action_three_slot_update_command`
(`0x00416319`) passes 20 native snapshots. The quiet worker executes the
shipped command while redirecting the selector reader, mode predicate,
configuration type and identity readers, and all three fixed record update
operations to ordered recording callbacks. Coverage includes every selector
sentinel, identity boundaries, all five word normalizations, high-word
truncation, empty and populated updates, the native base/detail split controlled
by normalized slot zero, configuration record indices zero and `0x72`, terminal
scan misses, nonzero mode results and each update operation. Output SHA-256 is
`8c0282a81bf9a8c73af8afdab006dffd740769c2e489c5e0bc331c9fd9f74352`.

```powershell
python tools\run_action_three_slot_update_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_three_slot_update_command_probe.exe `
  --output verification\action-three-slot-update-command.json
```

The selected-action commit `commit_action_candidate` (`0x004591A1`) passes 12
native snapshots. The quiet worker calls the shipped stdcall routine while
redirecting identity resolution, configuration reads, nested lookup, kind
mapping, animation selection, action initialization, sound, camera, map,
sprite, image-container, copy, frame, timing and action-toggle dependencies to
ordered callbacks. Coverage includes the identity boundary, missing records,
non-type-three records, complete nested-match misses, all five kind mappings,
both direct and twelve-slice animation paths, high packed coordinates, action
value forwarding and final state. Native execution corrected two source-level
assumptions: `0x0045F670` receives its record in `ECX`, and the camera-relative
tile helper consumes only the packed coordinate word rather than inheriting
camera pixel bits. The three focused C++ tests also prove that the candidate
selection command reaches the real commit implementation. Output SHA-256 is
`3c452c6f73762df857ad9e7e31b7a2be44bd2544f0a10e50336a8444bf8c1575`.

```powershell
python tools\run_action_candidate_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_commit_probe.exe `
  --output verification\action-candidate-commit.json
```

The item-use commit `commit_item_use` (`0x0045991B`) passes 14 native snapshots.
The quiet worker executes the shipped thiscall function while redirecting unit
identity, configuration and availability reads, both high identity resolvers,
the action event, unit-index lookup, coordinate and tile-origin helpers, surface
capture, resource lifetime, decoding, sound, frame drawing, timing, title action,
item classification, key/condition update, insertion and map refresh to ordered
recording callbacks. Coverage includes display disabled, low-scan success and
every miss predicate, high selectors `0x401` through `0x404`, selector boundaries
`0x200` and `0x400`, optional secondary playback, class three, the inclusive
three/nine caps, class two amount and flag overrides, item index zero and all
eight overlay frames. Native execution corrected five source-level assumptions:
the 0x104-byte resource holder is constructed and destroyed on every path, the
action event uses four cdecl arguments, title mode two carries both the fixed
caption and the small-record value, packed coordinates must be read after the
record-coordinate helper writes the destination record, and the pass-through
item-class helper must bind the stack-cleanup convention. The focused C++ test
passes all fourteen snapshots. Output SHA-256 is
`9107e638cc2a17042b5746ac7d6e73272193c69b0ac4b963a18c207de505ad85`.

```powershell
python tools\run_item_use_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\item_use_commit_probe.exe `
  --output verification\item-use-commit.json
```

The packed scene effect dispatcher `dispatch_packed_scene_effect`
(`0x0041405B`) passes 16 native snapshots. The quiet worker executes the shipped
cdecl command while redirecting selector reads, optional map focusing, tile
origin resolution, signed viewport extents, event presentation, MEFF palette and
resource operations, scene reset and MCALL event loading to ordered recording
callbacks. Coverage includes every selector sentinel, absent effect, high-word
truncation, non-center and centered paths, negative and boundary coordinates,
the event-scene and MCALL branches, and MEFF append results that render or skip
rendering. Native execution corrected two source-level assumptions: event
presentation takes two cdecl coordinates with the fixed scene selected inside
the implementation, and both resource and MCALL effect indices truncate to the
low byte before use. The focused C++ test passes all sixteen snapshots. Output
SHA-256 is
`28e5a44f4ae0a81c50d6703e312a4283b10df311ef02d92a55884068c100e781`.

```powershell
python tools\run_packed_scene_effect_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\packed_scene_effect_probe.exe `
  --output verification\packed-scene-effect.json
```

The action visual preparation `prepare_action_visual_state` (`0x004214BF`)
passes twelve native snapshots. The quiet worker executes the shipped fastcall
routine while redirecting attack preparation, selected-record coordinates,
camera dimensions and origin, tile-origin resolution, event presentation,
effect-sequence playback, image-output lookup, MEFF resource loading,
related-record append, scene presentation and destruction, frame retention,
record refresh and timing to ordered recording callbacks. Coverage includes
the direct action `0x40`, an invalid source record, action `0x26` sequence
dispatch, a sentinel class, short and full class tables, both centered actions,
signed tile coordinates, equivalent action overrides, an even camera width,
and empty or long relation lists. Every callback order and the final coordinate,
presentation, effect-offset and effect-class state match the original
executable. The focused C++ test passes all twelve snapshots. Output SHA-256 is
`cc2fad4f2a861b7f83d2ffbc4879aed2dda1cd9923c375adc0b9985526295075`.

```powershell
python tools\run_action_visual_preparation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_visual_preparation_probe.exe `
  --output verification\action-visual-preparation.json
```

The complete action unit update `complete_action_unit_update` (`0x0043AD1C`)
passes twelve native snapshots. The quiet worker executes the shipped fastcall
function while redirecting score selection, unit and mask reads, action-scope
rebuild, friendly and alternate records, coordinate and boundary copies,
route/fill/range/path operations, route restore, movement commit, neighbour
decision and selection, action-panel launch, field-action start and fixed
route/special globals to ordered recording callbacks. Coverage includes all
three entry gates, direct and alternate routes, matching, nonmatching and
scrolling probes, selected and absent targets, statuses zero through four, the
above-four fallback and special action `0x39`. Every callback order and the
final unit and global bytes match the original executable. The focused C++
test passes all twelve snapshots. Output SHA-256 is
`b18e31435db0e86e15ad42afcf130838b748a99e25c250c9a10bca2b7ea17751`.

```powershell
python tools\run_complete_action_unit_update_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\complete_action_unit_update_probe.exe `
  --output verification\complete-action-unit-update.json
```

The startup interaction loop `run_startup_interaction_loop` (`0x0042C223`)
passes fourteen native snapshots. The quiet worker executes the shipped
function while redirecting overlay clearing, cursor selection, configuration
and session reads, menu and content operations, compact text, loyalty progress,
notice waiting, all five mode handlers, timing and random seeding, session
cleanup, condition storage, window layout, fixed-scene servicing and startup
transition waiting to ordered recording callbacks. Coverage includes every
configuration mode, an unknown mode, zero and nonzero session content, the
mode-two low-word mask, repeated editor cleanup action one, actions three,
four and five, cleanup fallthroughs, fixed-scene servicing, multiple outer
passes and both terminating and repeating result masks. Every callback order,
the complete 32-bit result, the attract state and the startup wait byte match
the original executable. The focused C++ test passes all fourteen snapshots.
Output SHA-256 is
`f09244ac014be0d1386498ac1daf78248944b068191dce4a5ceeba661978e326`.

```powershell
python tools\run_startup_interaction_loop_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\run_startup_interaction_loop_probe.exe `
  --output verification\run-startup-interaction-loop.json
```

The action visual initializer `initialize_action_visual_layout` (`0x00423D6C`)
passes twelve native snapshots. The quiet worker executes the shipped fastcall
function while redirecting activation, dimension, selected-unit, record-metric
and object-metric queries, visual preparation, panel and auxiliary state
computation and final layout to ordered recording callbacks. Coverage includes
rejected activation, the dimension boundary and above it, zero and minimum
wrapped heights, a first clamp followed by different repeated query results,
overflowed and exactly equal thresholds, high side calculations and header
preservation. Native execution corrected two source-level assumptions: the
first three activation arguments are byte-truncated by the callee, and the
dimension and object-metric receiver is the scalar value at object `+8` rather
than a pointer to that value. Every callback order and final field matches the
original executable. The focused C++ test passes all twelve snapshots. Output
SHA-256 is
`422178bbaee9bd8ed97b19f318112df009d93bf9b6e7023494a7b7d88d779696`.

```powershell
python tools\run_initialize_action_visual_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_action_visual_layout_probe.exe `
  --output verification\initialize-action-visual-layout.json
```

The action slot initializer `initialize_action_slot_layout` (`0x00423960`)
passes twelve native snapshots. The quiet worker executes the shipped
thiscall function while redirecting action selection, validation, candidate
refresh, per-slot visual initialization, delay and selection score queries,
candidate score storage, and visual and sequence preparation to ordered
recording callbacks. Coverage includes selector return values with high bits
set but only the low byte observed, FF selection rejection, validation
rejection, an empty candidate list, unavailable and available visuals,
larger-result queries followed by different second results, equal and preserved
maxima, mixed slot lists, action FF record addressing and sentinel termination.
The native receiver identity is checked without depending on process allocation
addresses. Every callback order and all 116 slot bytes, availability bytes,
score dwords and completion bytes match the original executable. The focused
C++ test passes all twelve snapshots. Output SHA-256 is
`80385ffba3f6b38d9d2b2fc79389f29710a8c61593d7ab5017a79477c83590d4`.

```powershell
python tools\run_initialize_action_slot_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_action_slot_layout_probe.exe `
  --output verification\initialize-action-slot-layout.json
```

The probabilistic action candidate initializer
`initialize_probabilistic_action_candidate_values` (`0x0042335B`) passes 13
native snapshots. The quiet worker executes the original thiscall entry with
its one stack dword while recording unit selection, validation, candidate
filtering, action probability, effect and condition queries, selection weights,
visual preparation and presentation preparation. Coverage includes FF
selection, validation rejection, an empty candidate list, zero and nonzero
parameters, all parameter bits, successful and failed probabilities, mixed
candidate lists, stored maxima that are equal or already larger, repeated reads
that replace a larger first result with the second result, unsigned high
values, untouched score dwords and five consecutive candidates. Native output
corrected the mode-parameter positions: byte `+0x2C9` is the range argument and
the parameter-derived value is the interaction argument. Every callback order,
argument, fixed record pointer, availability byte, maximum, weight and enabled
dword matches the shipped executable. The focused C++ test passes all 13
snapshots. Output SHA-256 is
`92f81beae766904ad9759154aaad7c8dd43eb0a4143f26f927a62ff28f5fbeeb`.

```powershell
python tools\run_initialize_probabilistic_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_probabilistic_action_candidate_values_probe.exe `
  --output verification\initialize-probabilistic-action-candidate-values.json
```

The scored probabilistic initializer
`initialize_scored_probabilistic_action_candidate_values` (`0x00423549`) passes
13 native snapshots. The quiet worker records selection, validation, candidate
filtering, probability, candidate unit action, action priority, effect and
condition queries, selection weights, visual preparation and presentation
preparation. Coverage includes FF selection, validation rejection, empty and
five-entry candidate lists, zero and nonzero parameters, all parameter bits,
successful and failed probabilities, mixed lists, independent action indices
and scores, repeated reads whose second result is retained directly, equality,
preserved larger maxima, high unsigned values and disabled chain endpoints.
Native execution confirms that failed availability does not skip candidate
scoring or maximum updates. Every callback order and argument, fixed record
pointer, score, availability byte, maximum, weight and enabled dword matches
the shipped executable. The focused C++ test passes all 13 snapshots. Output
SHA-256 is
`b31e424cc83a3d42cb794cdf0d498ee4dab07c4913ee7615c7664addbea02750`.

```powershell
python tools\run_initialize_scored_probabilistic_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_scored_probabilistic_action_candidate_values_probe.exe `
  --output verification\initialize-scored-probabilistic-action-candidate-values.json
```

The negative action candidate initializer
`initialize_negative_action_candidate_values` (`0x0042378D`) passes 12 native
snapshots. The quiet worker records selection, validation, candidate filtering,
candidate value, effect and condition queries, selection weights, visual
preparation and presentation preparation. Coverage includes FF selection,
validation rejection, empty and five-entry candidate lists, zero and high
action arguments, negated zero, high-bit and `FFFFFFFF` values, copied
availability, repeated reads whose second result is retained directly,
equality, preserved larger maxima, duplicate candidates and the enabled-block
tail clear. Native execution corrected the candidate source argument to the
full 32-bit `CONCAT31` value made from the object pointer's upper 24 bits and
source byte `+0x01`; it is not a byte-truncated source. Every callback order and
argument, fixed unit record pointer, selected candidate, negated score,
availability byte, maximum, weight and enabled dword matches the shipped
executable. The focused C++ test passes all 12 snapshots. Output SHA-256 is
`31706f55b99412da90216894cc0b85e81826926c509c218a1db608ca967c8895`.

```powershell
python tools\run_initialize_negative_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_negative_action_candidate_values_probe.exe `
  --output verification\initialize-negative-action-candidate-values.json
```

The randomized action candidate initializer
`initialize_randomized_action_candidate_values` (`0x00423EDC`) passes 17 native
snapshots. The quiet worker records selection, validation, filtering, random
choice, candidate unit action, action priority, candidate value, effect and
condition queries, selection weight, visual preparation and presentation
preparation. Coverage includes FF selection, validation rejection, empty and
mixed candidate lists, all eight random branches, the fixed class used by
branch four, negated zero and high values, duplicate candidates, strict maxima
with repeated queries and equality. Native execution corrected branch seven's
source value: the high 24 bits are zero, so the candidate action value receives
source byte `+0x01` as a full dword rather than bits copied from the object
pointer. Every callback order and argument, hidden receiver, fixed record
pointer, class byte, score, maximum, weight and enabled dword matches the
shipped executable. The focused C++ test passes all 17 snapshots. Output
SHA-256 is
`4693f458a2696644c83ce585f0a6cd6f01183eb68bb2ff1b874c941a116227b3`.

```powershell
python tools\run_initialize_randomized_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_randomized_action_candidate_values_probe.exe `
  --output verification\initialize-randomized-action-candidate-values.json
```

The same-side action candidate initializer
`initialize_same_side_action_candidates` (`0x00424513`) passes 15 native
snapshots. The quiet worker records configuration, side and condition
filtering; candidate values and probabilities; effect, condition and selection
weights; visual preparation; the class-five fastcall score cap; and action
properties over every scanned unit record. Coverage includes empty, rejected,
single, mixed and five-candidate lists, zero probability, strict maxima with
repeated reads, equality, high unsigned and negative scores, availability
clearing, indices zero and 0x72, wrapped cap limits, and final enabled-block
clearing. Native execution corrected the condition and property action
argument to the full dword composed from the object pointer's upper 24 bits and
the low action byte, while candidate value uses the independently composed
source byte. It also established that `0x0043F6CD` is fastcall with its
candidate byte in EDX. Every callback order and argument, fixed unit pointer,
score, class, maximum, weight and trailing clear matches the shipped
executable. The focused C++ test passes all 15 snapshots. Output SHA-256 is
`de1ce46f2c59bd51a62dec6035a3394114b20d4a4cc4e4de1a457ad005c5c11f`.

```powershell
python tools\run_initialize_same_side_action_candidates_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_same_side_action_candidates_probe.exe `
  --output verification\initialize-same-side-action-candidates.json
```

The selected action display initializer
`initialize_selected_action_display` (`0x00423B2F`) passes 8 native snapshots.
The quiet worker records direction-table queries, current-direction reads,
visual preparation, resource handle and load calls, record addition, scene
rendering and destruction, direct-sound playback, deadline setup, timing wait,
weather updates, and effect and condition queries. Coverage includes action
classes 3A, 3B and 3C, the unknown-action resource path, equal and unequal
directions, high resource handles, accepted and rejected appends, both resource
and sound branches, and direct value replacement. Native execution confirmed
that record addition uses source byte `+0x01` and scene rendering receives
`(context=0, finalize=1)`, details omitted from the Ghidra pseudocode.
Every callback order and argument, fixed pointer, display dword, class byte,
effect, condition and enabled dword matches the shipped executable. The focused
C++ test passes all 8 snapshots. Output SHA-256 is
`f5b4409242441859096637ed7aaab07a96dadd3febd155a07a5bdd3d8218f8c3`.

```powershell
python tools\run_initialize_selected_action_display_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_selected_action_display_probe.exe `
  --output verification\initialize-selected-action-display.json
```

The class and unit configuration loaders `0x004125C5` and `0x004129A4` are
differential-verified with 33 native snapshots. The quiet worker redirects the
packed-value reader, trimmed participant statistic and fixed record address to
ordered callbacks, seeds 128 records with identical nontrivial bytes in both
runs, and hashes the complete record region after each invocation. Coverage
includes records `0x0F` through `0x22` and `0x23` through `0x72`, every selector
sentinel position, `0xFFFF` identity skipping, all four switch modes, modes with
no switch write, all kind flag classes, signed class-bias normalization, trim
values on both sides of `0x33`, and the `0xFFFF` replacements for conditions,
mode, trim and switch. Native disassembly confirmed that identity is written as
a zero-extended dword, not a two-byte field.

```powershell
python tools\run_configuration_record_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\configuration_record_loading_probe.exe `
  --output verification\configuration-record-loading.json
```

All 33 snapshots match with output SHA-256
`3ff8cfd69046af593d954bf099918be1062634a957718cebfe7e232391d710ad`.

The stream configuration pair `0x004143C2` and `0x0041688B` passes 36 native
snapshots. The quiet worker redirects every direct selector read, average
action-record-level query, availability and early-value predicate, state-band query, text and
message path, item commit, request insertion, condition adjustment,
configuration write, action-record read, transition render and transition
request. Both implementations emit the same ordered event stream containing
every argument and return value. Coverage includes all sentinel positions,
invalid and `0xFFFF` identities, `0xFFFF` parameter normalization, editor and
normal presentation, bands zero through three, available and unavailable
records, 3/9 amount rules, inclusive clamps, skipped members, selector-four
reward wrapping and ordered three-unit processing. Output SHA-256 is
`aa476bf9a7896d7cda4a3b9f2e11955c9c92517bd21c939bfc6421ea103b4977`.

```powershell
python tools\run_configuration_stream_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\configuration_stream_loading_probe.exe `
  --output verification\configuration-stream-loading.json
```

The randomized action presentation passes 24 native snapshots.
The quiet worker executes the shipped routine and redirects every direct callee,
including candidate filtering, random class selection, score accumulation,
condition-byte mutation, map refresh, class-specific direction/property/cap
operations, timing, muted audio, coordinate retrieval, camera and cursor
updates, tile-origin calculation and unit drawing. Coverage includes no
candidates, every random class, multiple candidates, configuration and
condition rejection, unsigned maximum comparisons, repeated score reads, mask
branches zero through three, wrapping action negation, score-cap underflow and
completion state. The differential exposed four corrections: the native
condition-byte test is `& 3`, the effect callback receives the candidate index,
the coordinate callback is invoked independently for copy, cursor and tile
origin, and the hidden `EDX` candidate value is forwarded to the record score
cap before its explicit limit. Output SHA-256 is
`a4a36b7a1a6038d5e885d08a336ae3cca436fcf78a83ffa15ad66fdc2e24519e`.

The attack-effect presentation `0x004218D6` passes 8 native snapshots. The
quiet worker executes the shipped routine with every resource, image, timing,
audio, coordinate, camera, frame, animation, drawing and title-action callee
redirected. Coverage includes actions 0x42 and 0x43, presentation states zero
through three, the camera-skip mask, all four image blocks, and both sides of
the title-action deadline. Native execution corrected three omissions from the
pseudocode: `0x0043FC48` must consume its source stack argument even though the
value is not read, the title action is a three-argument call with mode two,
format `0x0048B8A8` and the derived action-state pointer, and state one looks
up `+0xA000` before `+0x9000` before reversing rows from the latter to the
former. The temporary resource is exactly 65 dwords. Output SHA-256 is
`2bdb69d50fbcc9bcf2a20057e71fff610fbafd77c1e4d169617340c1540b7f51`.

```powershell
python tools\run_action_attack_effect_presentation_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_attack_effect_presentation_probe.exe `
  --output verification\action-attack-effect-presentation.json
```

The opposing-side initializer `0x0042423A` passes 8 native snapshots. The quiet
worker redirects all configuration, side and condition queries, action-record
lookup, priority, effect, condition and selection scoring, attack presentation
and both presentation preparers. Coverage includes no candidates, retained
maxima, multiple candidates, same-side and condition rejection, equal and
maximum values, record 0x72 and five consecutive candidates. Native execution
corrected the query order to candidate side then reference side, and confirmed
that the empty branch clears byte `+0x2C8`. The later completion write is one
aligned dword at `+0x4AC`. Output SHA-256 is
`1d45afefd6dc603faca081c4523ad6a2ae018963c42147dfee8d5f81258ec3bf`.

```powershell
python tools\run_opposing_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\opposing_action_candidate_values_probe.exe `
  --output verification\opposing-action-candidate-values.json
```

The random candidate preview initializer `0x00424E9E` passes 8 native
snapshots. The quiet worker executes the shipped routine with action selection,
filtering, random sampling, record values, action records, priority and score
helpers, attack presentation, coordinate conversion, scene presentation and
both action-presentation preparers redirected. Coverage includes cancellation,
the empty pool, accepted and unavailable candidates, tail replacement, the
five-acceptance limit, all-unavailable input, and record 0x72 with unsigned
maxima. Native execution corrected the empty-pool path to retain all five
random-modulo-zero queries and the FF-record checks; unavailable candidates do
not consume an acceptance attempt. Output SHA-256 is
`b49335b7fa99796f8ff5ca35ce048526c654c026c8793d9f16901bdc3ff20dd0`.

```powershell
python tools\run_random_action_candidate_previews_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\random_action_candidate_previews_probe.exe `
  --output verification\random-action-candidate-previews.json
```

The action transition dispatcher `0x00425627` passes 55 native snapshots. The
quiet worker executes the shipped function while redirecting state
initialization, source status, record-action validation, event-scene load and
termination, cost preview, every candidate initializer and every presentation
initializer. Coverage includes validation rejection, class-table thresholds,
class FF, the default branch, all action ranges and both candidate parameters.
Native execution corrected the precondition ABI to
`validate_record_action(action, source, status_byte == 7)`: the third argument
controls diagnostics and there is no separate target argument. Output SHA-256
is `fe81675303f5b7cec94201543f20dace5f08aeb0267ce403dd27a6dc49c8e62c`.

```powershell
python tools\run_action_transition_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_transition_dispatch_probe.exe `
  --output verification\action-transition-dispatch.json
```

The post-action unit outcome update `0x0043CDDD` passes 18 native snapshots. The
quiet worker executes the shipped class-two path while redirecting class lookup,
terrain and range queries, both score caps, marker presence and value reads, the
active-unit gate, map centering, the eight-argument action card and all three
digit lanes. Coverage includes class rejection, out-of-range actions, weighted
range scores, carried marker divisors, attack and movement clamps, inactive
marker rejection, independent primary and secondary extras, zero floors,
combined deltas and the maximum unsigned range score. Native execution confirms
the explicit terrain read precedes the range predicate, which performs its own
terrain lookup, and that the card is skipped only when all five contribution
values are zero. Output SHA-256 is
`2e037a4fccae2587e67b7a8ea5ff65c33831f4341671574f7522bfa1ea7efe4f`.

```powershell
python tools\run_action_unit_outcome_delta_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_unit_outcome_delta_probe.exe `
  --output verification\action-unit-outcome-delta.json
```

The adjacent-unit special effect `0x0043D108` passes 18 native snapshots. The
quiet worker executes the shipped scan over all eight directions while
redirecting coordinate conversion, map occupancy, fixed unit records, action
class, group and configuration predicates, resource lifecycle, image decoding
and reversing, camera conversion, frame retention, tile and unit drawing,
release and timing. Coverage includes no neighbors, every direction, invalid
coordinates, empty occupancy, class, group and configuration rejection,
multiple adjacent targets, resource-open failure, unit icon mapping and all
five frame indices. Native execution corrected the source copy offset to
`0x6900`, confirmed that the final reversed block must be obtained through a
fresh `0x7B00` query, and confirmed that scanning continues after the first
matching neighbor. Output SHA-256 is
`d29e62a43584a9840004dbff9c3f701c51daa015914f6a1c7fdde7b5579ca372`.

```powershell
python tools\run_action_adjacent_unit_effect_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_adjacent_unit_effect_probe.exe `
  --output verification\action-adjacent-unit-effect.json
```

The action target selection and move-confirmation routine `0x0043D538` passes
21 native snapshots. The quiet worker executes the shipped routine while
redirecting record-variant, class, global and mask predicates, adjusted range
propagation, map mode and outline updates, selected-coordinate polling,
candidate availability and occupancy, sounds and messages, global flag-eight
dispatch, path search, position markers and unit advancement. Coverage includes
all immediate rejection modes, cancellation, same-side and blocked targets,
one-step, multi-step and diagonal motion, flag-eight empty and blocked targets,
invalid cells and a rejected neighbor direction followed by a valid step.
Native execution corrected the split record masks at byte `+0x1E` and byte
`+0x0D`, the path-search target/start argument order, and the two diagnostic
message branches. Output SHA-256 is
`c0918780eb1fe4d2756bd08d40c6e54f152b6e3ad0d4c8761c72fcb45a008c67`.

```powershell
python tools\run_action_target_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_target_selection_probe.exe `
  --output verification\action-target-selection.json
```

The selected-unit action transaction `0x0043DDE3` passes eight native
snapshots. The quiet worker executes the shipped orchestration while replacing
map refresh, window visibility and identity selection, target selection, action
record class and variant, range validation, marker presence and indexed marker
tables, unit action-index and action-record limits, UI flags, loyalty state,
completion masks, input production, mouse posting, the three action dispatchers,
coordinate restoration, action-image refresh and final map initialization.
Coverage includes early target rejection, cancellation after a completed move,
pre-set completion, source-local action discovery, a neighboring action match,
and special-action, field-action and text-dialog dispatch followed by
cancellation. Native execution corrected four observable details: source-local
scanning derives the action-record index directly instead of calling the unit
action-index reader; input `0xFF` performs one more completion query before
exit; a nonzero neighbor marker repeats action-class and marker lookup before
reading the action index and limit; and those calls preserve the native left-to-
right order. Output SHA-256 is
`860c93aa2bf756af351cbe4988035b4fd937705c0904b7d6a33e737185163dc8`.

```powershell
python tools\run_selected_unit_action_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\selected_unit_action_probe.exe `
  --output verification\selected-unit-action.json
```

The staged battle-unit builder `0x0044CC85` passes three native snapshots. The
quiet worker executes the shipped resource extent probe and progress load, then
the complete 0x73-source scan while redirecting source lookup, initialization,
configuration, action loading, growth, growth-request, score-cap and commit
helpers. Coverage includes an empty scan, ordinary units, an FFFF gap, friendly
clear and populated action configurations, other-status units and all three
independent slot cursors. Native execution confirmed that the commit coordinate
word is read once and its low and high bytes are passed as the final arguments;
the action load receives the original extent result and preserves the extra
extent query before every nonordinary load. Output SHA-256 is
`24a09ca2f4459943815450bef18de4932fedcb73ab8c318c3471606407b8f7b6`.

```powershell
python tools\run_battle_unit_record_build_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_unit_record_build_probe.exe `
  --output verification\battle-unit-record-build.json
```

The battle action-order suite isolates `0x0044DA7A` with twelve native
snapshots. It redirects configuration, coordinate, tile-action,
affordability, range, action-class, class-mapping, source-class,
physical-class and byte-store helpers, then compares every ordered callback,
the complete 0x73-record byte snapshot and cumulative order values. Coverage
includes both scan ranges, configuration rejection, each of the six priority
passes, failed short-circuit paths, class nine exclusion, fallback assignment
and numbering carried across passes. Native execution confirms that the
common old-order read occurs only after a pass predicate succeeds, the third
pass preserves range-before-class ordering, and class nine continues to the
later fallback pass rather than being assigned in the class pass:

```powershell
python tools\run_battle_action_order_assignment_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_action_order_assignment_probe.exe `
  --output verification\battle-action-order-assignment.json
```

The battle status-row suite isolates `0x004655E5` with twelve native snapshots.
It redirects the action-record lookup, row preparation, unit-name and icon
fields, class-index lookup, status predicates, text-colour call, ImageList draw,
text draw and all formatting helpers. Coverage includes an empty row, all three
entry kinds, all four low-bit styles, predicate short-circuiting, null and
non-null ImageLists, negative coordinates and wrapping widths. Native execution
exposed the renderer's dedicated class-name pointer table and confirmed the
per-row message order, rectangle updates, signed center calculation and final
style draw:

```powershell
python tools\run_battle_status_row_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_status_row_render_probe.exe `
  --output verification\battle-status-row-render.json
```

The battle status-window layout suite isolates `0x00465FF9` with ten native
snapshots. It redirects the list messages, scroll bars, rectangle queries,
window positioning, dialog-item lookup, coordinate transforms, parent lookup,
unit coordinates, map geometry and screen-size fields. Coverage includes the
zero-row default layout, five-row minimum, maximum visible-row cap, right and
bottom placement, both screen clamps, a failed item rectangle, signed grid
values and wrapping geometry. Native execution confirmed the nine-dword default
item layout, the repeated dialog-item lookup, the row-height capacity limit and
the second screen-height query on the bottom clamp path. Output SHA-256 is
`d8f19a57e3239a074ab6896a1659010aae27411befbcbc80dc1607635b19bd89`.

```powershell
python tools\run_battle_status_window_layout_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_status_window_layout_probe.exe `
  --output verification\battle-status-window-layout.json
```

The battle status-action-list suite isolates `0x00465A40` with six native
snapshots. It redirects layout assignment, list messages, action-class and
action-index queries, class validation, coordinate lookup, four-direction
neighbor generation, coordinate copying, tile occupancy, all 68 candidate
slots, class limits, action insertion and dispatch, action text, score and unit
fields, the status-window layout and its two dialog-item moves. Coverage
includes both status modes, no candidates, selected-unit-only actions, all four
neighbor directions with an occupant merge, slot `0x43`, and the native
score/field storage order. Native execution exposed that the four-direction
scan always steps from the selected unit's original coordinate pair; the
neighbor result is copied into a separate pair and must not become the next
direction's origin. Output SHA-256 is
`f0856746977ec67622b454fabca66047c158ba5388b9b41cb7af68588866a777`.

```powershell
python tools\run_battle_status_action_list_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_status_action_list_probe.exe `
  --output verification\battle-status-action-list.json
```

The game main-window suite isolates `0x00474E57` with twenty-eight native
message snapshots. It redirects the sizing handler, default window procedure,
configuration predicate and record read, placement, AVI centering, audio and
layout preservation, fixed-slot destruction, repaint, fixed mouse state,
application-event dispatch, fixed string matching, window-style and visibility
queries, child-window show and send operations, and the final game procedure.
Coverage includes `WM_SIZE`, `WM_ERASEBKGND`, `WM_MOUSEACTIVATE`, min/max info,
window positioning, hit testing, all twelve notification-text identifiers and
an unmapped notification, command forwarding, all three system-command
branches under both hidden-state values, mouse messages, timer refresh, fixed
string matching and fixed-child forwarding. Native execution exposed that the
mouse-state helper receives `lparam` coordinates and that `WM_USER+1` targets
the fixed child handle rather than the main window. Output SHA-256 is
`5a7911266306e735e0cba1e7bd8dcc0e205430285bb510e3f86cd97a55697314`.

```powershell
python tools\run_game_window_procedure_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\game_window_procedure_probe.exe `
  --output verification\game-window-procedure.json
```

The unit-record comparison suite isolates `0x004671A5` with twenty-nine native
snapshots, redirects all twelve helper paths and compares the complete ordered
helper trace as well as every return value. Coverage includes every mode
from zero through twelve, an unknown mode, self-comparison, both class-band
branches, both not-three branches, scaled and formatted quantities, mapped and
counted class values, action-record counts, condition totals, early-state flags,
and signed dword subtraction with 32-bit wraparound. Native execution confirms
that modes one and two evaluate the second unit before subtracting the first;
modes five, seven, ten and eleven use second-minus-first ordering; modes three,
four, six and nine use first-minus-second; mode eight subtracts first dword four
from second; and mode twelve subtracts second dword eight from first. Output
SHA-256 is
`eecf04c1e75e3c83ef8db6d2c5ab315c890524f0ab8d2ff3cd9fbba789cf44f6`.

```powershell
python tools\run_unit_record_comparison_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\unit_record_comparison_probe.exe `
  --output verification\unit-record-comparison.json
```

The action-dialog class-list suite isolates `0x0046C53B` with five native
snapshots. Sampling occurs while the spawned process remains suspended at its
entry point, so startup ImageList creation and resource loading cannot interleave
with the target trace. The worker redirects layout assignment, every width
query, text formatting, list messages, ImageList creation, module-path
construction, module loading, the surface holder, bitmap load and refresh,
ImageList insertion, surface cleanup, module release, error display, action
notification and insertion, and relayout. Coverage includes successful
creation, allocation failure, reuse of an existing list, a wrapping user count,
signed and wrapping column widths, null-mask ImageList additions and all
twenty-eight action rows. Native execution confirmed one surface-holder
initialization, resources 100 through 127 in order, per-resource surface cleanup,
the fourteen class labels and the exact message and insertion ordering. Output
SHA-256 is
`addd52c6db24e39121e9bd6ad2b9acc9a35790bca09538dd0a865e421233416a`.

```powershell
python tools\run_action_dialog_class_list_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_class_list_probe.exe `
  --output verification\action-dialog-class-list.json
```

The action-dialog class-row suite isolates the renderer with five native
snapshots while the spawned process remains suspended at its entry point. It
redirects identity lookup, row preparation, style and width messages, image
drawing, all four marker predicates, marker index and list lookup, name
formatting, column text, text colour, device caps, integer scaling, font
creation and selection, text drawing and per-column cleanup. Coverage includes
one identity-only column, all four markers in three columns, signed rectangle
wrapping, selective markers and a non-restorable text-colour sentinel. Native
execution corrected the first marker sequence so the image index precedes the
shared marker ImageList lookup. Output SHA-256 is
`9298c67f2754ab9d6f38ef782a8567b657621027b9a3fc33651fd1980f64ef0b`.

```powershell
python tools\run_action_dialog_class_row_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_class_row_render_probe.exe `
  --output verification\action-dialog-class-row-render.json
```

The fresh-session suite isolates `0x0044D427` with four native snapshots while
the spawned process remains suspended at its entry point. It redirects action
record construction and teardown, status and cursor control, the three
direct-sound calls, visibility and dialog cleanup, status and notice mode,
battle flags, scene lookup, palette and surface operations, the logo pipeline,
both menu variants, splash rendering, the hex map, resource allocation and
filling, every condition and unit-record initializer, map-resource waiting,
timing, camera and window restoration, action replacement, unit-record building,
mask and condition cleanup, movement-image preparation, origin selection, map
copy and refresh, frame release, window update, message draining and map-left and
map-top round trips. Coverage includes a fully populated context, a hidden
session with an absent window, signed and high-bit rectangles, all-zero and
boundary counts, inverted state bytes and distinct preset values. The first
Frida implementation attached at instructions inside the target frame; native
execution showed that those trampolines replaced the saved state pointer with
their own code address. The suite now observes only real dependency boundaries
and restores thiscall state slots without injecting interior breakpoints. Native
execution also corrected the logo resource argument order from `(object, 4, 0,
0)` to `(object, 0, 0, 4)`. Output SHA-256 is
`323d7eba5840a2b9786719ea9621899bbc5109eabd8a5e0ef8ef90ea4785d1ba`.

```powershell
python tools\run_fresh_game_session_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\fresh_game_session_probe.exe `
  --output verification\fresh-game-session.json
```

The saved-session restoration suite isolates `0x0044D092` with three native
snapshots while the spawned process remains suspended at its entry point. It
redirects the stack action-record constructor and destructor, status and cursor
control, all DirectSound phases, dialog and notice cleanup, fixed battle/map
markers, palette and surface operations, the complete logo and menu pipeline,
splash rendering, the conditional session-mode update, map-resource waiting,
hex-map initialization, camera and window restoration, all 115 configuration
queries, configured movement-image preparation, selected-name and origin
resolution, map copy and refresh, frame and palette cleanup, renderer draining,
sound-state forwarding, the five-tick deadline, window activation and update.
Coverage includes a mode change, two mode-equality paths, maximized and ordinary
status words, zero and full configured counts, signed and high-bit rectangles,
all-zero and all-one sound state, distinct destructor returns and boundary
selection words. Native execution confirms that the loaded unit table is not
cleared, session mode is reapplied only when its current marker differs, and the
destructor result is returned with its low byte masked. Output SHA-256 is
`8d81892b4fd225ed65990033a62bdc3ecc0dd7d5d8da2f96323385b4184a096e`.

```powershell
python tools\run_saved_game_session_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\saved_game_session_probe.exe `
  --output verification\saved-game-session.json
```

The item-use presentation suite isolates `0x004083EF` with seven native
snapshots while the spawned process remains suspended at its entry point. It
redirects the ITEM.E5 open/decode/close path, action events and sound, dialog and
bitmap operations, text movement, surface and colour state, class and
availability queries, icon lookup, nondigit name lookup, mode strings, grade and
level formatting, frame retain/release, timing, cursor hold, top-layer drawing
and action-record construction/teardown. Coverage includes physical, magic and
map variants, both active-configuration action chains, an invalid item index and
an invalid variant. Native execution corrected three implementation details: the
availability format and value were missing from the class header, the item-name
path requires a second nondigit lookup and the fixed item-suffix format instead
of drawing the same name twice, and the first item move precedes its nondigit
lookup. Output SHA-256 is
`456033dbfe782215c26583acd766bd34403a6866a0bc91802e855e0f3f93690d`.

```powershell
python tools\run_item_use_presentation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\item_use_presentation_probe.exe `
  --output verification\item-use-presentation.json
```

The scene-character overlay suite isolates `0x00421F04` with twelve native
snapshots while the spawned process remains suspended at its entry point. It
redirects the UNIT_SPC.E5 open/decode/close/release sequence, linked-unit action
icon and state/mask queries, the thiscall coordinate-prefix helper, tile-origin
and camera-relative transforms, frame retain/release, tile and image rendering,
signed coordinate labels, dual-mask shading and row reversal. Coverage includes
the class guard, every defined and an unknown state, selected masks 0x40 and
0x80, selected mismatch, unsupported flags, dual masks and a four-unit sequence
mixing ordinary, skipped, alternate-selected and state-three paths. Native
execution confirmed that the third stack selector argument is present in the
call ABI but unread, that `0x43FC48` receives the linked-unit byte, that decoding
always targets the frame base and its returned result initializes the slot, and
that image rendering receives pointer-high bits in its fifth argument with the
linked unit in the low byte. Output SHA-256 is
`385b2eaa451b4ea4e484be8415d5475724449ee06cc6ec5c9402571bf9b43222`.

```powershell
python tools\run_scene_character_overlay_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_character_overlay_probe.exe `
  --output verification\scene-character-overlay.json
```

The code-only runtime gate can persist a machine-readable record of a complete
story, option, enemy-round, friendly-round, movement and native-attack run:

```powershell
\.\tools\test-code-only-runtime.ps1 `
  -Executable .\build-win32\RelWithDebInfo\caocao_readable_remake.exe `
  -Image .\build\native-image\Ekd5.image.bin `
  -NativeDirectory C:\Users\40902\Desktop\sanguozhi `
  -ExerciseStory -ExerciseStoryChoice -ExerciseUnitAction -ExerciseAttack `
  -EvidenceOutput .\verification\first-stage-attack-runtime.json
```

The evidence file records the source revision, translated executable hash,
mapped image hash and canonical native executable hash, the trace hash, the
exercised checkpoints, read-only native sections, enforced mute and absence of
the external music helper. It is written only after the gate succeeds.

