#pragma once

#include <cstdint>

namespace caocao::native {

using FieldActionTransitionEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint8_t, std::uint8_t) noexcept;
using FieldActionBitsEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using FieldActionRefreshEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;

struct FieldActionState {
  std::uint8_t reserved[4];
  std::uint8_t source_mode;
};

struct FieldActionDependencies {
  FieldActionTransitionEntry begin_transition;
  FieldActionBitsEntry set_object_bits;
  FieldActionRefreshEntry refresh_global_events;
};

FieldActionDependencies& field_action_dependencies() noexcept;
void reset_field_action_dependencies() noexcept;

// The native entry is a this-call: the state pointer arrives in ECX and the
// selected action is the sole stack argument, which the callee removes.
void __fastcall start_field_action(
    FieldActionState* state, void* unused_edx,
    std::uint8_t action) noexcept;

}  // namespace caocao::native
