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

const std::array<StaticLifecycleSequence, 23>&
static_lifecycle_sequences() noexcept;

void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_1() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_2() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_3() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_4() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_5() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_6() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_7() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_8() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_9() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_10() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_11() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_12() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_13() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_14() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_15() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_16() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_17() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_18() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_19() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_20() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_21() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_22() noexcept;
void __cdecl initialize_and_register_caocao_implement_lifecycle_sequence_slot_23() noexcept;

}  // namespace caocao::native
