# Cao Cao Zhuan readable C++ reconstruction

This repository is a Windows desktop reconstruction of the native
Three Kingdoms Cao Cao Zhuan runtime into readable, portable C++.

The project deliberately does not continue the previous Web port. Its first
deliverable is a desktop application whose observable behaviour matches the
recovered native runtime.

## Source authority

Behaviour is established in this order:

1. The shipped Windows binary and its resources.
2. The byte-exact recovered x86 assembly.
3. Differential traces captured from the native runtime.
4. Readable C++ translated from those sources.
5. Ghidra output is only a reading aid and is never treated as source truth.

Translated functions are referred to by behavioural names in source and
user-facing documentation. Their original image addresses remain in the
translation ledger and explicit evidence manifests as binary provenance. A
function is not considered verified merely because it compiles or looks
plausible.

When browsing evidence, a leading `0x...` value is a native address, memory
offset, message value or test operand, not the name of a recovered C++ function.
The readable function ledgers contain only the C++ behaviour name, observed
behaviour and verification state, with no native-address column. Known native
call targets are also replaced by their readable behaviour names inside the
public behaviour descriptions. The private
`reference/manifests/readable-function-addresses.tsv` map retains the exact
native provenance for verification. For example, the source symbol is
`finish_map_drag`, while that evidence map separately records its native
address. Run `python tools/check_readable_identifiers.py` to audit this
boundary. The remaining hexadecimal values in public prose describe memory
offsets, masks, constants or data objects, not function names. The current
source tree has no address-based C++ identifier debt.

## Architecture

- `game_core`: portable game state, timing, menus, battle, story and persistence.
- `platform_api`: narrow interfaces for input, window geometry, rendering,
  audio, files and time.
- `desktop_win32`: a Win32 backend that preserves native window, GDI, MFC,
  cursor and message-loop behaviour.
- `reference`: external, non-shipped oracle data used only by differential
  tests.

The byte-exact recovered assembly and full function inventory are now stored
under `reference/`. The public `translations/implementations.tsv` is generated from
readable implementation names and contains no native-address identity column.
Exact verified-entry addresses remain in the private evidence ledger at
`reference/manifests/translation-ledger.tsv`; that separation keeps verification
provenance without presenting binary addresses as function names.

`reference/ghidra/Ekd5` also preserves all 2743 complete Ghidra decompilation
records and the recovered internal call graph. These files are checksummed and
treated only as reading evidence, never as translated source. Validate them with
`python tools/verify_reference_corpus.py --check`.

The fixed corpus can be mechanically rendered into a compile-oriented evidence
draft with:
```powershell
python tools/generate_recovered_cpp_draft.py --language c `
  --output build/translation-drafts/Ekd5_recovered.c
```
All 2743 records currently pass a 32-bit MSVC syntax/ABI smoke build. The draft
still contains absolute native addresses and explicit unresolved-runtime
markers, so this checkpoint does not increase the differential-verified count.
See `docs/native-image.md` for the independent PE mapping and import model.

The core must not call Win32 directly. This separation preserves native
behaviour while allowing another host backend to be introduced later without
rewriting the game logic again.

## Current status

The repository is at the reconstruction baseline, not a completed game.
The 32-bit native reconstruction host now reaches and sustains its Win32
message loop. A trace-verified bootstrap releases the unavoidable
`0x00400000` loader reservation, maps the relocation-free original image at its
canonical address, binds its imports, and executes the recovered startup chain
through creation of the hidden `三国志曹操传` main window and `SmallMap` child.
Mechanical generation now also preserves non-void tail-call results and
Ghidra-implied stack object offsets, including contiguous structures consumed
through API pointers. Resource-module identity, rendering, audio, input and
full-game native differential coverage remain unfinished.
All 2,977 behaviour-bearing native functions have passed differential snapshots
against the shipped executable. All 115 `Koeicda.dll` functions and all 113
`AutoDLL.dll` functions are verified. No C++ draft, untranslated function or
translated path remains without native differential proof.
The inventory separately excludes 296 DLL entries classified as resource or
CRT support.

Function-level reconstruction is complete, but that does not make the whole
desktop game acceptance-complete. The remaining work is end-to-end native
differential verification across real startup, story, menus, input, timing,
rendering, audio, saves and complete scenario playthroughs.

The first real-runtime code-only acceptance gate is reproducible without
opening a visible window or producing game audio. It starts the readable host
on an isolated desktop, protects every native executable section as read-only,
opens the title menu, starts a new game, verifies that the first-stage turn
display appears, and rejects either an active audio session or a launched
`Mp3SERV.DAT` helper:

```powershell
.\tools\test-code-only-runtime.ps1 `
  -NativeDirectory 'C:\path\to\original\game'
```

Use `-EvidenceOutput verification\code-only-runtime.json` to write a
deterministic pass record only after every selected interaction, native-section
protection, mute, helper-process and trace check has succeeded. The record pins
the Git revision, executable, mapped image, reference executable and trace
digests so a later review can distinguish this run from a screenshot or a
partial launch.

Add `-ExerciseStory` to drive the complete opening story after the first-stage
overlay. The default limit is 240 interactions, and the gate fails if the story
has not reached a terminal boundary by then. Each click must complete the
current `begin_hover_toggle_wait` state and enter the next one, while the trace
must confirm that the action-text command `0x14` came from the readable
dispatcher. With `-ExerciseStoryChoice`, a choice is accepted only after the
native sequence resumes, a campaign-transition page advances, or the next native
wait starts; merely highlighting a row is not progress. The story terminates
only when the expected native unit action menu becomes visible. This catches
regressions where dialogue renders but the opening story cannot be completed,
and prevents the gate from mistaking a battlefield action menu for another
dialogue choice.

Add `-ExerciseUnitAction` with the story options to execute the first native
unit command after the opening story. The gate locates the real action menu,
posts mouse input to its `wait` button, and requires the menu to close. It then
requires the battle input loop to resume through a new map-interaction trace,
map render, or sequence command, rejects a native exception, and requires the
native toolbar to remain visible. It also rechecks audio after this interaction
and fails if a `Mp3SERV.DAT` helper starts or an active audio session is not
muted.

Add `-ExerciseMovement` with the unit-action options to cover the post-story
friendly round after the enemy side completes. The gate selects a rendered
friendly sprite, confirms a reachable adjacent destination through native
target selection, and parses the native tile-transition trace. It requires at
least one intermediate animation frame and two distinct rendered screen
positions before accepting the destination render. Only then does it require
the destination action menu, and it selects the native wait command to return
to the battle loop. This catches movement that teleports, renders no transition
frames, opens the action menu before arrival, or fails to resume after the
destination command.

Add `-ExerciseMovementCancel` with `-ExerciseMovement` to verify the reverse
movement path. After the unit reaches its destination, the gate clicks the
native `IDCANCEL` control in action-menu resource `0x117`. It requires the
native `0xFF` input result, the action menu to close, the latest rendered
position to return to the saved origin, and the battle input loop to resume.
This catches cancellation that closes the menu but leaves the unit at the
temporary destination or fails to restore its native record.

Add `-ExerciseAttack` with the unit-action options to execute a real attack
against a rendered enemy. After moving beside the target, the gate clicks the
native attack command and enemy cell. It parses the native 27-frame battle
animation and requires the defender's cell to remain fixed throughout it. It
also requires the frame-8 ordinary/class-dependent branch selected by the
attacker class; a special branch must execute all six tinted frames, while the
class-dependent branch must execute its eight-tick hold. The gate then requires
the five-frame damage-card sequence to reach exactly the post-settlement HP
value. This proves that the selected attack reaches the recovered animation,
death/retreat presentation and damage resolvers, and fails if the defender
moves during the action, a required branch effect is skipped, the HP animation
is skipped, the menu closes without applying damage, or the battle loop does
not resume.

Add `-ExerciseEnvironmentDialog` to exercise the native environment dialog
without persisting a test preference. The gate records the original state of
checkbox `0x40D`, toggles it through `BM_CLICK`, applies with the native OK
command, reopens the dialog, and requires the newly checked state to be
restored. It then toggles the value back, applies again, and reopens once more
to prove the original state was restored before canceling and returning to the
title menu. This catches host wiring that renders the dialog but leaves the
native selection callbacks or apply/initialize path disconnected.

Add `-ExerciseLoadGame` to open the native load-progress dialog, require all
ten rows, select the first slot through the in-process list notification path,
accept the native confirmation, and require the saved stage to replace the
title menu. Pass `-LoadSlotIndex 0` through `-LoadSlotIndex 9` to select a
specific slot; the default is the first slot.

Add `-ExerciseInformationMenus` with `-ExerciseLoadGame` to exercise every
command in the original `APPMENU` information submenu. The gate resolves the
dialog resources, titles and control identities directly from the shipped PE,
then requires the unit, item, terrain, treasure, victory-condition and version
paths to open their native controls and close back to the same stage. It also
requires the battle minimap command to show the native `SmallMap` window and
verifies that a repeated command keeps it visible, matching the original
`BringWindowToTop` branch.

Add `-ExerciseSaveGame` with `-ExerciseLoadGame` to exercise a complete save
round trip. The gate creates an isolated runtime containing copied save slots,
opens the native save-progress dialog, selects slot 1, accepts the save
confirmation, requires the saved-notice dialog, verifies the three slot
artifacts were rewritten in the sandbox while the source slots stayed
byte-identical, then loads slot 1 again and requires the stage to return.

Add `-CaptureBattleCheckpoint` to any `-ExercisePlaythrough` or
`-ExerciseLoadedBattle` gate to save the reached state through the game's own
save dialog into an isolated slot-1 sandbox. The evidence records the sandbox
path and all three artifact hashes, and the source save slots remain untouched.
The fast `-LoadedCheckpointOnly -CaptureBattleCheckpoint` form proves the save
and reopen path in about 16-20 seconds; use the resulting sandbox as the
`-NativeDirectory` for later focused battle checks instead of replaying the
opening story.

The production host adds a nested `倍速` radio menu to the original `功能`
submenu. Its `0.5x`, `1x`, `2x`, `3x` and `5x` commands use the readable-host
command range beginning at `0xC100`; changing speed preserves the current
virtual game time, so active animation deadlines remain monotonic. The native
differential probes keep this extension disabled and continue to observe the
shipped `APPMENU` unchanged. Exercise every speed and the restored `1x` state
through the real main-window command path with:

The separate top-level `编辑器` menu opens a `兵种攻击范围` editor. It reads
the same live 53-row class table used by the recovered unit information panel
and edits byte one of each 27-byte class record, the `HITAREA.E5` attack-range
shape selector. All 16 shipped range shapes are selectable; changes are staged
per class and applied together through `确定`. The production runtime gate
opens the editor, verifies all 53 rows and 16 shapes, applies range 15 to class
zero, closes the editor, and then proves that starting a new game still reaches
the first stage.

```powershell
.\tools\test-code-only-runtime.ps1 `
  -NativeDirectory 'C:\path\to\original\game' `
  -ExerciseApplicationMenuExtensions `
  -EvidenceOutput verification\application-menu-extensions-runtime.json
```

Passing this gate proves that the exercised startup, menu and first-stage path
does not fall back to native x86 execution. It is not a substitute for the
remaining complete-playthrough differential gates.

Audit all committed runtime evidence and all ten native save slots with:

```powershell
python tools\audit_runtime_acceptance.py `
  --native-directory C:\path\to\original\game `
  --output verification\acceptance-summary.json
```

The audit verifies binary identity within each source revision: all receipts
for one revision must share the same readable executable, host library, mapped
image and native executable. Historical receipts from different revisions are
reported as separate identity groups instead of being compared as if they came
from one build. The audit also requires mute enforcement, read-only native
sections, stable tracing and the absence of the music helper.
Each supplied `*playthrough-runtime.json` is accepted only when it records a
native terminal battle state, a real attack and at least one player action. The
campaign count increases per validated scenario, while `completionClaim` remains
false until all 58 stages have story, objective, battle, rendering, audio and
transition evidence.

To map the ten shipped save rows without conflating the UI row number with the
sequence number, trace each row serially and summarize only its confirmation
text and final engine byte:

```powershell
python tools\trace_original_slot_load.py `
  --native-directory C:\path\to\original\game --slot 1 `
  --output build-win32\slot-map-1.jsonl

python tools\summarize_original_slot_traces.py `
  --trace-directory build-win32 `
  --output docs\native-save-slot-sequence-map.json
```

The checked-in map records the exact trace hashes used for the current ten
slot-to-`R_/S_` sequence assignments. Run the original slots serially; the game
rejects concurrent instances through its normal single-process guard.
`audit_runtime_acceptance.py` consumes the same map and reports native save
entry coverage separately from full playthrough coverage. An entry checkpoint
never counts as a completed scenario.

During development, do not run every CTest and every native differential after
each edit. Select only the test suites and differential probes that use the
changed source files:

```powershell
python tools\verify_affected.py
```

The default `auto` profile is a function gate for one changed source and a
group gate for several related sources. A function gate runs one focused CTest
and the exact changed native address; a group gate builds its selected
test/probe targets once and runs the union of their focused evidence. Neither
profile rebuilds the product on every edit. Use the explicit release profile
at a handoff boundary, when product launcher/host DLL changes are part of the
change, or before publishing:

```powershell
python tools\verify_affected.py --release
```

The runner derives affected CTest names from `CMakeLists.txt`, follows header
dependencies to their consumers, and builds only selected test/probe targets
unless the release profile requests the actual product. On first use it
configures an isolated Ninja build in `build-win32-ninja`; later focused builds
avoid the roughly nine-second Visual Studio solution scan. An up-to-date Ninja
tree is checked with a dry run, so the verifier does not pay the MSVC
environment startup cost merely to discover there is nothing to relink. The
plan is cached against the changed files, source/test/tool metadata, project
configuration and verifier revision; evidence is cached against artifact and
original-executable hashes. Per-source receipts are content-addressed rather
than commit-addressed: they survive a new commit when the source, dependencies,
built test/probe artifacts and native executable are byte-identical. The
verifier's own hash is part of the evidence key, so a change to acceptance
logic invalidates old passing receipts.
Native differential runners may cache their native rows independently of the
C++ probe. The cache key includes the reference executable hash, runner hash,
working directory and the exact vector payload; every accepted candidate still
runs the C++ probe and every row is compared again. For the 69-vector
small-forwarder suite this reduced a repeated differential from about 2.6
seconds to about 0.18 seconds on the current host. Use
`--no-native-cache` when validating the native capture mechanism itself.
The shared snapshot cache is also used by the text-dialog save/load,
text-dialog save-progress and session-lifecycle differentials. Their repeated
native captures fall from roughly 2.7-3.1 seconds to about 0.30 seconds each
while their C++ probes continue to run. The cache binds the traced JavaScript,
reference manifest, original-image digest, working directory and complete
typed vector payload; changing any of them forces a new native capture.
The runner resolves zero-context Git hunks to the exact implementation bodies
they overlap. A one-function edit therefore selects only probes that call that
function, not every readable implementation in the same translation unit.
Function names present in the private prose manifest are resolved against only
the changed translation unit, avoiding a whole-tree symbol scan. An include
hunk is attached only to the function bodies changed in the same source; a
standalone include edit still uses the structural fallback because it has no
provable consumer. The JSON receipt records the exact names in
`changedFunctions` and the resulting suites in `symbolMappedSources`. Changes
outside a known function body, such as class layout, macros or file-scope data,
deliberately use the safer whole-source fallback and are listed in
`structuralFallbackFiles`. A source with neither a same-name suite nor any
behaviour consumer still fails as uncovered instead of silently triggering a
full run.
If that mapping reaches an omnibus runner that supports address selection, the
runner reads the source's native addresses from the translation ledger and
passes only the matching vectors. `filteredDifferentials` records the exact
subset, preventing one small function change from launching thousands of
unrelated snapshots.
For a committed pull-request range, pass `--base origin/main`; for an ad-hoc
file list, use `--files`. A source change with no matching focused test fails
the check instead of silently falling back to a full-suite run.

Use the following acceptance ladder. Do not jump to a slower gate merely to
feel more certain about an isolated change.

For the normal development loop, run the short native-checkpoint segment
catalog instead of starting a full battle. See `docs/runtime-segments.md` and
`tools/runtime-segments.json`; the runner enforces a small wall-clock budget
per boundary and keeps longer checks explicit.

Before selecting the next runtime fix, generate the stage matrix instead of
starting a playthrough to discover coverage:

```powershell
python tools\audit_runtime_acceptance.py `
  --native-directory 'C:\path\to\original\game' `
  --output verification\acceptance-summary.json
```

The audit takes well under a second and always emits all 58 scenarios. Each
row is `verified`, `failed`, `invalid` or `missing` and records whether story,
terminal battle, a real attack, a player action and all objectives have
independent evidence. Choose the smallest missing/failed boundary and create a
reusable checkpoint for it; do not spend the matrix-generation time replaying
already-covered stages.

| Gate | Use it for | Typical feedback time |
| --- | --- | --- |
| `verify_affected.py` cache hit | Rechecking an unchanged affected slice | about 0.6 seconds on the current host |
| Function gate, unchanged targets | One-function edit with an exact address | about 1.5 seconds on the current host |
| Function/group gate, changed targets | Focused incremental compilation | normally 3-25 seconds |
| `--release` product gate | Product launcher/host DLL handoff | stage boundary only |
| `-LoadedCheckpointOnly -ExerciseLoadedBattle` | Save loading, startup wiring and restored battle state | about 16 seconds on the current host |
| `invoke-runtime-acceptance.ps1` cache hit | Rechecking unchanged runtime evidence and resources | about 0.4 seconds after the first run |
| Attack checkpoint seed | One-time capture of a native battle state already adjacent to an enemy | roughly 2 minutes, reused by later gates |
| `-LoadedBattleAttackOnly` | Attack target selection, HP settlement, damage rendering path and restored input | about 17 seconds from an attack checkpoint on the current host |
| Last-hit victory boundary | Terminal defeat, post-encounter boundary and objective proof after loading the low-HP checkpoint | about 50 seconds on the current host |
| Mid-scenario round checkpoint | One-time capture before a later battle phase | one-time cost, reused by later gates |
| Focused runtime interaction | The specific story, input, menu or battle interaction changed | seconds to a minute |
| Full scenario playthrough | Story sequencing, transitions, objectives, battle AI or end-to-end integration changed | minutes |
| All-scenario campaign audit | Release evidence across all 58 stages | release/acceptance only |

Original slot traces stop early when the native command stream settles into an
exact repeated cycle. The recorder requires four identical periods, emits a
`sequence-stable-cycle` marker with the period and command count, and then
stops collecting commands. This distinguishes a real input wait from a fixed
duration timeout without truncating a non-periodic story. Both the idle timeout
and the hard recording limit remain explicit command-line options:

```powershell
python tools\trace_original_slot_load.py `
  --native-directory C:\path\to\original\game `
  --slot 10 `
  --post-load-duration 20 `
  --post-load-idle-timeout 3 `
  --stable-cycle-repetitions 4 `
  --max-sequence-commands 4096 `
  --output verification\original-slot10.jsonl
```

A trace containing either `sequence-stable-cycle` or
`post-load-stable-cycle-stop` is complete for the current input state. A trace
containing `sequence-dispatch-limit` is truncated and must not be used as an
acceptance oracle.

Set `--stable-cycle-repetitions 0` only for an interaction experiment that
intentionally injects input during a native wait loop. Normal passive captures
should keep the default of four repetitions.

The focused differential is the first proof for a local function change. The
loaded checkpoint is the first proof that the production executable and native
runtime still agree. A full playthrough is not a substitute for a missing
focused test, and it must not be repeated after every isolated rendering,
panel or other local fix. Escalate one gate only when the changed boundary can
actually invalidate the faster gate's assumptions. A failed fast gate is useful
evidence; waiting for an unrelated later scene before reporting the failure is
not.

A source-wide code-only re-entry audit runs whenever the affected-file plan
cache is cold. It rejects inline machine-code moves and direct calls that would
branch back into the protected native executable, a failure mode that focused
behaviour vectors can miss. The audit result is reused only while every source,
test and tool file is unchanged, and a failed audit is never cached.
The audit adds well under a second and runs before any compilation or runtime
gate, so this class of crash fails immediately.

For an ordinary local fix the normal feedback loop is the focused differential
plus one affected runtime gate, normally under one minute after the build. A
full scenario is a phase/objective gate, not an iteration gate. If a targeted
gate spends several minutes waiting after the native action has visibly ended,
the acceptance driver is at fault and should be fixed before another product
run. Attack settlement now matches the exact attacker/defender pair and fails
on the new `battle-unit-action end` marker when that pair publishes no outgoing
damage; enemy counterattacks no longer hide the result behind the old
ten-minute generic-damage timeout. Successful attacks record
`SettlementSeconds` in their evidence.

The native `combat_score` path has a probability check before damage, so a
zero-score attack is a legitimate original-game miss. Full-scenario driving
accepts that case only when the exact selected target publishes
`action-panel-value ... attack=0` and the unit action reaches its native end
marker. Those attempts are recorded separately as `attackAttempts` and
`nativeMisses`; they are not reported as damage settlements.
`-LoadedBattleAttackOnly` remains damage-only, because its purpose is to prove
the settlement path from a deterministic attack checkpoint.

`-LoadedBattleAttackOnly` is the narrow gate for combat changes that do not alter
round sequencing or objectives. It stops immediately after one native attack
has settled and input has resumed. Create the reusable seed once with the
following command; the evidence records an isolated `nativeDirectory`.

```powershell
.\tools\test-code-only-runtime.ps1 `
  -NativeDirectory <known-good-native-directory> `
  -CaptureLoadedAttackCheckpoint -LoadSlotIndex 0 `
  -EvidenceOutput verification\attack-checkpoint-capture.json
```

Subsequent attack checks load that recorded directory directly, so they do not
repeat story playback, enemy rounds or destination search:

```powershell
.\tools\test-code-only-runtime.ps1 `
  -NativeDirectory <captured-native-directory> `
  -LoadedBattleAttackOnly -LoadSlotIndex 0 `
  -EvidenceOutput verification\attack-checkpoint-runtime.json
```

For work that depends on a later round, capture that native state once and
reuse the recorded sandbox instead of replaying the story and every preceding
round after each edit:

```powershell
.\tools\test-code-only-runtime.ps1 `
  -NativeDirectory <known-good-native-directory> `
  -ExercisePlaythrough `
  -CapturePlaythroughCheckpointAtRound 3 `
  -CapturePlaythroughCheckpointOnly `
  -EvidenceOutput verification\scenario-round-3-checkpoint.json
```

The evidence contains
`playthrough.playthroughCheckpoint.nativeDirectory`. Point later gates at that
directory with `-ExerciseLoadedBattle`; the original story is not replayed.
`phaseSeconds` records `launch`, `title`, `stage-entry`, `story-to-battle` and
`battle`, so a regression is attributed to the slow boundary instead of being
hidden inside one total duration.

For terminal-state work, capture one reusable checkpoint after the first
scenario objective has fallen but before the last objective is defeated:

```powershell
.\tools\test-code-only-runtime.ps1 `
  -NativeDirectory <known-good-native-directory> `
  -CaptureVictoryEdgeCheckpointOnly `
  -EvidenceOutput verification\first-scenario-victory-edge-checkpoint.json
```

The capture records the isolated directory and the remaining objective unit.
It deliberately waits for every native action-restore and hover-wait to settle
and for the battle input candidate to be republished; a save taken immediately
after lethal damage can reload in the middle of a scripted sequence and is not a
valid checkpoint. Subsequent state-machine changes load that directory once
with `-ExerciseLoadedBattle`, so only the final round and victory transition
run. Run `verify_affected.py` first for every focused source change. The full
scenario is required again only when story setup, round traversal or the
checkpoint format itself changes.

For a faster terminal-state loop, add
`-CaptureVictoryEdgeCheckpointHPThreshold 30`. The same gate then saves one
additional checkpoint after a nonlethal hit reduces the remaining objective to
30 HP or less. Subsequent `-LoadedBattleVictoryBoundaryOnly` runs load directly
before the lethal attack, so they do not replay the earlier attack and
settlement animations. The evidence records `captureTrigger` and
`remainingObjectiveHp`; the full-scenario terminal rule is unchanged.

Runtime control commands run through one persistent process on the game's
hidden desktop by default. Previously every pointer move and click started
several PowerShell processes. Use `-NoPersistentControlHost` only to diagnose
the control host itself.

For a repeated gate, use the caching wrapper. It reruns when the executable,
host library, image, checkpoint directory contents, runner or arguments change,
and otherwise verifies the existing evidence receipt instead of starting the
game again:

```powershell
.\tools\invoke-runtime-acceptance.ps1 `
  -NativeDirectory <captured-native-directory> `
  -LoadedBattleAttackOnly -LoadSlotIndex 0 `
  -EvidenceOutput verification\attack-checkpoint-runtime.json
```

Pass `-NoCache` to force a fresh execution. The cache stores only a receipt and
directory fingerprint under `build-win32`; it never rewrites the acceptance
evidence. The first fingerprint read hashes every shipped resource. Later reads
reuse per-file hashes only when that file's relative path, length and UTC
modification time are unchanged, so a warm resource check does not reread the
full shipped tree.

The direct attack gate intentionally requires an immediately adjacent native
target. If the checkpoint is not attack-ready, it fails early rather than
wandering through unrelated rounds. If a full playthrough fails, the same
`-EvidenceOutput` path now receives a failure record containing the terminal
state, every attack, objective-unit HP snapshots and the trace digest before the
script throws.

A full-scenario gate accepts either authoritative native completion path:

- `state-five-return state=5` without post-encounter processing; or
- the complete `phase-return` -> `process-begin` -> `return` state-two sequence,
  with consecutive phase numbers, matching limit/caller fields, and the final
  `return` record.

Both paths also require at least one real attack and proof that every scenario
objective unit was defeated. A bare state value, an early `phase-return`, or an
unfinished state-two sequence is not completion evidence. State 3, including a
round-limit terminal, is always a failure. The sub-second
`runtime_trace_evidence` test rejects truncated and phase-mismatched state-two
sequences before any native process is launched.

Full-scenario driving has a separate semantic progress watchdog. It keys on
the active candidate, its map position, the priority targets, target positions
and target HP, so render and dialog tracing cannot hide a closed loop. The
default stops after 20 seconds without any of those values changing; use
`-PlaythroughStallTimeoutSeconds` only for a known slower boundary. It also
ends a destination probe as soon as native resource `0x117` opens and returns
without publishing control 1287, instead of waiting for the generic
destination timeout. A failed run now produces the actionable native state
instead of consuming the full `-PlaythroughTimeoutSeconds` allowance.

The default sequence-command dispatcher now connects all 95 command cases
explicitly present in the recovered native switch to their readable handlers.
Commands absent from that switch retain the native out-of-range result, and the
focused dispatcher, sequence-runtime and action-status-selection tests pass.

The action-dialog and action-availability production defaults now call their
verified native behaviours directly. Action rows open through the recovered
row dialog, action images use the original 32-bit argument boundary, the fixed
click sound is no longer misrouted through the RichEdit helper, availability is
read from the unit action record, and adjacent-unit effects and action-command
updates reach their recovered implementations. Focused default-wiring tests
guard every connection; the complete translated binary remains pending on the
separate end-to-end acceptance gates.

Long battle logs can be audited without treating dormant record slots as live
units. The command parses every complete battle-side snapshot, applies the
native overlap predicate (valid coordinates, `action_state != 3`,
`status != 7`) only to collision checks, rejects an active tile collision or
native occupancy mismatch, and requires at least one enemy unit to have
actually changed coordinates. Movement uses its separate native predicate
(valid coordinates, `config == 2`, `action_state != 3`) because configured
records with `status == 7` still move. Movement transitions are reported per
boundary stream and the `begin` stream is the aggregate default, so one
physical move observed at `begin`, `prepared`, `assigned` and `end` is not
counted four times:

```powershell
python tools\audit_battle_side_snapshots.py `
  --trace build-win32\background-logs\<run>.hidden-stderr.log `
  --output verification\battle-side-audit.json
```

`--minimum-enemy-moves 0` is available only for focused diagnostics; the
default `1` prevents a stationary enemy round from satisfying the movement
gate.

The first `AutoDLL.dll` suite contains thirty-two native snapshots covering
the indexed lock acquisition and release paths, dynamic lock-slot creation,
twelve fixed-slot release wrappers, runtime-handle closure, complete lock-table
initialization and two-pass teardown, local-unwind forwarding, the exported
dummy placeholder and the `RtlUnwind` import thunk. Native and
reconstructed execution agree on every emitted lock event, storage cursor,
failure-pointer reset, allocation and cleanup order, runtime-handle transition,
imported unwind arguments, lock-table flags and no-op state transition. Output
SHA-256 is
`58cbdf9c63805e56c7581592faa96abf65b53d5c5771cef9c2d61d7a50f063e5`.

The `AutoDLL.dll` CRT memory suite contains thirteen native snapshots covering
byte filling, narrow-string copy and append, string length and overlapping
forward/backward memory moves. Every returned pointer and buffer byte matches
the shipped image. Output SHA-256 is
`4a64148607ff78a074da86a30daf3c001b4169aa7603f5297ec2668ce347ed29`.

The `AutoDLL.dll` runtime-support suite contains twelve native snapshots. It
covers exact character-state clearing without touching the independent runtime
flag, one-time initialization through the runtime initializer, new-handler
dispatch, maximum-size rejection, first-attempt allocation, runtime-mode retry,
retry acceptance and rejection, and the per-thread error-record offset. Native
execution corrected the allocator model: the requested size is passed to the
underlying memory allocator while a separate runtime mode controls retry
through the installed new handler. All snapshots match with output SHA-256
`bba712008e365ce4ba303d8f9ae262b0f1b3bd961f520779495c72d254024b1c`.

The `AutoDLL.dll` runtime-query suite contains fourteen native snapshots covering
object-header initialization, startup-mode selection, exception-status
inversion under the native lock-8 boundary, containing-record lookup and
security-cookie validation. The
comparison normalizes the initialized vtable to its module-relative offset so
identical behaviour is not obscured by ASLR. Native and reconstructed execution
agree on return values, acquire/query/release ordering, callback events, record
selection offsets and every tested object byte. Output SHA-256 is
`1f7bcf92e02f24e9b1e0dd518585d1e91a136ee7e9fbc2a9588c49aeae3fcebf`.

The `AutoDLL.dll` runtime-dispatch suite contains thirteen native snapshots
covering thread-event forwarding, callback-range traversal with null slots,
C++ exception filtering and the complete four-value exception-code map. The
native runner reproduces the register-supplied callback-range input and confirms
callback order, return propagation and rejection of unrelated exception codes.
Output SHA-256 is
`9bac025931a750ed781499f069b927886256867d47027b4952fa0b1d4f8f4385`.

The `AutoDLL.dll` runtime-foundation suite contains eighteen native snapshots
covering record-arena publication and failure retention, lock-ordered special
allocation and fallback, zero-length normalization, startup-mode-specific
sixteen-byte rounding, the maximum-size boundary, ordinary heap failure, and
new-handler rejection, acceptance and repeated retry. The native runner patches
the shipped heap import and allocation hooks so callback order, requested byte
counts, returned storage offsets and persisted state are compared directly.
Output SHA-256 is
`526964e23b3ccc742adf285bbd0e869b1e7aaa63143bd8b6e3cc327c08446579`.

Thirteen `Koeicda.dll` CRT entry points are differential-verified with four
native snapshots. The suite covers file-I/O locking, nested lock release,
termination argument ordering, per-thread record initialization and the errno
field return address. Output SHA-256 is
`6bc7d2ace134116768d201250c0bc7859ee29601155bfaee51937d8c706fef21`.

Twelve further `Koeicda.dll` runtime entries are differential-verified with
twelve native snapshots. They cover runtime-check enumeration, heap-mode
selection, exact SBCS field clearing, three unlock aliases, exit-handler
registration, new-handler dispatch, retrying allocation, runtime-mode malloc,
the fastcall security-cookie check and the `RtlUnwind` thunk. The native run
also corrected the heap layout: type is at `0x10008920`, version is at
`0x1000892C`. Output SHA-256 is
`cb38eb85e5bfeb521cbf6d4c026945249f53d1fcdc2d2255a591973057a0aacb`.

The seven-slot monetary locale release at `0x10004B0E`, the locked exit-handler append at
`0x10002805`, the process-environment conversion at `0x10001C4A`, the small-block region
append at `0x10003330`, the small-block group allocation at `0x100033E7`, the small-block
block resize at `0x100034ED`, the small-block block allocation at `0x100037CC`, the
small-block block release at `0x10003018`, the locale-time
record release at `0x1000491F`, the Koeicda local-unwind walker at `0x100041C2`, the Koeicda
CRT message-box wrapper at `0x10004497`, and the complete
locale-information release at `0x100028F7` are differential-verified. The locale
thread-locale reference update at `0x100029C7`, the locale
character classifier at `0x10005C45`, the SBCS case-table rebuild at
`0x10002B1B`, the locked multibyte code-page installer at `0x10002CA7` and
locale-aware `_atol` at `0x100059B1` are also covered by native snapshots.
Native execution corrected the monetary pointer layout, which begins at allocation offset
`0x0C`, and the exit-handler call convention, whose handler arrives in `EDI`. The environment
suite proves first-use multibyte initialization, assignment filtering, stable source ordering,
pointer-table and string-allocation failure retention, original-block release only after a
complete conversion, and the initialized flag transition. The region vectors cover table growth,
descriptor and virtual-allocation failure cleanup, sentinel initialization and append ordering.
The locale-time vector proves all forty-three release calls preserve the native non-sequential
slot order. The locale-information vectors independently cover owned release, all five default
aliases, shared, numeric, category and time reference suppression, and null category state. The
thread-locale vectors cover a no-op default record, null-to-default installation, decrementing
and incrementing every reference level, release after the old root reaches zero, and suppression
of the native static fallback object. The distinct `+0x4C` time-reference marker and `+0x50`
owned time allocation are preserved separately.
character vectors cover direct word-table classification, lead-byte multibyte conversion and
bridge failure. The SBCS case-table vectors cover exact `GetCPInfo` success checking, ASCII and
code-page case mappings, classification bits and lead-byte ranges rewritten as spaces before the
classification bridge. The decimal parser vectors cover whitespace, signs, minimum signed value
and unsigned wraparound. The multibyte vectors cover a packaged 936 table, dynamic single-byte and
lead-byte paths, exact `GetCPInfo` failure return, automatic fallback and code-page zero. The
code-page installer vectors cover already-active pages, `GetOEMCP`, `GetACP`, the process ANSI
page, cache reuse and replacement, allocation failure, and failed-install release versus retained
cache blocks. The Koeicda runtime suite now contains 264 vectors. Its 258 non-`onexit` vectors
pass together with output SHA-256
`cb6f05aa80548d354ad2f0142fcc15a164213a36dab142a86aaf2aa211d3375e`; the five dedicated
local-unwind vectors also pass in isolation with output SHA-256
`e83ee9ab7f91c86c3cff6482d16862a06e45b41c76a385484df0c73d7b85c112`. The six legacy
`onexit` detour vectors are isolated because the local Frida worker access-violates while
swapping the pre-existing exit-handler hook; that host failure reproduces on the parent
checkpoint and is independent of the local-unwind implementation.
Sixteen focused structured-exception vectors prove the byte-exact exception prolog and
epilog, registration alignment and stack checks, ordered scope validation, image-section
checks, validated-page cache insertion, reuse and movement, contention behavior and
thread-context redirection. They match the shipped executable with output SHA-256
`f5a9c81950ecdaa29b456a01605b9fa49d611f21e9e81a3534f7789ef97afbb1`.
The small-block allocator itself passes ten focused snapshots with output SHA-256
`7c241d1c9c812e3f5707b30f3b6f3dd1a128e331b2b75775711f83944718f4ff`.
The Koeicda CRT message-box suite contains ten native snapshots. It verifies lazy
`user32.dll` procedure resolution, active-window and popup-owner selection, the
heap-mode-two window-station query, invisible-station flag selection for pre-version-four
and later runtimes, retained high message-box bits, absent procedures, and preloaded caches.
All snapshots match with output SHA-256
`74b541a7d9451c327c42bf1ade7cd7178c5206c6f81aad3e6fe9902096116780`.

The Koeicda CRT reallocation suite contains fifteen native snapshots. It verifies
null-input allocation, zero-size release, direct `HeapReAlloc`, heap-mode-three
small-block resize and copy paths, normalized fallback requests, region
re-resolution, allocation and copy failures, and new-handler retry and rejection.
Native execution corrected both the unlock-before-`HeapReAlloc` ordering and the
retained normalized request passed to a retry handler. All snapshots match with
output SHA-256
`816dbf3fd5dc07b97d96729647160c2cce1389ce86bd6b5aa55a275e368d792d`.

The Koeicda stack-probe suite contains eight native snapshots. It verifies the
single-instruction sub-page path, guarded page-by-page descent and the final
partial-page touch for zero, boundary and multi-page requests. All snapshots
match with output SHA-256
`422241701e269d7454461110d513851cb87bb184cb404b6a76319df7c123583d`.

The Koeicda thread-record teardown suite contains eight native snapshots. It
verifies the six owned-block releases, initializer-address exception, temporary
reference decrement and sentinel retention, lock 13 and lock 12 ordering,
locale nested-reference decrements, default and static locale retention,
non-default locale release and final record release. All snapshots match with
output SHA-256
`1e2f7d54ecbda720057168a664b513f244368013d4acb387afa11b75f5cee0e7`.

The Koeicda multithreading suite contains seven native snapshots. It verifies
lock-table failure, absent kernel32 module, direct FLS resolution, the TLS
fallback selected by a missing `FlsGetValue`, FLS index allocation failure,
thread-record allocation failure and FLS installation failure. The successful
paths check the resolved entry slots and every byte of the initialized 0x8C-byte
thread record. All snapshots match with output SHA-256
`d57cb836305096acad90f858e53c7c2a939c5fac66b292c890f51799b3ab68df`.

The Koeicda security-error suite contains six native snapshots. It verifies the
custom handler path, missing and short module paths, unknown-security text,
the 49-character truncation boundary and a long truncated path. The native run
confirms both handler arguments, the fixed `Microsoft Visual C++ Runtime
Library` caption, message-box type `0x12010`, the unknown-program fallback and
exit code three. All snapshots match with output SHA-256
`1881e8bcdc67df1bfe20023b4db4e567392e042efd0409046eee12d21ae2a899`.

```powershell
python tools\run_koeicda_security_error_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_security_error_probe.exe `
  --output reference\manifests\koeicda-security-error-differential.json
```

The Koeicda environment-string suite contains eleven native snapshots. It
verifies successful Wide conversion, ANSI fallback with and without
`ERROR_CALL_NOT_IMPLEMENTED`, both cached modes, an unavailable cached Wide
block, an invalid cached mode, both conversion failures and both allocation
failures. All snapshots match with output SHA-256
`e12019655c33101c468fe613ccf61b15e5b9d02ee9e32e46bdb3a2a152c01bb6`.

```powershell
python tools\run_koeicda_environment_strings_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_environment_strings_probe.exe `
  --output reference\manifests\koeicda-environment-strings-differential.json
```

The Koeicda command-line parser is differential-verified with 27 native
snapshots. Unlike the Main module's tokenizer, this CRT revision omits every
quote encountered while scanning the first argument, including an escaped
quote, and only applies backslash pairing after the first delimiter. The suite
covers ordinary and quoted tokens, empty input, all optional outputs,
whitespace, doubled and unmatched quotes, every backslash/quote parity,
embedded quotes and DBCS pairs. All snapshots match with output SHA-256
`cc8ea69751416909debce5a84aba4333a45f48355b9536c8519e879cf5cd2ffa`.

```powershell
python tools\run_koeicda_command_line_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_command_line_probe.exe `
  --output reference\manifests\koeicda-command-line-differential.json
```

The Koeicda argument-vector initializer `__setargv` is differential-verified
with nine native snapshots. It covers first-use multibyte initialization, a
supplied command line, null and empty process-command fallback to the module
path, the initializer's single allocation, allocation failure, the measured
argv/string layout, every parser quote path and the 0x104-byte module-path
boundary. All snapshots match with output SHA-256
`dd611890f6c18a70860cd149db8f412e0132a15ad42369e77736481bbbccdf26`.

```powershell
python tools\run_koeicda_setargv_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_setargv_probe.exe `
  --output reference\manifests\koeicda-setargv-differential.json
```

The Koeicda stack-guard recovery entry `__resetstkoflw` is
differential-verified with ten native snapshots. The suite covers query and
system-information failure, heap type one and three extent selection, the
reserved-limit rejection, committed-region walking, an existing guard page,
base-address edge cases, ignored commit completion and both `VirtualProtect`
results. All snapshots match with output SHA-256
`a4fd5f2fb9a21e46eab690b04b28e8405eed17d4b14f56836ced8b07089117d3`.

```powershell
python tools\run_koeicda_stack_overflow_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_stack_overflow_probe.exe `
  --output reference\manifests\koeicda-stack-overflow-differential.json
```

The Koeicda process-exit entry `_doexit` is differential-verified with seven
native snapshots. The suite covers ordinary termination, empty and sparse
reverse handler walks, skipped handlers, retained-lock return, already-started
immediate termination and nonzero termination mode. It verifies lock eight,
both terminator ranges, the final below-base handler cursor, shutdown state,
exit status, retained mode and both lock-release branches. All snapshots match
with output SHA-256
`a87fdc00f13a81c4c97ae8cf6495da79c1f9e276019d86f06f75711884dfaf64`.

```powershell
python tools\run_koeicda_exit_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_exit_probe.exe `
  --output reference\manifests\koeicda-exit-differential.json
```

The Koeicda process CRT initializer `__CRT_INIT@12` is differential-verified
with eighteen native snapshots. The suite covers every DllMain reason,
nonpositive and active process reference counts, shutdown suppression,
version-query and heap/multithreading failures, I/O and every later
initialization failure with the exact teardown prefix, both platform build
encodings, unknown reasons and thread-record allocation, installation,
initialization, field-writing and failure cleanup. All snapshots match with
output SHA-256
`218823192d76537a11076823e80051b0b815d86b56ceb66ca5e1361a9cb2dcb8`.

```powershell
python tools\run_koeicda_crt_init_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_crt_init_probe.exe `
  --output reference\manifests\koeicda-crt-init-differential.json
```

The Koeicda `___DllMainCRTStartup` dispatcher is differential-verified with
twenty-two native snapshots. The suite covers zero-reference process detach,
negative retained counts, all process, thread and detach branches, absent,
successful and failing registered callbacks, initial CRT failures, a failed
reason-one fixed DLL-main call with its ignored rollback result, teardown CRT
failure and callback replacement, and both unknown and all-ones reasons. It
checks every instance, reason and reserved-argument forwarding event and the
exact callback, CRT and fixed-target order. All snapshots match with output
SHA-256
`6414ef0e1499ef4a3b621d6e35fdc11ae70bbae0014d85658a5a9fdee760cd74`.

```powershell
python tools\run_koeicda_dll_main_crt_startup_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_dll_main_crt_startup_probe.exe `
  --output reference\manifests\koeicda-dll-main-crt-startup-differential.json
```

The Koeicda I/O initializer `__ioinit` is differential-verified with thirteen
native snapshots. Coverage includes ordinary standard streams, inherited
handle filtering, pipe inheritance without a file-type query, growth across the
first 32-entry block, growth allocation failure, the full 0x800-entry capacity
boundary, first-allocation failure, and critical-section failures during both
inherited and standard-stream setup. The CRT process initializer now calls this
differential-verified implementation instead of its temporary success stub.
All snapshots match with output SHA-256
`d2dc73fb23b9cdc8a9c8cca065a450df9fcf6a6efa30438819a1486991830a24`.

```powershell
python tools\run_koeicda_io_init_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_io_init_probe.exe `
  --output reference\manifests\koeicda-io-init-differential.json
```

The Koeicda runtime-message writer `__NMSG_WRITE` is differential-verified
with twenty-nine native snapshots. Coverage includes all fixed messages,
unknown identifiers, direct diagnostic and graphical modes, the exceptional
0xFC path, path-query failure and the exact length-59, length-60 and longer
prefix-replacement boundaries. The runtime's default message writer now
delegates to this implementation. All snapshots match with output SHA-256
`acabeb09ac8a7f51ac06db281e92827409802da149f7f829655bc263a03a65df`.

```powershell
python tools\run_koeicda_runtime_message_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_runtime_message_probe.exe `
  --output reference\manifests\koeicda-runtime-message-differential.json
```

The Koeicda structured-exception filter `__XcptFilter` is differential-verified
with fifteen native snapshots. The suite covers registered and missing records,
zero and sentinel payloads, ordinary callbacks, temporary exception-pointer
publication, every floating-point selector mapping, configured payload clearing,
restoration and the native unhandled-exception fallback. The runtime exception
filter slot now delegates to this implementation. All snapshots match with output
SHA-256
`1b1a9d8fee95a25099474053b2866791587749a4789187398bec43eaa7c869db`.

```powershell
python tools\run_koeicda_exception_filter_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_exception_filter_probe.exe `
  --output reference\manifests\koeicda-exception-filter-differential.json
```

The Koeicda code-page converter `___convertcp` is differential-verified with
eighteen native snapshots. Coverage includes equal and single-byte code pages,
multibyte source and destination pages, automatic and explicit lengths,
caller-owned output buffers, duplicated API queries, allocation and conversion
failures, source-length updates and a large temporary conversion. Native
execution confirmed the CRT's historical reuse of the queried multibyte extent
as the following conversion's wide-character count. All snapshots match with
output SHA-256
`e836c11cac854329a38d74f670cd3c36675970f6854bcff811ccb233ddaaffa1`.

```powershell
python tools\run_koeicda_convert_code_page_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_convert_code_page_probe.exe `
  --output reference\manifests\koeicda-convert-code-page-differential.json
```

The Koeicda ANSI string-classification wrapper `___crtGetStringTypeA` is
differential-verified with fifteen native snapshots. Coverage includes wide and
ANSI capability modes, unresolved and unknown cache states, empty-string probing,
the native 0x78 fallback error, default locale and code-page substitution,
caller character-type output, ANSI code-page conversion and cleanup, query and
conversion failures, and the distinction between query flags and the fixed flag
1 used by the second conversion. The runtime `get_string_type` default slot now
delegates to this implementation. All snapshots match with output SHA-256
`36acb244f475c2fdf94079e8a9e045dd382cb6b29a24516d2c9345750ce95f98`.

```powershell
python tools\run_koeicda_get_string_type_a_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_get_string_type_a_probe.exe `
  --output reference\manifests\koeicda-get-string-type-a-differential.json
```

The Koeicda ANSI string-mapping wrapper `___crtLCMapStringA` is
differential-verified with twenty native snapshots. Coverage includes wide and
ANSI capability modes, direct ANSI pages, cross-code-page conversion,
sort-key output and capacity rejection, embedded NUL truncation, default
locale and code-page substitution, temporary-allocation and conversion
failures, and native cleanup ordering. Native execution confirmed that the
sort-key output failure returns the earlier queried count, while the ANSI
map-query failure returns an uninitialized stack dword that changes between
runs; that undefined field is explicitly excluded while every defined field is
compared. The runtime `map_string` default slot now delegates to this
implementation. All defined snapshots match with output SHA-256
`7fe0ce683a5c4e4c44250cc3ab635ea505e464f828a744ad1599d6f41a12fd80`.

```powershell
python tools\run_koeicda_lcmap_string_a_differential.py `
  --dll C:\Users\40902\Desktop\caocaozhuan-remake\Koeicda.dll `
  --host build-win32\Release\dll_module_host.exe `
  --cxx-probe build-win32\Release\koeicda_lcmap_string_a_probe.exe `
  --output reference\manifests\koeicda-lcmap-string-a-differential.json
```

Fresh-session initialization `initialize_fresh_game_session` is
differential-verified with four native snapshots. The quiet worker covers the
complete reset sequence from action, status and sound teardown through state
field clearing, logo and menu rendering, palette restoration, all 250 condition
records, all 115 unit records, configured-unit preparation, map-camera setup,
cursor and window refresh, map-origin selection and final action teardown. The
snapshots also cover no-window, fully populated window context and boundary
counts. Native execution corrected the logo resource argument order to
`(object, 0, 0, 4)`. Output SHA-256 is
`323d7eba5840a2b9786719ea9621899bbc5109eabd8a5e0ef8ef90ea4785d1ba`.

```powershell
python tools\run_fresh_game_session_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\fresh_game_session_probe.exe `
  --output verification\fresh-game-session.json
```

Saved-session restoration `restore_saved_game_session` is differential-verified
with three native snapshots. It preserves the loaded unit table while rebuilding
presentation, sound, camera and map state, conditionally reapplying the current
session mode, preparing every configured movement image, selecting the first
configured unit, refreshing the viewport and returning the masked action-record
destructor value. The native worker covers mode equality and replacement,
maximized and ordinary status words, zero and full unit counts, signed
rectangles, sound-state forwarding and boundary selection words. Native
execution confirmed the conditional mode-marker branch, the five-tick final
wait and the low-byte masking of the destructor return. Output SHA-256 is
`8d81892b4fd225ed65990033a62bdc3ecc0dd7d5d8da2f96323385b4184a096e`.

```powershell
python tools\run_saved_game_session_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\saved_game_session_probe.exe `
  --output verification\saved-game-session.json
```

The active battle-round body `execute_active_battle_round` is
differential-verified with twelve native snapshots. The quiet native worker
covers both auto-save exits, all 35 friendly records, cursor and occupant
changes, timing/message ordering, action gate and selection paths, the state
five/six transitions, round action dialog, inactive-unit cleanup, spent-mask
rescan and both status-UI restoration paths.

The battle-side scanner `execute_battle_side_round` is differential-verified
with twelve native snapshots. It covers the friendly and enemy phases,
phase-specific action setup and damage settlement, both unit ranges, selection
state filtering, map-input blocking, action dispatch, cleanup, map refresh,
interrupts and the nonzero dispatch request that reassigns the current side's
action order and restarts its scan. Output SHA-256 is
`a6e47105045cbce54ee5ef0a50406d296ad7471c026fc50639fb5169dba4439d`.

The staged battle-unit builder `build_battle_unit_records` passes three native
snapshots. The quiet worker executes the shipped resource probe, progress load,
source lookup and all initialization helpers while covering an empty scan,
ordinary units, a skipped sentinel, both friendly configuration paths and all
remaining units. It verifies the three independent byte cursors, every full
growth and score operation, commit arguments and call ordering. Native execution
confirmed that selector byte `0x0C` and the word at `0x0E` are passed to commit
together, with that word also supplying both byte coordinate arguments. Output
SHA-256 is
`24a09ca2f4459943815450bef18de4932fedcb73ab8c318c3471606407b8f7b6`.

```powershell
python tools\run_battle_unit_record_build_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_unit_record_build_probe.exe `
  --output verification\battle-unit-record-build.json
```

The battle action-order assignment `assign_battle_action_order` passes twelve
native snapshots. The quiet worker executes the shipped routine while
redirecting configuration, coordinate, tile-action, affordability, range,
action-class, class-mapping, source-class, physical-class and order accessors.
Coverage includes both scan boundaries, reset-only ranges, configuration
rejection, every one of the six priority passes, short-circuit failures,
rejected class nine and cumulative numbering across passes. Native execution
confirmed the common order read is delayed until after each pass predicate,
the action-range and class mapping order in the third pass, and the fallback
pass assigning every configured byte still equal to FF. Output SHA-256 is
`cdfe41dc7b7946abe6686b9ed53bc0fae953cd6cc9076ab43fa9c0a25620ddf6`.

```powershell
python tools\run_battle_action_order_assignment_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_action_order_assignment_probe.exe `
  --output verification\battle-action-order-assignment.json
```

The battle status-row renderer `render_battle_status_row` passes twelve native
snapshots. The quiet worker executes the shipped control-row routine while
redirecting record lookup, preparation, unit fields, class text, status
predicates, text colour, ImageList drawing, text drawing and formatting.
Coverage includes an empty row, all three entry kinds, all four style values,
predicate short-circuiting, null and non-null ImageLists, negative coordinates
and 32-bit width wrapping. Native execution corrected the dedicated class-name
pointer table and confirmed the exact row-message, rectangle and format order.
Output SHA-256 is
`5927b03df64c3bc56e345053c18c989bc27beb448d6b5c8aadfb599e065a5272`.

```powershell
python tools\run_battle_status_row_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_status_row_render_probe.exe `
  --output verification\battle-status-row-render.json
```

The map hover popup `update_map_hover_popup` passes seventeen native snapshots.
Coverage verifies the complete positioning control flow: text and action-state
rejection, client bounds, interaction cancellation, unchanged anchored text,
body width, map-right and top-edge placement, fixed-window movement, marker
transitions, text copying and show/update ordering.
The production dependency reads the native frame-height global dynamically;
its `.data` default is asserted as `0x14`, matching the recovered
`0x0048687C` value instead of relying on a test-only substitution.

The action target selection and move-confirmation routine
`select_action_target_and_apply_movement` passes 21 native snapshots. Coverage
includes all four immediate rejection modes, cancellation, one-step and
multi-step routes, diagonal movement, same-side occupancy, global flag-eight
dispatch and blocking, invalid-cell and blocked messages, and an invalid
neighbor followed by a valid route step. Native execution corrected three ABI
and branch details: mask 8 belongs to record byte `+0x1E` while mask 2 belongs
to `+0x0D`; path search receives the source coordinate first and the selected
destination second; and empty or empty-cell targets use the blocked-message
address while occupied valid cells use the invalid-selection address. Output
SHA-256 is
`c0918780eb1fe4d2756bd08d40c6e54f152b6e3ad0d4c8761c72fcb45a008c67`.

The selected-unit action transaction `execute_selected_unit_action` now passes
eight native snapshots. Its coverage includes target rejection, cancellation
after movement, pre-set completion, unit-local and neighboring action scans,
and all three interactive action dispatchers followed by cancellation or
completion. Native execution corrected the unit-local path so it computes the
action-record index directly, confirmed the extra completion query after input
`0xFF`, and preserved the repeated class, marker and action-index reads required
by nonzero neighbor markers. Output SHA-256 is
`860c93aa2bf756af351cbe4988035b4fd937705c0904b7d6a33e737185163dc8`.

```powershell
python tools\run_selected_unit_action_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\selected_unit_action_probe.exe `
  --output verification\selected-unit-action.json
```

The positioned sequence text renderer `draw_positioned_sequence_text` now has
eleven native snapshots that execute the shipped renderer itself rather than
replacing it. Coverage includes the empty path, byte advancement, optional
second-line reset, zero-first and past-last-line resets, all five transition
frames, action modes zero/one/two, hover mode and multi-byte renderer
consumption. The differential exposed and corrected two native-call errors: the
last-line reset draws the bitmap instead of capturing it, and every transition
frame repeats its pixel lookup after tinting before drawing. Output SHA-256 is
`ce191169abe81cb3136dd456caddc6b4c1e2ad7e8e7cc030dce57d7267b051de`.

```powershell
python tools\run_positioned_sequence_text_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\positioned_sequence_text_render_probe.exe `
  --output verification\positioned-sequence-text-render.json
```

The action visual initializer `initialize_action_visual_layout` passes twelve
native snapshots. Coverage includes rejected activation, dimensions above and
at the boundary, zero and minimum-wrapped heights, repeated metric queries,
overflowed and equal clamp thresholds, header and status copies, and high
panel and auxiliary state results. Every ordered callback and final object
field matches the original executable. Output SHA-256 is
`422178bbaee9bd8ed97b19f318112df009d93bf9b6e7023494a7b7d88d779696`.

The action slot initializer `initialize_action_slot_layout` passes twelve
native snapshots. Coverage includes selection result truncation to its low
byte, the FF rejection path, validation rejection, an empty candidate list,
available and unavailable candidate visuals, repeated score queries only when
a larger result appears, equality and preserved maxima, mixed candidate lists,
the high action record pointer and sentinel termination. Every ordered callback
and all 116 slot bytes, availability bytes, score dwords and final completion
flags match the original executable. Output SHA-256 is
`80385ffba3f6b38d9d2b2fc79389f29710a8c61593d7ab5017a79477c83590d4`.

The action-choice presentation `prepare_action_choice_presentation` passes 35
native snapshots. Coverage includes the scene-frame modulo branches, every
action icon selector and its indicators, signed availability comparisons,
available and unavailable image rendering, two independent coordinate reads,
the zero-capacity wait, all four attack/movement class forms, clamped default
values, target-marker and configuration sound gates, and multiple candidates
with wrapped index advancement. Every ordered dependency call, argument,
pointer identity and final candidate byte matches the original executable.
Output SHA-256 is
`bd1370fd25f0d983ac2b9ae3c500649d031d52d61eee6fca6a9dea0216de13b6`.

The selected-action cost preview `apply_action_cost_preview` passes 20 native
snapshots. Coverage includes disabled activation, all default speed/movement
relations, marker divisors with and without remainders, the 0x14 and 0x16
clamp and repeated-read paths, signed threshold comparisons, 32-bit wrapped
differences, the FF class fallback, and independent score caps and digit
updates. Every ordered dependency call, full argument, pointer identity, card
delta, cap value and final action toggle matches the original executable.
Output SHA-256 is
`949581afe0da514e4de76c8ccb007a4255c855ad42e1c9d314b99b191c393422`.

The action candidate initializer `initialize_action_candidate_values` passes 12
native snapshots. Coverage includes FF selection, validation rejection, an
empty list, zero and nonzero candidate scores, independent maximum fields,
effect and condition equality, repeated larger-result reads, high dword values,
and five consecutive candidates. Every ordered dependency call, argument,
fixed record pointer, final score, availability byte, maximum, weight and
enabled dword matches the original executable. Output SHA-256 is
`cd66d3560fb4ae86ab62f1d96f49fcc0e2d16b10c93edfa4e30a708de889f9e6`.

The probabilistic action candidate initializer
`initialize_probabilistic_action_candidate_values` passes 13 native snapshots.
Coverage includes FF selection, validation rejection, an empty list, zero and
nonzero stack parameters, all parameter bits set, mixed probability results,
independent stored maxima, repeated effect and condition reads, equality,
preserved larger maxima, high unsigned values, unchanged score dwords, and
five consecutive candidates. Native execution corrected the two mode-parameter
positions: byte `+0x2C9` is the range argument and the parameter-derived mode is
the interaction argument to unit selection. Every ordered dependency call,
argument, fixed record pointer, availability byte, maximum, weight and enabled
dword matches the original executable. Output SHA-256 is
`92f81beae766904ad9759154aaad7c8dd43eb0a4143f26f927a62ff28f5fbeeb`.

The scored probabilistic initializer
`initialize_scored_probabilistic_action_candidate_values` passes 13 native
snapshots. Coverage includes FF selection, validation rejection, an empty list,
zero and nonzero parameters, all parameter bits, successful and failed
probabilities, mixed candidate lists, individual action indices and scores,
repeated effect and condition queries, equality and preserved maxima, high
unsigned values, unchanged disabled chain endpoints and five consecutive
candidates. Native execution confirms that a failed availability probability
does not skip scoring or maximum updates. Every ordered dependency call,
argument, fixed record pointer, candidate score, availability byte, maximum,
weight and enabled dword matches the original executable. Output SHA-256 is
`b31e424cc83a3d42cb794cdf0d498ee4dab07c4913ee7615c7664addbea02750`.

The negative action candidate initializer
`initialize_negative_action_candidate_values` passes 12 native snapshots.
Coverage includes FF selection, validation rejection, an empty list, immediate
candidate scoring, 32-bit wrap and high-bit negation, copied availability,
repeated effect and condition queries, equality and preserved maxima, high
unsigned values, duplicate and five consecutive candidates, and clearing the
three trailing enabled bytes. Native execution corrected the candidate source
argument to the complete 32-bit `CONCAT31` value composed from the object
pointer's upper 24 bits and source byte `+0x01`. Every ordered dependency call,
argument, fixed unit pointer, negated score, availability byte, maximum,
weight and enabled dword matches the original executable. Output SHA-256 is
`31706f55b99412da90216894cc0b85e81826926c509c218a1db608ca967c8895`.

The randomized action candidate initializer
`initialize_randomized_action_candidate_values` passes 17 native snapshots.
Coverage includes FF selection, validation rejection, an empty candidate list,
every random branch from zero through seven, the fixed class used by branch
four, positive and negated zero, high unsigned scores, mixed candidate lists,
duplicate negative candidates, strict effect and condition maxima with repeated
queries, equality and preserved maxima. Native execution corrected the branch
seven source value: its high word is zero, so the candidate action value
receives source byte `+0x01` as a full dword rather than the object pointer's
upper 24 bits. Every ordered dependency call, hidden receiver, fixed unit and
action pointer, score, class byte, maximum, weight and enabled dword matches the
shipped executable. Output SHA-256 is
`4693f458a2696644c83ce585f0a6cd6f01183eb68bb2ff1b874c941a116227b3`.

The C++ catch-object pointer adjustment primitive `indexed_member_address`
passes eight native snapshots. It adds
the non-virtual base offset, then for a nonnegative virtual-base index reads
the base pointer from the object, loads a signed displacement through that
pointer and adds both values with native 32-bit wrapping. Coverage includes
negative indices, zero and positive offsets and displacements, negative values,
address wrap and all-ones inputs. Output SHA-256 is
`541a13f26e111f5bb6bec45ec970961c21316f549aa1619976b3283a6577a785`.

The C++ exception-object destructor dispatch primitive
`destruct_cpp_exception_object` passes eight native snapshots. It reads the
destructor from the type descriptor at `ExceptionInformation[2] + 4`, passes
`ExceptionInformation[1]` in ECX, preserves the callback's complete EAX value,
and skips the call for a missing type or destructor. Native execution exposed
that a null exception record returns the incoming `FS:[0]` registration rather
than zero; the differential normalises that pointer as `PREVIOUS`. Coverage
includes null records, null destructor entries, zero and high-bit object values,
all-ones values and distinct callback results, with the registration restored
after every returning invocation. Output SHA-256 is
`f945a954ab8bfc27e4d472ad15615dda55bf961bb96520b44442570bad9b23ec`.

The same-side action candidate initializer
`initialize_same_side_action_candidates` passes 15 native snapshots. Coverage
includes class, side and condition rejection, empty, single, mixed and
five-candidate lists, zero and nonzero probability, score and condition strict
maxima with repeated reads, equality and preserved values, high unsigned and
negative scores, copied availability, indices zero and 0x72, the fastcall 500
cap and action-property ordering. Native execution confirmed that the condition
and property calls receive the complete pointer/byte-composed action dword,
that candidate values receive the separately composed source byte, and that
the 500 cap receives its candidate argument in EDX. Every ordered callback,
fixed record pointer, class byte, score, maximum, weight and enabled dword
matches the shipped executable. Output SHA-256 is
`de1ce46f2c59bd51a62dec6035a3394114b20d4a4cc4e4de1a457ad005c5c11f`.

The selected action display initializer
`initialize_selected_action_display` passes 8 native snapshots. Coverage
includes action classes 3A, 3B and 3C with their three direction requests and
class bytes, the unknown-action resource path, equal and unequal current
directions, high resource handles, accepted and rejected record appends, both
rendering and sound/weather branches, and direct effect and condition
replacement. Native execution confirmed that the hidden record addition uses
source byte `+0x01` and the render loop receives `(context=0, finalize=1)`.
Every ordered dependency call, fixed pointer, argument and final field matches
the original executable. Output SHA-256 is
`f5b4409242441859096637ed7aaab07a96dadd3febd155a07a5bdd3d8218f8c3`.

```powershell
python tools\run_prepare_action_choice_presentation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\prepare_action_choice_presentation_probe.exe `
  --output verification\prepare-action-choice-presentation.json
```

```powershell
python tools\run_apply_action_cost_preview_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\apply_action_cost_preview_probe.exe `
  --output verification\apply-action-cost-preview.json
```

```powershell
python tools\run_initialize_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_action_candidate_values_probe.exe `
  --output verification\initialize-action-candidate-values.json
```

```powershell
python tools\run_initialize_probabilistic_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_probabilistic_action_candidate_values_probe.exe `
  --output verification\initialize-probabilistic-action-candidate-values.json
```

```powershell
python tools\run_initialize_scored_probabilistic_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_scored_probabilistic_action_candidate_values_probe.exe `
  --output verification\initialize-scored-probabilistic-action-candidate-values.json
```

```powershell
python tools\run_initialize_negative_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_negative_action_candidate_values_probe.exe `
  --output verification\initialize-negative-action-candidate-values.json
```

```powershell
python tools\run_initialize_selected_action_display_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\initialize_selected_action_display_probe.exe `
  --output verification\initialize-selected-action-display.json
```

The startup interaction loop `run_startup_interaction_loop` passes fourteen
native snapshots. Coverage includes every configuration mode, the unknown-mode
fallthrough, compact-text and loyalty refresh with zero and nonzero session
content, mode dispatch masking, repeated editor retries, every editor cleanup
result, fixed-scene servicing and the terminating `0x6C` mask. Every ordered
callback and final transition byte matches the original executable. Output
SHA-256 is
`f09244ac014be0d1386498ac1daf78248944b068191dce4a5ceeba661978e326`.

The complete action unit update `complete_action_unit_update` passes twelve
native snapshots. The worker executes the shipped fastcall routine
while recording action-score selection, status and mask reads, action-scope
rebuild, coordinate copies, route/fill/range/path callbacks, movement commit,
neighbour selection, action-panel launch, special-action marking and global
route state. Coverage includes all three early-return gates, the direct and
alternate route branches, matching, nonmatching and scrolling range results,
selected and absent targets, every status class through four, the above-four
fallback and special action `0x39`. Every ordered event and final unit/global
byte matches the original executable. Output SHA-256 is
`b18e31435db0e86e15ad42afcf130838b748a99e25c250c9a10bca2b7ea17751`.

The display-format initializer `initialize_display_format_state` is now
differential-verified with eight native snapshots. The suite covers standard,
compact, non-zero-pair, maximum-pair, high, zero, wide-only and tall-only
dimensions. Every snapshot compares the ordered surface, dimension, pair and
mode events together with all thirteen fixed state addresses. Output SHA-256 is
`001dd1514559b31769043a6588bad966750d40190d4a9efe8e8a66aa764f635c`.

```powershell
python tools\run_display_format_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\display_format_state_probe.exe `
  --output verification\display-format-state.json
```

The character-glyph renderer `draw_character_glyph` is now
differential-verified with 102 native snapshots. Coverage includes every row of
the original 0x0048ECF8 ASCII bitmap table, both double-byte lead boundaries,
both paired-byte stretch modes, signed coordinates, the in/out width behavior
for unsupported bytes and the three secondary-surface globals in assembly
order. Every rendered bitmap byte matches. Output SHA-256 is
`d1c4b0dfa6661c7472e6a13472c62a01fbb7f380cc06879b822fc3c1478293e0`.

```powershell
python tools\run_draw_character_glyph_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\draw_character_glyph_probe.exe `
  --output verification\draw-character-glyph.json
```

The scene status-selection update `refresh_scene_status_selection` is now
differential-verified with nine native snapshots. The suite covers the complete
query early return, unchanged and changed scene status, non-one and low-word-one
resource results, consumed triggers, the 0x80 index boundary, zero-extended
0xFFFF, a real selected record and the 0xFFFF record sentinel. Every snapshot
compares the ordered status, record, pair, save/restore, render, window and
transition events with all fixed status words. Output SHA-256 is
`3e779e9fb06f67e9678a860e6db5b801800ee22c5879864e1d547ec8af0f65e2`.

```powershell
python tools\run_scene_status_selection_update_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\scene_status_selection_update_probe.exe `
  --output verification\scene-status-selection-update.json
```

The cursor status selection `refresh_status_record_under_cursor` is now
differential-verified with fourteen native snapshots. Coverage includes the scene
gate and zero-count exits, reverse pointer-table order, class `0x3000` skips,
the coordinate sentinel pair, a single `0xFFFF` coordinate, signed negative
coordinates with word-wrapped edges, inclusive right and bottom edges, one-word
outside misses, lookup failure and successful source/cursor publication. Every
ordered helper call and final fixed word matches the original executable.
Output SHA-256 is
`ebc4e5855597532dd1f51951eb4d73c2ec93252a3940c14e82da88407456d7ae`.

```powershell
python tools\run_status_record_cursor_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_record_cursor_selection_probe.exe `
  --output verification\status-record-cursor-selection.json
```

The active-owner message box wrapper `show_owner_relative_message_box` is now
differential-verified with ten native snapshots and two invocations per vector.
Coverage includes lazy loading and caching, failed library and MessageBoxA
resolution, either owner procedure missing, zero active and popup handles,
preloaded procedure caches, high-bit handles and the full signed MessageBox
result. Output SHA-256 is
`e614c965aeeef03d1000a01e0ee49561f28ccba790df3e9e35e0c669f1e44f68`.

```powershell
python tools\run_owner_message_box_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\owner_message_box_probe.exe `
  --output verification\owner-message-box.json
```

The candidate action command `dispatch_action_candidate_choice_command` is
differential-verified with 21 native snapshots. Coverage includes every
selector-order sentinel, both `0xFFFF` normalizations, the mode-three gate,
configuration type-three nested lookup, the index-fifteen boundary, mode-zero
identity fallback, byte truncation of all three commit fields and every path
that intentionally leaves the candidate uncommitted. Output SHA-256 is
`c05f0f8ef343c3b5254665365c734441d6a95065c8eeabbab359fb7196c5ebdb`.

```powershell
python tools\run_action_candidate_choice_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_choice_command_probe.exe `
  --output verification\action-candidate-choice-command.json
```

The terrain-edit action command `dispatch_action_terrain_edit_command` is
differential-verified with 16 native snapshots. Coverage includes every
selector-order sentinel, both selector-`0x26` normalizations, add/remove branch
selection by the low mode word, high mode bits, coordinate and terrain byte
truncation, and both commit receivers. Output SHA-256 is
`8edd9792d0906afe8cd801a09924005d8c0d3afdf9eeb205d5037266cd7b9891`.

```powershell
python tools\run_action_terrain_edit_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_terrain_edit_command_probe.exe `
  --output verification\action-terrain-edit-command.json
```

The unit-blink action command `dispatch_action_unit_blink_command` is
differential-verified with 11 native snapshots. Coverage includes the selector
sentinel and mode gate, `0xFFFF`, `0x1FF` and `0x200` identity boundaries, the
zero-extended signed comparison, ignored high identity bits, exhaustive scan
misses and type mismatches, record indices zero and `0x72`, packed coordinate
bytes, the fixed map and timing receivers, and all six alternating draw/delay/
tick cycles. Output SHA-256 is
`0dcd60c93a10aae77f7a4c512e6e69e39ec2d42eacbc6296b6da85c0f2ba3946`.

```powershell
python tools\run_action_unit_blink_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_unit_blink_command_probe.exe `
  --output verification\action-unit-blink-command.json
```

The three-slot action command `dispatch_action_three_slot_update_command` is
differential-verified with 20 native snapshots. Coverage includes all six
selector-order sentinels, identity `0x1FF`/`0x200` and `0xFFFF` boundaries, all
five `0xFFFF` normalizations, high-word truncation, empty and populated updates,
the slot-zero-controlled base/detail split, configuration scans at indices zero
and `0x72`, final-index misses, nonzero mode values and all three fixed update
receivers. Output SHA-256 is
`8c0282a81bf9a8c73af8afdab006dffd740769c2e489c5e0bc331c9fd9f74352`.

```powershell
python tools\run_action_three_slot_update_command_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_three_slot_update_command_probe.exe `
  --output verification\action-three-slot-update-command.json
```

The display-capability initializer `initialize_display_capabilities` is now
differential-verified with ten native snapshots. Coverage includes both
surface-rebuild outcomes, each support bit, exact and partial primary-mask
results, zero and non-zero format candidates, duplicate candidates, byte
truncation, both callback registrations and every fixed output dword. Output
SHA-256 is
`1c4aba208f7a1636c0dd714ecca50fcdb0272f6bbc1777f9cedf7b0076e47e35`.

```powershell
python tools\run_display_capability_state_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\display_capability_state_probe.exe `
  --output verification\display-capability-state.json
```

The child-window resource initializer `initialize_window_resources` is now
differential-verified with forty-one native snapshots. Every one of the
seventeen class-registration failures and twenty-one child-creation failures is
checked at its exact short-circuit point, together with signed client offsets,
32-bit coordinate wrapping, `INT_MIN` and high-bit maximum sizes, all class
names and titles, all fixed styles and geometries, every renderer-surface call,
all twenty-one global handles, and both final draw-surface selections. All
forty-one snapshots match with output SHA-256
`e8f176f33417be7256f098e3ea48d5154237f0e404d893b541e4142249436596`.

The application-window constructor `create_main_window` is now
differential-verified with fourteen native snapshots. The suite covers existing
window restoration and popup activation, low colour depth, small work areas,
class-registration bypass and failure, window-creation failure, cursor/resource
and session initialization failure, and two successful size constraints. It
compares every Win32 argument, the complete dependency order, both fixed global
stores and the final timer.

The application-runtime entry `run_game_application` is now
differential-verified with six native snapshots. It preserves the four-stack
argument ABI, stable zero on main-window failure, fixed exit-handler callback,
startup-scene order, and cursor cleanup receiver. The original success path
returns a never-initialized stack dword, so only its side effects are compared
and the successful return is explicitly marked non-contractual.

The startup LOGO text renderer is now native-differential verified with
fourteen snapshots spanning empty and comment-only blocks, ordinary and
prefixed records, mixed spacing, nonzero cursors, high-byte text, zero lengths,
and wrapped `0x08000001` and `0x7FFFFFFF` widths. Native execution corrected two
substantive draft errors: the render loop was loading records without the
native `+800` cursor bias, and ordinary-line spacing was incorrectly increased
after every prior ordinary line instead of only after a prefixed line.

The final startup frame is native-differential verified with eight snapshots.
Native execution corrected all three author-title rectangle boundaries while
preserving the conditional LOGO decode, icon overlay, two palette transitions,
four waits and resource-holder destruction order.

The startup LOGO portrait page is native-differential verified with eight
snapshots. Native execution corrected the configuration branch polarity,
per-scroll-frame background acquisition, three independent blend-container
reads, source-first pixel-copy order, the second non-special title extraction and
the battle-result caption. The page, statistics fields, special record-order
handling and page-specific hold now match the shipped call trace.

The session unit-detail refresh is now native-differential
verified across six snapshots. The trace covers both early-return gates, the
full unit-resource path, every text and numeric control, repeated level and
stat reads, all eight progress blocks and final invalidation. Native execution
corrected the selected-record byte offset, two selector-to-control mappings and
the eight block offsets; the implementation and probe now preserve those exact
operations and their order.

The session dialog message router is also native-differential verified with
fourteen snapshots. Coverage includes initialization, owner draw, list draw,
confirmation, cancellation, repaint, reparent and all mapped colour messages.
Native execution corrected the dialog colour branch and showed that the
confirmation path has exactly one timing pump followed by the sound reset; the
prior C++ contained an additional cursor-wait call that does not exist in the
shipped routine.

The session-dialog selection pair is native-differential verified with twenty
snapshots. It executes the shipped apply and toggle routines directly and
compares the selected byte, selected count, complete sixteen-byte selection
array and exact callback order across sentinel, range, full-list, removal,
missing-entry, cursor-boundary and confirmation-enable paths. Native execution
corrected the text-state order in the action-record draw and the polarities of
the two inside/outside hit-test calls.

The ButaiSlct input window procedure is native-differential verified with
sixteen snapshots covering command passthrough, null and present sessions,
capture-owned hover tracking, hit-and-apply movement, left-button entry,
capture-owned release, normal prepare/repeated-read/toggle, absent selection,
right-button finalization, capture-change release, other messages and the full
32-bit message range.

The session dialog layout initializer is native-differential verified with five
snapshots. It covers normal and clipped heights, zero and non-zero item counts,
selected and unselected tile colour ranges, resource-open failure and both
parent-binding failure messages. Native execution restored the second list and
secondary-control rectangle reads, three separate reads of the tertiary parent
handle, a second pixel-container lookup before each panel draw, the item surface
configuration and the exact `0x0C` window-position flags; it also removed a
surface selection that the shipped routine never performs.

The action-unit tile transition is native-differential verified with eleven
snapshots across all four directions, local and camera-scrolling moves, both
occupancy-restore branches and both frame-step tables. Native execution showed
that the shipped routine reads both camera origins again for the unit-relative
cells, captures the destination cell once before the frame loop and restores
that capture at the destination while interpolating from the source cell. The
implementation now preserves that exact repeated-read and draw order.

The complete caller-frame exception-cleanup family is now recovered through one
readable implementation backed by generated evidence. All 168 native funclets
pass 337 targeted snapshots covering frame-slot addresses, stored pointers,
pointer adjustments with 32-bit wrap, the conditional null-adjustment branch,
heap values, all 33 cleanup targets, call ordering and returned accumulator
values. Output SHA-256 is
`b9b20d031a549a7b899228a105bf35bb5a5dfd126f02f7f5dabafa808c71fc4b`.
The public function ledger is generated from readable names and contains no
address-named implementation rows; raw addresses remain only in the evidence
manifests.

The record suite compares return values, returned
object offsets and the complete 15,632-byte record buffer. The scalar-call
suite checks
thiscall/cdecl stack behavior, argument widths, return width and the complete
post-call object buffer across 2,488 vectors. The floating-window placement used
by native function `place_floating_window` has deterministic boundary tests but still
requires native differential verification.

The shared dialog surface blits `draw_dialog_bitmap` and `blit_clamped_dialog_bitmap` are
differential-verified with sixteen native snapshots. The suite covers the
optional `0x270`-by-`0x80` backdrop, null and `0xFF` bitmap gates, compact and
standard insets, both resource selections, unsigned horizontal clamping with
32-bit wrap, full bitmap-header mutation, and the exact `0x4000`-byte resource
copy. Native execution corrected the second routine's ABI: the caller supplies
separate pixel and bitmap-header objects rather than one combined bitmap.
WinMM and Koeicda imports are muted before native execution. Output SHA-256 is
`124f2ed5e16b0979fac5676ee4381a848be80bb3f66f8a90ff97cc366bc6a481`.

Eight dialog-icon renderers, eight adjacent state/action animations, and the
sixteen-way dispatcher at `dispatch_dialog_icon_action` are differential-verified with forty-one
native snapshots. The suite covers front/back state exchange,
low-byte action selection and invalid actions, alternating frames, both
eight-pixel direction rules, larger `0x18`-pixel steps, linked action-class
sound ordering, state-byte toggling, unit-index scaling by `0x6300`, resource
bases `0x2400/0x4800/0x5100`, `UNIT_SPC.E5` and `UNIT_ATK.E5`, 48-to-96 and
64-to-128 pixel magnification, four-frame `0x1000/0x4000` strides, two complete
attack passes with two-tick frame waits, sounds
`6/7/8` with restart `1`, frame retain/release ordering, and the matching
`0x60`/`0x80` blits. The detailed special-attack sequence additionally verifies
CD track `0x15`, 16-bit row reversal, the 17-frame alternation, nine-step
left/right motion, eight-step/right plus four-step-left unit motion, and the
20-step-left plus 18-step-right `0x80` attack passes with waits
`2/4/8/0x14/0x28`. The mixed unit sequence verifies CD track `0x14`, four
source frames, four alternating display groups, two reversed/output unit frames,
the final two display groups, and the native `4/8/10` wait split. WinMM and
Koeicda imports are muted before native execution. Output
SHA-256 is
`4cf6924d9f3f19469646c8a4e2579150979cbd369e1c780fd3cf7ee2c768dd71`.

The text-dialog chain `show_layout_text_dialog`, `show_composite_text_dialog` and `dispatch_text_dialog_results` is
differential-verified with nine native snapshots. The suite covers the 0x98-byte
layout-composite temporary, the 0x10C-byte text-composite temporary, resources
`0x11A` and `0xF2`, the current game window as parent, full-versus-byte return
width, destruction ordering, mask-bit-2 short circuiting, and every non-`0xFF`
dialog result dispatched to the verified action-sound marker. Output SHA-256 is
`01e5a5bd674fa7ea9b3323eb2fcc716c31dffdd9d540728dcf151b3f15eebf22`.

The unit move-animation predicate `requires_animated_unit_move` is differential-verified with
twelve native snapshots. It preserves the exact unsigned identity interval
`0xA2..0xA9`, the independent class alternatives `0x31/0x32`, and the
identity-before-class call order. Output SHA-256 is
`e8aa0c0a660ea40ccf65b1f404ce9654a918bfb1bdd85dbb1f660584cfa1cfc2`.

The scene transition update `dispatch_scene_transition_update` is differential-verified with eleven
native snapshots. It preserves the sentinel-word short circuit, complete-state
`2` block, low-word mode and value truncation, fixed scene receiver, the
read-only mode-zero path, mode-one write path, ignored other modes, and the
always-zero return. Output SHA-256 is
`276e536a37c911c175f3b1c6413924853f5685b518e432e056e2f15a9c7d9458`.

The dialog sequence pair `show_primary_dialog_sequence` and `show_mode_dialog_sequence` is differential-verified
with eight native snapshots. It restores the primary `0x778`-byte temporary
dialog, the mode-zero `0x288`-byte resource-`0x147` path, the mode-one
`0x784`-byte resource-`0x149` path, exact full-dword mode dispatch, the global
instance and game parent, and construction/open/destruction ordering. Output
SHA-256 is
`767ced54fcf4eaf6706de8e87189e656745e7d5dcb411f41940f1aa9e00d00f0`.

The tracked-window message router `route_tracked_window_message` is differential-verified with
seven native snapshots. It restores global tracker lookup, the first virtual
handler call with all three message arguments, exact `WM_DESTROY` handling,
unregister-before-field-clear ordering and full signed return propagation.
Output SHA-256 is
`87ce2d410a0b6aa10b9eb460b6159b618c53c289776b4841e80fc0e74eba899a`.

The item-detail formatter pair `format_item_detail_label` and `format_item_effect_label` is
differential-verified with fourteen native snapshots. The suite checks the
missing-item paths, all three category-specific detail formats, the generic
item-label fallback, both effect branches, byte truncation of categories and
scaled counts, wide and negative item indices, and the exact formatter and
dependency call order. Output SHA-256 is
`4f5583a9d9e29ee730f11f3fe9b3f4031564aead1238993d0324bd579c5104e3`.

The map-drag finish routine `finish_map_drag` is differential-verified with seven
native snapshots. It checks inactive capture, the fixed camera and condition
objects, exact rectangle forwarding, the two independent packed-dimension
lookups, signed multiply-and-divide semantics including 32-bit wrap, both
camera-origin stores, reset and capture-release order, and unconditional
surface-zero restoration. Output SHA-256 is
`e48a7d90b67971b8f8d9c51403677b92b8bce62be043b87fc92ee45e3cd7cba7`.

The action-unit notification and record-copy pair `queue_unit_action_notification` and `copy_action_unit_record`
is differential-verified with seven native snapshots. The suite checks the
suppression and unit-state gates, low-byte unit-index truncation, the exact
identity/X/Y queue arguments and drain order, destination-based status
selection, action-record indexing, every copied record field, and source/
destination aliasing. Output SHA-256 is
`b1edecf50f0d65278e59535df015cf4b00bae9b96b4dfdb82e971dd64ee49b18`.

The settings mode-button painter `draw_settings_mode_button` is differential-verified with five
native snapshots. It routes the dialog default control to the parameterless
owner draw and the four mode controls to image-list indices `0/1/2/3`, preserving
the exact `GetDlgCtrlID`, fixed image-list source and shared mode-one draw call
order. Output SHA-256 is
`4f2666d316fb0f2820529d87190e1f930583563af64341b53d310c154a0a2b6a`.

The action-unit configuration group `configure_action_unit_position`, `copy_action_unit_configuration` and `reset_action_unit_state`
is differential-verified with thirteen native snapshots. The suite covers the
map-boundary rejection paths, low-byte coordinate truncation, both unit lookup
failures, byte `+4` to `+8` copying, and the exact set/reset/clear ordering of
the state-reset path. Output SHA-256 is
`c97927406bd1257b7e876174aa8089f8ef5edb3030b3be30d6407a09e08a58ed`.

The action-unit region reset `reset_action_units_in_region` is differential-verified with thirteen
native snapshots. It preserves inclusive map-boundary clamping, row-major scan
order, configured-record filtering, the exact state selectors `0..6`, and the
identity plus unchanged-parameter arguments sent to the reset operation. Output
SHA-256 is `aa619fb64ecdb515408b32cbf83e0c9024fac1eb3efda62a1f9b21ae967c5e09`.

The action-unit region commit `commit_action_units_in_region` is differential-verified with nine
native snapshots. It preserves map-boundary clamping, row-major scan order,
configured-record filtering, the exact state selectors, commit-selector
truncation, unchanged configuration identity and low-byte coordinates. Output
SHA-256 is `e626289801ffd5be5e4ff2df9c30da38f56b36b85e2247b0ef4040de061c1669`.

The action-unit group assignment `assign_action_unit_group` is differential-verified with
eleven native snapshots. It preserves roster synchronization, special and
missing records, both 35-entry free-record pools, the single source-reuse path,
record copy ordering, availability-derived modes and image/map refresh gates.
Output SHA-256 is
`8cf069e51f63a6cbd49365bac443785a693e3459d470bcada3c84c060bd381b9`.

The action-unit selection commit `commit_action_unit_selection` is differential-verified with ten
native snapshots. It preserves the selector rejection boundary, action-record
clear gate, table-derived status byte, and the distinct copy-versus-position
tails for selectors `3/5` and `4/6`. Output SHA-256 is
`8f78ba3ab50905d494dc47be97a593fd63392cb47e053d04c10478f8ad321f2f`.

The progress-load path `load_text_dialog_progress` is differential-verified with nine native
snapshots. It preserves signed slot rejection, prompt confirmation, the distinct
`close_owned_handle` and `release_owned_handle` cleanup paths, header validation, status reset,
`0x56DC`-byte state reload, `0x80` status and `0x200` action loops, scene and
global-state updates, and both editor and ordinary-mode tails. Native execution
also corrected the `copy_bytes` direction: the loaded `0x496F60` buffer is copied
into the save-source container. Output SHA-256 is
`3b0bb8f70cde4b7c5965f690728075fc35d89f8ad6464ebe8917b4ebf426716a`.

The action-dialog record-order initializer `initialize_action_dialog_record_order` is differential-verified
with four native snapshots. It restores the seven-entry order
`0/3/8/5/11/7/6`, the alternate `0x1009` rebuild, population of the action
records at `+0x54`, current-role clearing and layout without a focus call.
Output SHA-256 is
`637963eed4794f2153fb3fba4eda4955a15c4b4cb42388acf246f1c2a11e2210`.

The selected-record delta display `display_selected_action_record_delta` is differential-verified with six
native snapshots. Negative indices bypass selection and display the fixed
eight-byte unselected record; nonnegative indices resolve one record and pass
the unchanged pointer to the `+0x50` controller. Output SHA-256 is
`6ab01d1fb4323dbd097c126f1a25043c17b4afd1d2babecdead185c738f2120d`.

The action-slot locator `locate_action_record_slot` is differential-verified with six native
snapshots. It preserves the byte-counted 200-entry boundary, source-byte
selection `0/2/3`, unit lookup from fixed table `0x004AEB68`, the receiver
`+0x0C` notice window, fixed text `0x0048E708`, and the full 200 return.
Output SHA-256 is
`19f382792b346c4d0e96cd727507e943e26fe8aa10694b7ca77df1f0db6cde28`.

The progress-save path `save_text_dialog_progress` is differential-verified with six native
snapshots. It preserves the unrestricted 32-bit slot arithmetic, prompt and
cancellation, the `0x54DC` serialized payload, `0x80` status and `0x200` action
records, scene write, editor stream or 30-byte ordinary scene trailer, fallback
creation and completion notice. Native execution corrected the status/action
boundary: status packing starts at the end of the config field and lands at
`0x14DC`, where the action-record cursor is then explicitly reset. Output SHA-256
is `fda0064b1a48bd4d3b5d4621f1e29e7ed98b53ea8bb1c2ea4d49639e76832778`.

The progress-resource loader `load_progress_resource` is differential-verified with four
native snapshots. It preserves holder construction, failed-open cleanup without
a close call, indexed decode into an optional output, successful close-before-
destroy ordering, and the zero-size decode result. Output SHA-256 is
`43cc3718717d2eb7c4fdf0c3cbabda481ad9d2fb278c2c0b1e46f085691b8e35`.

The configuration-block access pair `write_configuration_block` and `read_configuration_block` is
differential-verified with five native snapshots. Native execution corrected a
misleading pseudocode branch: a zero return from `NativeFileHandle::open_file_with_retry` means the existing
file was not opened, so the full `0x6C`-byte block is created and written; an
already-open file takes the single-byte write path. The suite also verifies
low-byte selector truncation, one-byte reads and close-before-release ordering.
Output SHA-256 is
`3d55277b3d50ed4bb7e82b97918b5bd78640e3446648f5368548a3216c7687fc`.

The configuration-window procedure pair `configuration_window_procedure` and `initialize_configuration_window_controls` is
differential-verified with twelve native snapshots. The suite covers dialog
initialization, button and combo notifications, owner draw, the three
`WM_CTLCOLOR*` paths, IME handling and mode-list population. Native execution
caught reversed edit/button color branches and the required item-count requery
on every list-loop condition. Output SHA-256 is
`51944a8ac75699b0e59312198a7004b3ecd298d5c5ad997d1cf6ea982601e268`.

The adjacent selection-dialog procedure `selection_window_procedure` is also
differential-verified. Its twelve native snapshots cover initialization, owner
draw, all three color paths, both IME messages, the four selection commands and
an unknown message. The suite proves low-16-bit command matching, dialog closure
before the global selection store, and the distinctive return value of command
`0x423`. The combined twenty-four-snapshot output SHA-256 is
`db777717893ce5d9428dc1a07f22f3385df7a25fdf0a8046445e44815fc8dc9a`.

The action-record submission entry `submit_action_record` is differential-verified with
twenty native snapshots. It rejects negative signed indices without invoking
dependencies, resolves nonnegative records through `lookup_action_record`, validates them
through `validate_action_record`, and only after a nonzero validation result loads receiver
`+0x50` and submits the exact controller and record through `commit_action_record`.
Output SHA-256 is
`37867409cd96607fd9c82298aeadefc3042786a992262ece793c4edfe2ed31bb`.

The action-record validation path `validate_action_record` is differential-verified with
sixteen native snapshots. Its suite covers the record gate, missing controller
entries, the 200-record allocation boundary, fixed failure presentation,
confirmation cancellation and success, unsigned total updates, every
affordable-to-unaffordable row crossing, negative item counts, high action
bytes and independent `field_u32_add_available_actions` and `field_u32_default_field` record fields. Native
execution corrected two pseudocode traps: the controller lookup uses the
`nested_state_band` state band rather than the action byte, and the full-table notice
uses the secondary record's `field_u32_add_available_actions` field. Output SHA-256 is
`bfe1462159c67e5e1c7017a76e8a9d5f5c77644103d96db73ac5b22924d3fdbb`.

The action-record condition refresh `refresh_action_record_condition_values` and affordability query
`action_record_is_affordable` are differential-verified with fifteen native snapshots. The
coverage includes every slot available and unavailable, alternating and
duplicate action values, controller and notification identity, negative and
maximum row indices, selection rejection, and the less/equal/greater cost
boundaries. The adjacent selected-record refresh `refresh_selected_action_record` remains covered;
its readable API is now `refresh_selected_action_record`, while this batch uses
`refresh_action_record_condition_values` and `action_record_is_affordable`.
New public C++ identifiers no longer embed native addresses, including when the
address appears before a readable suffix. The address-to-name mapping lives in
the translation ledgers and `reference/manifests/function-prose-names.tsv`.
`python tools/check_readable_identifiers.py` rejects any five-to-eight-digit
hexadecimal identifier segment. The documentation audit rejects translated
function addresses used as prose names and fails when a differential-verified
function address has no validated C++ prose name. Data addresses, field offsets,
sentinels and other evidence operands remain explicit hexadecimal values.

The weather-selection updater `update_weather_selection` is differential-verified with twelve
native snapshots. It preserves the byte-wide request gate, one-step random
advance and zero/seven wrap, unchanged-weather early exit, timer 999
cancellation, palette lookup, centred `MEFF.E5` scene presentation, matching
`WEATHER.E5` refresh, 500 ms timer restart and exception-frame cleanup order.

The campaign transition request inserter `insert_campaign_transition_request` is differential-verified
with nine native snapshots. It scans the 200 stride-three request slots at
receiver `+0x13`, stops at the first `0xFF` entry, preserves the `0xFF` request
bypass, and reproduces the full-table title and unit-detail dialog boundary.
The overflow snapshot also corrected a Ghidra-style ambiguity: the return index
is `200`, while the dialog receives the original class and selection bytes. The
verified implementation is now the default target of both campaign follow-up
insertion and wrapper `insert_triplet`.

The narrative unit-action dispatcher `play_campaign_transition_action_event` is
differential-verified with nineteen native snapshots. The suite covers the unit
lookup and state gate, signed camera-pixel division, map refresh, every event
from zero through twelve, both attack frame delays, all four sprite-frame copy
and row-reversal variants, combined movement/special playback, and the start and
finish timing exceptions. Native execution corrected the sprite archive names,
the attack and special vertical origins, the 0x1000-byte attack frame stride and
the 0x1200-byte movement workspace destination.

The dialog entry helpers `action_dialog_modified_entry_available`, `action_dialog_entry_available` and `register_action_dialog_command` are
differential-verified with seventeen native snapshots. They preserve the signed
selection gate, the byte modifier supplied by the selected three-byte entry,
the `0xFFFF` condition sentinel and the `0x57` command-to-slot byte wrap. The
registration path now dispatches the complete eight-byte slot through the
restored action-window insertion function.

The selection dispatchers `dispatch_action_dialog_selection` and `dispatch_action_dialog_quantity` are differential-verified
with eight native snapshots. They preserve selected-record resolution, receiver
virtual gate `+0x20`, the sound-before-final-dispatch order and exact forwarding
to the affordability and quantity paths. Native tracing corrected a Ghidra
reading that omitted the virtual gate from `dispatch_action_dialog_quantity`.

The action-dialog quantity path `apply_action_dialog_quantity` is differential-verified with ten
native snapshots and is now the default implementation reached by `dispatch_action_dialog_quantity`.
It preserves the first binding read before the modal, the repeated read after
acceptance, the full wrapped subtraction passed to the binding writer, the
redraw-versus-remove boundary, wrapped condition-times-quantity cost, total
control refresh and unconditional temporary-object destruction.

The action-dialog role reset `reset_action_dialog_records` is differential-verified with four
native snapshots. It preserves the distinct six-entry order ending in `9`, the
record region beginning at `+0x54`, the `0x1009` rebuild path for nonzero modes,
the clear-current and relayout order, and the final `SetFocus` call on window
`+0x10`. The nearby setup function `finish_action_dialog_setup` is intentionally different: it
ends the order in `8`, begins records at `+0x58`, and does not set focus.

The action-dialog command reset `reset_action_dialog_commands` is differential-verified with four
native snapshots. It preserves the distinct five-entry order ending in `9`, the
command region at `+0x50`, the zero write to `+0x1C`, the nonzero-mode `0x1009`
rebuild path and the final layout order.

The action-dialog record builders `fill_action_dialog_records` and
`populate_current_class_action_records` are differential-verified with ten
native snapshots. They preserve the 200-entry general table and 16-entry
current-class table, optional predicate evaluation, `0xFF` exclusion,
condition-band filtering, notification and insertion order, and wrapped dword
return counts. The native differential covers pre-filled records as well as
every fill/filter branch.

The action-dialog window router `route_action_dialog_window_message` is differential-verified with ten
native snapshots and is now the default target of list-control window
`list_control_window_run_slot_2`. It preserves ignored initialization dispatch results, the exact
primary/secondary short-circuit order, device notification marker handling and
the low-byte mode handoff to `toggle_action_dialog_mode`.

The action-dialog selection commit `commit_action_dialog_selection` is differential-verified with
ten native snapshots. It preserves signed index and count comparisons, selected
record mutation, the copied commit record, conditional commit/remove order,
window-update bracketing and the final virtual-slot handoff. The native image
references this function from vtable slot `0x004873D4`.

The list-control grade formatter `format_list_control_grade` is differential-verified with ten
native snapshots. It preserves the signed six-band mapping from virtual result
to `--`, triangle, circle, double circle, star and cross labels with their fixed
attribute ids. The native image references this entry from vtable slot
`0x004874E0`.

The quantity-dialog initializer `initialize_quantity_dialog_default_calculate` is differential-verified with ten
native snapshots. It preserves the four receiver fields, decimal multiplier and
digit-count loop, fixed initialization command `0x140`, null text argument and
the tail call's effective return value despite Ghidra labeling the function
`void`. Quantity application now calls the readable implementation by default.

The quantity-dialog runtime `initialize_quantity_dialog_default_initialize` is differential-verified with ten native
snapshots. It preserves class lookup, child creation, optional fragment render,
modal result capture, conditional message pumping and unconditional child
destruction in the original order.

The list-control message pump `pump_list_control_messages` is differential-verified with thirteen
native snapshots. It preserves the 300 ms timer, cursor-table selection, drag
transitions, `WM_SETCURSOR` close markers, message translation/dispatch gates,
session teardown and `KillTimer` EAX result. The native dispatch table also proved
that mouse movement and button-down messages jump directly back to the loop;
Ghidra's pseudocode incorrectly showed those paths falling through to forwarding.
Quantity-dialog runtime now calls this readable pump instead of the bare native
address.

The list-control initializer `initialize_list_control` is differential-verified with eight
native snapshots. It preserves the selected-record bitmap decode, card and text
layout, three bitmap strips, fill rectangle, fixed list-window reparent/resize,
client-to-screen transform and final `SetWindowPos` result. The runtime dialog
width and height are read through injectable boundaries instead of being fixed
to the default `436x100`; vectors cover a `496x144` resize and wrapped negative
dimensions.

The quantity-dialog chain `update_quantity_dialog_value`, `handle_quantity_dialog_message` and `initialize_quantity_dialog_controls` is
differential-verified with twenty-eight native snapshots. It restores the unsigned
quantity modulo and reduction loop, disabled and enabled price states, fixed
control updates, caret-hiding notification, edit-command and scroll routing,
combo/edit initialization, mode-selected text, action-binding rejection,
virtual dispatch and the exact native stack-cleaning and EAX boundaries.

The selection visuals `draw_action_dialog_selection` and `update_action_dialog_selection` are differential-verified
with nine native snapshots. They preserve the exact old/new control redraw order,
fixed ids `0x56F`/`0x572`/`0x575`, byte-state wrapping, system colour fallbacks,
selected colour overrides, the zeroed action-delta record and style-before-detail
paint order.

The mode toggle `toggle_action_dialog_mode` is differential-verified with eight native
snapshots. It preserves the conditional visible-owner sound, mode-zero and
mode-one window order, the two subobject field indirections, high-byte mode
wrapping and forced direct-sound boundary `play_direct_sound_forced`.

The startup runtime helpers `current_drive_from_directory`, `guarded_masked_draw`, `dispatch_exception_or_abort` and
`abort_via_run` are differential-verified with thirteen native snapshots. The
suite covers the complete byte range of the current-drive calculation, both
masked-draw gate outcomes and all five forwarded drawing arguments, the exact
`0xE06D7363` exception record discriminator, nonmatching exception records,
the five-argument stdcall cleanup, and preservation of a returning abort hook's
full 32-bit result.

The event and overview bridges `present_scene_event` and `send_overview_message` are
differential-verified with seven native snapshots. The suite proves the fixed
event-scene and timing-object addresses, signed centre forwarding, four-tick
deadline, unconditional timing pump, the exact `FF 00 00 01 00 00 00 00`
overview message, original receiver forwarding and full EAX result preservation.

The conditional event-scene helpers `load_event_scene` and `conditional_event_scene` are
differential-verified with twelve native snapshots. They preserve the copied
eleven-byte `MCALL00.E5` template, low-byte modulo-100 formatting, fixed palette
lookup, the pre-pushed `0x44C00` scene limit, full scene-loader EAX propagation,
the nonzero presentation gate and signed centre-coordinate forwarding.

The action dispatch helpers `action_condition_matches`, `apply_action_direction` and `apply_action_properties` are
differential-verified with fifty-one native snapshots. The suite covers all four
five-entry condition groups, both direction-state branch outcomes, all property
masks, unknown outer actions, low-byte action and unit index truncation, the
fixed `0x24`-byte record stride, unconditional refresh, and full forwarding of
high-bit action indices and range-branch results.

The condition-weight selector `action_condition_weight` is differential-verified with
twenty-six native snapshots. It preserves the action-class lookup, the object
gate and condition-class gate, class-zero/one acting-versus-selected comparison,
the direct class-two weight, unsupported-class zero weight, full 32-bit selected
unit identity times `0x48` with wraparound, low-byte score extraction, unsigned
multiplication and division by ten, and the fastcall ABI with no stack cleanup.

The action-selection weight `action_selection_weight` is differential-verified with
twenty-two native snapshots. It preserves the acting and selected record reads,
full 32-bit identity multiplication with wraparound, class-zero and nonzero-slot
gate, strict greater-than weight three versus four, predicate rejection before
scoring, the second identity lookup, low-byte score narrowing, and unsigned
division by ten.

The action-record refresh `refresh_selected_action_record` is differential-verified with eight
native snapshots. It preserves the signed index guard, the exact reset, select
and apply call order, the unchanged selected-record pointer, thiscall stack
cleanup, and the absence of every dependency call for negative indices.

The action-record application `apply_action_record` is differential-verified with twenty
native snapshots. It preserves the byte-indexed cost table lookup, byte-wrapped
affordability factor, unsigned quantity division, capture scope, signed failure
gate, second binding read, wrapped binding addition and consumed-value product,
clamped subtraction, dialog update, two cost measurements per candidate, exact
old/new affordability boundaries, selected-row notifications and cleanup order.

The action-record availability check `action_record_is_available` is differential-verified with
fourteen native snapshots. It preserves the signed index guard, lookup-before-
predicate order, full 32-bit predicate truth test, byte-indexed cost resolution,
unsigned affordability comparison and the zero-call path for negative indices.

The action-record removal path `remove_action_record` is differential-verified with twelve
native snapshots. It preserves the first-byte missing-action success path, the
repeated first getter, third and fourth byte placement in the controller scan
block, controller vtable+0x58 dispatch, the signed-stack local gap, the 199/200
scan boundary and the exact 0xFF/0/0 reset triplet.

The action-record commit path `commit_action_record` is differential-verified with sixteen
native snapshots. It preserves validation-before-band order, immediate failures,
byte-indexed band resolution and removal, the exact four-argument triplet store,
dialog notification, masked source-word read and final full 32-bit selection
toggle with high-word and wraparound coverage.

The action-record class-stat value function `action_record_stat_value` is differential-verified
with eighteen native snapshots. It preserves action `0xFF` early return,
low-byte class comparison, band-selected base/scaled values and the independent
early-state branch while accumulating results as 32-bit values.

The signed difference formatter `format_action_delta` is differential-verified with eleven
native snapshots. It preserves the empty-string, `+%d` and `%d` branches across
the full signed 32-bit range and returns the original output buffer.

The action-record delta panel updater `display_action_record_delta` is differential-verified with
twelve native snapshots. It preserves both candidate-selection paths, all
sixteen class-stat calls in candidate-before-current order, nine synchronized
numeric controls, eight formatted text controls and the fixed success result.

The action attack image preview `preview_action_attack_image` is differential-verified with six
native snapshots. It preserves `UNIT_ATK.E5` decoding and all four image modes:
direct copy into `0xA900` or `0x6900`, direct copy into `0xE900`, and the
`0x40` by `0x100` row reversal from `0xE900`, plus the no-operation default and
resource destruction order.

The action special image preview `preview_action_special_image` is differential-verified with
eleven native snapshots. It preserves fixed-stride unit lookup,
`UNIT_SPC.E5` decoding, normal versus highlighted slot selection, all four
direction modes, the `0x30` by `0x30` reversal, fixed +/-8 offsets, 4/8-pixel
highlighted displacement, and resource destruction on every path.

The action-unit preview sequence `update_action_unit_preview` is differential-verified with
eight native snapshots. It preserves one-based list iteration and restoration,
special-image and coordinate refresh, signed camera cell versus wrapped pixel
origins, operation `0x11`'s timed unit/image/label/sound branches, operation
`0x19`'s saturating availability threshold and `0x20` status bit, and the
cell-coordinate tile versus pixel-coordinate unit render arguments.

The action-ready check `check_action_ready` is differential-verified with six native
snapshots. It preserves fixed global and receiver gates, low-byte condition
ratio random comparison, list-head restoration and unconditional clearing of
receiver dword `+0x604`.

The action-panel initializer `initialize_action_panel` is differential-verified with six
native snapshots. It preserves acting/target record binding, target coordinate
copy, special-class state, all four candidate-array fills, expansion seeding,
the panel state predicates and conditional publication of the acting class to
fixed action state `0x004B5DF0`.

The action-panel run loop `run_action_panel` is differential-verified with four native
snapshots. It preserves initialization, the two-cycle limit, full-width ready
results, immediate zero-result exit and unconditional value-display plus tail
updates.

The action-panel render `render_action_panel_default_render_slot_2` is differential-verified with five native
snapshots. It preserves attack/special preview order, selected-state writes,
target-coordinate following, conditional `0x19` restoration text, target-map
refresh and the final panel close.

The action-panel completion gate `finish_action_panel` is differential-verified with
eight native snapshots. It preserves the fixed gate reset/validation rules,
selected-byte publication, four rejection paths and the recursive re-entry
arguments on success.

The action-panel secondary updater `update_action_panel_secondary` is differential-verified with
twelve native snapshots. It preserves every candidate-row marker and state
mask, both range caps, score publication, the two sound-0x57 branches and the
unconditional mask-0x20 clear.

The action-panel score updater `update_action_panel_default_update` is differential-verified with
fifteen native snapshots. It preserves both candidate-lane clears, index-zero
random scoring, signed three-halves truncation, `'9'`, `':'` and `'<'` marker
rules, attack and movement caps, and the exact repeated-read maximum updates
for all three panel score lanes.

The selected-unit direction updater `evaluate_unit_relative_direction` and image selector
`select_unit_action_image` are differential-verified with twenty-seven native snapshots. The
suite preserves the two fixed coordinate reads per record, all eight relative
directions, the distinct diagonal masks for near and far cells, paired direction
writes, sentinel and equal-unit paths, and the state-one-only image refresh.

The action-unit message formatter `format_action_unit_message` is differential-verified with
eight native snapshots. It preserves the fixed twenty-one-entry unit table,
class/random indirect record selection, 200-byte record load and the exact
literal backslash-`n` to newline translation without changing other backslashes.

The action-unit label dispatcher `format_action_unit_label` is differential-verified with six
native snapshots. It preserves the active-definition predicate, the `0xFF`
bypass, full signed index forwarding and the original empty `wsprintfA`
fallback for inactive or missing definitions.

The action-sound dispatcher `dispatch_action_sound` is differential-verified with twelve
native snapshots. It preserves the initialization call, all six action-family
branches, the optional configuration-binding decrement, and both ordered action
class refreshes. The result marker `mark_action_sound_result` is verified with five snapshots
for its fixed sound state, object unit byte, mode one/restart zero arguments and
conditional bit-6 update.

The compiler adjustor thunk `native_adjustor` is differential-verified with eight
native snapshots. The naked reconstruction preserves the two pops, stack-dword
exchange and indirect tail jump, including the effective parameter cleanup and
the complete 32-bit ECX adjustment carried into the target.

The action-value display chain at `refresh_action_value_display`, `increment_action_value`, `add_action_progress`,
`set_action_secondary_digit` and `set_action_digit` is differential-verified with fifteen complete
native snapshots. The suite compares the primary draw arguments, all six growth
lanes and limits, the 50-point progress cap, seven-lane tier/table scan order,
hundred carry and lane saturation, record digit updates, fixed progress/sound/
title events, all `0x44` item probes and the final record state.

The action-record stream pair at `serialize_action_record` and `deserialize_action_record` is
differential-verified with eight full-buffer snapshots. It preserves the exact
32-byte field order, little-endian selected/score words, zero-cleared upper word
bytes on decode, untouched object gaps and the returned end pointer. The
training growth accumulator `calculate_action_growth` is verified with twelve snapshots over
the class remainder branches, 15/30-point completed-row subtraction, tier
averaging, duplicate previous-row accumulation, byte truncation and 32-bit
wraparound.

The growth-lane selector `select_action_growth` is differential-verified with thirty-two
native snapshots. It preserves selector-to-condition mapping, 32-bit index
wrapping, distinct band and predicate gates, the repeated active-state query on
derived requests, passive and active tier calculations, explicit-value clamps,
selector-two's forced `0xFF` lane byte, completion flags computed before that
override, and the two-stage publication gate.

The growth-row preparation `prepare_action_growth_row` is differential-verified with twenty
native snapshots. It preserves capped progress groups, quarter-tier derivation,
the tier-zero rollover through a second saturating subtraction, both class-row
scan ranges, low and middle table indexing, direct three-byte lane writes,
wide-parameter truncation and the observable decrement side effect on rejected
selectors.

The action-data loading trio `load_action_record`, `load_condition_records` and `load_class_records` is
differential-verified with nine native snapshots. They preserve indexed unit-row
decoding, the exact 0x68-record condition stream and 0x35-record class stream,
source strides, fixed destination addresses, loader failure short-circuits and
the fixed DATA.E5 stream selectors.

The SmallMap, ButaiSlct and GoButaiSlct window registrations `register_small_map_class`,
`register_unit_select_class` and `register_enemy_unit_select_class` are differential-verified with six additional
native snapshots. The suite now compares all seventeen registered classes,
including SmallMap icon resource `0x89`, both selectable class styles, exact
window-procedure identities, icon and cursor callback order, the complete
0x28-byte `WNDCLASSA` layout and low-16-bit atom truncation. Output SHA-256 is
`0a2fcd4a9fb933a08aa824885b39bad7280584bc1475cf7c853b44b23221beb3`.

The unit-record initializer `initialize_unit_record` is differential-verified with five
native snapshots. The test covers argument low-byte truncation at zero, one,
seven, eight and `0xFF`, then compares the complete `0x4000`-byte object after
the ordered `0xFFFF`, parameter-byte, `0xFF` triplet, zero, verified
configuration-byte setter, zero and verified configuration-word setter
sequence. Output SHA-256 is
`63de742d2de39cd14c53d9c630df6db767ab151035360723c6223f39b5c35af5`.

The unit command pair `apply_unit_effect_command` and `apply_unit_value_command`
is differential-verified with twenty-five native snapshots. The suite preserves
the ordered selector reads, low-word and complete-dword sentinels, `0xFFFF`
normalization, configuration-mode gate, full-value arithmetic operations,
low-byte configuration writes and loyalty-gauge dispatch. Every row compares
the return value, fixed unit-record receiver and the complete dependency-call
trace. Output SHA-256 is
`134afd7c4431a244b3bbe467709d3432abec61dc5167a66e85723712185e96a0`.

The packed-identity classifier `classify_packed_identity` is differential-verified with eight
native snapshots. It preserves the two separate selector-two reads, both
`0x8000` sentinel paths, the unsigned `< 0x200` bounds for both returned values,
the distinct-value requirement for result one and the equal-value or
out-of-range result-zero paths. Each snapshot compares the complete object and
packed byte-stream state after execution. Output SHA-256 is
`5e7782777846a6ee9ac875867e4f6ec6d5808e6eeb3f7f5f197a9d166006368d`.

The composite subobject destructor `destroy_composite_subobjects` is differential-verified with
two native snapshots. It destroys the nested windows object at `+0x24` before
running the inherited `cleanup_subobject` cleanup on the receiver. The snapshots
compare the complete `0x2400`-byte receiver and ordered dependency trace for
zero and patterned initial state. Output SHA-256 is
`b1038577ebeefaf6cf6248afffd5476e20a0152822c6a04bf051e554a725216a`.

The text-composite pair `initialize_text_composite_run` and `destroy_text_composite` is
differential-verified with four additional native snapshots. The constructor
runs the identity seam at `+9`, initializes the verified text composite and
installs vtable `0x004867C8`; the destructor restores that vtable, cleans the
inherited `+0xC` subobject and reaches the verified empty `empty_object_destructor` tail.
Zero-filled and patterned receivers compare the complete `0x2400`-byte object
and ordered cleanup trace. The combined composite suite output SHA-256 is
`ad6fb91d2f3320a1bea41ced0c5ddf79c5f007c1251e1e629d8711cf109bb718`.

The map selection interaction loop `select_map_interaction` is differential-verified with
fourteen native snapshots. It covers the static initialization pair, immediate
and normal exits, edge-scroll delays, map-region refresh, changed and unchanged
cursor cells, empty and occupied cells, configuration and identity-group
filtering, action-panel reset/render visibility, and the final selected
coordinate state. Output SHA-256 is
`7c1cea4eee108251491d5762c06d45e31ac5ab3951a04bbb59ddcf8aea029a95`.

The unit action-selection flow `select_unit_action` is differential-verified with twelve
native snapshots. It preserves the status-7/global-override gate, both coordinate
initializers before that gate, the 0x640-byte `0xFF` range fill, mode-dependent
range expansion, immediate map refresh, mode-specific action byte, selection and
message-pump order, invalid-cell and invalid-occupant retries, both inverse
identity-group rules and their distinct prompts, final outline/camera/map
cleanup, cancellation sound and wait, and the cursor/object reset. Output
SHA-256 is
`ffe704822954763a595258dc8f53309d815accd9f43cb6eb3116ab8dd6c4e015`.

The configured-unit holder validation `validate_unit_identity_in_second_field` is differential-verified
with seven native snapshots. It reads the identity at holder `+4`, resolves the
first active unit record with that identity, requires configuration kind `2`
and an unsigned nonzero value at `+0x10`, and returns the identity or
`0x0000FFFF`. The vectors cover missing, inactive, wrong-kind, zero-value,
last-record and high-bit-value cases. Output SHA-256 is
`cffd9e11086ac56cd318b46beba7bb1334b7dfc498118b9354b2e9b896b8c50f`.

The map interaction state `update_map_interaction_state` is differential-verified with seventeen
native snapshots. It covers auxiliary-window and reserved-top cursor overrides,
inactive-window rejection, every horizontal and vertical edge band, all native
combined-direction cursor values, the eight-cell interaction-step branch,
camera clamping at all four map boundaries, the ordered two-tick delay, map
state refresh, camera move and wait sequence, and the no-edge exit. Output
SHA-256 is
`1233c0408aa79590fad4a845bf55b357538d1db9192b07ca660e80baed790f81`.

The dialog-display pair `display_map_dialog` and `display_dialog_text` is differential-verified
with seventeen native snapshots. It preserves both dialog text formats, distinct
camera read order and repeated viewport reads, map-positioned four-way arrows,
the unit identity table, repeated status-coordinate lookups, narrator versus
portrait geometry, portrait backing-store restoration, three-line unit and
four-line narrator pagination, and the complete ordered paint, delay and hover
sequence. Output SHA-256 is
`96ad64a9f6ae506835b95e48b1d7ed31ed3661939b087b88ba5a9fe8cea0a371`.

The action-form tile renderer `draw_action_form_tile` is differential-verified with eleven
native snapshots. It covers signed camera origins and tile coordinates,
truncating division toward zero, 32-bit wrapping index and screen arithmetic,
map-width bytes zero and `0xFF`, the exact render-frame retain/lookup/draw/release
order, and the native upper screen inset. Output SHA-256 is
`5994cdfa1446c15c23017f39b7645d6da28aa738c54eb99054b68bd6ee5a76b9`.

The action score bars `action_panel_score_bar_action_score_bars_slot_1`, `action_panel_score_bar_action_score_bars_slot_2` and `action_panel_score_bar_action_score_bars_slot_3` are
differential-verified with twenty-eight native snapshots. The suite covers the
receiver action-record pointer, selected-unit entry and field reads, every
projected and saturated threshold branch, the special-word double, condition
suppression, receiver-flag gating, repeated native helper calls, and the third
bar's entry-record score lookup. Output SHA-256 is
`91d2fd26c5ddffb3b68150cc56145a9e0fc251672af5292ff282aa8639e29f54`.

The action-condition ratios `action_condition_ratio` and `action_condition_marker_ratio` are
differential-verified with twenty-five native snapshots. The suite covers both
helper variants, receiver and selected-unit record identity, every unsigned
ratio band, marker `0x29` detection, and the AL-only branches' preserved EAX
upper bits. Output SHA-256 is
`46153e30879f36e6243e1cb93158340b5b3a8aa61a30b20682e7ccd1104c9a91`.

The map-camera initializer `initialize_map_camera` is differential-verified with twelve
native snapshots. The suite compares the complete `0x1B86`-byte object, all
argument and constant stores, map-width and map-height reads in native order,
the `0xFF` marker at `+0x1B85`, and signed minimum branches for zero, negative,
high-bit and boundary origins. Output SHA-256 is
`67a8a216f22cad7b6eb5b9e5f4f089f4beed83ed69f264bb0ffe94299445b5a2`.

The map-marker patterns `mark_adjacent_cells`, `mark_diagonal_cells` and `mark_entire_map` are
differential-verified with twelve native snapshots. The suite covers ordered
orthogonal and diagonal neighbors, edge rejection, zero dimensions, map-width
and map-height byte bounds, row-major full-map traversal, and high-word masking
of the packed coordinate argument. Every successful marker call and the final
`action_neighbor_coordinates` scratch pair match the shipped executable. Output SHA-256 is
`d69f266bb36ebc34b1eb951ca18497153f496757e9080557a494f04a76a3aa08`.

The complete map-outline dispatcher `mark_map_outline` is differential-verified with
thirty-six native snapshots. It preserves the optional center mark, all sixteen
native pattern values, every radius and perimeter loop, combined adjacency and
diagonal paths, the empty case-11 default, entire-map traversal, signed byte
wrapping around the origin, and the exact successful marker-call order. Output
SHA-256 is
`517a208df0f275a6a26440ca72449250f7b0d83b0732479a691c1df7fae323db`.

The action commit sequence `reset_action_state` is differential-verified with twelve
native snapshots. It preserves the distinct selected-action sound/alignment path
and map-configuration path, the conditional disabled-action restore, action
record saturation update, fixed `0x004B3D08` resident-map restoration, action
toggle and image refresh, and the full `0x73` unit scan including the exact
required second status read before resetting a matching unit. Output SHA-256 is
`a8e24d105d65f6950a64f22c900bd2f1c0a7b24a17268046345b778c1df8e93e`.

The disabled-action restore wrapper `restore_disabled_action` is differential-verified with
five native snapshots. It preserves the unsigned `0x1A` boundary, the exact
`0xCC`-byte record buffer, the `load_resource_records_28a` loader call, and the fixed
`0x004B5DF0` receiver plus original index passed through `apply_restored_unit_action`. Output
SHA-256 is
`97736f338e2d522de00cd250db6488da6a9299438dba9be96c759d23e04d0cec`.

The action-form animation `animate_action_form` is differential-verified with seven
native snapshots. It preserves the receiver-pointer-high coordinate argument,
the two-pair fade, the twelve-frame shrink, the two-level fade followed by
sixteen tint and sixteen capture/blend frames, every repeated container lookup
in native order, and unconditional destruction of the local resource holder.
Output SHA-256 is
`a9eb506b6d5068f6306cb69a5d602ef650ba57fe5948b7e8ab0215a10ec0acdc`.

The restored-unit action display `apply_restored_unit_action` is differential-verified with
seven native snapshots. It preserves the ascending `0x73`-record identity scan,
first-match state-two gate, packed-coordinate map centering, text display, and
the conditional clear/display/set/refresh sequence for records carrying both
mask bits two and four. Output SHA-256 is
`527d726e317e835bcc7ba7404301bec6a7a5c07a57916b56da8a67eb6c646566`.

The camera-alignment trio `align_camera_to_unit`, `set_map_origin` and `follow_map_unit` is
differential-verified with twenty native snapshots. It preserves signed
truncation by `0x30`, byte narrowing and signed comparison of unit coordinates,
viewport expansion and contraction, zero and high-byte mode values, half-extent
saturation, fixed map-dimension clamping, the native wrapping result for
negative extents, selected-unit lookup, centered camera following, and signed
walking of both axes until the unit is visible. Output SHA-256 is
`bfd5fcc63d37b80c882d16d9fc76e3c4609e3ffbbb46a4b722a38c25aaf968b3`.

The camera-origin motion set `prepare_map_origin_motion`, `animate_map_origin` and `recenter_map_origin` is
differential-verified with seventeen native snapshots. It preserves the previous
region invalidation, one/three/five-cell inset extents, `0xFF` refresh skip,
the unconditional `invoke_fixed_default_wait` call, signed pixel-to-cell conversion, and every
one-to-four-cell movement step toward the requested byte origin. The recenter
wrapper covers positive, negative, sub-cell and high-bit `+0x48`/`+0x4C`
origins. Output SHA-256 is
`d650cd0796d0bec2cf1d53366d75bcf00168b9ac0ad77c1a43267df7b0f0ce1d`.

The unit map-focus entry `focus_map_on_unit` is differential-verified with ten native
snapshots. It preserves the configuration-byte-two gate, the global frame-lock
drain before coordinate lookup, the ordered prepare/center/resolve/panel-reset
sequence and the exact packed coordinate bytes supplied to each stage. Coverage
includes states zero through three, zero, two and `0xFF` frame locks, zero and
maximum coordinate bytes, and mixed boundary coordinates. Output SHA-256 is
`d3b7e49ce7ce6e5f855f12db48eb866a38b85e67d22a24b9a0ce50d2d44634f2`.

The map edge-scroll cursor loop `scroll_map_cursor` is differential-verified with seven
native snapshots. It preserves cursor ten initialization, the map-active flag,
the four-tick deadline, interaction-code polling, ten/eleven cursor toggling,
cursor and map refresh order, the fixed record byte increment modulo eight, and
the final inactive state with cursor zero. Output SHA-256 is
`765ed31d1bceb32d8918e9e01d3f37f291b467c392be114f1f25717806c6efa3`.

The map unit-hover entry `render_map_unit_hover` is differential-verified with eight native
snapshots. It preserves signed camera-origin division, the `0xFF/0xFF` early
exit and one-axis continuation, hover-cell render and capture, cursor
resolution, half-screen panel adjustment, the 3x2 information panel, fixed unit
names, player and command text formats, four grayscale status icons, all
conditional icon overlays, frame release, and the optional edge-scroll
interaction in exact dependency order. Output SHA-256 is
`01fd2e5117ebc2741cad71149976884fbe6624995360b69f4137badc8cca7502`.

The action-panel update sequence `update_action_panel_run` is differential-verified with ten
native snapshots. It preserves the two update ticks, mode-zero and mode-one
action-variant reads, mode-two item reads, the distinct mode-one and mode-two
render paths, record increment order, map refresh, cursor early exit, four-tick
delay and final preview cleanup. Output SHA-256 is
`6eee49873910cf188fc7b6ff319b37c5e6619b1240e7013971a5954ff1fae690`.

The occupied-cell unit-sprite chain `select_unit_sprite`, `render_unit_image` and `draw_map_unit`
is differential-verified with forty-one native snapshots. The map-region renderer
now calls the reconstructed sprite selector and renderer instead of a no-op.
Coverage includes terrain overlays, action-13 class variants and row reversal,
the tint and condition adjustments, every bit-2/4/8 status-icon texture and both
condition-mode positions. Output SHA-256 is
`78f2a9d5db1b4232d7a4564e46992726f0f0987727d0b0f221beffc316c7b1dd`.

The unit effect dispatcher `dispatch_unit_effect` is differential-verified with
thirty-one native snapshots. It preserves all six attribute comparisons,
less/equal/greater outcomes, mode-six state precedence and unconditional bit
`0x80` override, invalid modes, byte masking, the fixed `MEFF.E5` resource
lookup and limits, conditional single-frame presentation, unconditional scene
destruction and final action toggle. Output SHA-256 is
`07c67e768343e41d366b3968d23fa739ba8d8f0aa1d77b18292250d0124778a4`.

The action-tile sound selector `play_action_tile_sound` is differential-verified with
thirty-one native snapshots. It preserves selector and coordinate byte masks,
the selector-`0x14` early return, the `0xFFFF/0xFFFF` action-code shortcut,
action-code sound overrides, selector sound groups and the exact direct-sound
state and restart arguments. Output SHA-256 is
`dcbd7c5281a5af5936fc83899d71eb040dd89e5725caefd42822a04beb3f4033`.

The adjacent action-result helpers `play_action_sound`, `choose_action_mode` and
`refresh_action_map` are differential-verified with twenty-five native snapshots. They
preserve the fixed cursor sound coordinates, action-mode byte masking and title
error formatting arguments, signed camera quotient calculation and one-cell map
refresh arguments. Output SHA-256 values are
`3bfe5897392800f67cae1c1011e137f9db8688b92aeb37c430476ade022c53b7`,
`fdef2bbe2d9df36abe7ca5d47c4c5267d1a5e3084d1b2f8e7eef1253d8a027b4` and
`7ea6ebc76bf6ffb4facf063cc59c51a43df735eafe163e5d08b207be5552fd0b`.

The unit-action image refresh `refresh_action_image` is differential-verified with eight
native snapshots. It preserves the requested/reported state comparison, the
unit-class image offsets, both 48-by-96 and 48-by-48 row reversals into the fixed
scratch container, the 0x1200/0x900 byte copies and the final bit-eight update.
Output SHA-256 is
`f5dce78d352548464f8934749c6f57f75b6c7d699ddec386d74c849d93d329df`.

The movement-image preparation `prepare_action_movement_image` is differential-verified with seven
native snapshots. It preserves resource reset/open/icon/decode/close order, the
UNIT_MOV.E5 path, action-icon byte, fixed movement destination, the 0x6300-byte
class image copy, state-bit preservation and the two-path integration with
`refresh_action_image`. Output SHA-256 is
`f28e22fbd35899805ad0fbc87335e5e29e939fcc9e6f93071029704463fd5aa7`.

The action-status renderer `render_action_status_text` is differential-verified with ten native
snapshots. It preserves state normalization, the optional completed-action
color brightening, colors and shadow choices for states zero through three, the
fixed `0x00492F38` text surface, record-name formatting and the exact restoration
order for color, shadow index and shadow enablement. Output SHA-256 is
`f4ee19581aad1618aaba328d57922132e198847a904bf374e084e71e23ad3896`.

The action-gauge proportion helper `action_gauge` is differential-verified with
eleven native snapshots. It preserves action-limit selection, the mode-two
`0xFF` sentinel, 32-bit multiplication wraparound, shifting and unsigned
truncating division. Output SHA-256 is
`f941b911e6af347a71fe2b8c66d6d6ddd40bb58a539f5504987f32405f8a017c`.

The dual and single action-gauge renderers `render_dual_action_gauge` and `render_action_gauge` are
differential-verified with twelve native snapshots. They preserve the two-layer
value swap for label modes three and four, four palette offsets, exact
proportional fill rectangles, score labels, the mode-two MAX sentinel, fixed
text-surface attribute order and final shadow reset. Output SHA-256 is
`f5ceecc08922c5b8229424a4dbd2cf0afd1234b806311c53f3d3e09a829cf985`.

The action-display delta resolver `action_display_delta` is differential-verified with ten
native snapshots. It preserves item entry decoding, condition bytes `0x3F` and
`0x40`, unsigned available-capacity subtraction, the `0xFF` sentinel and the
native duplicate score lookup on the clamping path. Output SHA-256 is
`6544799e347cda2f87a1abf00ee1ccf22412e25285b1127bec24c019947ba35f`.

The map-region configurator `configure_map_region` is differential-verified with eight
native snapshots. It preserves the four byte-sized camera fields, 32-bit cell
coordinate wrapping, the 48-pixel capture extent, the fixed texture container
lookup sequence, tint and redraw order, all three border passes and the final
frame release. Output SHA-256 is
`08f3c9ac1fd0f91864686463e51445245c3ef02bb4c1a2d373daa986c1151698`.

The complete action-panel main renderer `render_action_panel_default_render_slot_1` is differential-verified
with sixteen native snapshots. It preserves the packed clamp result, the
4-by-2 map configuration, signed camera-to-text geometry, status and class
header order, every mode-zero through mode-four gauge and predicate branch,
both 24-pixel icon loads, the duplicate mode-zero record-byte lookup, the exact
text formats and colours, secondary panel dispatch, camera state clear and frame
release. The previously verified `reset_forwarded_object` forwarder now invokes this renderer
by default. Output SHA-256 is
`f863832fd622c497e81187244808da6311e682339c9b88d49d79c85a9134155c`.

The action-upgrade availability predicate `upgrade_action_availability` is differential-verified
with twenty-four native snapshots. It preserves item-condition lookup, the
diagnostic-only unit state checks for conditions `0x41` through `0x45`, action
level and source rejection boundaries, modulo-three upgrade thresholds, the
duplicate action-record lookup on the level-check path and all four native error
message argument layouts. Output SHA-256 is
`4d2f8407c8dca7a52c51c0cce306be567b170e0198a69b542422089a7e8e5488`.

The action-panel secondary text renderer `render_action_panel_secondary_text` is differential-verified
with seventeen native snapshots. It preserves all four native text modes, the
short-circuited generic-class checks, mode-two stack-local coordinate updates,
fixed action and weather pointer tables and the condition jump table that selects
direct values, valid-invalid text or unsigned divide-by-100 output. Output
SHA-256 is
`2c75a430b49b7d8d3b418b30f5580b16dcf76ae8dae92bb80e9a0244071e8e0c`.

The scene composition renderer `render_scene_composition` and both unwind continuations
`scene_composition_exception_cleanup`/`finalize_scene_composition` are differential-verified with ten regular native
snapshots plus two direct handler snapshots. The suite preserves inactive and
active state dispatch, zero through five layers, first-layer capture-only
behavior, conditional sound restarts, signed center coordinates, deadline
updates, exception reset/raise ordering and the exact handler continuation.
Output SHA-256 is
`3cc9b332e4d91db1232653edfd69685e20ff8d4045955e2a3d9712d4ee4114bc`.
The same audit corrected the native `ret 8` convention for `raise_cpp_exception` and the
missing reregister conventions of `render_scene_surface` and `state_allows_action`.

The embedded rich-edit modal initializer `initialize_embedded_rich_edit_modal` is differential-verified
with nine native snapshots. It preserves the exact control `0x5CF`
initialization, ten-row panel resize, screen-to-client movement of control 2 by
the signed delta, outer-window extension with flags `0xE`, unchanged position
origin and Z-order, and final centering over fixed game window `0x004B6A68`.
Cases cover zero and negative deltas, null handles, high-bit handles,
coordinate overflow and high-entropy return values. Output SHA-256 is
`ea682a06ead701d7051554aed4000772f3dfb6ef468163f510eb1c9b8b672292`.

The embedded choice-dialog handler `handle_embedded_choice_dialog_message` is differential-verified with
nine native snapshots. It preserves the editor-first short circuit, item
`0x2B`, the signed `< 200` selection-insertion gate, exact dialog result and
outer virtual fallback. Output SHA-256 is
`5050e11ee267b2df324a0b930cc63c80bd972dda10658836bc1952b7e56a0e10`.

The rich-edit modal initializer `initialize_rich_edit_modal` is differential-verified with
eight native snapshots. It covers fixed-level population, tracker attachment,
two-column layout, list replacement, editor initialization, action-zero
insertion, close-command removal and parent-relative centering. Output SHA-256
is `8b54dee92b8ebba49100678595bc10f04ec37317539a1ed03b438acff2c5671e`.

The rich-edit modal layout function `layout_rich_edit_modal` is differential-verified with
eight native snapshots. It covers font measurement, empty-line fallback,
newline-delimited extents, signed grow and shrink deltas, style replacement,
optional captions, mixed child classes, three-button sorting, width
distribution and default-focus behavior. Output SHA-256 is
`df69dd1f7d20ea8696d695f5ba678032977d2f40be1b9aa8f1cfb90ba7ec5cd5`.

The unit-information preview chain `refresh_unit_info_preview`, `refresh_hit_area_preview`, `refresh_effect_area_preview`
and `layout_unit_info_previews` is differential-verified with eight native snapshots. It
covers record-backed control text, tracker movement, class and movement fields,
both resource fallbacks, resource handle close/destroy ordering, surface
switching, signed 32-bit preview centering and companion-window reparenting.
Output SHA-256 is
`231a1ffa38b5acf61f2f8fe0b133a19e62a8711c2779fc56d4f4572e5bb51c36`.

The dialog-tracking pair `dialog_tracking_window` and `dialog_tracking_message` is differential-verified
with seventeen native snapshots. It covers tracker allocation success, existing
and failed-allocation paths, lookup hit and miss behavior, all eight vtable
slots, the conditional bold command, both reparent paths, the repaint path and
the preserved default-slot result. Output SHA-256 is
`49ed3bc9b723e6f6591e32585827fd8517df528058637f3e059e833164854cd3`.

The simple dialog forwarders `reset_forwarded_object`, `close_forwarded_dialog`, `dispatch_byte_pair` and
`dispatch_main_window_pair` are differential-verified with ten native snapshots. The suite
checks fixed reset arguments, low-byte update followed by `EndDialog`, the
original partial-register packing quirk in `dispatch_byte_pair`, and the copied
two-dword main-window payload. Output SHA-256 is
`f2f34db59d95a3ed33c9b995a865fe5afa0ea3d4900c06ac1d360d1c5abdf407`.

The action-class predicates `action_class_is_in_physical_set`, `action_class_is_two_or_four`, `action_class_is_in_default_set` and
`action_field_meets_fifth` are differential-verified with fifty-three native snapshots. They
preserve the low-byte class tests, the exact seven-value and eight-value class
sets, unsigned division by five, the conditional mask check and the native fact
that `action_field_meets_fifth` does not forward its incoming stack argument. Output SHA-256
is `cf22d0c3f531b8770353ef7c981c8335ef1235d5e9186f5e7aad63a959cc8806`.

The target-action availability check `target_action_is_available` is differential-verified with
fourteen native snapshots. It preserves the row-major map lookup, the special
`0xFF` branch that bypasses the class check, the class byte requirement of one,
and the final movement-cost low-byte test. Output SHA-256 is
`85b64a997872880981c3e3ca77eabb8f46e27d82b722ee70e4e108acfe761d45`.

The neighbor-occupancy check `target_in_neighbor_occupancy` is differential-verified with ten
native snapshots. It preserves the class-record position copy, four-direction
scan, `0xFF` x-coordinate skip, immediate target-`0xFF` rejection, and the fact
that only the low byte of the occupant result participates in the match while
the complete return value remains observable to the differential probe. Output
SHA-256 is `d5abeb619f4202e6bf9eedcc1fbcdca25fbcfeca27c90093f1b602b1db0e8900`.

The neighbor-decision check `target_neighbor_decision` is differential-verified with fourteen
native snapshots. It preserves the native high-address bytes when packing the
two occupancy arguments, tests the complete occupancy result for nonzero,
performs the `0xFF` coordinate comparison, reads state twice only when the
first byte is nonzero, and copies `+6/+7` to `+9/+A` followed by state `3` only
for first state `0` or `4`. Output SHA-256 is
`5dd2a9b2b3620a6a5565e3c373f7b1e2d3c309ef62bd40304a9d48b717c1031b`.

The bounded-parameter dispatcher `store_bounded_parameter` is differential-verified with
twenty-one native snapshots. It preserves the low-byte selector, unsigned clamp
order and exact destinations: five bytes limited to `0xFF`, dword `+0x1C`
limited to 500, byte `+0x20` limited to 250, and no write for other selectors.
Output SHA-256 is
`7eeb22eb151efea759325d7ef7ccb61151f0d66343da773b97192749705ee150`.

The editor-condition refresh `refresh_editor_condition` is differential-verified with four
native snapshots. It preserves the complete nonzero predicate test, the fixed
state receiver and value, the fixed map receiver, call order, and the no-call
zero-predicate path. Output SHA-256 is
`a8ccce6208abdc10801a04ca51390b06522f4a7ee949e53cd7c05fdb0a8e38c8`.

The cursor-field refresh `refresh_cursor_fields` is differential-verified with five native
snapshots. It preserves the fixed tracker poll, ordered reads of fields `+0x18`
and `+0x1C`, and writes to receiver `+0x1B70/+0x1B74` without disturbing the
surrounding object region. Output SHA-256 is
`c0a4df27bffe7cfb54daf63a44367f23f294c77d77a555d2277604f0f6219d58`.

The object-storage initializer `initialize_object_storage` is differential-verified with five
native snapshots. It proves the fixed 250-entry five-byte range walk, identity
callback `identity_and_return`, final `+0x508` identity call, both dword clears and the
returned receiver, comparing the complete `0x524`-byte object. Output SHA-256 is
`2bb9a396f5d7ae81e49e1f24dcd0ee5ffde66d51e75b7570954fdd88ecabbf3e`.

The record-stream codec batch verifies unit encode/decode `write_unit_state` and
`read_unit_state` plus class encode/decode `write_class_state` and `read_class_state`. Four native
snapshots compare the returned stream positions and every encoded or decoded
byte. Output SHA-256 is
`b9c3979babd2af0579d2ef5efb3e1ffc74b8c4223d0bab43bcc7af665e4704bd`.

The state-stream persistence pair verifies write entry `write_state_stream` and read
entry `read_state_stream`. Four native snapshots compare cursor transitions, exact
file operations, the complete `0x1703` payload, unit data, all 115 class
records and the map block. Output SHA-256 is
`8ba7a1fca7e629b1646ebcef084bd663a948ab71294f855b3b889596b9310c64`.

The map-selection clamp `clamp_map_selection` is verified with twenty native snapshots
covering selected and unselected records, width and height boundary paths,
camera wraparound and vertical walking. Output SHA-256 is
`c22405d0634d59204ab77d85cb69cfa22f789274bfd054e4e9b373470368ab03`.

The unit-coordinate label `draw_unit_coordinate_label` is verified with sixteen native snapshots.
It preserves the masked record lookup, the otherwise unused string-length call,
zero-value early exit, camera subtraction and signed viewport short-circuit order,
full-width formatting, low-byte color/shadow truncation, text offset `0x38`, and
the exact configure/move/retain/draw/release/disable sequence. Output SHA-256 is
`b6b0e2f6f7c8a894d3db34820846263eda858bb1b200e5dda94a0d154a1ef1c7`.

The state-dialog path now includes differential verification for the dialog
object constructor `initialize_save_dialog_object`, save entry `save_state_dialog`, load entry
`load_state_dialog`, load-success continuation `finish_load_state`, and prompt sequence
`prompt_and_save_state`. The suites cover the complete constructor buffer, the fixed busy
gate, signed dialog-result band `0..9`, unconditional embedded-object
destruction, modes 0 and 1, the no-UI cancellation branch, the exact mode-2
status clear/fade/close order, the mode-3 fixed byte-5 store, prompt
cancellation/acceptance, fixed text arguments and the always-executed palette
initialization. Their output SHA-256 values are
`612c4befc55bf11343f0d1c2a86103f0cbe8710af7586b9eeb23e80b900ab70e`,
`1ae73e430b5e076b809520ff26330ea46ab2572a97d39a33d4a10793f2e6569b`, and
`ff2fda36601bc06b10ccbea1597ab476840a32c8d20d2ac1144075367bb5c2d1`.

Three status-command paths are now differential-verified. `toggle_status_ui` proves
the three distinct fresh reads used to update the window border, command menu
and fixed state field. `toggle_popup_window` proves popup-window handle rereads around
the visible/hidden branches and the exact render/show/render order.
`run_configuration_dialog` proves construction, configuration-dialog invocation and destruction
of the exact `0xEA4`-byte stack object. Their output SHA-256 values are
`c8b4ab9cd8b5a244f3fedbe61b00ef3dbdc397170e8037ee315c39d3b9e1d78d`,
`fcb9b2bb5b039ca879b7ada74cc01ed623cd351ad5be98cef6adfe8d3a738c83` and
`246551fb02cc6f198591efb79ec363217392654e3cd9b0cb10625fd5a9c718b7`.

The status-window setup and cleanup chain `initialize_status_windows`, `drain_status_window_message_classes`,
`drain_status_window_messages`, `place_status_window` and `close_status_dialogs` is differential-verified with
twenty-one vectors. It also covers the shared `load_status_window_bitmap` bitmap-resource path:
the temporary seven-dword surface is initialized, the program-instance bitmap is
loaded and rebuilt, its detached GDI handle becomes the function result, and the
temporary surface is destroyed in all four resource-`0x155` through `0x158`
vectors. The setup chain preserves
message draining in both native class ranges, the four-or-none selector bound,
the 50-pixel status-window placement, all four dialog handles and procedure
addresses, show/redraw/wait ordering, action-table rebuild, final status-bit
clear, and ordered EndDialog calls followed by handle clearing in all four
slots. The verification also reports the full ordered native call trace and
complete `0x40`-byte receiver snapshot.

The four status-window procedures `status_window_proc_slot0`, `status_window_proc_slot1`, `status_window_proc_slot2` and
`status_window_proc_slot3` are differential-verified with twenty-eight native snapshots. The
suite covers resize, destroy, dialog initialization, command forwarding, both
active and inactive owner-draw paths, and unhandled messages for every procedure.
It proves the per-procedure resource IDs, global handle slots and status-bit
indices; the class-style read before the first `GetDlgItem`; the second
`GetDlgItem` after bitmap loading; the exact `SetClassLongA` and `SendMessageA`
arguments; and the always-zero return value. Output SHA-256 is
`f07df8e26bd3cbe3222b2ad8b8f1b9fe0ba94c9f0be2fe811280e0f581d7736f`.

The status-window command dispatcher `status_window_draw_content` is differential-verified with
fifteen native snapshots using its actual cdecl signature `(slot, bitmap,
command)`. The suite distinguishes invalid command words, already-active slots,
empty and nonempty warehouse/buy/sell flags, inactive selected records, all four
dispatch slots, candidate-selection success and failure, and out-of-range slots.
It verifies the unconditional selected-record read, the
menu/clear/release call sequence, action-table selector truncation, field
`+0x00` versus `+0x04` selection, item-name formatting, the exact GBK dialog
bytes including `是！`, pending-flag consumption, secondary-window transition,
and the final menu restoration. Complete `0x30`-byte receiver and
`0x004AE4C0` state snapshots are compared. Output SHA-256 is
`779bce0a9b21af379bf1649763ab2823a0de27d598d3ed81f3a7ee9a1823afee`.

The save/status list initializer `initialize_status_list` is differential-verified with
eight native snapshots. It covers the fixed three-column layout, both measured
column templates, three column formats and widths including zero and negative
results, all ten paired SV00D/SV00S reads, unused slots, generic/round/battle
text branches, record-index boundaries at `0x39` and `0x3A`, image-list
installation, and the ordered ten row update/submit sequence. The suite
compares the complete initialized `0x21C`-byte data/text area and full callback
trace. Output SHA-256 is
`4c431706bfa35c596ee0a1c0d4a0a44fb4c102919de5193c3fdb50cb540aab65`.

The unit property action `prepare_unit_property_action` is differential-verified with twelve
native snapshots. It preserves the selection call's non-zero-extended register
arguments, unit and action record stores, availability gate, effect byte `0x2C`,
all five selector masks and the untouched selector paths. Output SHA-256 is
`53b2c7f84267e3c7ce609f9bd25d5b863d255d2ddaed7cb9bceaae7d8c470fee`.

The action-slot path `prepare_unit_slot_action` is differential-verified with ten native
snapshots. It preserves the selection argument register residue, availability
gate, effect `0xFF`, action/item digit sum and refresh, both score calculations,
and the distinct deterministic/stale EDX paths into the class-five and class-six
limit stores. Output SHA-256 is
`9cce3fefd5653f43abed2898de9fbd641e3c0c5dc1dd086f00165d235d5f4a64`.

The runtime world reset `reset_runtime_world` is differential-verified with six vectors.
It preserves cursor resource `0x7F02`, the saved-cursor restoration, the
ordered reset/triangle/map/globals/transition chain, and the exact global
values `0x00498070 = 0`, `0x0049CEE4 = 0xFFFF` and `0x0049CEE0 = 0x00FF`.

The status-world transition `finish_status_world_transition` is differential-verified with nine
vectors. It preserves the sentinel clear, all 128 unit-status unpack operations,
the native high-nibble and marker filters, ordered rebuilt-record callbacks,
scene-mode clearing, palette/map restoration and the inactive-mode reset path.

The status battle-layout switch `switch_status_mode` is differential-verified with
eleven vectors. It preserves the eight-entry selector table clear, layer/row/
column scan order, mode-one unit creation and initialization, the `F100` to
`F800` slot classification, coordinate transformation, fixed `0x50` by `0x48`
dimensions, immediate sentinel termination and the independent `F900` path.

The status-record retirement path `retire_status_record` is differential-verified with
ten vectors. It preserves the native status marker `4`, the low-16-bit action
slot lookup from record `+0x3C`, the below-32 global bit clear at `0x00498070`
and the final `0xFFFF` slot retirement while comparing the complete `0x40`-byte
record and resulting global mask.

The status-record maintenance loop `maintain_status_records` is differential-verified with
eight vectors over the complete 128-record table. It preserves the fixed
`0x40` pointer stride, marker-bit `0x8000` gate, direct retirement for states
other than two, state-two stream processing, and retirement only when the
stream result's low word is `0xFFFF`.

The status occupancy check `check_status_occupancy` is differential-verified with thirteen
vectors. It preserves the native map rectangle probe and its complete argument
order, the unit-scan switch, exclusion of record words `0x49CEE4` and
`0x498078`, marker filtering, the valid `8..90` coordinate window and the
inclusive 3x3 target-area rejection.

The status pair-direction path `classify_status_pair_direction` is differential-verified with eight
vectors. It preserves the otherwise easily lost distinction between equal
coordinates, which read object `+0x2E`, and unequal coordinates, which call the
endpoint direction classifier and intentionally discard its return value.

The status direction selector `select_status_direction` is differential-verified with ten
vectors. It preserves the fixed container query and map-column lookup, the
early `0xFFFF` result for a zero starting cost, the four-direction order
relative to `0x00498058`, failed-footprint skipping, strict cost improvement
without tie replacement, and 16-bit direction wraparound.

The status path generator `build_status_path` is differential-verified with eight
vectors. It preserves first-clear-bit allocation, object fields `+0x3C` and
`+0x3E`, the shifted `0x400`-byte path offset, fixed-container lookup, initial
direction classification, cheapest-direction walk, low-word truncation for
terminal `0xFFFF`, terminal low-byte code OR `0x10`, and the final `0xEF`
sentinel.

The sequence and file-handle helpers `forward_run_slot_7`, `forward_run_slot_8`, `remove_file`
and `file_size` are differential-verified in the expanded forty-five-vector
small-forwarder suite. The snapshots cover canonical zero-or-one sequence
reload results, the four-byte mode-zero write followed by reload, handle close
before path deletion with the deletion result returned through EAX, and the
null-handle plus `0xFFFFFFFF` file-size failure paths.

The file-I/O helpers `read_file_default_read_file`, `seek_file`, `write_file_write_file_at` and `write_file_at`
are differential-verified with fourteen dedicated native snapshots. They preserve the
seven-call read retry boundary, first-read and null-handle paths, normalized
seek modes, invalid-mode fallback, null/full/partial write counts and the
WriteFile-failure zero result plus the composed seek-then-write call order,
without mocking the addresses under test.

The save-file creation helper `NativeFileHandle::open_or_create_file` is differential-verified with three
native snapshots. It leaves an existing holder untouched, creates a missing file
through `CreateFileA` with read-write access, share-read, `OPEN_ALWAYS` and flags
`0x80`, and preserves the native `0xFFFFFFFF` failure sentinel in the holder
while returning zero.

The file-size query `query_file_size` is differential-verified with four native
snapshots. It preserves the `FindFirstFileA` result and low size dword, the
immediate zero return without `FindClose` when the high size dword is nonzero,
the close of a valid handle, the close of `INVALID_HANDLE_VALUE`, and the skipped
close for a null handle.

The execution-error message path `show_execution_error` is differential-verified with two
native snapshots. It preserves the `%s` formatting call, the 128-byte stack
buffer, the exact GBK execution-error caption, the current main-window parent,
`MessageBoxA` flags `0x2030`, and the subsequent native exit request for both
populated and null parent handles.

The complete scene-persistence pair `load_scene_persistence` and `save_scene_persistence` is
differential-verified with three native snapshots. The load path preserves the
mode-two open, all `0x73` eight-field records, the `0x181`-byte tail block,
adjacent byte fields, `0x800` dwords, both final dwords, the ten-byte trailer,
trailer import, close and release. The save path preserves the inverse write
order, mode-one open, current-directory creation fallback, exported trailer
length, final write result, close and release. The snapshots compare all 2,975
access offsets and sizes, the FNV-1a hash of every scene byte written, and the
complete ordered I/O event sequence.

The status-flag helpers `clear_status_flag_and_write`, `set_status_flag_write_and_restore` and `pulse_status_mask` are
differential-verified with eleven dedicated native snapshots. They preserve the
16-bit status word at `0x004B0770`, sequence mode one, pushed transition argument
`0xFFFF`, the fixed-scene receiver `0x00492F90`, restoration after the temporary
set path, and the full 32-bit complement/AND behavior of the mask clear path.

The sequence storage lifecycle pair `initialize_sequence_storage` and `destroy_sequence_storage` is
differential-verified with seven native snapshots. The constructor checks the
control-window base fields, all `0x73` embedded `0x40`-byte record calls in
forward order, late vtable install and returned receiver. The destructor checks
the base vtable, signed forward pointer release order, both owned allocations
and the final destructor receiver at object offset `0x04`.

The sequence participant statistic `calculate_trimmed_participant_stat` is differential-verified with
ten native snapshots. It preserves the `0xFFFF` candidate terminator scan,
record byte `+0x2C` reads through the native action-record layout, descending
bubble order, one-quarter upper trim, the distinct `count - trim` summation
bound, and unsigned division by `count - 2 * trim`.

The sequence candidate selector `collect_sequence_candidates` is differential-verified with
seven native snapshots. It preserves the five-entry excluded and preferred
tables, the base-record insertion rule, the zero and `0xFFFF` filters, forward
record scanning, duplicate detection by the low 12 record bits, historical
capacity growth, the conditional native order dialog, and the published
candidate terminator. The participant statistic now uses the same action-record
storage as the rest of the recovered runtime.

The sequence transition reload `refresh_sequence_record` is differential-verified with six
native snapshots. It independently rereads the transition byte for the quotient
and remainder, updates both `R_xx.EEX` and `S_xx.EEX` names, selects the parity
path, and preserves the exact open, size, allocator-retry, allocation, read,
close, load, handle-release, buffer-free and error order for successful, short
read, load-failure, allocation-failure and open-failure paths, including the
selected filename passed to both named file errors.

The sequence control dispatcher `process_sequence_control` is differential-verified with
eight native snapshots. It preserves the initial reload gate, the distinct
state-four branches around `read_sequence_state`, the final field check through
`field_u32_reload_sequence_entries_slot_1`, the last-result return contract, and the exact increment, refresh,
virtual reset, begin-frame and commit-frame side-effect order.

The status-aware dispatcher `process_sequence_status` adds eight native snapshots. It scans
all 128 fixed status records, preserves the marked-record and state zero, one
or two short-circuit reads, continues scanning after a match, returns six when
any match exists, and otherwise delegates to the verified `process_sequence_control` state
contract.

The map reachable-area renderer `draw_map_reachable_area` is differential-verified with nine
native snapshots. It scans all `0x73` unit records, applies the original
configuration and state-byte filters, preserves the four draw-group colors and
their call order, and renders the group-zero inner overlay only when both mask
bits are present.

The full map initialization path `initialize_map_render` is differential-verified with six
native snapshots. It preserves the signed width/height division and 32-bit
multiply, complete bitmap draw, nested reachable-area and viewport calls, saved
viewport reset, frame lock order and final main-window activation.

The map phase transition `render_map_phase_transition` is differential-verified with thirteen
native snapshots. It preserves the truncated signed camera-origin division,
friendly/enemy checkerboard and text colors, the native 48/64-pixel threshold,
both forward and reverse column passes, the friendly-only round title, the
complete `0x73` unit action-mask cleanup, map rebuild, camera byte restoration
and replay of the same scroll direction with complete state, camera and unit
record hashes.

The item-card overlay `render_item_card_overlay`, its offset-bitmap helper `draw_map_offset_bitmap`, the
centered pause label `draw_centered_pause_text` and the pause-screen restore sequence
`restore_pause_screen` are differential-verified with thirty-two native snapshots. They preserve the
fixed `0x104`-byte resource holder lifecycle, zero-to-three slot validation,
signed rectangle mutation and midpoint rounding, five 48-pixel card tiles,
the six inner and two outer native line calls per card, `ITEM.E5` lookup and
decode order, text cursor setup, delayed rendering and the fixed `0x28/0x38`
camera clip insets. The pause functions preserve wrapping label geometry,
three shadow passes, both dialog-record redraws around the label, the
`0x270`-by-`0x180` backdrop, and waits `0x14/0x14/10`. The offset helper was
corrected from native evidence to use the fixed camera inset rather than the
image Y coordinate for its clip top. Output SHA-256 is
`7cbeb0aebbdf2dba249b73be0bf583b7526ca77a277aef25481962aaf6c9d6d6`.

The dialog-record pause transition `draw_dialog_record_surface` and `draw_pause_record_transition` is
differential-verified with sixteen additional native snapshots. It preserves
front/back record selection, the repeated `0x14000` capture-buffer lookups,
recursive grayscale and final record blit, the fixed pause backdrop, source
buffer `0x20000` versus `0x1C000`, unsigned compact-value comparison, double
evaluation of the saturating subtraction, palette-word doubling, and the final
`0x14`-tick deadline. Output SHA-256 is
`6d5e22c935b85a1c82fefae9e27bbf92809f07f8da7faa95ff124af4cf24df9e`.

The map picture-overlay state chain `draw_map_picture_overlay`, `enable_map_picture_overlay` and
`clear_u32` is differential-verified with nine native snapshots. It preserves
the enabled early branch, message pump and renderer call order, four-frame
`0xD8` by `0x32` texture lookup with wrapping byte arithmetic, the two-bit frame
advance, enable-time frame reset and auxiliary-window hide, and disable-time
frame preservation.

The small-map window initializer `initialize_map_window` is differential-verified with ten
native snapshots. It preserves signed map-extent division, camera-to-screen
translation, window-style adjustment, right-edge clamping, the one-shot text
height correction, state-byte clearing and the exact `SMLMAP.E5` decode order.

The action-detail window procedure `action_detail_window_procedure` is now differential-verified
with seventeen native snapshots. It preserves the stdcall `ret 16` boundary,
`WM_SETCURSOR` lock and owner gates, destruction reset, all three control and
tracker initialization paths, selected-record `0x48` stride lookup, static and
hover painting forwards, capture-driven mouse tracking, guarded click handling
and the native hover-lock increment/decrement order.

The adjacent terrain, unit and action-panel dialog procedures `refresh_action_terrain_window`,
`refresh_action_unit_window` and `dispatch_action_panel_dialog` are differential-verified with thirteen native
snapshots. The tests cover selected-record refresh, companion hiding and
reparenting, default/styled border forwarding, exact handled-message return
values, fixed action-panel receiver dispatch, forced `WM_INITDIALOG` control
`0x521` and propagation of all other dispatch results.

The settings-tab selector `select_settings_tab` is differential-verified with six native
snapshots. It preserves selected-page hiding, visibility-gated tab sound,
`-1` normalization, requested-page show command and publication through
`0x0048E9A8`.

The settings-window initializer `initialize_settings_window` is differential-verified with four
native snapshots. It preserves the original first-entry callback setup, all
five page resources and window procedures, tab text insertion, selected-tab
synchronization and final action-panel refresh.

The summary dialog procedure `dispatch_settings_summary_window` and selected-button renderer
`render_settings_summary_button` are differential-verified with eleven native snapshots. They
preserve the paint/border dispatch, five stat controls, all status modes and
the exact render-block and client-rectangle sequence.

The CD-audio state chain `initialize_cd_audio`, `play_cd_track` and `select_cd_track` is now
differential-verified with thirty-one native snapshots. The original executable
runs through its real addresses while only the imported `koeicda.dll` calls,
the retry dialog, the configuration-byte setter and the status-word reader are
controlled. The traces cover initialize failure, repeated `SOUSOU` open retries,
the exact retry result of one, sign-extended drive letters, same and changed
tracks, stop-before-play ordering, failed playback, the `0x15`/`0x16` track
boundary, and status bit `0x2000`.

The nested layout-destruction pair `destroy_layout_object_invoke` and `destroy_layout_range_destroy_layout_object` is now
differential-verified through the native-object lifecycle suite. It preserves
the `+0x0C` forwarding offset, the `+0x1C` range base, stride `0x34`, count
`0x32` and fixed destructor `destroy_atl_window_module` in the original reverse-cleanup path.

The composite constructors `construct_text_layout_pair`, `construct_nested_window_module_table` and `construct_window_module_table` are now
differential-verified with fifteen full-buffer snapshots. The `0xB00`-byte
receiver captures the `+0x0C` text object, the layouts at `+0x18` and `+0x68`,
and all fifty stride-`0x34` window modules from `+0x1C` through `+0xA34`.
Zero-, patterned- and `0xFF`-initialized receivers, object-count deltas,
returns and final vtables match the original executable byte for byte.

The variadic window-text formatter `format_window_text` and help-dialog resize/show path
`resize_help_dialog` are differential-verified together with fifteen native snapshots.
The suite observes the formatter buffer, every repeated dialog/control lookup,
all rectangle and base-unit inputs, window movement and sizing calls, field
query order, fixed-text variadic arguments, object mutation and show command.

The adjacent window-teardown chain is differential-verified with seven native
snapshots. It covers tracked-handle removal, child-chain destruction, both
fixed-window hide and reparent operations, repeated global loads, ignored return
values and receiver-field mutation in native call order.

The item product-panel refresh `refresh_item_product_panel` verifies dialog lookup, tracked-window
installation, wrapping record addressing, zero-extended field reads and the
complete five-argument panel-population call order.

The item-state painter `paint_item_state` extends the window-item layout suite to
one hundred thirty-two native snapshots. It verifies the unconditional state draw, dialog
item 0x565 branch, complete 0x20-byte render-block initialization, client
rectangle query and mode-five styled-text call.

The item activation guard `set_item_activation` verifies the zero-extended
resource-byte test, the conditional receiver write and unchanged `+0x14` state
on falsey results.

The item mouse-message state machine `dispatch_item_mouse_message` verifies the original
capture, hit-test, press, release, parent-notification and virtual base-dispatch
order for messages `0x0200`, `0x0201`, `0x0202`, `0x0204`, `0x0205` and
`0x0215`.

The item-detail refresh `refresh_item_details` verifies the dialog-tracker attachment,
visible and missing item formatting branches, control disable state, record
lookup and image-list selection in native call order. Its visible branch now
executes the recovered item-label formatter rather than a test stub.

The item-label formatter `format_item_label` verifies missing index `0xFF`, the
early-state record-byte rejection, category-table masking, bounded quantity
formatting and all zero, `0xFF` and numeric quantity branches. The native
differential executes the shipped formatter through its real cdecl wrapper and
checks the exact formatter pointer arguments and output buffers.

The quantity-label selector `format_item_quantity` executes as its real native target.
The vectors cover every category from `0x00` through `0x3A`, both out-of-range
categories, the early and late quantity bytes, selector masking, wrapped
negative record indexes, null output, and the zero, `0xFF` and positive number
format paths.

The item-list rebuild and centering path `rebuild_item_list` executes as its real native
target with fifteen vectors. The suite covers empty, single, alternating,
last-only and full 104-record lists, lower visible-row counts, measured and zero
sizes, oversized non-client areas, negative odd centers and wrapped 32-bit
width/height arithmetic. It compares all 104 record probes, every created-row
ordinal, scroll reset, client-in-parent rectangle, first-row measurement and
final `MoveWindow` arguments.

The startup lifecycle wrappers are differential-verified through
`destroy_startup_registry_run`. Eighteen snapshots check both fixed receivers
`0x004917B0`/`0x00492788`, initializer/destructor order, the verified exit
callbacks and the exact 32-bit value returned by every wrapper. Output SHA-256
is `a8ff6a210345d6a852d3f1b69c3990313f62026dc243abacc585bf41057d4c41`.

The startup allocation layout `initialize_allocation_layout`, scene allocation registration
`register_scene_allocation`, scene record sort `sort_scene_records`, scene collision marking
`mark_scene_record_collisions`, scene record addition `add_scene_records` and concrete object
initializers `initialize_scene_storage`, `initialize_large_scene` and `initialize_registry_state` are
differential-verified with thirty-nine full-buffer snapshots.
The suite covers empty, mixed,
signed-stride, full and already-initialized allocation tables, the native
`+0x294` cursor alias, successful and failed allocation registration,
restoration of the retry flag, the full `0x75`-entry boundary and stable and
cross-field insertion-sort order including equal primary keys, signed records,
positive, zero and negative sprite dimensions, the full 0x74-record collision
boundary, wrapped 32-bit bounds, record-capacity clamping, contiguous insertion,
individual allocation success/failure and mixed-capacity paths. Output SHA-256 is
`883920d30a8738f99097b7d129ebf0906278c77e12066f298aa12b5be5cae4a4`.

The scene resource loader `load_scene_resource` is differential-verified with fourteen
snapshots that compare the complete scene buffer, return value and ordered
resource dependency trace. Coverage includes open failure, low-byte resource
selection, unsigned stride division, signed and wrapped width-times-height,
wrapped output/used counters, close failure, ignored layout failure and exactly
one temporary-resource destruction on both paths. Output SHA-256 is
`3f24f9e39fae1b6aa8dc596eb75b7e5b3084fcce7f34288169e12a3222ed9957`.

The scene group record path `add_scene_group_records` and its single-record wrapper
`add_single_scene_group_record` is differential-verified with fourteen snapshots. The suite compares
the complete scene buffer, return byte, tile-origin inputs, screen-bounds query
order and centered records passed to `add_scene_records`. Coverage includes the
`0xFF` terminator, negative and wrapped X coordinates, exclusive width and
height bounds, rejected-record compaction, the exact `0x74` total-record stop,
the non-matching `0x75` case, low-byte count truncation and wrapper ID truncation.
Output SHA-256 is
`100295a93848f0d11c6ea6f368247eae68dac447b1b06f54f3989ff49422d885`.

The scene layer presentation path `update_scene_sound`, `present_scene_layer` and `capture_scene_record`
is differential-verified with thirteen snapshots. The suite compares the full
scene buffer, move-all return dword, fixed-sound arguments, surface-state
selection, frame begin/end order, draw/capture geometry and pixel allocation.
Coverage includes zero and `0xFF` sound bytes, low-byte record indexing, signed
dimensions and positions, empty scenes, layer-zero movement, capture-only mode,
X/Y and flag-driven layer changes, descending record order, collision-filtered
drawing and wrapped coordinate addition. Output SHA-256 is
`e780dc2837cd8c4ef680dcf7b4c7bec39a66f2d8d60de01e7d80c5a13fa32b0a`.

The scene record renderer `render_scene_record` is differential-verified with six
snapshots. It preserves low-byte layer and record indexes, optional overlay
selection below `0x28`, descriptor-driven primary/secondary image tables,
target and pixel pointers, and the exact argument order for combined, blended
and plain framed two-pass rendering. Coverage includes all three branches,
the `0x28` overlay cutoff, layer/index masking, signed geometry and width
masking. Output SHA-256 is
`6e64e520c103b8f0b045c66c79d6975396819ee89d1db5958647e6701eda71b8`.

The scene and registry destructor wrappers `destroy_startup_scene_run_slot_2` and `destroy_startup_registry_startup_object_destruction` are
verified with eight native snapshots. They preserve thiscall receivers, the
flag-one registry clear, the `+8` subobject pointer and the final nested return
value. Output SHA-256 is
`1ea3ce8fb600efdaf327a1513d185c852bd374cf7cbf87706585c63cd3e22d83`.

The startup attract loop `run_startup_attract_loop` and title preparation `prepare_startup_title` are
differential-verified together with thirteen native snapshots. The attract
suite preserves frame ordering, dialog and activation exits, start-menu input
polling, scene reset and title transition branches. The title suite preserves
menu and audio teardown, LOGO resource loading and placement, input flushing,
the deadline wait, title scene invocation, cleanup order and the returned scene
result. Output SHA-256 values are
`71c8dd51ed6390670c2d960453f2e3e20aff17a666153f51f50dad4a5aa68413` and
`09ae1d990d8d4a1a5611034c7181785a9ce152ffa6504da4164809e76a7e374c`.

The title text path `format_fullwidth_decimal`, `format_title_text`, `forward_title_format` and `initialize_title_string_list`
is differential-verified with twenty-two snapshots over the complete 0x200-byte
fixed title buffer and the complete 0x134-byte title-list object. The suite
covers ASCII and two-byte literal copying, the 1..8 width parser, `%s`, `%u` and
full-width `%w`, left padding, invalid-width fallback, the native variadic
stack-address forwarder, twelve-record construction, empty and multiple-string
lists, minimum-width selection, row limiting and fixed-data copying. Output
SHA-256 is
`14a471254edc77a55a71a36f4f7123ab77678d120dbba4e5ab25cb4d382ffa4b`.

The title menu path `draw_title_menu`, `execute_title_menu_action` and `exit_title_scene` is
differential-verified with twenty snapshots. The render pass covers default and
editor-window centering, ceil-half character width, all three native remainder
insets, row rounding and the complete draw/configure/delay/pop sequence. The
action pass covers all three menu update modes, result preservation and the
posted click. The exit pass covers the unavailable-scene return and mode-one
through mode-four teardown/audio branches. Every callback and fixed receiver is
compared in order. Output SHA-256 is
`ce19954dc61629f013e7f3e8ee6b5b254c5572c7968801052d7a70b2237a5f6a`.

The title-list row path `render_title_list_row`, `process_title_row_interaction`, `draw_title_list_rows`, `process_title_list_rows`
and `title_list_has_row_state` is differential-verified with twenty-two native snapshots. The
suite covers centered and left-aligned text, flag-dependent colors, empty text,
fixed and variable row stride, row initialization, first-action termination,
row-state aggregation, in-row and forced clicks, disabled rows, non-click input,
release inside and outside, inclusive boundary rejection and signed origins.
Output SHA-256 is
`461355668be3ca8b4c87f09930a11f2632f7d58629b47d6686b456c0d676ec5d`.

The scene member lifecycle `clear_scene_arrays` through `destroy_scene_members` is verified with
thirteen snapshots. The suite checks the previous +0x294 return value, exact
0xA0-byte clears, byte-counted pointer removal, tracked frees, slot compaction
and the native loop's count-reload behavior over a complete 0xFE0-byte buffer.
Output SHA-256 is
`826a541a9a5fa307b1d7696c00338194025f6725117d6e838fc1b958c65dcfd8`.

Ten additional static lifecycle pairs are now verified through the shared
native sequence oracle. The expanded suite checks all 23 hardcoded startup and
shutdown call orders against the binary. Output SHA-256 is
`0c42661035eb77334f16de6c163bdb0a67544f4a38aa74e1a10c04a1b4358c03`.

Fifteen fixed-receiver wrappers are now differential-verified independently
from their callees. Forty-five snapshots check exact receiver/callee pairs,
the constant-one cdecl call at `invoke_fixed_one`, the ten-holder ordered teardown
through `release_final_memory_holders`, `release_memory_holders`, `release_renderer_state`, `destroy_game_runtime` and
`select_startup_scene`, the full runtime shutdown branch, startup-scene low-byte
semantics, Win32 timer/window arguments and preservation of each callee's
32-bit return value. Output SHA-256 is
`310bc4a3a56172660c29631d60f69e681523609c9e9d18a21d89cd9c7229ac9c`.

Six startup resource helpers are now differential-verified with thirteen native
snapshots. The suite checks the ten fixed allocation receivers, sizes, order
and failure messages; the MMAP, FACE and IMSG bindings; the 0x0200 status gate
for both audio branches; and the scene-versus-attract return decision before
mode-one shutdown. Output SHA-256 is
`a3b4ebcd68b3ab5567b0301862a81d71ad3579788f008fceb8b0504a85423b7b`.

Four startup scene sequences are now differential-verified with fifteen native
snapshots. The suite preserves the six-frame LOGO path and loop byte, the
scene-one logo resource and draw geometry, the title surface plus all eight
icon-mask combinations, and the complete fixed startup call order through the
title scene. It also checks the native 32-bit wrap of `screen_second - 0x28`
and the final return value one. Output SHA-256 is
`80dd95791b181b2c1dab935f89ca5202c70f366b8e6bd406e5c54928c939dbae`.

Eleven small passthrough functions are differential-verified with 33 native
snapshots. The suite covers fixed string pointers, CRT exit argument triples,
the forced return-one path, thiscall receivers, ignored callee values and
preserved 32-bit results. Output SHA-256 is
`743088a71546f91eef31fd843d1dceca41fc76293fb2c362c5a5b0f60d2f93fc`.

Eleven small forwarder variants are differential-verified with 33 native
snapshots. The suite checks dialog handles loaded from receiver offsets,
thiscall stack arguments, a three-dword argument buffer, the mutable
`0x004B6A68` global, byte-width argument semantics and two fixed vtable stores.
Output SHA-256 is
`9aa19f2734071a0badc9319a3ae7360d6081e0deeb442d57ad92a8d85af43433`.

Ten micro wrappers are differential-verified with 30 native snapshots. The
suite checks thiscall receivers, fixed-width arguments, a receiver-relative
dword load, the fixed object registration call, descriptor-word unwinding and
the CD-audio termination sequence. Output SHA-256 is
`fe67680e68547f0b711c81fbf40793f7265c4ad4339edb731b6e1795dca6c8e2`.

The startup resource bridge is differential-verified through `initialize_command_icon` with
34 native snapshots. The suite covers the signed resource-state cutoff, the
byte-width apply argument, five-argument thiscall forwarding, receiver return
preservation, the fixed names, counts, modes and limits of all five icon
resources, and the complete resource-name to current-directory path,
`LoadLibraryA`, icon-list construction, receiver write-back and `FreeLibrary`
sequence of `construct_icon_resource`. Output SHA-256 is
`608a412851802d11111fedf38085c3073dadef4b122de19c94aabf1a960f40ac`.

The icon image-list constructor `construct_icon_image_list` is
differential-verified with twelve native snapshots. It preserves the 16-, 32-
and custom-size branches, the distinct masked and unmasked list flags, old-list
destruction before replacement, allocation-error reporting, wrapping signed
resource ranges, both resource-ID formulas, mask-before-colour refresh order,
and separate per-item and final surface cleanup. Output SHA-256 is
`25538356d0b2ebe259795133df9e1e24cd4c92541d053a5b5c1d1c31e5c10d18`.

Six resource record loaders are differential-verified with 25 native snapshots.
The suite preserves the 200-byte stride and multiplication wraparound,
four inclusive/exclusive record limits, the fixed `0x004AE4BC` source object,
the destination pointer and the terminating byte at offset 200. Output SHA-256
is `1023e5efe7a3b2364fe10ff2967adb381d91babcdeb456b07848d34a9cd6d511`.

Five draw-state and subobject wrappers are differential-verified with 19 native
snapshots. The suite checks both fixed four- and five-argument drawing tails,
the three byte-width fields extracted from a packed dword, thiscall receiver
preservation, the `receiver + 0x0C` cleanup target and caller-visible callee
results. Output SHA-256 is
`db91fbbc3db27ef0c3516c8b9a96b5786bce35c0fc21a00f05aff791bb1efe30`.

Four tile and text helpers are differential-verified with 18 native snapshots.
The suite checks both `mode & 0xFF00` and `mode & 0xFF` surface selectors,
32-bit block-to-pixel shifts, five-argument clipped drawing, the two-argument
byte walk termination contract, unsigned text-width padding, odd-padding
truncation, cursor wrapping and the render-frame begin/append/end ordering.
Output SHA-256 is
`80d579056f45e11809bfd8ba049563d42fb25cd67ca166acf167ce23c72859d9`.

The native text formatter `format_text_draw_formatted_text` and its render-frame wrapper
`draw_formatted_text` are differential-verified with 20 snapshots. The formatter
preserves C, D, S and U conversions, left and right alignment, zero and space
padding, precision, the lowercase `l` path, truncated format tails, the
malformed `%lu` signed-digit behavior and the original in-place absolute-value
write for negative `%d` arguments. The suite compares the complete 256-byte
buffer at `0x00492E30`, both output modes, parser stop results and wrapper
begin/end ordering. It also verifies the non-obvious ABI where the first stack
argument at `draw_formatted_text` is ignored and the format string is the second argument.
Output SHA-256 is
`f18249bae806701554434585302d85009c6df45fde68f9acf19bdf07d4e77e7f`.

The sequence word reader `read_sequence_words` is differential-verified with six native
snapshots. It preserves the unconditional header-word consumption, the signed
negative count gate, the optional extra word selected by object offset `0x34`,
low-byte-first word parsing, and unsigned 16-bit accumulation into both cursor
fields. The suite compares the complete 16,384-byte object, nested source block,
source pointer offset and both cursor values. Output SHA-256 is
`55b8fa9b99eb1f07001671d1bd5fe2f0465841f93a91bb4bf98f022bd843da5c`.

The sequence-storage functions `replace_sequence_pointer_array` and `fill_sequence_pointer_blocks` are
differential-verified with eight native snapshots. The suite checks replacement
and release of an existing counted pointer array, per-entry allocation sizes,
array and block allocation failures with rollback, retry-flag restoration,
length rejection, null-block rejection, and exact `0xFF` byte filling. The C++
test additionally checks the complete allocation and free order. Output SHA-256
is `cc4a92c4b5ec7b6dfa97859977104c7e19bda74f979610a563c2ff99d9386ef8`.

The sequence-runtime functions `reload_sequence_entries` and `load_sequence_record` are
differential-verified with fifteen native snapshots. The suite checks the
closed-sequence virtual branch, missing start and busy preconditions, signed
negative output rejection, repeated virtual-state collection, empty sequences,
EEX magic and version rejection, mode limits, notification-record traversal,
the native DDE transaction call, old-store release order and the derived cursor
and record span. Output SHA-256 is
`0ed1ced695a7650fb405dab83054a81035472bf31e84d9423445a0ee74f81605`.

The sequence state-machine functions `advance_sequence_frame` and `read_sequence_state` are
differential-verified together with the runtime functions above. The extended
suite contains twenty-eight native snapshots and checks all virtual-state
transitions, delayed-entry preservation and clearing, nested path selection,
terminal and exhausted entry handling, packed-word consumption and cursor
updates. Output SHA-256 is
`0e6633763cb3347f199202c61574ef4927d2e4c631350869632320adc7ca7a69`.

The sequence dword comparison `compare_sequence_dword` is differential-verified across ten
additional snapshots, including both signed comparison modes, equality, unknown
mode fallback, both selector rejection paths and the global-byte increment.
The combined sequence-runtime suite now contains thirty-eight native snapshots.
The sequence attribute comparison `compare_sequence_unit_attribute` adds seventeen snapshots for
action attributes, unit lookup, special identity mapping, parser rejection and
all unsigned comparison modes. Area comparison `compare_sequence_area_count` and its unit-count
routine `count_sequence_area` add twenty-three snapshots for the fixed unit table,
rectangle occupancy, class predicates, sentinel normalization and every parser
rejection path. The combined sequence-runtime suite then contained seventy-eight
native snapshots. Output SHA-256 was
`bd20ea562cf3676caf4361dd238dd05edc9aafb4983f50b1f75bddc0e656fe47`.

The sequence command dispatcher `dispatch_sequence_command` adds 109 native snapshots for the
fixed zero, one and out-of-range results plus every one of the 106 table-backed
commands from `0x02` through `0x6B`. The suite then contained 187 native
snapshots. Output SHA-256 was
`189e9fcfcbe83296395c2a7d9540b8e06e74ea138466a09f077f94f510e4da0b`.

Sequence command `0x24`, handler `select_sequence_status`, is differential-verified with
ten dedicated snapshots and is connected to the default command table. The
suite covers the unsigned low-word masks, `0x8000` unavailability, `0xFF`
status publication plus CD-audio destruction, and the non-wrapping low-word
plus-two track calculation, including `0xFFFF + 2 = 0x10001`. Output SHA-256 is
`df18c5f5a099a0d0e7644c2beb10203606bc2ae3cf2e1cfc6819d3fda83660ee`.

Nine table-backed sequence handlers are differential-verified next:
`sequence_command_mode_byte_match`, `sequence_command_index_predicate_pairs`, `compare_sequence_global_value`, `compare_sequence_indexed_value`, `compare_sequence_command_dword`,
`validate_sequence_text_operand`, `store_sequence_command_predicate`, `apply_sequence_dialog_word` and `store_sequence_command_dword`. Forty-two
additional snapshots cover mode-byte matching, both indexed predicate passes,
the three global-value comparison sources and comparison modes, indexed table
reads gated by status bit `0x20`, the indexed predicate store, dword and
terminated-text operands, command cursors, the global dialog word at
`0x004B0772` and receiver fields `+0x0038`, `+0x003C`, `+0x2038` and `+0x203C`.
The combined sequence-runtime suite now contains 229 native snapshots. Output
SHA-256 is
`103e4ecaa81cffc345c7d09dea005f881d193ecb9e54f980061536579eb04c15`.

The conditional action-search, terrain-target, status-position, status-reset
and unit-configuration handlers `sequence_action_search`, `sequence_action_target_match`, `configure_status_position`,
`configure_status_position_without_y`, `reset_status_objects_command` and `compare_unit_configuration_byte` add thirty native snapshots. The
comparison covers unit and direct-search selectors, mode-three gates, the
0x200 and 0x400..0x402 target ranges, low-byte coordinate forwarding,
identifier tagging, every 0x8000 parser sentinel, the nested status reset and
the action-record configuration byte at `+0x2A`. The native 16-bit argument
contract is preserved independently of undefined upper register bits. The
combined sequence-runtime suite now contains 259 native snapshots. Output
SHA-256 is
`3d747316d417d935964c6315c5e0fa1116fb2f6c63ae457b730154b729266d4c`.

The runtime-word, rectangle-target and four text-command wrappers
`compare_sequence_runtime_word`, `sequence_action_rectangle_match`, `present_sequence_text`, `present_sequence_wrapped_text`, `present_sequence_notice_text` and
`present_sequence_dialog_text` add twenty native snapshots. The suite verifies low-word runtime
comparison, all four coordinate-dword sentinels, the mode-three and selector
range gates, exact five-byte rectangle forwarding, line-marker copies, direct
versus copied text paths and the fixed display arguments `0xFFFF` and `0x20`.
The combined sequence-runtime suite now contains 279 native snapshots. Output
SHA-256 is
`fb6f1e5ffcf798fff11468838842454f5212d40ea00fd5cf18b7e9c692addabd`.

Nine additional table-backed command handlers are differential-verified:
`call_fixed_state_and_compare_five`, `call_fixed_state_and_compare_six`, `set_scenario_mode_main`, `release_indexed_fixed_entries`, `copy_sequence_text_to_fixed`,
`apply_fixed_state_text_in_mode_three`, `finalize_fixed_command_state`, `restore_fixed_command_state` and `release_fixed_entry`. Twenty-two
snapshots cover the indirect `copy_indexed_table_value` table reads, fixed-state calls,
direct `0x00496CA0` text copies, the global mode-three text path,
scenario-mode forwarding, the 0x200 indexed-release boundary, low-word
release operands, selector sentinels and the two fixed `0x004B3C80`
lifecycle wrappers. The combined suite contains 321 native snapshots. Output
SHA-256 is
`a5d4533bbb111f33235a8b0bb8c3f528df99361dff57697ad9c9aefa179dbb1c`.

Eight remaining short sequence commands are differential-verified:
`apply_action_record_byte_main`, `render_status_in_mode_two`, `configure_fixed_pair`, `cleanup_inactive_units_in_mode_three`, `select_fixed_direct_sound_main`,
`apply_runtime_mode_value`, `clear_fixed_command_state` and `apply_fixed_command_pair`. Twenty snapshots cover the
mode-three unit cleanup, mode-two status rendering, fixed-state clearing,
double-dword and mixed word/dword forwarding, the selector-0x12 runtime-mode
branch, direct sound selection and indexed action-record byte writes. The
comparison preserves every low-word and dword parser sentinel, masks the
native EDX high bytes that the selector-0x12 path does not define, and checks
the computed `set_configuration_byte_02` thiscall receiver index rather than undefined stack
padding. The combined suite contains 321 native snapshots and reports the
digest above.

The configured-unit name selector `select_configured_unit_name` adds sixteen native snapshots.
It verifies the primary `0`..`14` search, every end boundary in teams
`0`..`14`, `15`..`34` and `35`..`114`, the two opposite fallback orders,
first-hit short-circuiting and the all-zero result. The suite now contains 337
native snapshots with output SHA-256
`321de76e2bcb2698146043f3141d22a0b1c45c483f8369eb1a27444b9f705154`.

The text-window constructor and destructor are differential-verified with four
native snapshots. The suite checks the `0x00486458` vtable overwrite, inherited
base ordering, the exact `receiver + 0x2C` member receiver, destruction order
and the final base-result preservation. Output SHA-256 is
`56e698fb26c6ce97af6ff1e3c0a556fb1b3d6b2862da3a8c60035fc6048dfee1`.

The native text-character dispatcher `process_text_character` is differential-verified with
43 snapshots. The suite covers all ten parser states, command transitions,
single- and double-byte accumulation, horizontal and vertical advances,
automatic and punctuation-specific wrapping, player color and shadow setters,
surface-state updates and the `run_cursor_hold_scaled_by_thirty` notification. The comparison
intercepts the still-untranslated glyph renderer at `render_text_glyph`, so it proves
the dispatcher and cursor semantics independently of glyph rasterization.
Output SHA-256 is
`9428a7a28bd9b05b3e3538d7e9872efad07c1d17ebbe1502ab091c32bc1e806a`.

The text-glyph renderer and its shadow dilator are differential-verified as
`render_text_glyph` and `dilate_text_glyph` with eight snapshots. The suite covers digit-table
copying, single- and double-byte build routing, scanline expansion, both shadow
widths, the 32-by-32 render-mode path, primary redraw ordering, tail-color
configuration and final surface restoration. Glyph builders are intercepted at
`build_single_byte_glyph` and `dispatch_double_byte_glyph` with identical deterministic bitmaps; configuration
and masked drawing are captured at `configure_selected_secondary_surface` and `draw_surface_masked_bitmap`. Output SHA-256
is `15fc18e005a1e816e294bc3139f3e31dd38541d5f7b25b2f720d1559f47dce4f`.

The action-unit panel is differential-verified through `refresh_action_unit_panel`. Control
`0x5A6` gates the complete refresh; the five selector values are read and
installed in the native interleaved order; the low-12-bit identifier selects a
fixed 200-byte `IMSG.E5` unit-description record beginning at record 450; and
the final deployment/retreat text exactly preserves the configuration test,
record offsets `0x27` and `0x29`, GBK bytes and native `SetDlgItemTextA` order.
Twelve snapshots cover the missing-control gate, zero and maximum bytes, every
selector boundary, the `0xAD/0xAE` description cutoff, hidden counts and count
byte extrema. Output SHA-256 is
`93cf41e0f8bb4a4ccf5dd5a2f6efeb6550f54d7734cfe75e7ecf6a96f7ce39f2`.

The action-terrain panel is differential-verified through `refresh_action_terrain_panel`. The
complete refresh is gated by control `0x5A6`; class identity uses the full
53-entry GBK table; equipment and auxiliary compatibility scan slots zero
through eight; the five ratings are read in native order; and the fixed
200-byte class description begins at `IMSG.E5` record 350. `UNIT_MOV.E5`,
mode-three tinted overlays and `HITAREA.E5` preserve action-image selection,
the distinct `close_owned_handle` close and `destroy_action_record` final-destroy paths, surface
configuration, bitmap centering and zero-surface restoration. Twelve snapshots
cover the missing-control gate, equipment boundaries, rating extremes, movement
and class byte limits, both action-image branches, unit `0x72/0x73` and the
maximum resource indexes. Output SHA-256 is
`8032b42c5437ee3b70054f9e41205e99a32d718df6287fefe13a3aae5b51247b`.

The action-panel source layout is now differential-verified through
`complete_action_layout`. It attaches the fixed `0x004B5FD0` source window to control
`0x434`, obtains the target rectangle before positioning, preserves the native
signed 32-bit centering arithmetic and `+2` window extents, then moves the child
to the origin and shows it. Eight snapshots cover normal, negative, one-pixel,
wide, tall, maximum-byte, high-bit-wrap and zero rectangles. Output SHA-256 is
`6ea449eec53213079b5fcd5910147959e2df94bbd693ce968d8a140907f11b04`.

The action-command batch verifies `apply_action_command`. It rejects identities above
`0x200`, resolves the unit through the native record scan, and requires
configuration type two. Commands zero through five write the six action slots;
command six sets or clears mask bits according to bit `0x80`; and commands seven
and eight derive their unsigned requested limit from the selected axis before
applying the native score cap at `+0x10` or `+0x14`. Optional visual preparation,
post-mutation refresh and selected-action publication preserve their native
order. Seventeen vectors cover every early return, every command, mask changes,
both less-than and greater-than axis boundaries, preparation, and an unknown
command. The common scalar suite now passes all 2,443 native/C++ snapshots with
output SHA-256
`93fe3332c79540167b165cb505de47bd630aa733a0a6a850ffc1f704c7044a21`.
The differential harness now restores a temporary five-byte hook before reusing
the same native entry point, preventing an earlier action-availability probe
from contaminating later action-command snapshots.

A subsequent calling-convention audit of this path found that the recovered
entry points use the native register argument rather than a flat stack receiver.
`apply_action_command` and `scan_action_command_area` now take their `0x004B5DF0` receiver in `ECX`,
and the area scan forwards that same receiver to each command application.
`dispatch_action_command` does the same for both its direct and area hooks. Focused native
differentials pass 17 application, 13 area and 11 dispatch snapshots with
output SHA-256 values
`a2d9d0ac394f6c38b4cf23c1c14c59f855e7a3f7d697ce2ed5568d5b1f3e9430`,
`8b5ad7eeb22caed22edc283ff2c00233abe3d7042ba5d95fb124e3530416b9d1`
and `a3d11e4cf4bfeda4fc2c25003e871336b163146375e54de9fdeac52c3901d0f4`.
The focused runner applies the address filter inside both the C++ probe and the
native worker so module-global side effects follow the same vector sequence.

The action-row renderer `render_action_row` is now differential-verified against the
shipped implementation. It generates all eleven configured native columns,
preserves the special missing-unit and `Exp == 0xFF` branches, applies the
record/class/status colors and advances each row rectangle before invoking the
verified shadowed-text path. Six snapshots compare the full text, style, color,
rectangle and restoration trace with output SHA-256
`0622bb9f43ec8b22056cc548722a90516c83267dcb6133f6c43be948ea30a66d`.

The action-panel window procedure `dispatch_action_panel_message` is now differential-verified and
is the readable implementation used by the action-dialog dispatcher. Native
comparison found and corrected two porting errors: `WM_DRAWITEM` must take its
HDC from `DRAWITEMSTRUCT+0x18`, not `wParam`, and the initialization message
must be sent to the control handle stored at object `+0x10`. Twenty-three
snapshots cover both paint branches, all initialization child-handle branches,
every notification code, notification routing rejection, all three owner-draw
messages, activation, refresh and message-range boundaries. Output SHA-256 is
`eed6c86b95cbd93f7fe6e728cc04ddc0eb37ebdedb4a25efc037c3e0d0d7875b`.

Twenty-nine adjacent action-panel runtime functions are now differential-verified:
`reset_action_panel_state`, `update_action_panel_item`, `find_action_panel_selected_item`, `draw_action_panel_item`, `resize_action_panel`, `notify_action_panel_changed`, `action_panel_available`, `begin_action_panel_capture`, `begin_action_panel_update`, `end_action_panel_update`, `attach_action_window_child`, `destroy_action_window_window_runtime_dependencies`, `route_action_window_message`, `set_action_window_visible`, `select_action_panel_current_item`, `validate_action_panel_capture`, `handle_action_panel_pointer`,
`relay_action_panel_pointer`, the `dispatch_action_panel_input` input dispatcher, the `paint_action_panel` paint entry,
the `destroy_fixed_action_panel_objects` fixed-object destructor, the `attach_action_child_at_origin` child attach path and
the `query_action_panel_item_count` conditional count query, the `layout_action_panel_rectangle` rectangle layout
path, the `draw_action_panel_rows` action-row loop, plus item lookup, single-item redraw and
deletion by item data through `find_action_item_by_value`, `redraw_action_item_by_value` and `delete_action_item_by_value`, plus
cursor-to-row resolution through `handle_action_panel_cursor`.
They preserve the native reset/free order, previous-item toggle and three-word
request, first-item draw sequence, captured-control validation and pointer-event
routing. Machine-code comparison showed that `validate_action_panel_capture` obtains the current
item through vtable offset `0x10` rather than calling `find_action_panel_selected_item`, and that the
`handle_action_panel_pointer` key guard masks to 16 bits but compares against the full 32-bit
`-1`, making that first return path unreachable. `relay_action_panel_pointer` adds top-level
window traversal, active-window gating, nested capture entry/exit and pointer
message forwarding. `dispatch_action_panel_input` adds the panel's complete message-class
dispatcher, focus branch and vtable fallback. `paint_action_panel` verifies the ordered
palette-then-draw path; `destroy_fixed_action_panel_objects` verifies fixed-object destruction and
`attach_action_child_at_origin` verifies the origin-child attach gates; `query_action_panel_item_count` verifies the
conditional control-count query and `layout_action_panel_rectangle` verifies rectangle layout,
repeated secondary-window lookup and cached-height updates. `draw_action_panel_rows`
verifies the visible-row interval and signed parity color selection. `find_action_item_by_value`
preserves the native `0x100D` request shape and raw message result;
`redraw_action_item_by_value` verifies the found/missing split, `0x1015` single-item update and
`UpdateWindow`; `delete_action_item_by_value` verifies the `0x1008`/`0x102A` deletion sequence
inside the native window-update scope. `handle_action_panel_cursor` verifies cursor lookup,
`WindowFromPoint`, `ScreenToClient`, the rectangle-top rejection and the final
`0x1012` point request; its native success return is an uninitialized stack
local and is normalized separately from deterministic failure sentinels. `find_action_panel_selected_item`
re-queries the control result before every `0x102C` item probe and once after the
loop, with the final 32-bit equality producing the `-1` sentinel. `draw_action_panel_item`
selects the row text and fill colors from the exact selected state and vtable
`+0x20` value, including the odd/even unselected table, and is now the default
`+0x2C` message path. `resize_action_panel` hides the horizontal scroll bar and applies
the native positive-row or full-page height delta before resizing the control.
`notify_action_panel_changed` sends the zero-argument `0x102A` control notification.
`action_panel_available` is now the default availability path: it follows the native
child-window style chain to its top level and gates availability on zero capture
depth plus the exact dialog-owner lookup.
`begin_action_panel_capture` increments the native capture depth and releases capture only from
the action control. `begin_action_panel_update` and `end_action_panel_update` preserve the signed nested
window-update scope, including first-entry lock, zero clamping and final unlock.
`attach_action_window_child` now forwards child attachment through the readable object path
instead of a residual native call at the wrapper entry.
`destroy_action_window_window_runtime_dependencies` destroys the child window at offset `0x08`, ignores the Win32
result and then clears both the dialog and control handles.
`route_action_window_message` preserves the size-sync early return, base-first left-click
record probing with direct-sound index zero, command repaint order and the
vtable `+0x04` fallback. Its command branch now calls the verified readable
repaint routine `repaint_window_default_refresh_window`.
`set_action_window_visible` now maps the full 32-bit visibility selector to the native hide or
show command without assuming a Boolean parameter.
One hundred twenty-eight snapshots compare all state writes, message
arguments, request fields, vtable calls, capture operations and return values
with output SHA-256
`616056a290070df190cc91e475ce3348df02b59b023e489e5f1ade952de0a5bd`.

The action-area batch verifies `scan_action_command_area`. It traverses a byte-coordinate
rectangle with X varying fastest, asks the verified occupant lookup for each
cell, skips `0xFF`, and requires configured unit type two. Action state comes
from record byte `+0x05` through `byte_if_at_most_three`; groups zero through three require
equality, group four accepts states zero and one, group five accepts states two
and three, group six accepts every valid configured unit, and all other groups
reject. Each match forwards its identity, command and value to `apply_action_command`
with preparation enabled. Thirteen vectors cover empty ranges in both
dimensions, sentinel occupants, configuration rejection, every valid group,
invalid groups, command forwarding and a mixed 2x2 traversal whose event trace
proves X-inner/Y-outer ordering. The common scalar suite now passes all 2,456
native/C++ snapshots with output SHA-256
`7980ac7f15cdbd41d20512410a9847724bca2aaebba97e207a641c75fc473c43`.

The action-slot batch verifies `cycle_unit_action_slots`. It reads both availability branches
and advances the six unit bytes at offsets `0x18..0x1D`: states below two
increment, state two consults high availability, state four consults low
availability, states five and above decrement, and state three remains
unchanged. Nine vectors cover configuration rejection, zero/one/two/four slot
states, accepted and rejected rolls, a mixed interleaved order, and descending
wraparound states. The common scalar suite now passes all 2,426 native/C++
snapshots with output SHA-256
`304f995085405c1d9b0126530c7743f6c0794580f908c5d7bff5941e27862755`.

The action-dispatch batch verifies `add_available_actions`. It rejects units whose
configuration type is not `2`; resolves a present special action into command
`0x9E` and returns immediately; otherwise evaluates action availability with
the native nonzero branch and gates commands `0x82`, `0x84`, `0x88` and `0x90`
through unit mask bits `2`, `4`, `8` and `0x10`. The command-`0x88` path
preserves the native probability adjustment, including its repeated saturating
subtraction when the first difference reaches ten. Fourteen vectors cover the
configuration rejection, disabled and zero special probes, special
short-circuiting, every command mask, accepted and rejected probability rolls,
and one- versus two-subtraction paths. The common scalar suite now passes all
2,417 native/C++ snapshots with output SHA-256
`d8612ba1eb5a0591a0b66c6e99fc5690dd47970ff00506b97016fcd79f245eaa`.

The packed action-command dispatch batch verifies `dispatch_action_command`. It consumes the
command record in the native selector order, preserves signed and truncated
values, resolves direct and area targets through the fixed `0x004B5DF0` global,
and dispatches commands zero through eight with optional visual preparation and
native post-update ordering. Eleven vectors cover parser rejection, global
gating, configured and special targets, direct and area sequences, short-value
truncation, and the `0x403` boundary. The common scalar suite now passes all
2,467 native/C++ snapshots with output SHA-256
`071f2a7cedeaa7ad299948b7d0634c067bdec71bcb87bb4950e13750647a2dfc`.

The packed action-handler batch verifies eight native command handlers. It
separates fixed-state stores at offsets `+0x01`, `+0x04` and `+0x11`, preserves
the mode-three gates, consumes selector `0x22`, `0x47`, `0x37` and dword selector
`4`, rejects each handler's exact sentinel, clears all `0x100` indexed command
dwords, and records delay and status-reset calls. Fourteen vectors cover both
success and rejection paths for the parsers, both sides of the mode gate, the
two mode-three wrappers, the full indexed clear, and the delay/reset side
effects. The action-list builder `rebuild_action_identity_table` then rebuilds all 512 table
entries from the 0x73 configured unit records, preserving the exact `0x23`
status split, configuration-kind gate and unsigned identity ordering. Six
dedicated vectors cover empty, filtered, complementary, mixed and high-bit
cases. The common scalar suite now passes all 2,488 native/C++ snapshots with
output SHA-256
`8c8009a9a98302aba4e85028bc05fc67ad1002af68a12066414f36aa1a3d8006`.

The fixed-window image drawing functions `render_window_image`, `handle_window_message` and
`draw_window_image` are now differential-verified. The suite covers invisible
short-circuiting, direct image rendering, the native three-operation
compatible-DC blend, `WM_PAINT`, the virtual-message fallback, enabled and
disabled list-image centering, left/right mirroring, high-bit flag masking and
the native disabled-render width/height quirk. The window-transition suite
passes all 80 native/C++ snapshots with output SHA-256
`9978741863bd0f0b1eb54e11473b61324279f6787600dd502c355d754cc681cd`.

The visible-content transition path `activate_window_content`, `refresh_window_surface`,
`set_window_content_visible` and `refresh_selected_window_surface` is now differential-verified. The tests cover
companion hiding and showing, visibility-message gating, height-before-width
surface measurement, retry-suspended capture allocation, native surface resize
through `resize_raw_surface`, surface publication and cleanup, the complete five-window
lock scope, the unconditional `+0x10C` selector store, and all three exact
surface selectors.

The text and action window constructors `create_text_window` and `create_action_window`, together
with the session and title toolbar constructors `construct_session_window_window_runtime_dependencies` and `construct_title_window_window_runtime_dependencies`,
are now differential-verified. Eight snapshots cover exact `CreateWindowExA`
arguments and wrapped sizing, failed creation, companion attachment and
activation, bitmap-backed surface initialization through both plus-`0x0C`
branches, toolbar reuse, every child-module offset and measured geometry, and
the title-only fixed `0x38` store on success.

The title/session runtime lifecycle `render_action_window`, `update_title_window_content`, `construct_title_window_reset_title_window`,
`construct_session_window_default_construct_session`, `reset_title_window` and `reset_session_window` is now differential-verified across
14 native snapshots. Coverage includes both action-module offsets, every
selector branch, invalid-window short-circuiting, the complete three-module
lock/unlock order, fixed title and session construction, publication to
`0x004B6A8C`, both successful and failed rebuilds, message-five delivery,
visibility restoration and menu reset. The fixed receiver and action-dialog
call paths now use these readable functions instead of raw addresses.

The startup window-text pair `render_action_window_text` and `render_notice_window_text` is now
differential-verified across ten native snapshots. The shared path preserves
the editor-mode early return, signed divide-by-eight centering, native 32-bit
subtraction and logical half-shift, both width globals, the repeated rectangle
measurement, palette expansion, exact text state/color/tail sequence, direct
text-format pointer and selectors zero and one. Coverage includes both window
variants, remainder widths, the format-string canary, negative and high-bit
dimensions, text longer than the available width and unsigned arithmetic wrap.

The alignment/progress-bar renderer `render_alignment_progress_bar` is now differential-verified
with eight native snapshots. It preserves the editor-mode early return, native
width mapping, one-pixel minimum, `0x10` and `0x55` palette thresholds, both
eight-entry palette expansions, the two seven-pixel-high rectangles and the
final selector-two window refresh. Boundary vectors cover zero, one, both
threshold edges, the maximum byte and the editor short-circuit.

The turn-ratio bar renderer `render_turn_ratio_bar` is differential-verified
with eight native snapshots. It preserves low-byte argument truncation, the
fixed GB2312 count format, `MulDiv` division by a zero denominator, the full
`0x80`-pixel track, proportional fill width, both palette offsets, height
subtraction, text state and colors, and the unconditional final surface-zero
restore.

The window-dialog content batch `draw_window_list_item_default`, `draw_window_list_item` and `layout_window_columns` is
now differential-verified across 13 native snapshots. The tests cover the
default-color forwarding wrapper, owner-draw type gating, background fallback,
text and image message ordering, predicate highlighting, signed and wrapped
metrics, both two-column header records, global text publication and
dialog-unit child layout. The suite output SHA-256 is
`830f762d79c1cb5ac8ba27bedbbe1ba355f5b13585be8fb11c1de9d585e62b8d`.

The window-paint forwarding wrappers `draw_window_background_default` and `draw_window_border_default` are now
differential-verified across four native snapshots. The tests compare system
color `0x0F`, the full argument order and values for both background and border
paths, signed geometry, null options and discarded return values. The deeper
renderers remain independent translation targets.

The window background and border runtime path is now differential-verified for
`draw_window_background` and `draw_window_border` across seven complete native snapshots. Coverage
includes window ancestry, coordinate conversion, one-time tiled-resource
initialization, system-color selection, custom-color fallback, exact return
values and conditional clip-region cleanup.

The tiled background renderer `draw_tiled_background` is now differential-verified across
six native snapshots. The suite covers selector rejection, compatible-DC
creation failure, tile-resource preparation failure, existing-DC reuse,
one- and two-dimensional tiling, signed negative coordinates and modulo
offsets, null point handling, exact `BitBlt` arguments and the fixed
`SRCCOPY` operation.

The tiled-resource cache builder `prepare_tile_resource` is now differential-verified
across twelve native snapshots. Coverage includes every cache-invalidation
condition, exact selector and lookup arguments, surface initialization and
palette-shading failures, compatible-bitmap creation and reuse, 216-byte
descriptor refresh, background fill, complete 48-pixel tile traversal,
nonpositive geometry, ignored dependency results and ordered cleanup.

The window-palette path now verifies `prepare_palette` and `select_holder_palette` across ten
native snapshots. The tests cover old-palette deletion, heap-retry restoration,
allocation and palette-creation failures, both eight-bit and fixed-colour
`LOGPALETTE` construction, temporary-buffer release, lazy creation, existing
palette reuse, selection and realization, and signed foreground flags.

The action-availability batch verifies `action_availability_value`. It resolves the unit's
selected `0x48`-byte action record, returns `100` when the nonzero branch finds
marker `0x14`, otherwise reads selector four. The zero branch caps selector
values above `50` to `10`; accepted values are read again and passed to the
native saturating `60 - value` subtraction. Nine vectors cover marker presence
and absence, selector passthrough, both sides of the `50/51` boundary, zero and
fully saturated subtraction, a second selector read with a different value,
and a `0x100` branch argument that remains nonzero through the 32-bit compare.
The common scalar suite now passes all 2,403 native/C++ snapshots with output
SHA-256
`de63d1b3425f1f8add7a2e7646e9b25e7a05149a798eac4b661b078bc78f529e`.

The action-value batch verifies `action_value_action_panel_main_render_dependencies`. It reconstructs every native
action-code branch: the two score-minus-receiver paths, the attack and policy
stat scalings with their class-specific `+5..10` random bonus, the condition
byte path, and the final `250`/`500` target-score clipping against receiver
offsets `+0x14`/`+0x10`. Twelve vectors cover random acceptance and rejection,
explicit final-adjustment suppression, unsigned subtraction wraparound, both
condition ceilings, the default branch and low-byte action-code truncation.
The common scalar suite now passes all 2,394 native/C++ snapshots with output
SHA-256
`57e08a9ae6c6a1e0f3307dd604b00152c4a9f58eed3a002c12896a15396a2e97`.

The global-layout and indexed-copy batch adds four differential-verified
functions and six native snapshots. It covers initialization of the fixed
`0x004B4250` and `0x004B6C78` objects and both directions of the indexed-pointer
copy wrappers, including overlapping source and destination buffers. The
rebuilt common suite compares all 2,340 native/C++ snapshots.

The LZSS-entry wrapper batch adds three differential-verified functions. It
covers the fixed unit and UI resource contexts, the unsigned `0x73` unit-index
limit, arbitrary and negative index arithmetic, and propagation of the decoder
size through the reusable instance wrapper. The expanded LZSS suite compares
17 native/C++ snapshots with output SHA-256
`125c80b351c8daf028ed72608a176a816174d9d46ce7aaec91a112f6c2ce3bfb`.

The packed-selector batch adds `select_packed_value`. Six native vectors cover selector
word passthrough, matching and rejected dword/string forms, repeated word
consumption, the `0x8000` fallback and the exact byte-stream and cursor state
after each branch. The common suite now compares all 2,340 native/C++ snapshots
with output SHA-256
`2d754814756d1e7f0691875466cb30fbe9b9620de8e98e2c7c95022876ad1e44`.

The action-state and surface-refresh wrapper batch adds `action_record_configuration_is_clear` and
`refresh_selected_surface`. The first reads byte `0x2A` from the indexed `0x48`-byte action
record table at `0x004A1B68`; the second selects surface zero and refreshes its
complete rectangle. The common suite now compares all 2,343 native/C++
snapshots with output SHA-256
`d3c8f8482ba8cc5a0a5ed43673a635a0659eb1556a8d09d4a7a5e0d3187625fc`.
The renderer-surface suite compares all 14 snapshots with output SHA-256
`47a0716fb868b1dd053cee4175f137eb5d5aefe0a3b5bc89ec24af3d2166f031`.

The unit-and-condition lookup batch adds `find_unit_index_by_action_identity` and `evaluate_action_condition_value`.
The first scans the `0x73` unit records in mode `3`, requiring a nonzero
configuration byte at `+0x0C` and matching the first dword against the low 12
bits of the caller's identifier word. The second evaluates the indexed
`0x19`-byte condition record across all three state bands, including the
`+0x17` tag gate and class-table byte selection. Twelve native vectors cover
mode rejection, inactive records, first/last matches, masked input, high-dword
mismatch, invalid condition indices, every state band and both class-table
lookup bands. The common suite now compares all 2,355 native/C++ snapshots with
output SHA-256
`c9ddcd8d3c43eb3ac6d3af3ad950ab8b0b980561b68265cb1bdd63098fa9bd5e`.

The coordinate and unit lookup batch adds `tile_origin_pixels`, `find_configured_unit_by_identity` and
`action_score_with_floor`. The first reconstructs the native fixed-object camera-to-tile
pixel conversion with signed `idiv 0x30` truncation, the `0x38` Y origin and
32-bit wrapping, returning X and Y in `EAX` and `EDX`. The second scans all
`0x73` units at `0x004B2C50` for an active record whose leading identity dword
matches. The third applies the native action-score floor of ten while preserving
the original low-byte return path. Twelve new vectors cover division boundaries,
arithmetic wrapping, first/last unit matches, inactive records, and both score
floor branches. The common suite now compares all 2,367 native/C++ snapshots
with output SHA-256
`c967730abfb9976d1d24e7db75bd032d212776bb49ac1d085d1fe74e8eead9a7`.

The text-layout wrapper batch adds eight differential-verified functions and
ten native snapshots. It covers ordered bit mutation, two fixed text-layout
vtables, native base and composite constructors, copied layout words, and the
low-byte-indexed `0xFF` triplet store. The rebuilt common suite compares all
2,328 native/C++ snapshots.

The action-stat suite adds ten differential-verified functions covering the
five class-score record writers and the five unit-stat selectors, including
their native quality bands and 400 limit. The action-priority suite adds
`action_score_default_action_score` with 39 snapshots for swapped unit resolution, validation
short-circuits, strength bands, record markers, every action multiplier and the
class-0C action-14 bonus.

The menu-state suite adds six differential-verified functions with 33 native
traces. It covers checked-state early exits, top-level and submenu enable flags,
mode-three exceptions, exact command order, low-16-bit argument truncation,
state-bit updates, selected-word propagation from `4B0772`, fixed-resource menu
replacement and ordered check-mark clearing.

The status-source suite adds two differential-verified functions with 11 native
traces. It covers the fixed source path, typed table resolution, low-12-bit
indexing, out-of-table null results, default-object fallthrough, and exact
digit filtering including the native fifteen-character limit.

The status-record lifecycle suite adds seven differential-verified functions
with 23 native traces. It compares the complete `0x2040`-byte storage area,
including the previously omitted index-`0x80` sentinel object, plus the
`0x2000`-byte record region separately. The vectors cover unwritten-byte
preservation in the `0x40`-byte constructor, forward and reverse strided calls,
exception-cleanup order, the fixed `destroy_status_record_objects` registration and all `0x81`
objects in each initialization path.

The selector-lifecycle suite adds five differential-verified functions with
12 native traces. It records both the `0x70`-byte selector-entry storage and
the `0x40`-byte default object, including registration addresses. The native
entry initializer passes literal range arguments `0xE` and `0x8`; the recovered
C++ preserves that exact call and does not reinterpret them as fourteen
eight-byte objects, which would produce a different final memory layout.

The mouse-input suite adds twenty-five differential-verified functions with 117 native
traces. It covers cursor visibility state, both left and right button
transition words, captured and packed coordinates, client-to-screen positioning,
active-window matching, indexed cursor-table selection, client-boundary checks
the native interaction-state priority order, cursor-to-map-cell translation and
the complete 80-by-30 overlay buffer, including its fixed backup save and restore
path, the global cursor-region selector with its mode-dependent reserved height,
the timing-delay entry points, cursor interaction wait mapping and both
timing-gated cursor hold/toggle loops. Each
trace compares the complete `0x40`-byte tracker object, returned
position offset, tracker, overlay and backup hashes and ordered intercepted
message-pump, Win32, container, copy and fill calls.

The bitmap-surface suite extends the original reconstruction to twenty-nine
differential-verified functions with 152 native snapshots. It covers raw
eight-bit DIB metadata and palette construction, geometry updates, padded
source-row copying, native DIB creation and refresh, full-width depth comparison, bitmap rebuild
ordering, scratch allocation and release, heap retry state, reverse-row
materialization, row-stride calculation, null and zero-height paths,
selector-dependent bit preparation, ordered release of owner, scratch and GDI
resources, and the full ImageList create/add/draw/destroy sequence with bitmap
and mask repair paths. The raw-surface paths compare the complete `0x428`-byte
metadata block, updated width/inverted-height/data size, copied rows and all
allocation/failure cleanup orders. The mask
path includes real packed-bit output CRCs, source and output stride calculation,
allocation and preparation failures, and zero-size boundaries. The resource
descriptor path verifies all 72 cached three-byte entries, first, middle and
last mismatches, and the complete match result. The palette-shading paths add
fixed-palette bitmap recolouring through the four-bit reverse lookup, including
transparent-index handling and native `MulDiv` rounding, plus high-depth palette
scaling, exact indexed-colour decoding, zero-base fallback, low-depth dispatch,
byte-wrapped grayscale conversion, parity-based checkerboard filling, common
tint addition, asymmetric per-channel exposure adjustment, and indexed bitmap
magnification with edge fusion and transparent-cell corner filling.
The resource-loading path also verifies the low-16-bit resource identifier,
type-2 lookup, load and lock ordering, null lookup/load/lock branches, all four
supported bitmap formats, header-word fallback, and the exact
`header + 0x28 + palette_entries * 4` bit-pointer advancement.
The palette-creation path covers the halftone DC/null/failure branches,
heap-retry restoration, `LOGPALETTE` sizing, BGRX-to-RGB channel mapping,
palette creation failure and descriptor cleanup.
The palette-selection and stretch path covers the signed eight-bit display
threshold, palette creation fallbacks, `RealizePalette` return propagation,
missing metadata short-circuits, positive/negative destination dimensions,
source dimension query order, stretch mode `3`, zero source origin and the
fixed `0x00CC0020` raster operation.
The compatible-DC path additionally covers bitmap repair success/failure,
compatible-DC creation failure, `SelectObject` of the current bitmap, source
query order, `StretchBlt` arguments and temporary-DC deletion. The full-depth
dispatch verifies missing headers, exact bitmap-path selection at zero and
eight bits, DIB fallback at `24` bits, and rejection of `0x00010008` as a
match for an eight-bit header.
The `ImageList_DrawEx` path additionally covers list-creation failure, absent
bitmap or mask repair, both repairs together, repair failure, zero source and
destination extents, exact background/foreground ordering, draw flags, mask
flags, and the native early-return behavior that leaves the list undisposed
when either repaired handle remains null.

The session-image initialization suite adds four differential-verified
functions: unit action-icon selection `unit_action_icon_default_action_icon`, indexed record-image mapping
`record_action_icon`, shaded palette remapping `tint_session_image`, and `initialize_session_images`, which loads the native movement image set,
tints the drawable prefix, initializes ordering tables, action markers and the
512-entry unit-word table. The extended constructor suite now compares 123
native snapshots.

The session-dialog-layout suite adds four differential-verified functions that
map a selected unit or drawable entry into the native seven-column grid. It
covers found and missing entries for both column and row coordinate helpers,
including the native unsigned wrapping of the `0xFF` miss result.

The session-dialog-UI path adds sixteen differential-verified functions for
selection enablement, dialog attachment, previous/next commands, the
commander-count status line, selection activation and the two-stage hover state
machine, complete item-render and unit-refresh orchestration, plus both
grid-mapped unit bitmap drawing paths, the shaded-bitmap state transition and
the complete session-entry renderer. The underlying indexed-palette blend at
`blend_indexed_bitmap` is verified separately against the native fixed palettes and the
complete reverse-lookup table, including the original narrow-before-clamp order.
Its reverse-palette chain `nearest_palette_index` and `rebuild_reverse_palette` is verified with fourteen
native snapshots across all `0x1000` generated lookup entries; assembly and
native output established absolute channel differences and last-entry tie
retention.
The palette resource loader `load_palette_resource` is now also verified: all three fixed
resource modes, invalid-mode and open-failure cleanup paths, surface mode `7`,
the low-16-bit index mask, high-nibble narrowing and the two-stage cleanup path
match ten native snapshots. The adjacent refresh pair `animate_loaded_palette` and
`refresh_loaded_palette` shares the same suite and locks the mode-7 setup plus the entry-10,
count-`0xEC` and source-offset-`0x1E` palette animation arguments.
The render-frame lock pair `retain_render_frame` and `release_render_frame` is also verified,
including the increment-before-update order, release update-before-decrement
order, zero-release no-op and byte wraparound at `0xFF`.
The status-record suite adds seven verified functions. It compares all 8,192
record bytes for inactive-first lookup, the final record slot, signed identifier
words, coordinate globals with their native four-byte spacing, category state
bands, the two clear sentinels and every optional `configure_status_record` field path. The
native oracle also checks the nine-byte template address and byte copied by
`assign_status_record_template`. The record initializer `initialize_status_record` is covered across ordinary
identifiers, both `0x1000` selected-record branches, the complete `0x4001`
subtype branch, boundary record slots and both tested templates, for thirty-one
deterministic traces in total.
The free-position selector `choose_free_record_position` adds another verified function. Eleven
native snapshots cover the second PRNG draw, invalid-footprint retries,
non-avoidance mode, inactive and active record filtering, the occupied-first and
occupied-last slots, X-only and Y-only comparisons, unsigned `0xFFFF` mode
narrowing and multi-candidate retries while comparing the complete 8,192-byte
record buffer and exact callback counts.
The status-record creation suite adds five verified functions. Twenty-seven
snapshots cover first-free and full record tables, the `0xCD`/`0xCE` type
boundary, state-slot reuse and assignment, source-nibble rejection, every
low-twelve-bit position fallback, all four base-record lookup slots, typed
identifier and template bounds, and the field-`0x30` state-four predicate.
Each row compares the complete 8,192-byte record region, 15 state bytes, 15 age
bytes, the four-entry `0x38`-byte base table, selected word and ordered
dependency-call trace.
The status-record resource suite executes the real slot-initialization,
selection-finish and selected-record validity routines. Eleven vectors compare the ordered reset, container,
resource-open, two decode destinations, close, two reverse row-copy operations
and destructor call stream against the native executable. Each map vector also
hashes the complete 245,760-byte slot buffer, including 16-bit index truncation,
16-bit slot multiplication and the resulting 32-bit container offset. Selection
vectors compare the returned native record address and the `0xFFFF` to `0x80`
fallback, while four validity vectors cover active, inactive, unselected and
out-of-range selected words.
The seven-function timing chain `set_timing_deadline_default_set_deadline`, `capture_timing_epoch`, `elapsed_timing_ticks`,
`set_timing_deadline_timing_wait`, `remaining_timing_ticks`, `wait_timing_ready` and `wait_for_timing` now matches
twelve deterministic tick and pump traces, including the global elapsed-time
epoch, DWORD wraparound, the native signed comparison and second tick sample.
The dialog-text pair `set_dialog_action_word` and `render_dialog_text` adds thirteen native
snapshots covering the corrected `0x004B0772` action word, mode-two dispatch,
single- and double-byte advancement, interactive interruption, the native
punctuation exceptions, one- and six-tick waits, and complete draw-coordinate
traces.
Its 49 native
snapshots compare dialog-item and enable calls, all `WM_COMMAND` arguments, the
formatted label buffer, threshold boundaries, capture ownership, changed-region
refresh order, masked unit activation, active-window restoration, complete
draw and surface order, bitmap addresses and coordinates, palette-blend inputs,
the reset `0/0/0` surface configuration, level and name placement, selection palettes, complete object
buffers and ordered hit tests against
native `PtInRect` behaviour.
The dialog-support suite adds four differential-verified functions with twenty-two
native snapshots. It covers inclusive rectangle conversion and surface selection,
independent 16-bit-width row reversal, the ordered dialog-window prepare/draw
calls, and every native unit-name width branch selected by identifier and flags.
The dialog-window suite adds `draw_dialog_window_background`, `prepare_dialog_window`, the integrated
`draw_dialog_window` path and `draw_dialog_window_top_layer` with twelve native snapshots. It verifies the
capped layer descriptor, native inset and area arithmetic, primary-surface
resolution, render-frame lifetime, the `0x30`-pixel tile grid, all three style
masks, both mode branches, layer popping and the final border order through the
wrapper's real child calls.
The window-frame suite adds `redraw_window_frame`, `set_window_span`, `refresh_window_thumb`,
`draw_window_tint` and `draw_window_edge` with twelve native snapshots. It verifies the
progress-position division path, all three nested color bands, mode-specific Y
placement, signed coordinate wraparound, thumb change gates, span update order
and the complete multi-function repaint sequence.
The window-scrollbar suite adds `update_scrollbar_pointer` with eleven native snapshots. It
covers the outer hit rectangle, local interaction priority, top and bottom
arrows, page steps, drag entry, range clamping, cursor-show timing, wait order,
thumb storage and the final native return value.
The scrollbar-primitive suite adds `poll_scrollbar_cursor` and `scrollbar_interaction_state` with six
native snapshots. It verifies the ordered message pump and cursor-position
refresh, the fixed game-window handle argument, all tested interaction return
values and preservation of the remaining tracker bytes.

The action-priority suite adds `action_priority` with 32 snapshots covering the
direct-action gate, relation rejection, validation, early action-point returns,
condition/strength comparison, all action multiplier groups, record markers,
both random branches and the final action-point cap.

The action-search suite adds `find_action_target_relation` with 20 snapshots covering the global
mode gate, both action-index regimes, missing-unit and zero-value rejection,
direct and bidirectional reachability, eight-direction short-circuiting, and
the high-selector target matcher.

The rectangle target matcher `rectangle_contains_action_target` is now readable and
differential-verified with fourteen native snapshots. It preserves the native
Y-outer/X-inner inclusive traversal, early return at the first match,
configuration and nonzero-strength gates, selector `0x400`, both class sides of
`0x401`/`0x402`, and exact action-identity matching. The action-command handler
now calls this readable function instead of retaining a raw native tail call.
Output SHA-256 is
`40b77b4478507e06644ffef8417f371f7af5ec7f98adae69189627f564fb4ff2`.

The action-search leaf suite directly verifies `candidate_list_contains_reachable_unit` and `map_tile_matches_action_target`
with twenty-four native snapshots. It covers candidate-list termination and
membership, all action-class marker overrides, unchanged expansion flags,
selector and map gates, empty occupants, configuration and strength rejection,
both class branches and exact identity matching. Output SHA-256 is
`82344f615d84626f58b1c7d25f6c5177b2dc15982c4a8c0da9a8495b3d9b42a8`.

The action-probability suite adds `source_class_gate`, `relation_probability` and
`action_probability` with 42 snapshots. Native assembly corrected a prior assumption:
`relation_probability` does not read its action argument. The verified reconstruction
preserves the exact source/target swap, class and marker gates, target mask,
strength bands, marker modifiers, wrapper mode selection and strict random
threshold call order.

The combat-score suite adds `combat_score` with 34 snapshots covering missing
targets, chance-scaled power bands, every source-class jump-table case,
target-class multipliers, both marker paths, probability rejection, all jitter
branches, score reduction and the repeated capacity read used by clamping.

The action-candidate-bonus suite adds `action_candidate_bonus` with 25 snapshots covering
the `0xFF`-terminated candidate walk, all six mode dispatch targets, the empty
list adjustment, source-target matching, score/capacity and density bands,
candidate state gates, multiple candidates, negative scores and 32-bit signed
overflow flooring to zero.

The action-candidate-selection suite adds `action_candidate_selection` with 63 snapshots
covering every first-group dispatch path and the dedicated `0x16`, `0x1F/20`,
`0x25`, `0x27/28/2B`, `0x29/2A`, `0x2C/2D`, `0x2E/2F` and `0x39` branches,
including candidate expansion, ordered side effects, density bands and all
three bonus modes.

The action-candidate-dispatch suite adds `action_candidate_dispatch` with ten snapshots for
the direct-occupancy path, its original output-start return semantics, the
high-bit-insensitive mode byte, mode-one limit forwarding and the unconditional
fallback expansion mode.

The action-candidate-aggregate suite adds `action_candidate_aggregate` with ten snapshots for
action-group rejection, cumulative direct scoring, preferred-candidate bonus,
byte overflow, signed candidate clamping and later-action replacement. It
compares the returned score byte, both selected globals and the complete ordered
dependency trace.

The action-tile-bonus suite adds `action_tile_bonus` with eight snapshots for the
inclusive `0x12..0x16` fast award, the strict chance gate at ten, the ordered
double read and the second-read minus-ten result.

The action-record-variant suite adds `action_record_class` and `action_record_variant` with seven
snapshots for the first-dword action-record selector, marker `0x2A` presence
and value paths, absent-marker class selection and the full class-table byte
range. Assembly evidence corrected the decompiler's `void` result on
`action_record_variant`.

The window-geometry group adds nine native/C++ snapshots for `query_work_area` and
`resize_game_window`. Six Win32 window APIs are replaced with ordered callbacks so the
suite verifies work-area fallback, caption/frame subtraction, client-size
correction loops, initial clamping to the selected surface, stalled-client
termination, surface-bound centering, bottom-right clamping and the final
outer-window move.

The input-pump group adds 11 native/C++ snapshots for `pump_and_check_input`,
`wait_for_input`, `pump_window_message` and `process_renderer_input`. It replaces the three message
APIs with ordered callbacks and compares the complete 16-word input ring,
wrapped read index, returned word, mouse-button state and every
translate/dispatch event across empty and non-empty queues, injected input,
recognized mouse transitions and an unrecognized message forwarded unchanged.

The memory-bitmap helper group adds 11 native/C++ snapshots for
`create_compatible_device_context`, `initialize_bitmap_info`, `allocate_memory_holder` and `release_memory_holder`. Nine GDI and
global-memory APIs are replaced with ordered callbacks, and complete holder and
`BITMAPINFO` buffers are compared across allocation failure, null lock, mode
and state gates, and every release branch.

The surface-creation suite adds fifteen snapshots for `resize_selected_surface` and
`create_renderer_surface`. It compares the full DIB header, returned DC, sixteen
object/orientation/delta slots and the ordered GDI path across success and
creation failures, then checks the resize callers that depend on the renderer
rebuild, selected-index writes and reload, rebuild failure and draw-base
restoration.
The same pass corrected `get_object_bits` to its assembly-proven caller-buffer
signature and revalidated all 38 image-wrapper snapshots.

The renderer-setup suite adds eight snapshots for `rebuild_renderer_surfaces`. It replaces the
surface creator, palette initializer, font, DIB, DC, selection, text-metric and
version APIs with ordered callbacks and compares every renderer handle, all
sixteen surface/object/retained slots, the complete one-bit `BITMAPINFO`,
`TEXTMETRICA`, legacy-palette flag and ordered calls. Cases cover an initialized
early return, zero and negative counts, first and middle surface failures, and
all sixteen successful slots. This pass also corrected the modeled text-metric
extent from `0x60` to the actual 32-bit `TEXTMETRICA` size of `0x38`, including
its shared tail in the native draw-palette storage.

The renderer-registration suite adds six snapshots for `register_renderer_surface`. It calls
the native registration routine with the selected-surface resize and game-window
resize children replaced by ordered callbacks. Every row compares the returned
old index, advanced surface count, selected slot, all sixteen width and window
array entries, both child-call arguments and their exact order. The flag matrix
verifies the native `0 -> 0x8000` and non-zero `-> 1` mapping.

The window-state suite adds eleven snapshots for `hide_auxiliary_windows`, `repaint_window_default_refresh_window` and
`reparent_child_window`. It replaces the visibility, show, send, invalidate, update and
parent APIs plus surface selection, mode selection and pixel plotting with
ordered callbacks. It checks all hidden and visible combinations, the exact
popup-close command, the repaint routine's four-window game-window sequence,
null-handle behavior, ignored high-bit update result, and the complete child
reparent/draw/restore sequence. The rich-edit-navigation suite adds twenty-eight
snapshots for `dispatch_rich_edit_mouse_message`, `select_rich_edit_line`, `format_rich_edit_lines` and `draw_rich_edit_control_line`.

The cursor-position suite adds four snapshots for `cursor_position`. It verifies the
active-window client-point refresh, inactive-window saved-point branch,
negative-coordinate arithmetic and complete `0x28`-byte tracker layout. The
window-hit suite adds six snapshots for `cursor_inside_game_windows`; it composes the real cursor
helper with the main, popup and secondary window checks and covers inclusive
edges and every visibility gate.

The character-glyph dispatch suite adds five snapshots for `dispatch_double_byte_glyph`. It
replaces the bitmap builder, compares the exact 32-byte output and verifies the
native low-16-bit high-byte/low-byte recomposition for ASCII, mixed, `0xA1A1`
and discarded-high-bit inputs.

The glyph-bitmap suite adds six snapshots for `build_double_byte_glyph`. It replaces the five
GDI calls, compares the exact 32-byte mono bitmap and ordered call stream, and
covers the `0xA1A1` blank, no-copy threshold, full and half-row reversal,
odd-offset overwrite and negative metric clamp.

The single-byte companion suite adds five snapshots for `build_single_byte_glyph`. It
compares the exact 16-byte mono bitmap and ordered GDI call stream, and covers
the space fast path, full and half rows, odd clipping and negative metric clamp.

The animated-palette suite adds four snapshots for `update_animated_palette`. It compares the
complete logical and native palette blocks, every ordered GDI event and both
legacy and direct palette-update paths across index skipping, upper clamping,
channel shifts and high-bit-depth repaint.

The window-procedure suite adds six snapshots for `window_proc_game_window_proc` and
`terminate_renderer`. It compares paint, palette realization, default-message,
activation and close callbacks plus the shutdown hand-off and exit path. The
activation case distinguishes the `0x4BC010` callback from the independent
`0x4BC014` close hand-off.

The window-layout suite adds nineteen snapshots for ten functions from
`constrain_window_layout` through `choose_window_placement`. It compares the native layout
object and ordered Win32 event stream across grid truncation, signed limits,
iconic and zoomed restoration, style masking, client clamping, title
restoration, surface clipping, work-area centering and auxiliary frame sizing.

The MCI-audio suite adds twenty-six snapshots for fourteen functions from
`initialize_avi_device_initialize_fixed_avi_device` through `resume_current_mci_audio`. It replaces the native command API with a
recording callback and verifies AVI device initialization, device gating,
status item and stopped codes, paused-only state, seek-before-play, pause and
notification flags, low-word window notification, playback state transitions
active close, hook removal, client invalidation, video-rectangle centering,
screen-coordinate conversion, overlay placement and all fixed-object wrappers
without emitting sound.

The thread-lifecycle group adds 52 native/C++ snapshots for suspended-thread
creation, priority, exit-code polling, suspend/resume, termination, stop-flag
shutdown, message pumping, vector-field access, worker restart, cleanup
registration and fixed-size file loading. Each row compares
the complete `0x40`-byte thread object, return value and ordered Win32 API
event sequence.

The renderer-surface group adds 13 snapshots for dirty-rectangle union,
surface clipping, legacy palette conversion, direct surface copying and
draw-base selection across `add_surface_dirty_rectangle`, `blend_surface_rectangle` and `select_surface_draw_base`.

The palette-rebuild group adds 11 snapshots for system-reserved palette creation,
the black reserved-entry realization path, complete surface palette updates and
the native color-cube initializer across `allocate_system_palette`, `rebuild_black_reserved_palette`,
`rebuild_surface_palette` and `initialize_surface_palette`. Each row compares the full
`0x400`-byte palette and native-entry blocks, return handles, range globals and
the ordered GDI event sequence.

The surface-initialization group adds six snapshots for rectangle refresh and
full surface-array initialization at `refresh_surface_rectangle` and `initialize_renderer_surfaces`. Each row
compares all sixteen surface-state slots, clip and rectangle arrays, draw-base
selection, input-queue clearing, actual framebuffer contents, and ordered
`GetObjectA` and `ShowWindow` calls.

The surface-cleanup group adds six snapshots for the paired release and full
renderer teardown paths at `release_surface` and `destroy_renderer_surfaces`. It verifies every
surface-slot gate, retained GDI object restoration, object/DC deletion order,
main-DC map restoration, palette deletion and the clearing of every released
surface and palette handle.

The surface-pixel group adds fourteen snapshots for `plot_surface_pixel`. Each vector
compares the selected surface index, dirty rectangle and a CRC of the complete
16 KiB framebuffer after calling the original binary. Coverage includes all
native pixel states, four clipping directions, source offsets and both vertical
orientation branches.

The surface-horizontal-line group adds fourteen snapshots for `draw_surface_horizontal_line`. It
covers every native drawing state, mode-7 XOR, palette-mask operations, span
boundaries, mask wrap, offsets, orientation and a non-zero surface slot while
also proving that this lower-level routine leaves dirty-rectangle ownership to
its caller.

The surface-vertical-line group adds fourteen snapshots for `draw_surface_vertical_line`. It
repeats the complete drawing-state matrix while verifying the selected surface
row stride, pointer-based span interface and the same caller-owned dirty
rectangle behavior.

The sign-aware rectangle-intersection group adds twelve snapshots for
`intersect_surface_rectangle`, covering merged bounds, inclusive center gates, disjoint and
touching rectangles, containment direction and 32-bit center-sum wraparound.

The explicit-pattern pixel group adds fifteen snapshots for `plot_surface_pattern_pixel`. It
covers every native surface mode, clipping and orientation while proving that
this lower-level helper leaves dirty-rectangle ownership to its caller.

The Bresenham line group adds fourteen snapshots for `draw_surface_line`. It covers
both major-axis branches, all normalized endpoint directions, shallow and
steep slopes, 16-byte mask wrapping, clipping, mode-7 XOR and the function's
deliberate mutation of its four-integer input array without updating the dirty
rectangle.

The clipped-line group adds twenty-two snapshots for `draw_surface_clipped_line`. It covers
surface offsets, all drawing states, bitmask expansion, horizontal and vertical
span fast paths, diagonal intersection, clipping, disjoint lines, reversed
endpoints and dirty-rectangle accumulation.

The solid-rectangle group adds twenty-two snapshots for `fill_surface_solid_rectangle` and
`draw_surface_rectangle`. It covers clipping, every drawing state including the original
state-four fallthrough, primary and tail colors, orientation, surface offsets,
reversed coordinate normalization, all three dispatch modes and invalid input.

The bitmap group adds twenty-two snapshots for `draw_surface_bitmap` and `capture_surface_bitmap`.
It covers 4bpp expansion, mode-7 direct pixels, all six draw states, independent
draw/capture clipping, orientation, surface offsets, packed and direct capture,
bitmap samples and dirty-rectangle accumulation.

The patterned-fill group adds nineteen snapshots for `fill_surface_pattern_rectangle`. It covers
one-to-four-row pattern periods, all drawing states, zero-mask replacement,
mode-7 XOR, both orientations, clipping and the complete dirty rectangle.

The rectangle-outline group adds eighteen snapshots for `draw_surface_rectangle_outline`. It covers
all drawing states, every clipped edge combination, single-point and degenerate
rectangles, non-zero surface selection and the original unusual behavior when a
rectangle fully encompasses the clip region.

The action-tile-walk suite adds four verified functions for the range map
writer, the four direct and diagonal neighbor expansions, and the complete map
sweep. Thirteen native snapshots cover bounds short-circuits, hidden and
blocked writes, exact map offsets, occupant filtering, low-byte argument and
return semantics, all eight neighbor directions, and the native y-major sweep
order.

The range-expansion suite adds `action_expand_range_shape` with 21 native snapshots covering
all sixteen jump-table shapes, center suppression, the ignored `0x80` mode bit,
the `0xFF` early return, candidate-list reset and the exact secondary-list scan.
The native trace corrected the decompiler's apparent `0xFF` fallback: reaching
the list sentinel returns the last candidate examined rather than the sentinel.

The adjacent-opponent suite adds `action_has_adjacent_opponent` with seven native snapshots. It
checks the action-record marker gate, all four cardinal neighbors, empty and
sentinel coordinates, both group comparisons and action-index masking, while
matching the complete ordered dependency trace.

The action-path-search suite adds `action_search_path` with eight native snapshots. It
checks the native target/start argument direction, four-way cost greedy search,
blocked return path, strict budget and cost ordering, tie handling, destination
stop, final area adjustment and reversed native direction output. The suite
also preserves the original failed-search residue behavior caused by one extra
path-count increment rather than substituting a cleaner sentinel.

The action-area-fill suite adds `action_fill_block_area` with nine native snapshots. It
verifies the minimum amount gate, zero-cell write rule, occupant and unit
position exception, chance-stat rejection, the unusual repeated class call,
classes `0x0F` and `0x10` termination, recursive cardinal propagation and both
amount decrement paths.

The action-cost suite adds `action_movement_cost` with eight native snapshots. It covers
the class-table range boundary, low-byte action indexing, the `0xFF` unavailable
value, marker `0x22` replacement and the native repeated class gate. The movement
path implementation now calls this reconstructed function directly instead of
bridging through a fixed native address.

The action-record-state suite adds `action_record_special_class`, `action_record_special_class_discarded`, `action_record_state_or_invalidate`
and `action_set_direction_state` with 21 native snapshots. It covers the special class and
marker fallback, discarded call result, state preservation and invalidation,
all six direction-state byte selectors, the enabled flag and the native
five-index cutoff.

The action-record-operations suite adds `action_record_score_default_stat_49f`, `action_record_apply_score_cap_500`,
`action_record_apply_score_cap` and `action_record_adjusted_score` with 18 native snapshots. It covers both
class-score cap selectors, caller-versus-record limit selection and state-band
score adjustment.
`unit_chance_stat` is covered by the existing action-chance stat suite.

The image-context-wrapper suite adds six fixed-holder cleanup entry points with
seven native snapshots. It verifies the exact ECX holder addresses, ordered
callee dispatch and native return-value propagation for palette and image-list
cleanup.

The start-dialog-flow suite adds `run_start_dialog_flow` with seven native snapshots. It
covers the initial fixed-object and buffer initialization, all four mapped menu
selections, the default retry path, high-bit selections, the selection-check
failure cleanup and the successful status reset/end-marker path.

The game-session-dialog suite adds `run_game_session_dialog` with five native snapshots. It
covers the allocation-failure message path, session initialization, dialog
resource `0xEC`, the 15 command selectors, `0xFF` skips, the 31-word return
table, the overlapping secondary word at `0x004B5E44`, and destruction with
flag 1.

The game-session-constructor suite adds `construct_game_session`, `initialize_render_block_default_initialize_block`,
`clear_command_images` and `destroy_game_session` with thirty-two native
snapshots. It compares the complete constructor object with guard bytes,
four holder offsets and buffer sizes, initialization and allocation order,
every individual and combined allocation failure, the exact failure-message
addresses, render-block guard bytes and lifecycle release/free ordering. The
same suite also verifies `sort_session_bytes`, `order_session`, all six fixed ordering
comparators, and rank mapper `action_rank`. It covers both sort directions,
byte-only comparator arguments, exact call ordering, every mode dispatch,
high-byte masking, comparator subtraction direction, active-mode refresh
through `refresh_session_order` and post-call records.

The trivial-call batch adds `destroy_surface_default_destroy_surface_slot_2`, `select_zero_action_and_return_seven`, `store_nested_u32` and
`initialize_render_block_construct_layout_render_composite` with seven native snapshots. It compares the empty surface cleanup,
the zero action-word write and fixed return seven, nested receiver forwarding at
offset `0x24`, and render-block initialization with a `0x26` count and preserved
receiver pointer.

Two fixed-handle destructor callbacks, `destroy_fixed_handle_invoke_slot_1` and `destroy_fixed_handle_invoke_slot_2`, add two
native snapshots. They verify the exact `0x004AC538` and `0x004AC640` global
receivers and confirm both use the reconstructed close-handle chain without
changing the callback's stack contract.

The wrapper follow-up adds `update_selected_game_menu_state_menu_state_slot_2`, `initialize_fixed_avi_device` and `destroy_fixed_handle_invoke_slot_3` with
six native snapshots. It verifies selected-menu forwarding, fixed-object AVI
device initialization for success and failure, and release of the fixed
`0x004AE4BC` owned handle.

The scalar-wrapper batch adds `detach_and_destroy_surface`, `initialize_stride_blocks`, `reset_nested_u32_cursor`,
`consume_packed_word` and `read_packed_adjacent_bytes` with twelve native snapshots. It verifies
surface-handle detachment before destruction, 32-bit `0x30`-stride wrapping,
nested indexed cursor rebasing, and both two-byte packing orders. The suite now
contains 2,292 differential snapshots.

The control-wrapper batch adds `clear_flag_in_mode_three_and_return_one`, `initialize_control_window`, `initialize_six_fields_title_string_dialog_dependencies`,
`initialize_rectangle_initialize_zero_rectangle` and `initialize_identity_object` with eight native snapshots. It verifies the
mode-three flag clear, the complete `0x00486628` control-window constructor,
five- and seven-argument constructor forwarding, and the two offset identity
calls with the final `0x0000FFFF` dword store. The suite now contains 2,300
differential snapshots.

The composite-constructor follow-up adds `initialize_text_composite_default_construct_composite` with one full-object
native snapshot. It verifies the existing text-composite initialization, the
second text-layout subobject at offset `0x24`, vtable `0x00486710` and the live
object counter. The suite now contains 2,301 differential snapshots.

The unit-class mapping adds `unit_class_code` with eight native snapshots. It reads
the real record byte at offset `0x0F` and verifies the native jump table rather
than assuming an identity mapping: `0` returns `1`, `1` and `3` return `2`, and
all other bytes return `0`. Cases cover `0x00` through `0xFF` boundaries, unit
index `2`, and the final valid index `0x72`. The trivial-call suite now contains
2,309 differential snapshots.

The unit-record lifecycle entries add `construct_unit_records`, `destroy_unit_records` and
`initialize_unit_records`. The common suite grows to 2,311 snapshots and compares the full
`0x102C`-byte record region after forward construction and reverse destruction.
The combined initializer is checked in the separate
`verification/native-unit-record-initializer.json` clean-process suite, where
its complete record region and exact exit-callback registration address are
compared without depending on the host CRT's initialization order.

The small shared-wrapper batch adds seven differential-verified functions.
The packed-word wrappers preserve native word-consumption order and 16-bit
halves. The nested-record destructor preserves the offset, `0x18` stride,
twelve-element reverse order and `empty_object_destructor` callback. The rectangle
constructor forwards seven zero arguments. The nested identity wrapper uses
offsets `0x44`, `0x46`, `0x54` and `0x1B86` and returns its receiver. The final
layout initializer runs `initialize_layout_object_construct_layout_render_composite` and then stores vtable `0x00487678`.
The common trivial-call suite now contains 2,318 native/C++ snapshots.

`release_and_fade_and_return_one` adds two low- and high-depth snapshots for the native palette
cleanup wrapper. It verifies the release-first order, the mode-one fade call and
the fixed return value of one.

The action-list suite adds six differential-verified functions:
`send_action_panel_command`, `refresh_action_panel_redraw_action_panel_with`, `select_action_identity`, `toggle_action_selection`, `replace_action_list_with_identity` and
`ensure_action_index_selected`. It covers the secondary-panel command, hidden/visible refresh,
split-table rebuild fallback, removal and selected-index repair, single-action
replacement and ensure-selected recovery. Seventeen reachable states match
the native oracle exactly. The synthetic no-result state is recorded separately:
the original attempts its literal out-of-image read at `0x004F6CEC` and raises
an access violation, while the readable implementation retains the same
`0xFFFFFFFF` refresh-guard semantics without reading unmapped memory.

`select_action_at_index` is now differential-verified across five additional native
snapshots. It rejects negative indices before every other action, queries the
UI item identifier through message `0x1005`, selects only its low `0x0FFF` bits,
checks the full dword at object offset `0x54`, and performs the fixed
begin-then-load unit-status notification before activating
`0x004B7508`. The vectors cover mode-off, both low and high dword mode bits,
mask truncation, zero identity, a zero mask and the maximum positive index.
Output SHA-256 is
`311db35d5a208d28ea6831103bf39083f1977afd3f2c7a38c7d0e4f3dd89b283`.

The window-control helper batch adds six differential-verified functions. It
preserves exact `WM_QUERYENDSESSION` and `WM_ENDSESSION` arguments, return
normalization, the `+0x0C` embedded-destructor target, both `+0x10` window
messages, the `+0x04` dialog termination result, and the EAX return from the
`0x1004` notification used by its caller. Thirteen native snapshots cover all
branches, message arguments and return paths. Output SHA-256 is
`30fddcf4dc57012b6e653855432a457416d42aafcc3a1021a2e52c7d46d2fd13`.

The action-panel redraw helper `redraw_action_panel_controls` is differential-verified across
normal, high-bit and null dialog identities. It resolves controls `0x560`,
`0x564` and `0x565` in native order and invalidates each with a null update
rectangle, null region and `RDW_INVALIDATE`. The production default for
`refresh_action_panel_redraw_action_panel_with` now invokes this helper instead of returning a no-op. Output
SHA-256 is
`2d8e5c6aaa25ba043fb32b095de6a3e04e49bc8a7da7090e5f2f74e12115d5c1`.

The direct-sound path now verifies ten functions from `stop_direct_sound_stop_direct_sound_adapter` through
`play_direct_sound_selector`. Thirty-three native snapshots cover the `0x1000` enable bit, idle-state
gate, all `SE00/SE_M_00/SE_E_00` index ranges and boundaries, conditional and
forced playback, loop mode, repeated playback with six-tick waits, failures and
the native signed negative-index behavior, plus active-flag stop, remembered
restart and selector dispatch. Action-panel open sound is connected to this
verified path and plays `SE00.WAV` through the current-directory-prefixed
filename. Output SHA-256 is
`8f560e87382a32129d79adae832d0bb7b5413b431c87a98d600999dc7298369d`.

The action-status-text routine `set_action_status_text` is now differential-verified against
the original executable. Its twelve snapshots compare the complete GBK output
for the status-mask order, all five stat labels, neutral values, the disabled
unit, the `Normal` fallback and the action-complete suffix.

The action-panel refresh routine `refresh_action_panel_default_refresh_panel` is connected to
`refresh_action_panel_redraw_action_panel_with` and differential-verified across eleven native snapshots. The suite
covers action-list control enablement, unit and team lookup, class and level
text, the real status-line builder, two container reads, action-image surface
setup and the ordered five-panel refresh sequence. The production defaults now
resolve the real source dimensions and all five nested panel handles and expose
the complete 53-entry class table through the `0x34` boundary.

The action-equipment panel path is differential-verified across nine native
snapshots. `refresh_action_equipment_panel` gates refresh on control `0x521`, and `refresh_action_equipment_object`
matches the native initialize/notify branch, all 68 class- and level-filtered
slots, layout refresh and row-zero selection. The shared slot-byte helper
`record_indexed_byte_11` is exercised in the same real native call chain.

The action-summary panel path is differential-verified across nine native
snapshots. `refresh_action_summary_panel` now resolves the unit before its score, uses integer
display for team groups below four, and preserves the native
`score + 2 ( +2 )` formatting for other teams. `redraw_action_summary_children` redraws controls
`0x566` through `0x56A` in their exact order and flags.

The title-string dialog `run_title_string_dialog` is now differential-verified against the
original executable across nine native vectors. The suite covers non-scroll
selection, plain-background cancel behaviour, scrollbar hover and drag with
full-page text redraw, zero-row clamping, ignored cancel, overflow-free and
outside scrollbar clicks, and empty-list handling, including the native
absolute-row return and selected-state writeback.

Run `tools/run_native_differential.py` with a legally obtained copy of the game
to reproduce native comparisons; the shipped binary is not stored in Git.

See `docs/translation-policy.md` and `docs/function-ledger.md`.

## Build

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Only CMake and a C++20 compiler are required for the portable baseline.

### Silent background launch

`tools/run-desktop-background.ps1` starts the native reconstruction on an
isolated, non-visible Windows desktop by default. Its main window and every
later modal dialog therefore remain off the interactive desktop. It also
passes `--mute`, applies a Windows audio-session mute, and keeps a window
guard active as defence in depth. Use `-InteractiveDesktop` only when the
window must be visible. `--mute` replaces the native
`WINMM.dll` playback imports and every `koeicda.dll` import while the image
import table is being bound, before the game can create an audio session.

```powershell
$exe = (Resolve-Path '.\build-win32\Release\caocao_remake.exe').Path
$image = (Resolve-Path '.\build\native-image\Ekd5.image.bin').Path
& .\tools\run-desktop-background.ps1 -Executable $exe $image `
  --native-dir 'C:\path\to\game' --start
```

## Translation progress

```powershell
python tools/report_translation_progress.py --check
```

This command cross-checks translated addresses against the complete native
function inventory, verifies source paths and prints the number of untranslated,
draft, verified and blocked functions.

The separate native-address audit finds executable C++ paths that still call an
unrecovered function through a raw address. It reads both the main executable
and DLL translation ledgers and reports comment references separately from
executable code/data references:

```powershell
python tools/audit_native_address_references.py --list-untranslated
```

Its counts are bridge debt, not translated functions. Native addresses quoted
in source comments document how the readable implementation was recovered and
do not count as bridges. `--require-no-untranslated` returns nonzero whenever
executable code or data still references a function without a readable,
translation-ledger-backed implementation.

The native message-dialog pair `show_native_error_message` and `confirm_native_message` is
differential-verified with fourteen snapshots. The suite compares buffered ANSI
formatting, the main-window handle, exact error and confirmation caption bytes,
flags `0x2030` and `0x2035`, and every tested MessageBox result branch. It also
preserves the native confirmation comparison with literal `4` rather than the
Windows `IDYES` constant. Output SHA-256 is
`047f77b994f97bde18c518387118e39e964bd0826a83c43e6686a67ebd204ac7`.

The fixed-dialog entries `show_fixed_dialog` and `show_main_window_dialog` are differential-verified
with nine native snapshots. They compare the complete stack receiver, resource
`0x0153`, effective parent, instance and fixed procedure through the real dialog
initialization path, including replacement of the caller parent with the current
main game window. Output SHA-256 is
`0bbbf8dfeb8187d4d7e6c5dc6a36ffd7145e7c2b2c7613549d75ba34d6b39331`.

The scene-object table lifecycle functions `initialize_scene_object_table`, `release_scene_object_table` and
`destroy_scene_object_table` are differential-verified. The suite compares the full `0x140`-byte
object, receiver return identity, 80 ordered release addresses and the exact
delete-flag masking in ten native snapshots. Output SHA-256 is
`5af411c42fc8460f268d8fdb8649e04a482790f4b8a1142915f5638675887360`.

The scene lifecycle reset functions `wait_for_scene_thread`, `reset_scene_lifecycle` and
`terminate_scene_lifecycle` are also differential-verified with nine native snapshots.
Coverage includes null and active thread waiting, message pumping, the 50 ms
poll interval, nested table destruction, owned-handle release, state exchange,
all cleared ranges and the restored `-1000` position pair. Output SHA-256 is
`db677fb5655c2aad47c7b0c880110209d5eac89c19e3c7800a96beb9797c218d`.

The scene header restore path `forward_default_read_at`, `restore_scene_header` and `scene_file_size` is
differential-verified with eleven native snapshots. Coverage includes zero,
patterned and maximum seek arguments, preservation of the read return value,
short and long reads, an exact `0x14` byte count, zero and maximum wrapped
durations, unsigned division by `50`, non-exact-length field preservation and
wrapped scene-size arithmetic from the header bytes and dimensions.
Output SHA-256 is
`60deb0e7164e7a4e544aa5ce4533b139cb52dc49345d81bf0000cf01246607fe`.

The scene thread start path `start_scene_file_thread` is differential-verified with five
native snapshots. The suite compares the complete `0x80`-byte scene object,
return value and ordered file-open, thread-creation and priority trace. Coverage
includes open failure with ignored thread values, successful open with a null
thread, successful thread creation and the maximum handle. Output SHA-256 is
`a5fff8a5aaea1a636ed15780091fc9fdd758dcef77287c64d0de7871768e391d`.

The ATL destructor wrappers `destroy_lambda`, `destroy_lambda_members` and `destroy_atl_window_module` are
differential-verified with six native snapshots. The suite compares the full
`0x80`-byte receiver and ordered dependency trace, including the `destroy_lambda`
forward, the lambda member offset `+0xC` and the ATL window-module offset
`+0x20`. Output SHA-256 is
`17d8eb6fb546562d4a784b77eec26b82a6bc0314a07471a9ab9c23796b64c3da`.

The action dispatch and window-module constructor `dispatch_window_action` and
`initialize_window_module` are differential-verified with six native snapshots. The suite
compares the complete receiver, object-count delta, constructor return identity
and the exact `0x1004`/`0x1007` message trace, including all nine request
dwords. Output SHA-256 is
`7a3832cdecdb4c19fae0d7a0caa0f5a8f5ea567be09744c3a93a65fbbd6dab41`.

Fourteen composite object constructors and destructors are differential-verified
with twenty-eight full-buffer snapshots. The suite compares a `0x2400`-byte
receiver, object-count changes, every nested construction/destruction offset and
the conditional heap-release call. It also caught an argument-order error in
`construct_render_table`: the native path creates three `0x20`-stride render blocks rather
than thirty-two. Output SHA-256 is
`7f1a78b3b1033b1fae5a5611be409f0daf20372bf0eeef37eca296432538d269`.

The fixed confirmation wrappers `confirm_fixed_dialog` and `show_exit_confirmation` are
differential-verified with eight native snapshots. The suite compares the
complete six-dword receiver, resource `0x0154`, parent, dialog procedure,
main-window forwarding, the null-text fallback to `0x0048E848`, and the strict
result comparison with literal `6`. Output SHA-256 is
`47e06e082a943d2e3946b6eae204a1dd910c30cc4a230d2d4954dd759ef76c66`.

The program-exit coordinator `request_program_exit` is differential-verified with six
native snapshots by replacing only its confirm, hide and teardown dependencies.
The suite covers global-state short-circuiting, rejection and acceptance, and
proves that the native branch tests the full EAX result rather than only AL.
The accepted trace requires hide-before-destroy order and the exact fixed
confirmation addresses. Output SHA-256 is
`84d6a7d3e0e6ac4132021efc636221c22445e760642545f8ff06bcd9454928b8`.

The dialog-owner chain `resolve_tracked_dialog`, `find_dialog_owner` and `is_not_dialog_owner` is now
differential-verified with ten native snapshots. It preserves the global
tracker lookup, virtual owner-class comparison against the exact `0x00486A98`
pointer, the signed `GetWindowLongA(-16)` parent-style test, and the native
one-for-null-owner result. Output SHA-256 is
`222aeeea7a6e689a551a4c266731be0b8e24cc1101ad96452f1e1892886478ac`.

The styled-text renderer `render_styled_text` is now differential-verified with sixteen
native snapshots. It preserves the mode-selected texture and colour presets,
proportional clipping bands, null-text formatting order for modes five, eight,
nine and the generic path, the fixed GB2312 nine-point font, three clipped text
passes, and the complete restoration and destruction sequence. Output SHA-256
is `2ecc7785b943d07e72a283555f9c456534e3b805d47353a8f8a20a4f17c8ff7d`.

The window-hover renderer pair `render_window_hover` and `render_hover_record` is now
differential-verified with eleven native snapshots. The suite checks the three
selected-control IDs, the two record IDs, low-byte hover indexing, system
colours 13 and 14, the unused leading stack argument recovered from assembly,
global record selection and `0x48` stride addressing, the complete `0x26` render
block, client rectangle, colour fields and final mode-five null-text draw.
Output SHA-256 is
`747910e6e8e59220d64776186466817aca1695a29811bd2a6a87cbd92ea1083e`.

The startup frame-render batch adds four differential-verified functions with
twelve native snapshots. It covers fixed-size drawing, selector modulo reduction,
the alternating A/B image-cache state machine, capture under surface mode seven,
and primary-surface configuration before drawing. Output SHA-256 is
`a6d7dafb5bb2c2bc40dbcdc5b4393420257dc50b4b56da7f7dbac76e3adeee9f`.

The startup callback and unit-gallery batch adds three differential-verified
functions with thirteen native snapshots. It covers the complete 512-record
name lookup, AVI mouse-hook command and completion branches, and all 0xE4
gallery frames with both formatted-text tables and wait exits. Output SHA-256
values are `288477094b91a844f0872b7cf5c8c199df37a32e2a535951a191201d27a8989a`
and `c070818a2da1d8bc8af61f7a78b33687a21790121ea4e3c92dc944f97d03f2ee`.

The inactive-unit cleanup `cleanup_inactive_units` is differential-verified with twelve
native snapshots. The runner seeds the complete fixed unit table, replaces only
`reset_action_state`, and compares the exact ascending reset trace. Coverage includes
records `0`, `0x23`, `0x24`, `0x71` and `0x72`, nonconfigured record types,
nonzero low, high and high-bit count fields, shuffled input order and adjacent
filtering. Output SHA-256 is
`69b7092cf14113d941d439659ef4ca034b0ea46507f2eb28bbc840a8165720a9`.

The termination bridge `abort_via_main` is differential-verified with five native
snapshots. It replaces only `abort_main_runtime` and proves the native call/return thunk
preserves the complete 32-bit result for zero, one, three and repeated calls,
including zero, high-bit and `0xDEADBEEF` values. Output SHA-256 is
`7a00dc31d68eddf72d45d4151894702e8a27983030db5c1c8f55273b04b846fd`.

The main abort entry `abort_main_runtime` and CRT `abort_crt_runtime` are
differential-verified with six native snapshots. The suite replaces the
registered callback, CRT abort, runtime-error, signal and exit entries, then
checks callback presence, exact call order, the `0x0A`, `0x16` and status-3
arguments and all returned 32-bit values. Output SHA-256 is
`b01eede035a9853f9fb9a95d98cf3d3d5d220792a2a3d2aca140f71a5df43a3f`.

The CRT signal dispatcher `dispatch_signal_handler` is differential-verified
with twelve native snapshots. It checks every supported fixed and registered
branch, handler value one, invalid signals, SIGFPE's temporary context and
ascending record clear, active-signal save/restore order, all handler slots and
the complete lookup table. This recovered the actual jump-table distinction
that the pseudocode obscured: SIGSEGV uses the registered table while SIGABRT
uses a fixed slot. Output SHA-256 is
`2f7731c7a6d8036bb75d807b88e05b4550af51ffe5866dd22286b673a4ce120e`.

The action-dialog command filler `fill_action_command_records` is
differential-verified with four native snapshots. It compares all `0x11` binding
queries, the complete `0x88`-byte command buffer, ordered notification and
insertion callbacks and the final inserted count. Output SHA-256 is
`c9b6024b2615da9a2181be793fa15a5583ae3ba468c3330cd8c686398dfac3e7`.

The unit-status transfer pair `unpack_unit_status` and `pack_unit_status` is
differential-verified with six native snapshots. The suite compares both complete
`0x40`-byte buffers and the returned `+0x24` pointer. It covers the exact sparse
destinations, all eighteen 16-bit fields, preserved gaps, wrapping byte patterns
and high-bit values. Output SHA-256 is
`f804878c6fb2b244e5b78fca6704d56cde87b0c2a1592d506cfb5e0507ccd2b4`.

The status-record step at `advance_status_record` is differential-verified with seven
native snapshots. The suite advances the template byte index, refreshes the
template byte and validates the translated two-dimensional footprint before
committing coordinates and direction. It compares the complete `0x40`-byte
record, template buffer, preserved pointer, return value, index wrap, blocked
footprints, boundaries and truncated direction words. Output SHA-256 is
`72caceb9ff23b4adf81309c2d17f7755aff6492cfc42bbb3250251226fa14ae5`.

The command-stream parser at `process_status_stream` is differential-verified with ten
native snapshots. The suite checks counter promotion, the fixed `0x004AE4C8`
container lookup, byte-table reads and advances, movement and direction
commands, immediate and deferred terminators, unrecognized command classes,
complete records and exact callback order. Output SHA-256 is
`180ead6100c23809d7413ac455f48b7e133c79688c4b6864febf9c63daa5f990`.

The small-forwarder batch adds six differential-verified functions with eighteen
new snapshots. It preserves fixed-receiver dialog calls, the original low-byte
replacement semantics for packed receiver and input registers, two downstream
forwarders with retained register high bytes, the startup refresh/wait sequence,
and the fixed text-pair loader. The expanded suite now compares 69 complete
native snapshots. Output SHA-256 is
`69da43976c1a84787ecf9b4aae8c88f7cda866829037e4d388c20fec030f8f3a`.

The list-control runtime batch adds six differential-verified functions with
eighteen native snapshots. It preserves the receiver and `+0x24` double paint,
the fixed `0x3C`-stride action-table lookup with low-byte reduction, global
tracker lookup and output publication, hide/reparent/window-chain teardown,
parent activation before window destruction, and image-list reference release
before action-panel reset. Output SHA-256 is
`8c35de081b94283704612cd8d12a0ef012507874e6ce30966cdca5d8b40b3ed8`.

The list-control procedure batch adds six differential-verified functions with
twenty-four native snapshots. It preserves table-byte fallback, the incoming
`EAX`/`ECX` high-byte residuals around virtual slot `+0x54`, `%d`/`--`
formatting and position mapping, plus four global receiver lifecycles with
their exact `WM_INITDIALOG`, forwarding, unconditional `WM_DESTROY` dispatch,
binding and clear order. Output SHA-256 is
`258fd83af25a5a073a736f45e1124678fe348ef91d2702447d29bffc579c118c`.

The battle-phase processor `process_battle_phase` is now differential-verified with five
native snapshots. Its complete trace covers title/menu/window refresh, sequence
waiting and message pumping, all 35 scanned unit indices, action configuration,
the saturating `+0x28` increment to `0xFF`, reset and save-prompt ordering, and
the final sequence call. Output SHA-256 is
`7b5f824f6c3b8c45c45c038f8702e598c3a004a4625f48d6496c1b0e25126c7e`.

The cursor initialization function `initialize_cursor_position` is now differential-verified
with six native snapshots. It covers game-window publication, the fixed
320-by-240 point and extent fields, client-to-screen conversion, cursor
positioning, fixed cursor-table selection, failure paths and signed/high-bit
coordinates. Output SHA-256 is
`82a072655447e5bfd7e2b7fed974bfcef398b503f6700f79ade632a6ffa7c159`.

The cursor resource loader `load_cursor_resources` is now differential-verified with six
native snapshots. It covers all 24 original cursor identifiers, instance versus
null-instance loading, ordered publication into the fixed cursor table,
first-failure short circuiting, trailing-entry preservation and wrapping
pointer values. Output SHA-256 is
`f84a4ac237c7e4100dc6b1335c3acc69d2639d2f084eef72f828ce8f9eab9d6b`.

The dialog message forwarders `initialize_nested_dialog_run_slot_1`, `initialize_nested_dialog_run_slot_2` and `forward_dialog_message` are
differential-verified with ten native snapshots. The suite checks the single
`GetDlgItem` call and fixed `0x521` nested-dialog payload, root and nested
virtual dispatch, `WM_COMMAND` end-dialog ordering, full message forwarding
and retained return values. Output SHA-256 is
`71c93c3e06fe345d6f0f707c230c827d89fc1615db1da29bb2a7486f8872e246`.

The dialog window activation pair `prepare_embedded_window` and `probe_tracked_window` is
differential-verified with eight native snapshots. The suite checks conditional
`EnableWindow` and receiver `+0x14` publication, unconditional tracker
attachment, missing-window and missing-tracker exits, virtual slot `+0x24`
dispatch, high-bit pointer values and the strict result comparison against one.
Output SHA-256 is
`0c094126935690ad47af785dfbf419932f5d4ae465d7cf99884323ecb6255f81`.

The dialog control actions `handle_secondary_dialog_message`, `close_secondary_dialog` and `confirm_quantity_dialog` are
differential-verified with twelve native snapshots. The suite checks the low-word
command predicate, virtual slot `+0x28`, complete message forwarding, the two-tick
deadline and wait ordering, mode-dependent sound selection, quantity-byte
`EndDialog` results, high-bit pointers and both close paths. Output SHA-256 is
`8e24ef33d92ca4bf232f752d754dc27d8450eabb105b56a357e371a41d8be0f1`.

The dialog owner message forwarder `handle_dialog_owner_message` is differential-verified with
eleven native snapshots. It preserves the two system-command child paths, the
secondary `WM_COMMAND` shortcut, send-then-dispatch messages, owner-chain focus
restoration, the exact activation result four, and fallback through virtual slot
`+0x04`. Output SHA-256 is
`06b309f62d8e0ef3489e06a3cb7d8c14d001db179a1fbfd5bf2d096abec8b919`.

The dialog positioning helper `position_dialog_over_parent` is differential-verified with eight
native snapshots. It centers against the fixed main-window rectangle, reads the
nested child through the verified `field_u32_default_field` boundary, clamps the vertical
position against the child's bottom edge and preserves signed 32-bit coordinate
semantics. Output SHA-256 is
`b3ae194fdd3f168a8accf1f640ce7de9278a3c9748e232961f4fba73beab1154`.

The unit-detail dialog initializer `initialize_unit_detail_dialog` is differential-verified with
eight native snapshots. It preserves class-byte truncation, the `nested_state_band`
state-band split for optional selection bytes, fixed count and mode fields, and
resource `0x149` dialog entry under the game-window parent. Output SHA-256 is
`332d63000ab03563a581fb68ca420a84c8dea3d2d46d630a15ce60b76fdf78ef`.

The unit-detail population `fill_unit_detail_dialog` is differential-verified
with twelve native snapshots. It preserves the native four-stack-argument
`ret 0x10` boundary, both independent nested-band queries, the `0xFF` quantity
and unavailable-cost branches, all class and formatter output controls, and the
collapsed 38-row skill mapping that enables the 27 mapped controls once each.
Output SHA-256 is
`b86f843de13c204e48a5da71848205655d0e28773b5613069ad83a2c6a0a4f74`.

The session lifecycle cleanup `run_session_lifecycle_cleanup` is
differential-verified with nine native snapshots. It preserves the saved-mode
branch, the post-initialization queue-loop gate, the exact fixed scene and title
receivers, the ordered weather/overlay/notice teardown chain, the status-bit
camera branch and the final saved-mode handoff. The suite also verifies that the
returned state byte is read after the final lifecycle step. Output SHA-256 is
`dcaa8d31bb6f5903336ef853018c7d7509ab6759d83be78b5f1ac56a2b2da725`.

The dialog drag handler `handle_dialog_drag_message` is differential-verified with eight native
snapshots. It covers capture-gated movement, signed packed coordinates,
client-to-screen translation, origin-relative window placement, the secondary
system-command notification, drag-start cursor capture, drag-end restoration and
all nonmatching branches. Output SHA-256 is
`fc89f9a238da6ddf532f0d98ad0b477e8c22a2a959ff6e96a520138271f6fa89`.

The dialog fragment renderer `render_dialog_fragment` is differential-verified with eight
native snapshots. It preserves surface `0x14`, the retained frame, the fixed
background position and `windowWidth - 0x94` geometry, color `0x1F`, text origin
`(14,31)`, row pitch `20`, the inclusive `y < 91` limit, native fragment-length
advancement and final surface restoration. Output SHA-256 is
`ad0a19e319d06c72e2cb40feda9701b9aa01e6a599b1772dff452d524b5cf410`.

The dialog format renderer `format_dialog_fragment` is differential-verified with seven
native snapshots. It preserves the 64-byte clear of the 128-byte local buffer,
native `wvsprintfA` variadic behavior, the `receiver + 0x0C` nested-renderer
publication and the exact formatted byte stream for literals, signed and unsigned
numbers, hexadecimal, strings, percentages and mixed arguments. Output SHA-256 is
`a11bdfe12420320c7970000bbe034f72dfd0350a29dc5e683158dcd675dc1c26`.

The purchase and sale prompt builder `render_purchase_message` is differential-verified with
six native snapshots. It follows the native zero/nonzero branch rather than the
misleading helper names: zero mode uses the condition-value helper and the exact
`0x00486D88` sell format, while nonzero mode uses byte `+0x12` times 100 and the
exact `0x00486D68` buy format. The suite checks both helpers, entry identity,
low-byte quantity extraction, formatted argument order and 32-bit total-price
wrapping. Output SHA-256 is
`d9a13f2b0f348fa1de86bf2ca3c46161ceadc7915b4e057d3b22db68b304c021`.

The scene render loop `run_scene_render_loop` and its exception/finally arms are
differential-verified with eight native snapshots. The implementation preserves
the null-target early exit, every low-byte layer and record bound, collision
masking, character-overlay refresh, cursor suppression of the per-layer wait,
sound restart, deadline reload and optional final layer-zero presentation.
Output SHA-256 is
`f8735f4eee2cfb21f88db56d835a2fd0d2b1a70a223d00c414831ad7d6ee24dc`.

The unit-frame rendering pair `draw_unit_frame` and `capture_unit_frame` is now
differential-verified with six native snapshots. Both functions preserve the
low-byte index reduction, fixed `0x0048C950` lookup, stride-`0x0C` receiver
entry, `+4` x coordinate and `+8` y coordinate reads, `0x004AE4C8` container
resolution with four entries, and the exact `0x40` by `0x50` draw or capture
arguments. The suite compares the complete post-call object buffer after
normalizing only its stored heap pointer. Output SHA-256 is
`6870a2f9efec054b9995eef2a5accd2957eff1c730bcd0cc4c1adbb625078abc`.

The unit-frame movement, animation and presence functions `move_unit_frame`,
`animate_unit_frame`, `hide_unit_frame` and `show_unit_frame` are now differential-verified with
twelve native snapshots. The suite preserves the
eight-entry stride-`0x0C` identity search, native quarter-distance velocity,
coordinate clamping and write order, render-frame retention, complete
draw/capture/restore sequence, deadline and message-pump ordering, and the
fifteen-frame mask blends through the fixed tables and containers, the
sixteen-frame unit disappearance path, the exact `0xFFFF` slot claim and
`+0x28` vertical presentation offset, and the palette-entry-`0x3A` black-frame
branch that selects whether appearance is animated.
Output SHA-256 is
`550b15b6d892996aaa9be4e52ed6dc6d0c9683cd16ea8d660728842e12eacd01`.

The action-record order sorter `sort_action_record_order` is differential-verified with five
native snapshots. It preserves the twenty-five-pass adjacent-swap algorithm,
the unsigned `+0x27` rank comparison, stable ordering when ranks are equal,
the initialized one-through-twenty-five permutation and the fixed completion
sentinel clear. Output SHA-256 is
`5ba8caf3239796ec1d60f7a571a5ad29f81828e88ddea91cf7d1f135e52c5543`.

The campaign-transition message predicates `query_campaign_transition` and `prepare_campaign_transition` are
differential-verified with six native snapshots. The suite covers both
`0x004B2C10` text branches, zero and nonzero low query bytes, ignored high query
bytes, every fixed text-restore call and the six-argument transition selection
call. Output SHA-256 is
`9f172697f21c1dc52b710c0136ce2718af337b7c2772459677016b8c68a6dd06`.

The campaign-transition tile marker pair `mark_campaign_transition_tile` and `clear_campaign_transition_tile` is
differential-verified with six native snapshots over the complete `0x4000`-byte
map buffer. The suite covers marker values three and `0xFF`, multiple map
widths, the fixed `0x1F40` base offset, original-coordinate indexing, camera
relative refresh coordinates and 32-bit wrapping. Output SHA-256 is
`9f3702c133c82c760e6dbbc083a4027aa1038b0420a4a6b135a96e952e0d1ec5`.

The startup title and credits renderers `render_startup_title` and `render_startup_credits` are now
differential-verified against the shipped executable. The suite executes both
original entry points in a suspended process and compares the complete ordered
event stream: fixed `0x004AAB68` bitmap lookup and `0x280` by `0x190` draw,
frame retention and release, surface configuration, every rectangle and text
byte, title palette restoration, shadow offsets and deadline waits. Output
SHA-256 is
`a4b3a264585409a8d2c23d244aa583276411e0dfe886122d8c9132db77c09b05`.

The transition-page orchestrator `render_campaign_transition_flow` is differential-verified with
seven native snapshots. The suite covers immediate skip, first-page-only,
progressive second, third and fourth pages, full-width nonzero predicates,
successful-sequence finalization, the `0x004B2C10` and `0x004B2C08` follow-up
branches and the fixed `0x0048C970` mode-`0x9D` closing-text restore. Output
SHA-256 is
`e8d13fe5b3c8914d4ffb6700499d3e194243ebdfc23ce1f4f6ead86b2bba0bb9`.

The first transition page renderer `render_campaign_transition_first_page` is differential-verified with
four native snapshots. The suite covers packed-coordinate wraparound, the fixed
scratch-pair thiscall, ten text restores, two interface selections, seven mark
and seven clear operations, six four-tick row advances, the action-record reset,
three status events, map refresh and final marker cleanup. Output SHA-256 is
`615c4aab012257019d0640c56b5ad0d23e886df9a4199fcf0c7ae9061d1f33ba`.

The second transition page renderer `render_campaign_transition_second_page` is differential-verified with
six native snapshots. The suite covers the action-record coordinate copy and
fixed-target restore, low-byte marker wrap, sixteen text restores, four
selections, eight status events, action score and variant rendering, both map
outlines, two map-region refreshes and both direct-sound resets. Output SHA-256
is `334b2e05df5f71558d6863670222d2904a0b0333a70f9a3196abf229808510e2`.

The third transition page renderer `render_campaign_transition_third_page` is differential-verified with
six native snapshots. The suite covers the first fixed-target restore, nineteen
text restores, five selections, seven status events, six vertical marker
advances with byte wraparound, two complete action renders, four map-mode
changes, four outlines, five map-region refreshes, the map-state initialization,
the fixed dialog coordinate/state sequence and the final event/text cleanup.
Output SHA-256 is
`ab84da93fbcfda45ebccbce48ccd7c8b553eecb4d02c03d9f99abc2286fab2f4`.

The fourth transition page renderer `render_campaign_transition_fourth_page` is differential-verified with
six native snapshots. The suite covers twenty-five text restores, eleven
selections, fourteen status events, nine marker/clear pairs, the hovered-unit
panel call, six four-tick marker moves, the fixed action-target restore with
single-byte X overflow, the action-object reset, two direct-sound resets and the
final map/text sequence. Output SHA-256 is
`497ea3d6427e6d114a6717e9b05e20661fa5cb954e1dcfb710a1cfaa50f55eb8`.

The transition initializer `initialize_campaign_transition` is differential-verified with six
native snapshots. The suite covers all three unit-identity lookups, the
record-coordinate copy, three resource probes, the full 104-record follow-up
scan, late and early termination, nonzero scan probes that continue the scan,
and the exact resulting unit pointers, coordinate, count and follow-up flag.
Output SHA-256 is
`c20708a9f0071e4ab6e04956d28d1a160a684f0917db7d251002fcc5195c6086`.

The transition follow-up branches `run_campaign_transition_followup` and `run_campaign_transition_unit_table` are
differential-verified with thirteen native snapshots. The suite covers all
three resource-count branches, all four resource-query outcomes, action growth
amounts one, two, three and six, both score caps, failure delays of 2000, 4000
and 10000, the full 104-record unit-table scan, nested state-band selection and
the exact zero/`0xFF`/three insertion values. Output SHA-256 is
`342d4734ee496d7498ca565e26841fe76034bbe1efa6020b45e165e816e61fdd`.

The action-dialog control hit test `hit_test_action_dialog_controls` is differential-verified with
thirteen native snapshots. It covers disabled controls, an unrelated top-level
window, direct and one/two-level parent traversal, all three control outcomes,
no hit, null and secondary window pointers, inclusive left/top and exclusive
right/bottom rectangle boundaries, and negative screen coordinates. Output
SHA-256 is
`8503a10fda913d9a4c31692cb95995e3ba79ed7e547e44549ee5e29c3cbf9d5a`.

The action-dialog mouse gate, begin and move handlers `can_begin_action_dialog_mouse`,
`begin_action_dialog_mouse` and `update_action_dialog_mouse` are differential-verified with fourteen native
snapshots. The suite covers owner and local-state rejection, parent traversal,
all hit results, capture ownership, virtual selection dispatch and release.
The machine code masks the begin parameter to 16 bits but compares it with the
full 32-bit `-1`; the readable path preserves that always-taken native branch.
Output SHA-256 is
`ff0c4ece1e992cb2d06aac433b1f39ee44edc70cdef458c29a0b2905edaf507a`.

The action-dialog item painter `paint_action_dialog_item_default_paint` is differential-verified with
sixteen native snapshots. The suite covers one-time resource initialization,
light and dark shadow selection, cursor-owned hover, disabled colors, record
and class text, separator pens, clipped tiled backgrounds, fallback solid
fills, negative coordinates, record failures and list values that suppress the
tile origin. Native traces also caught the pre-dialog global-mode call, the
destructive one-pixel rectangle expansion performed by the original, and the
condition-before-class query order. Output SHA-256 is
`35c9e239f905acbb60fca8a848358729e3ab2c20ae556502c49ee33216be9630`.

The action-dialog completion path `finish_action_dialog` is differential-verified with
twelve native snapshots. It attaches the three detail-window trackers, applies
the shared action-state image list, reparents and centers the fixed overlay,
rebuilds the exact 174-record list selection, notifies code nine, and installs
the device-derived row height. Patterned record predicates, negative and
wrapping geometry, high handles and wrapped row heights are covered. The
native differential corrected the `SetParent` argument order. Output SHA-256 is
`a2d4a01dc72a0f33c90b01256caac83f7225b3d7c53570f0523b92184bc38ce8`.

The action-dialog detail painter `draw_action_dialog_detail` is differential-verified with
eight native snapshots. It scans controls `0x58E` and `0x58F` independently,
checks enablement only after resolving a matching child, and renders each
enabled match through its stride-`0x20` text block. The vectors cover both
slots, disabled and absent controls, mismatched windows, duplicate handles,
null children and signed rectangle wrapping. Output SHA-256 is
`27ff03f6736bfe20e105588a87cb85da80fd7b78c4bfbb5dd33568254b4d3a96`.

The action-dialog affordability path `apply_action_dialog_affordability` is differential-verified with
eight native snapshots. It covers primary display failure, both text-format
branches, the 200-slot boundary, missing and mapped icons, registration versus
non-registration, signed values, high bytes and complete receiver-state hashes.
The native trace corrected two Ghidra omissions: the condition modifier keeps
the receiver pointer's high 24 bits because the machine code writes only `CL`,
and the conversion branch independently reacquires the target then source
identity addresses. Output SHA-256 is
`71fbe390989640278c7bd75861fc6f2524fdb74e2a7edc8887fb738862e1da5b`.

The action-facing updater `update_action_unit_facing` is differential-verified
with seventeen native snapshots. It replaces the remaining campaign-transition
raw selection call with readable C++ and preserves sentinel and relative
target modes, sound ordering, camera waits, mask-bit-six bracketing and both
post-action waits. Native execution corrected a Ghidra simplification: the
rotation switch re-reads facing after action-image selection. Output SHA-256
is `c123e1d44aa4f392de29558f49a8683e57b46277e95569bc8a1ab9133a60deff`.

The unit map-position path `apply_unit_map_position` is differential-verified
with eight native snapshots. It preserves the two state reads for every non-one
configuration, state-one image promotion and nearest compatible-tile search,
state-two old-marker clearing, packed byte order, visible-cell and occupancy
writes, both refreshes and the zero-work early return. Native execution
corrected the skip path: its nonzero final flag bypasses every helper and leaves
the record unchanged. Output SHA-256 is
`635231f17a5f5b10bf4743d4e780f89840a72446db05ba5bb44fc07bd40c2dd9`.

The action unit-image effect `show_action_unit_image_effect` is
differential-verified with four native snapshots. It replaces both remaining
bare callers through the action-slot and property paths. The restored sequence
covers the `UNIT_SPC.E5` action icon, `ITEM.E5` mask, two independent coordinate
reads per record, the first record's five/ten-tick sprite and overlay blink,
sound `0x29`, sixteen capture and blend frames over the second record, the
optional `MEFF.E5` scene, the `+3` append byte, the final `+0x1C` marker and
resource cleanup. Native execution corrected the second and third render source
to container offset zero and exposed the receiver-plus-stack call convention of
the record-prefix copy. Output SHA-256 is
`712d388427740068a109fc0e32a31bc56c21ed9e3c946468b8b70f565b699568`.

The renderer-finalization entry `finalize_renderer_state` is
differential-verified with six native snapshots. It replaces the remaining raw
call to `finalize_renderer_state` with readable C++ that preserves the no-op prelude,
handoff exchange, flag-4 acknowledgement, flag-8 refresh/release branches and
the first-argument termination call. Output SHA-256 is
`404ab31ce9c9a7af4bdf6a513ce7f2f86b50c8175e1f29b3d66101a1cb3c5c6b`.

The marker-resource loader `load_mark_resource` is differential-verified with
four native snapshots. It preserves the two record initializations, the
`MARK.E5` read-mode open, fixed container probe, zero-offset `0x1C7E0`-byte
request, and all three cleanup calls without branching on helper results.
Open failure, a zero destination, a retry after close failure, and total close
failure are covered. Output SHA-256 is
`d1ddec974efdc142649193d357139bdb3063cf93dd67fcd8288b5bd21dcd30fb`.

The sequence effect dispatchers now delegate to readable target-selection and
mode-dispatch functions instead of raw callbacks. The pair is
differential-verified with seventeen native snapshots. The harness replaces
only the child operations, leaving both original functions to select their own
receiver slots, reset conditionally, mask the action byte, and perform the
ordered child calls. Coverage includes both sides, high `side` bits, every valid
action, invalid actions `5` and `0xFF`, full-width values and the clear-mode-two
path that must not reset first. Output SHA-256 is
`17e556fb5ea3ea6bce82602df2607f7b7e7d6ba92a5fd87189d65ddeba4e4fd7`.

The action-unit attack resolver `resolve_action_unit_attack` is
differential-verified with seven native snapshots. It preserves mode-zero record
aliasing, the exact four-argument unit-selection order, `0xFF` selection
rejection, selected-unit and action-class publication, availability gating,
unit-image effects, coordinate copying, camera following, the delayed action
card, and the class-five attack cap. Native execution corrected two recovery
errors: selection receives interaction before the range-four selector, and the
common display path operates on the selected unit record rather than the action
record. Output SHA-256 is
`4aefa37f51cb734fde6f2d1bff4601da81bddfa8b1da55e9b2a45e226b454868`.

The configured unit-action refresh `refresh_configured_unit_actions_and_map` is
differential-verified with six native snapshots. It scans the complete
115-record unit table, updates only configuration-mode-two records, preserves
unrelated action and status bits, applies the selected class-five score cap,
and then refreshes the map region and render in fixed receiver order. The
vectors include empty and multiple matches, index `0x72`, exclusion of index
`0x73`, and the complete map-call suffix. Output SHA-256 is
`a57d9a01dadf0ee7a78834c97339ddfeee0c2761432544a0ed9253a0113c7ddf`.

The action-range extension selector `action_range_extension_score` is
differential-verified with nine native snapshots. It expands the supplied
range shape, walks the shared candidate list through the inclusive `0x72`
boundary, scores every candidate, and retains the first strictly greatest
low-byte result together with that candidate index. The vectors cover an empty
or failed expansion, an immediate out-of-range candidate, ascending and
descending scores, ties, zero scores, high scores and an unsorted maximum.
Native execution exposed that the score callback receives a partially
undefined high word from the candidate cursor, while only the low 16-bit packed
coordinate is semantically consumed. Output SHA-256 is
`5af32e25db577f2b726acad8b25e4555ae2e3cee3251c2269548dde3eb1ddacc`.

The traversed-tile range bonus `apply_action_range_tile_bonus` is
differential-verified with eighteen native snapshots. It preserves the initial
walkable-tile/start-coordinate gate, mask short circuit, branch-four composite
skip, extension and aggregate ordering, the strict comparison that keeps the
extension action on ties, terrain-bonus saturation, the special start-tile
adjustment, boundary clearing, and strongest-tile publication. Native execution
corrected the initial gate from a non-returning condition into an exact early
return and confirmed that branch four still applies the terrain bonus and
publishes selection state. Output SHA-256 is
`9d84b984b68b01b25a1db0679cf0b96ddee3cba5c828f1e5f56af0f9d1d44911`.

The range-candidate score `action_range_candidate_score` is
differential-verified with twenty native snapshots. It preserves the candidate
and group gates, combat/capacity and two-stage ratio bands, repeated native
capacity and limit reads, cached-versus-refreshed action-index checks, mask and
fixed-scene bonuses, class filtering, seeded candidate bonus, marked-tile
decrement and the complete dependency call order. Native execution corrected
candidate-then-object group ordering, the duplicate capacity/limit reads on the
low-score branch, the second action-index read inside the bonus branch, and the
block-container reacquisition after range expansion. Output SHA-256 is
`4b1d90d14ee642f5f17c35c5e06e3b2f9bf9c176653df6330679501f2404cb6d`.

The action-query modal `query_dialog_action` is differential-verified with four
native snapshots. The harness executes the
shipped modal while replacing its map-extent, surface, text, container,
portrait, palette, cursor, timing and top-layer dependencies. Coverage includes
one to three rows, alternate selected rows, small and high-coordinate windows,
the fifteen-frame portrait fade, complete text capture/transform ordering, the
first rejected hover position, the accepted row and final low-byte result.
Native execution corrected the vertical-before-horizontal extent reads, the
0x120-by-0x40 panel capture, and the second pixel-container lookup before each
row transform. Output SHA-256 is
`2d8c0e5084a34de0bcc5eb2a67b0ee8d5e4649d617d77cccfd678b3fc77890d6`.

The action-growth request dispatcher `apply_action_growth_request` is
differential-verified with seventeen native snapshots. It preserves the exact
unsigned index and low-byte selector gates, configuration and action-index
preconditions, fixed 0x48-byte record resolution, separate row-preparation,
three-byte clearing and value-selection branches, and the final selected-action
refresh with the complete 32-bit index. Native execution confirmed that the
selector reaches each child as a byte-valued semantic argument while the
dispatcher itself preserves the distinct index boundaries and call order.
Output SHA-256 is
`061102f85eb1cc4fc79e699419e964be2dd55288074b80409198e0e9852524d1`.

The startup logo resource mode selector `select_logo_resource_mode` is
differential-verified with seventeen native snapshots. It preserves the complete
dword comparison against the requested low byte, store-before-threshold order,
the four reload modes, fixed LOGO.E5 holder lifecycle and block decode, ignored
read failure, null block forwarding, configuration selector `0x6B`, and the
original low-byte return. Output SHA-256 is
`42a4b697d234d87069c0f98579a6175316f73ccb7fbff09341e8b4af835fcab7`.

The packed unit-transition event dispatcher
`dispatch_packed_transition_event` is differential-verified with twelve native
snapshots. It preserves ordered selector reads, low-word sentinels, the
configuration-word `0xFFFF` shortcut and flag normalization, plus the native
EAX-byte residue that becomes part of the event-code argument. Output SHA-256
is `58bac0ad690ed22596df9d613a6873c602e8d36d32b5dfdf68a8571b635f1999`.

The campaign configuration publisher `apply_campaign_configuration` is
differential-verified with twenty-four native snapshots. The
suite compares all ten ordered selector reads, every `0x8000` early return, the
selector-four full-dword sentinel, high-word truncation, progression
normalization and byte wrapping, both selector-two value markers, and the
`0xFFFF` normalization of the two optional bytes. Native execution corrected
two Ghidra ambiguities: the optional-byte sentinels are full low words rather
than low bytes, and the two presence words are derived from selector-two values
rather than the selector-`0x32` results. Output SHA-256 is
`7a8881f5b26ce79d2f4494e61d973a13bd0aa4eab0a01b441baeb6dfa2b6e13c`.

The selected-action dialog opener `open_selected_action_dialog` is
differential-verified with nine native snapshots. It rejects negative
selections before any child call; otherwise it constructs the native temporary
window object, queries the selected action through receiver window `+0x10`,
passes the complete result and receiver window `+0x0C` to the resource-`0x11D`
opening routine, and destroys the temporary object. Coverage includes both
negative forms, zero and maximum signed selections, boundary action bytes and a
null parent. Output SHA-256 is
`0dc2a33d49e9d6db1e11513c502c056bed30e250163911ceeff2bda65c703ea1`.

The class-selection record filler `fill_action_class_selection_records` is
differential-verified with sixteen native snapshots. The
suite checks all 174 source indices, unavailable-record compaction, the exact
source stride and base, high filter-bit noise, null and non-null predicates,
zero and maximum predicate values, `0xFF` exclusion and overwrite behavior,
full-width notification values, ignored insert results, and both source-table
boundaries. Native execution exposed that the original predicate byte and
predicate dword use the source index times twelve, not the compacted output
index; the C++ path now preserves that observable layout exactly. Output
SHA-256 is
`259c18d110c5e33e2936cb9e7dbc5ec5cc804585c026c2fdd81f1ff4703d7f91`.

```powershell
python tools\run_action_dialog_class_selection_fill_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_dialog_class_selection_fill_probe.exe `
  --output verification\action-dialog-class-selection-fill.json
```

The class-action dialog initializer `initialize_class_action_dialog_records`
is differential-verified with eight native snapshots. It checks the
seven-entry action order and menu reset for mode zero, the `0x1009` rebuild
request for every nonzero mode, the 200-record general fill, current-role
clear, and three cumulative class-record insertions. The suite compares all
callback arguments, complete callback results, output offsets and the full
4096-byte receiver after execution. Native execution confirmed that the call
sites retain unrelated high register bytes when pushing the count and filter,
while the receiving routines consume only their low bytes. Output SHA-256 is
`969cb3efa7530da2e958fbff4d2181e29dce3c05db52efa15b99d49b18c95b57`.

```powershell
python tools\run_class_action_dialog_initialization_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\class_action_dialog_initialization_probe.exe `
  --output verification\class-action-dialog-initialization.json
```

The application event dispatcher `dispatch_application_event` is
differential-verified with twenty-two native snapshots. It checks every native
command ID, the two ignored unknown-ID paths around the compact switch, all
child-call ordering and arguments, the application instance and window globals,
zero and maximum input values, and the `0x9C89`, `0x9CD3`, `0x9CD6` and
`0x9CD7` dialog paths. Temporary objects are checked by identity at construction,
opening and destruction; every path returns zero. Output SHA-256 is
`aec752d9341f6cfcc907a6f0363e058a6ec578678a3d43e583e6f2e2b8734b44`.

```powershell
python tools\run_application_event_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\application_event_dispatch_probe.exe `
  --output verification\application-event-dispatch.json
```

The formatted three-line option chooser
`choose_formatted_option_from_three_lines` is differential-verified with
fifteen native snapshots. It checks both selector sentinels, `0xFFFF`
normalization, empty and one-to-four-line descriptors, three-line truncation,
newlines and control bytes, popup visibility preservation and restoration, the
query relation word and selected text, low-byte result wrapping, and the final
store at receiver `+0x2038`. Native assembly corrected the Ghidra signature:
this entry is a one-stack-argument `cdecl` function whose caller removes the
argument after return. Output SHA-256 is
`34d03108e3d1d8aa7e104dfd4b381fa2661a84a72de84965c697a858ab4ec919`.

```powershell
python tools\run_formatted_option_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\formatted_option_selection_probe.exe `
  --output verification\formatted-option-selection.json
```

The selected-action parameter editor `apply_selected_action_parameter` is
differential-verified with twenty-eight native snapshots. It checks selector
order and all four sentinels, mode-three identity resolution at the
`0x400..0x402` boundaries, index and field rejection boundaries, the record
pointer stride, store/increment/subtract dispatch, unsigned zero clamping,
selection refresh, return statuses, full-width selector noise and the unchanged
command receiver. Native execution exposed partial-register arguments whose
unused high bits contain prior register state; snapshots normalize each helper
argument to the low byte that the helper consumes while retaining every
meaningful bit. Output SHA-256 is
`f8bd28be3c02215d86648f70947da7d18fcc20c4430c6718b5794cae136b573b`.

```powershell
python tools\run_action_parameter_edit_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_parameter_edit_probe.exe `
  --output verification\action-parameter-edit.json
```

The action-unit reset command dispatcher
`dispatch_action_unit_reset_command` is differential-verified with twenty-one
native snapshots. It checks selector order, all seven sentinels, the
non-mode-three status clear and its `0x1000` bias, mode-three single-unit reset,
synthetic identity resolution, the `0xFFFF`-to-six state fallback, byte
coordinate filtering, fixed receiver identity, helper argument order, ignored
helper returns, and the unchanged 80-byte command. Native execution again
confirmed that partial-register byte pushes contain unrelated high bits while
the region helper consumes coordinates and state as bytes. Output SHA-256 is
`845e8df9d11ecc17c9a853aabad67b88f9d7e43ca4076c4ec9956245dbee4ea0`.

```powershell
python tools\run_action_unit_reset_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Debug\action_unit_reset_command_probe.exe `
  --output verification\action-unit-reset-command.json
```

The CRT process-exit dispatcher `exit_process_dispatch` is
differential-verified with nine native snapshots. It calls the shipped function
directly and compares termination arguments, shutdown flags, reverse dynamic
callback order, both fixed callback ranges, the exit request and every global
afterward. The suite covers initialization, null callbacks, an empty range, a
null dynamic storage base, and nonzero range starts. The assembly resolved the
two vector globals that the pseudocode made ambiguous: `0x004BD890` is the
nonzero storage base and `0x004BD88C` is the current end, and each non-null
dynamic callback causes the storage base to be reloaded before the unsigned
backward comparison continues. Output SHA-256 is
`8a8173c98175db864bcb7a05ef606a1bee018ee8d4826064da2f57542952a255`.

```powershell
python tools\run_exit_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\exit_dispatch_probe.exe `
  --output verification\exit-dispatch.json
```

The map-configuration command `configure_map_from_selector_stream` is
differential-verified with ten native snapshots. It checks all five selector
reads in order, the three word sentinels and two complete-dword sentinels,
sentinel-adjacent values, low-word and low-byte truncation, both configuration
branches, ignored helper returns, the fixed action identity, the zero field in
the typed status record, and the complete ordered side-effect trace. All ten
snapshots match with output SHA-256
`171d01d5a45c4de77b543a5254c05950d50646dd4583d7d07cf0c4564765cd03`.

```powershell
python tools\run_map_configuration_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\map_configuration_command_probe.exe `
  --output verification\map-configuration-command.json
```

The action-text command dispatcher `dispatch_action_text_commands` is
differential-verified with fourteen native snapshots. It checks the selector
sentinel, untagged and multi-segment text, anchored fixed-identity commands,
one- and two-digit numeric tags, parsed-byte record selection, class rejection,
action-name success and failure, non-mode-three tag handling, control bytes,
two-byte text, identity truncation, ordered helper calls, and the fixed action
receiver. All fourteen snapshots match with output SHA-256
`5b9eca87341fafcb5b5ea53ed8691ce10a836f7c24fb1fe8523076dce9d6d7a1`.

```powershell
python tools\run_action_text_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_text_command_probe.exe `
  --output verification\action-text-command.json
```

The action-unit commit command `dispatch_action_unit_commit_command` is
differential-verified with seventeen native snapshots. It checks every selector
read and sentinel, `0xFFFF` mode normalization, non-mode-three early return, the
low-byte selector and payload truncation consumed by the two commit helpers,
the fixed receiver, single-unit and rectangular paths, and the corrected
rectangle mapping: X start/Y start/X end/Y end from the first four selector-four
values. All seventeen snapshots match with output SHA-256
`c23d3c6cd98da3ebf20420c2f295495444f6ce8569e1027558394406cb330a21`.

```powershell
python tools\run_action_unit_commit_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_unit_commit_command_probe.exe `
  --output verification\action-unit-commit-command.json
```

The action-region reset command `dispatch_action_region_reset_command` is
differential-verified with thirty-one native snapshots. It checks the complete
selector order, every word and dword sentinel, high-bit noise, selector-`0x26`
normalization, the separate mode-three predicate, synthetic identity resolution,
single-unit and rectangular reset paths, every byte-consuming coordinate,
the `0xFFFF` state fallback, and the fixed `0x004B5DF0` receiver. Helper results
that the native routine discards are explicitly checked by ordered call traces.
All thirty-one snapshots match with output SHA-256
`68568d17d2aa64f930c00861e12e6eb9558078629db5ecce61e3e938bbc4ea30`.

```powershell
python tools\run_action_region_reset_command_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_region_reset_command_probe.exe `
  --output verification\action-region-reset-command.json
```

The unit action-record initializer `initialize_unit_action_record` is
differential-verified with thirty-one native snapshots. It checks the complete
initialized record, every helper call and receiver, packed mode and priority
selection, coordinate flag bits, byte truncation, wrapped fixed-table indices,
both score stores, both configuration branches, the ignored position result,
and order-byte saturation at its boundaries. All thirty-one snapshots match
with output SHA-256
`139fbf7ed5cefa5e05fac171c8448aff272b8262f8118848a1c6824de918dafb`.

```powershell
python tools\run_unit_action_record_initialization_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_action_record_initialization_probe.exe `
  --output verification\unit-action-record-initialization.json
```

The unit action-growth update `update_unit_action_growth` is
differential-verified with twenty-seven native snapshots. It checks the fixed
action-record selection, the high-index global mode override, every class-row
and growth-count threshold, low-byte truncation, all seven ascending growth
lanes, complete signed amounts, and the unchanged unit record. All twenty-seven
snapshots match with output SHA-256
`3245bf937f3c0acf83a4b9c100225450a5eac2123387dea0b0fbfd42d1c2135c`.

```powershell
python tools\run_unit_action_growth_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_action_growth_probe.exe `
  --output verification\unit-action-growth.json
```

The unit position-marker pair `refresh_unit_position_marker` and
`clear_unit_position_marker` is differential-verified with twelve
native snapshots. The worker calls both shipped thiscall functions directly,
replaces the cdecl occupancy writer and thiscall action-map refresh with ordered
recording callbacks, and mutes every WINMM and KOEICDA import. Coverage includes
the first and last valid unit indices, absent-unit boundaries, the `0xFF`
sentinel, high input noise, low-byte unit and coordinate truncation, and the
deliberately different side-effect sequence of refresh versus clear.

Every snapshot compares the complete pre-patterned `0x80`-byte record, both
coordinate bytes, the complete unit-index argument after native byte semantics,
both receiver kinds, and the exact writer-then-refresh order. All twelve
snapshots match with output SHA-256
`78ebdfe8afdfe1bebbc791683e9b3fc04b306d261bad36916513bb63c5ddbea1`.

```powershell
python tools\run_unit_position_marker_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\unit_position_marker_probe.exe `
  --output verification\unit-position-marker.json
```

The battle-phase cycle `execute_battle_phase_cycle` is differential-verified
with eleven native snapshots. The worker calls the shipped thiscall function
directly, replaces all ten transition, selection, status and round-body edges
with ordered recording callbacks, and mutes every WINMM and KOEICDA import.
Coverage includes both zero and nonzero phase arguments, exact 32-bit argument
comparison, stage-byte wrap from `0xFF` to 256, terminated and active states,
and every interaction between the friendly and enemy paths.

Every snapshot compares the complete pre-patterned `0x524`-byte battle state and
the exact call sequence. The friendly path is checked for all 35 records in
ascending order through both action-availability and finalization loops; status
UI, round body and completion ordering are checked separately. All eleven
snapshots match with output SHA-256
`1ca090539c940f06560375e82f7f2090f068ab16f897b32a29c90e6949b417e9`.

```powershell
python tools\run_battle_phase_cycle_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\battle_phase_cycle_probe.exe `
  --output verification\battle-phase-cycle.json
```

The session-dialog window dispatcher `dispatch_session_dialog_message` is
differential-verified with fourteen native snapshots. It preserves the direct
WM_COMMAND return path, all three handled mouse messages, the session-dialog
null check, packed coordinate extraction, the deliberately repeated selected
index read, and the common default procedure fallback. Every snapshot compares
the complete `0x120`-byte dialog object, callback order and return value; all
fourteen match with output SHA-256
`461d3240980f36205d87b0f7a3eae7938ac59f18596930e0fcf370e4ac83285e`.

```powershell
python tools\run_session_dialog_message_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_dialog_message_probe.exe `
  --output verification\session-dialog-message.json
```

The session-dialog selection pair is native-differential verified with twenty
snapshots. The complete selected byte, selected count, sixteen-byte selection
array and callback trace match the shipped `apply_session_dialog_selection` and `toggle_session_dialog_selection`
routines. Output SHA-256 is
`f924275bd6154431acbf858cc748cd41dbf943c7cf152d05e6f9888e336372e1`.

```powershell
python tools\run_session_dialog_selection_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_dialog_selection_probe.exe `
  --output verification\session-dialog-selection.json
```

The ButaiSlct input window procedure `dispatch_session_input_message` passes sixteen native
snapshots with exact branch order, repeated selected-index reads, capture
ownership behavior and complete return values. Output SHA-256 is
`9e5cc85c0819c4e7ff992a7411fd0f9f5c1a664136ab5240fde11cfc51444385`.

```powershell
python tools\run_session_input_message_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\session_input_message_probe.exe `
  --output verification\session-input-message.json
```

The campaign-transition action restore `restore_campaign_transition_action_unit`
passes eight native snapshots covering missing units, type-three placement,
both out-of-bounds axes, empty and zero targets, occupied-cell nearest
placement, and an out-of-range saved status. Native and C++ traces match on
every helper call, return value and affected unit byte. Output SHA-256 is
`63acf1c97709bace950f71ad7056eadf4af528b1262b37bee5fb3a708140c3ec`.

The special-action selection flow `run_special_action_selection` passes seven
native snapshots covering the first range miss, an available target, a missing
period marker, both second-click outcomes, a 32-bit action-index wrap, and the
maximum byte selection. Native and C++ traces match on every helper call,
byte-truncated argument, fixed record offset, final branch byte, mask update
and map refresh. Output SHA-256 is
`108ce5b2981edc8985033a7c673072116c86505341c2b2bac20b04349a09d63b`.

```powershell
python tools\run_special_action_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\special_action_selection_probe.exe `
  --output verification\special-action-selection.json
```

The special-terrain assembler `assemble_special_terrain_records` passes seven
native snapshots covering ordinary markers, edge and interior nine-cell gate
expansion, byte-coordinate 0xFF, asset 0xFE, and repeated writes to one cell.
Native and C++ snapshots match on all 250 coordinate calls, loader order,
record order, nine-slot copy destinations, and both resulting map-buffer
digests. Output SHA-256 is
`7887498df46a71d2216caf78fc00f391e79800806f584216e42caae06682b7f2`.

```powershell
python tools\run_special_terrain_assembly_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\special_terrain_assembly_probe.exe `
  --output verification\special-terrain-assembly.json
```

The status-marker commands `place_status_marker` and `remove_status_marker`
pass 33 native snapshots. The suite verifies low-layer markers, GATE.E5
nine-cell effects, adjacent-marker timing, coordinate wrapping, the complete
250-record table, record replacement and misses, and exact resource
close/destroy ordering. Eight additional snapshots execute the real terrain-edit
command from `dispatch_action_terrain_edit_command` into the real marker
commands, compare the complete map, record, marker and effect state, and prove
that exactly 32 packed command bytes are consumed. Output SHA-256 is
`fc7520c38dda1361af756bab57b04441308e50365775b0ee6b8b04661f7a90d4`.

```powershell
python tools\run_status_marker_commands_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\status_marker_command_probe.exe `
  --output verification\status-marker-commands.json
```

The selected-action commit `commit_action_candidate` passes 12 native snapshots
covering every identity, configuration-type, nested-match and action-kind
branch, plus both direct initialization and the complete twelve-slice extended
animation path. The worker and C++ snapshot compare the ordered dependency
trace, updated record and nested flags, image buffer and final action toggle.
The differential corrected the native `ECX` record convention for
`field_u32_add_available_actions` and the low-word camera-relative coordinate
input. Output SHA-256
is `3c452c6f73762df857ad9e7e31b7a2be44bd2544f0a10e50336a8444bf8c1575`.

```powershell
python tools\run_action_candidate_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_candidate_commit_probe.exe `
  --output verification\action-candidate-commit.json
```

The battle-phase state machine `run_battle_phase_state_machine` passes ten
native snapshots. The worker calls the shipped
one-stack-argument thiscall routine directly, replaces its thirteen callable
dependencies with ordered recording callbacks, copies test records into the
fixed 35-record table at `0x004B2C50`, and mutes every WINMM and KOEICDA import.
Coverage includes immediate processor entry, both crossed count boundaries that
take the title-action path, the empty-record scan and configuration-two
fallback, multi-iteration weather processing, phase-five cleanup, a later
cleanup pass, and nonterminal phase results flowing into the tail processor.

Every snapshot compares the returned phase byte, state bytes zero through three,
the cleared dword at `+0x14`, the round-trigger byte, all 35 record reads, reset
order and the exact callback trace. Native execution corrected the limit branch:
it does not clear `0x004B4238`; only the iterative path does. All ten snapshots
match with output SHA-256
`b262924e77718a224dd784896887bad6d4b88d62067766345f464eff527190bc`.

```powershell
python tools\run_battle_phase_state_machine_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_phase_state_machine_probe.exe `
  --output verification\battle-phase-state-machine.json
```

The available-unit selector `rotate_available_unit_selection` passes ten native
snapshots across no candidates, first and last records, filtered traversals,
trigger advancement and wraparound. The worker executes the shipped no-argument
function, records every short-circuited record predicate and both map calls, and
mutes every WINMM and KOEICDA import. Every snapshot compares the return value,
round-trigger byte, all ordered predicate visits, the title-action mode and the
selected unit index.

The native trace corrected the empty-candidate call site: it supplies mode zero
only, with no fixed second pointer argument. Output SHA-256 is
`f33c9aa7df8fabc44914794e98381c8c2946698c68126c8e8ea88848a4dee4ed`.

```powershell
python tools\run_battle_unit_selection_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\battle_unit_selection_probe.exe `
  --output verification\battle-unit-selection.json
```

The side damage settlement `apply_side_unit_damage_records` passes ten native
snapshots across both side boundaries, empty and gapped ranges, score floors,
health caps and zero-health unsigned wraparound. The worker executes the shipped
fastcall routine and records every predicate, repeated health read, action
identity, score lookup, coordinate copy, map origin, damage card, health cap and
selection refresh while muting all WINMM and KOEICDA imports. Output SHA-256 is
`f3f0d54a3519665d5452c6e96938fb393e53b2f0c8985b6c67dc14997d97c261`.

```powershell
python tools\run_side_unit_damage_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\side_unit_damage_probe.exe `
  --output verification\side-unit-damage.json
```

The item-use commit `commit_item_use` passes 14 native snapshots covering both
display modes, all selector classes, low-record scan matches and misses, the two
high identity fields, optional secondary playback, class-three condition
updates, three- and nine-item caps, class-two overrides, the complete eight-frame
`ITEM.E5` overlay and final action-map refresh. The quiet worker compares the
ordered dependency trace, captured surface, decoded image and final receiver
state. Native execution corrected the unconditional 0x104-byte resource-holder
lifecycle, the four-argument cdecl action-event call, the three-argument title
action, the coordinate read order and the stack-cleanup convention for the
pass-through item-class helper. Output SHA-256 is
`9107e638cc2a17042b5746ac7d6e73272193c69b0ac4b963a18c207de505ad85`.

```powershell
python tools\run_item_use_commit_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\item_use_commit_probe.exe `
  --output verification\item-use-commit.json
```

The action visual preparation `prepare_action_visual_state` passes twelve
native snapshots. The worker executes the shipped fastcall routine while
redirecting attack preparation, record coordinates, camera dimensions and
origin, tile-origin lookup, event presentation, action sequence, image lookup,
MEFF resource loading, related-record append, scene presentation and destruction,
frame retention, record refresh and timing to ordered callbacks. Coverage
includes direct, invalid-source, effect-sequence, short, centered, signed tile,
class-mapped, empty-relation and timing-clamp paths. Every callback order and
the final coordinate, presentation, effect-offset and effect-class state match
the original executable. Output SHA-256 is
`cc2fad4f2a861b7f83d2ffbc4879aed2dda1cd9923c375adc0b9985526295075`.

```powershell
python tools\run_action_visual_preparation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_visual_preparation_probe.exe `
  --output verification\action-visual-preparation.json
```

The class and unit configuration loaders
`load_class_configuration_records` and `load_unit_configuration_records` pass 33
native snapshots covering all twenty class rows and all eighty unit rows,
every selector read position, both sentinel widths, default replacement,
identity skipping, all mode and kind branches, both sides of the trim boundary,
signed class-bias normalization and reserved-byte preservation. The quiet
worker redirects only packed-value selection, trimmed-statistic lookup and fixed
record addressing, then hashes the complete 128-record scratch region in both
implementations. Native execution corrected an important write width: both
loaders zero-extend the 16-bit identity by writing a complete dword at record
offset zero, including clearing bytes `+0x02` and `+0x03`. Output SHA-256 is
`3ff8cfd69046af593d954bf099918be1062634a957718cebfe7e232391d710ad`.

```powershell
python tools\run_configuration_record_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\configuration_record_loading_probe.exe `
  --output verification\configuration-record-loading.json
```

The single-unit and three-unit stream configurators
`configure_single_unit_from_stream` and `configure_unit_group_from_stream` pass
36 native snapshots. Coverage includes every selector sentinel, full-dword
selector four, invalid and `0xFFFF` identities, `0xFFFF` parameter and
condition normalization, editor and normal presentation paths, bands zero
through three, available and unavailable records, both class-average amount
rules,
inclusive clamps, skipped `0xFF` members, transition reward wrapping, ordered
transition and item commits, and configuration-byte writeback. The original
instruction stream corrected two details: the insertion path queries the
early-value predicate a second time, and the constant-address test in the
three-unit function does not invoke an editor predicate. Review of the native
call sites also replaced the initial placeholder defaults with the reconstructed
average-level, fixed-record, title-message and clamped-transition implementations,
corrected the transition render state to `0x004B3D08`, and corrected request
insertion to receiver `0x004B0770`. Output SHA-256 is
`aa476bf9a7896d7cda4a3b9f2e11955c9c92517bd21c939bfc6421ea103b4977`.

```powershell
python tools\run_configuration_stream_loading_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\configuration_stream_loading_probe.exe `
  --output verification\configuration-stream-loading.json
```

The randomized action presentation `initialize_randomized_action_presentation`
passes 24 native snapshots. The worker executes the shipped candidate
presentation routine
while redirecting record configuration and conditions, random selection, action
value, effect and condition scoring, selection weights, visual preparation,
unit ordering, condition-byte access, map refresh, direction and property
updates, record score caps, timing, audio, coordinates, camera origin, cursor
resolution, tile-origin lookup and unit drawing. Coverage includes no
candidates, every random class, multiple candidates, ineligible and
nonmatching records, unsigned score maxima, repeated score reads, all four
condition-object mask branches, action-value negation, score-cap underflow and
the final completion dword. Native execution corrected four production
details: the condition byte uses `& 3`, the effect scorer receives the candidate
index, record coordinates are queried separately for copy, cursor and tile
origin, and the hidden `EDX` candidate value is forwarded to the record score
cap before its explicit limit. Output SHA-256 is
`a4a36b7a1a6038d5e885d08a336ae3cca436fcf78a83ffa15ad66fdc2e24519e`.

```powershell
python tools\run_randomized_action_candidate_presentation_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-native-port\desktop-native\build\recovered-runtime `
  --cxx-probe build-win32\Release\randomized_action_candidate_presentation_probe.exe `
  --output verification\randomized-action-candidate-presentation.json
```

The attack-effect presentation `present_action_attack_effect`
passes 8 native snapshots. The quiet worker executes the shipped routine while
redirecting the 65-dword resource lifecycle, image-container lookup, action
icon selection, timing and muted audio, candidate and source coordinate reads,
camera setup, frame retention, animation refresh, row reversal, tile drawing,
render and surface helpers, title action and resource destruction. Coverage
includes actions 0x42 and 0x43, states 0 through 3, the camera-skip mask,
premature and overlong title-action timing, and all four decoded image blocks.
Native execution corrected the `record_action_icon` ABI to consume its source
stack argument despite not reading it, restored the three-argument title action call,
and established the native state-one reversal order. Output SHA-256 is
`2bdb69d50fbcc9bcf2a20057e71fff610fbafd77c1e4d169617340c1540b7f51`.

```powershell
python tools\run_action_attack_effect_presentation_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_attack_effect_presentation_probe.exe `
  --output verification\action-attack-effect-presentation.json
```

The opposing-side candidate initializer `initialize_opposing_action_candidates`
passes 8 native snapshots. It scans all 115 unit records, retaining configuration
class two records whose side differs from the reference record and whose action
condition succeeds. The worker redirects configuration, side and condition
queries, full-dword action-record lookup, priority scoring, effect and condition
maxima, selection weights, attack-effect presentation and both presentation
preparers. Coverage includes the empty fallback, retained maxima, multiple
candidates, same-side and condition rejection, equal unsigned maxima, wrapping
priority maxima, record 0x72 and five consecutive candidates. Native execution
established that the candidate side is queried before the reference side and
that the empty branch clears byte `+0x2C8`, not the candidate-class lane.
Output SHA-256 is
`1d45afefd6dc603faca081c4523ad6a2ae018963c42147dfee8d5f81258ec3bf`.

```powershell
python tools\run_opposing_action_candidate_values_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\opposing_action_candidate_values_probe.exe `
  --output verification\opposing-action-candidate-values.json
```

The random candidate preview initializer `initialize_random_action_candidate_previews`
passes 8 native snapshots. The quiet worker executes the shipped routing while
redirecting action selection, candidate filtering, random sampling, unit
record values, action records, priority and score helpers, attack-effect
presentation, coordinate and tile-origin conversion, scene presentation and
both presentation preparers. Coverage includes cancellation, an empty pool,
one accepted candidate, unavailable candidates, tail replacement, the
five-acceptance cap, all three unavailable entries, and record 0x72 with
unsigned maxima. Native execution established that an empty pool still performs
all five random-modulo-zero queries, and that unavailable candidates are
removed without consuming one of the five accepted attempts. Output SHA-256 is
`b49335b7fa99796f8ff5ca35ce048526c654c026c8793d9f16901bdc3ff20dd0`.

```powershell
python tools\run_random_action_candidate_previews_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\random_action_candidate_previews_probe.exe `
  --output verification\random-action-candidate-previews.json
```

The action transition dispatcher `dispatch_action_transition` passes 55 native
snapshots. The quiet worker executes the shipped dispatcher while redirecting
state initialization, unit status, action validation, event-scene loading and
termination, cost preview, and every candidate/presentation initializer. The
vectors cover validation rejection, class bytes below 100, byte 100, 0xFE and
0xFF, a default action, every switch range and every distinct target call,
including both parameter values. Native execution corrected the validation ABI:
the function receives the action, source unit and a message-enable flag derived
from unit status byte +0x0E equaling seven; it does not receive a separate target
unit. The fixed action-class byte is read inline from the per-action table.
Output SHA-256 is
`fe81675303f5b7cec94201543f20dace5f08aeb0267ce403dd27a6dc49c8e62c`.

```powershell
python tools\run_action_transition_dispatch_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_transition_dispatch_probe.exe `
  --output verification\action-transition-dispatch.json
```

The post-action unit outcome update `apply_action_unit_outcome_delta` passes 18
native snapshots. The quiet worker executes the shipped class-two update while
redirecting class lookup, terrain lookup, the inclusive 0x12-through-0x16 range
test, both score caps, marker presence and value reads, the active-unit gate,
map centering, the eight-argument action card and all three digit lanes.
Coverage includes class rejection, out-of-range actions, weighted range scores,
carried marker divisors, attack and movement clamps, inactive marker rejection,
independent primary and secondary extras, zero floors, combined deltas and the
maximum unsigned range score. Native execution confirms the first terrain code
is read before the range predicate, which performs its own terrain lookup, and
that card drawing is skipped only when all five contribution values are zero.
Output SHA-256 is
`2e037a4fccae2587e67b7a8ea5ff65c33831f4341671574f7522bfa1ea7efe4f`.

```powershell
python tools\run_action_unit_outcome_delta_differential.py `
  --exe C:\Users\40902\Desktop\sanguozhi\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\sanguozhi `
  --cxx-probe build-win32\Release\action_unit_outcome_delta_probe.exe `
  --output verification\action-unit-outcome-delta.json
```

The adjacent-unit special effect `animate_action_adjacent_unit_effect` passes
18 native snapshots. It scans every direction, rejects invalid coordinates,
empty occupancy and mismatched action, group or configuration state, and
applies the five-frame `UNIT_SPC.E5` effect to each matching neighbor before
the complete holder teardown. Coverage includes all eight directions, multiple
matches, icon mapping and all four image-block phases. Native execution
corrected the first copied image offset to `0x6900` and showed that the final
reverse source is re-read from `0x7B00` rather than reused. Output SHA-256 is
`d29e62a43584a9840004dbff9c3f701c51daa015914f6a1c7fdde7b5579ca372`.

```powershell
python tools\run_action_adjacent_unit_effect_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_adjacent_unit_effect_probe.exe `
  --output verification\action-adjacent-unit-effect.json
```

The action-dialog class-list initializer
`initialize_action_dialog_class_list` passes five native snapshots. The quiet
worker samples while the process is still suspended before its startup entry,
then redirects layout assignment, column-width queries, text formatting, list
messages, ImageList creation, module-path construction, module loading, bitmap
surfaces, image insertion, error display, item notification, item insertion and
relayout. Coverage includes first-use creation, creation failure, reuse of an
existing list, a wrapping user count and signed/wrapping column widths. Native
execution confirmed the fourteen fixed class columns and their GBK labels, the
single surface-holder initialization followed by twenty-eight
load-refresh-add-destroy cycles for `MapAtr.dll` resources 100 through 127, the
null-mask ImageList additions, the shared reference count and the twenty-eight
ordered action rows. Output SHA-256 is
`addd52c6db24e39121e9bd6ad2b9acc9a35790bca09538dd0a865e421233416a`.

```powershell
python tools\run_action_dialog_class_list_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_class_list_probe.exe `
  --output verification\action-dialog-class-list.json
```

The action-dialog class-row renderer `render_action_dialog_class_row` passes
five native snapshots. The worker remains suspended at process entry while it
isolates the identity lookup, row preparation, style and width messages,
identity icon, four conditional markers, name formatting, column text, text
colour, DPI font selection, drawing and per-column cleanup. Coverage includes a
single row, all markers across multiple columns, signed coordinate wrapping,
selective markers and the colour-restoration bypass. Native execution corrected
the marker order: the assembly obtains each marker image index before querying
the shared marker ImageList, then draws it. Output SHA-256 is
`9298c67f2754ab9d6f38ef782a8567b657621027b9a3fc33651fd1980f64ef0b`.

```powershell
python tools\run_action_dialog_class_row_render_differential.py `
  --exe C:\Users\40902\Desktop\caocaozhuan-remake\Ekd5.exe `
  --working-directory C:\Users\40902\Desktop\caocaozhuan-remake `
  --cxx-probe build-win32\Release\action_dialog_class_row_render_probe.exe `
  --output verification\action-dialog-class-row-render.json
```
