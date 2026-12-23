# Translation policy

## Non-negotiable rules

- The shipped binary is the behavioural authority.
- Recovered assembly is the primary representation of the binary.
- Ghidra pseudocode may explain assembly but cannot overrule it.
- Readable C++ must preserve integer width, signedness, rounding, call order,
  mutation order and observable side effects.
- Visual similarity is not verification.

## Readable naming

- Public C++ functions, types, fields and parameters describe game behaviour.
- Addresses identify recovered functions only in the private evidence ledger
  `reference/manifests/translation-ledger.tsv`, native trace harnesses and
  verification evidence. The public `translations/implementations.tsv` is generated from
  readable implementation names and has no address column.
- The public function ledger contains only the readable C++ behaviour name,
  observed behaviour and verification state. It has no native-address column;
  exact address provenance remains in the private evidence manifests.
- An address is never part of a public C++ identifier. For example,
  `refresh_action_record_condition_values` is correct;
  `refresh_action_record_values_46871c` is not.
- The prohibition also covers an address glued directly to a descriptive
  prefix, such as `kHoverState48eba4`; rename it to `kHoverState`. Six
  hexadecimal characters with at least one decimal digit at the end of an
  identifier are treated as native-address debt.
- Historical address-suffixed identifiers are implementation debt. They are
  renamed whenever a touched subsystem is repaired, and no new instance may be
  introduced.
- Source comments describe behaviour. They do not label declarations with
  `Native function 0x...`; the exact address remains in the translation ledger
  and native differential harness.
- Source comments also do not identify a recovered function by its absolute
  address. Refer to the readable C++ behaviour name instead; the ledger maps
  that name back to the native address for verification.
- When a name is ambiguous, derive it from the verified inputs, state changes and
  output. Do not invent a name from a superficial Ghidra label.

## Translation states

- `untranslated`: no readable implementation exists.
- `cxx-draft`: readable C++ exists but has not passed native differential tests.
- `translated-pending-native-differential`: the recovered call graph and
  platform effects are implemented, but that exact function still needs its
  native differential proof.
- `differential-verified`: C++ matches the native oracle for recorded inputs,
  outputs, memory effects and platform commands.
- `blocked`: a binary, resource or runtime oracle is missing.

## Platform boundary

Game logic uses platform interfaces rather than Win32 handles. The Win32 host
translates those interfaces into native operations.

The boundary must not erase native semantics. APIs such as `MulDiv`,
`GetSystemMetrics`, message ordering, GDI state and cursor ownership require
adapters whose contracts match Windows where observable.
