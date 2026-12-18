# Translation policy

## Non-negotiable rules

- The shipped binary is the behavioural authority.
- Recovered assembly is the primary representation of the binary.
- Ghidra pseudocode may explain assembly but cannot overrule it.
- Readable C++ must preserve integer width, signedness, rounding, call order,
  mutation order and observable side effects.
- Visual similarity is not verification.

## Translation states

- `untranslated`: no readable implementation exists.
- `cxx-draft`: readable C++ exists but has not passed native differential tests.
- `differential-verified`: C++ matches the native oracle for recorded inputs,
  outputs, memory effects and platform commands.
- `blocked`: a binary, resource or runtime oracle is missing.

## Platform boundary

Game logic uses platform interfaces rather than Win32 handles. The Win32 host
translates those interfaces into native operations.

The boundary must not erase native semantics. APIs such as `MulDiv`,
`GetSystemMetrics`, message ordering, GDI state and cursor ownership require
adapters whose contracts match Windows where observable.
