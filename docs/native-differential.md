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
and the complete `0x28` byte state snapshot are identical.

```powershell
python tools/run_native_differential.py `
  --exe path\to\Ekd5.exe `
  --cxx-probe build\Release\text_layout_cursor_probe.exe `
  --output verification\native-text-layout-cursor.json
```

The executable SHA-256 must match `reference/manifests/reference-modules.json`.
This prevents a different game build from being accepted as the oracle.
