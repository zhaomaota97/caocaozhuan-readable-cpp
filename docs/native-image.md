# Native PE image model

`tools/native_pe.py` reads the canonical 32-bit `Ekd5.exe` without third-party
packages. `tools/extract_native_image.py` reconstructs the virtual image, records
all sections, imports and relocation entries, and writes both a binary image and
a deterministic JSON manifest.

For the canonical image, the extractor establishes these facts from the PE
headers:

- preferred base: `0x00400000`; entry point: `0x004817E0`;
- mapped image size: `843776` bytes;
- sections: `.text`, `.rdata`, `.data`, `.rsrc`, `.Silvana`;
- seven imported DLLs and 253 imported symbols;
- no base relocation directory, so this image is hard-bound to its preferred
  base and cannot be copied to an arbitrary address without discovering every
  absolute pointer independently.

Run it against a legally obtained native copy with:

```powershell
python tools/extract_native_image.py `
  --image-output build/native-image/Ekd5.image.bin `
  --manifest-output build/native-image/Ekd5.image.json
```

Generated drafts address native globals through
`GHIDRA_IMAGE_ADDRESS(original_va)`. A test or desktop loader can call
`GhidraSetNativeImageBase(mapped_image)` and move the image without editing all
2,743 translation records. Named globals and string symbols no longer embed a
process-specific pointer. Raw numeric addresses still present in decompiler
expressions remain a known translation gap and cannot be treated as solved.

## Reachable function ranges

The recovered instruction dump is a linear reading aid: 97 native function
entries fall inside one of its instructions. `tools/verify_ekd5_function_ranges.py`
therefore decodes each function independently from the mapped image, follows
direct control flow without entering another recorded body, and stops at
non-returning CRT and Win32 termination calls. It writes the per-function byte
hash to `reference/manifests/ekd5-function-ranges.json`.

Run `python tools\verify_ekd5_function_ranges.py --check` after changing the
native image, import manifest or function ledger. The verifier requires the
Python `capstone` package; the native image itself is still the authority.
