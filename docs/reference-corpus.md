# Native decompilation evidence

`reference/ghidra/Ekd5` preserves the full Ghidra 12.1.4 reading aid for
the canonical `Ekd5.exe` (SHA-256 `199b1b67cf966ead46c49b430b9aab84bdc7d4f0e8dfa8e0ebeec5da280b01e0`).
It contains one decompilation record for each of the 2743 complete native
functions, the function inventory, and the recovered internal call graph.

This corpus is review evidence, not reconstructed C++ and never counts toward
translation progress. Ghidra output may be wrong or less specific than x86. The
shipped binary and `reference/recovered/Ekd5/text.asm` remain authoritative.

Validate it with:
```powershell
python tools/verify_reference_corpus.py --check
```

`tools/generate_recovered_cpp_draft.py` mechanically converts this evidence
into a compile-oriented C draft for the next translation pass. The result is
explicitly a draft: it retains native virtual addresses and marks unresolved
stack, label and exception-runtime behaviour. Compiling all 2743 records proves
that the mechanical conversion is syntactically complete; it does not count any
function as translated or differential-verified.

