#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogPredicateLookupEntry = const std::uint8_t* (__fastcall*)(
    void* object, void*, std::int32_t action_index) noexcept;
using ActionDialogPredicateStateEntry = std::uint8_t (*)(
    const void* object) noexcept;

struct ActionDialogPredicateDependencies {
  ActionDialogPredicateLookupEntry lookup_record;
  ActionDialogPredicateStateEntry nested_state_is_not_three;
};

ActionDialogPredicateDependencies&
action_dialog_predicate_dependencies() noexcept;
void reset_action_dialog_predicate_dependencies() noexcept;

// Native function 0x004653A9. Compare two signed 32-bit values directly in
// mode zero, or compare the zero-extended byte fields at offsets 0x0F and
// 0x0E of two 0x46-byte action-state records in modes one and two.
std::int32_t __fastcall compare_action_state_values_4653a9(
    void* object, void*, std::int32_t left, std::int32_t right,
    std::int32_t mode) noexcept;

// Native function 0x00467146. A nonnegative action is selectable unless its
// lookup record has a zero dword at +0x04 while the condition record selected
// by its first byte is in native band three.
std::uint32_t __fastcall action_record_is_selectable_467146(
    void* object, void*, std::int32_t action_index) noexcept;

}  // namespace caocao::native
