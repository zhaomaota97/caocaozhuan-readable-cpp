# Short native runtime segments

Full battle playthroughs are release gates, not the inner development loop.
Development uses small segments that start from an existing native checkpoint,
exercise one observable boundary, and finish inside a fixed wall-clock budget.

List the current catalog:

```powershell
python tools\run-runtime-segments.py --list
```

Run the default short segments:

```powershell
python tools\run-runtime-segments.py
```

The default set is intentionally small: the three scenario 41 core boundaries
finish in about one minute. Run every catalog entry, including save-slot and
longer regression gates, only when the changed area needs that breadth:

```powershell
python tools\run-runtime-segments.py --all
```

Run selected segments only:

```powershell
python tools\run-runtime-segments.py `
  --segment scenario41-round12-attack `
  --segment scenario31-slot9-movement-cancel
```

Use `--native-directory` when the checkpoint catalog was copied to another
machine. The runner launches the desktop test through Windows PowerShell with
an isolated Windows PowerShell module path, so it behaves the same when the
caller is PowerShell 7.

Each catalog entry records its scenario, checkpoint boundary, evidence path,
and wall-clock budget in `tools/runtime-segments.json`. A result is accepted
only when the test process exits successfully, the evidence document records
`result: pass`, and the elapsed time stays inside the budget. Segments with
`default: false` are explicit regression gates that take longer and are not
part of the normal fast run.

The catalog currently covers:

- native UI save-slot restoration for scenarios 2, 31, 36, 41, 43, and 45;
- scenario 1 and scenario 41 player-controlled battle input;
- one native attack and HP settlement;
- unit action menu and wait;
- movement commit followed by cancellation and immediate coordinate restore;
- scenario 41 enemy-round completion with unique final unit cells.

When a segment fails, first classify the failure as product behavior or test
infrastructure. A harness precondition or timing error must be fixed in the
harness and demonstrated with the same short segment. Only product differences
that survive the same native checkpoint comparison should change C++ runtime
behavior.
