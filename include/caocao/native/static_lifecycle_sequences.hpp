#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using StaticLifecycleStepEntry = void(__cdecl*)(std::uintptr_t);
using StaticLifecycleSequenceInvoker = void(__cdecl*)() noexcept;

struct StaticLifecycleSequence {
  const char* native_address;
  std::uintptr_t initialize_address;
  std::uintptr_t register_address;
  StaticLifecycleSequenceInvoker invoke;
};

StaticLifecycleStepEntry& static_lifecycle_step_entry() noexcept;
void reset_static_lifecycle_step_entry() noexcept;

const std::array<StaticLifecycleSequence, 13>&
static_lifecycle_sequences() noexcept;

void __cdecl initialize_and_register_40b583() noexcept;
void __cdecl initialize_and_register_419570() noexcept;
void __cdecl initialize_and_register_41ef40() noexcept;
void __cdecl initialize_and_register_41ef7f() noexcept;
void __cdecl initialize_and_register_425b70() noexcept;
void __cdecl initialize_and_register_42b070() noexcept;
void __cdecl initialize_and_register_42b2b9() noexcept;
void __cdecl initialize_and_register_42b3f2() noexcept;
void __cdecl initialize_and_register_42b431() noexcept;
void __cdecl initialize_and_register_42b470() noexcept;
void __cdecl initialize_and_register_45f88f() noexcept;
void __cdecl initialize_and_register_474350() noexcept;
void __cdecl initialize_and_register_47438f() noexcept;

}  // namespace caocao::native
