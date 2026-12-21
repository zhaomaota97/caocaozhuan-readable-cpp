#pragma once

#include <cstdint>

namespace caocao::native {

using ActionConditionClassEntry = std::uint8_t (__cdecl*)(
    const void* class_record) noexcept;
using ActionConditionTripleEntry = std::uint8_t (__cdecl*)(
    const void* action_record) noexcept;
using ActionConditionClassifierEntry = std::uint32_t (__cdecl*)(
    std::uint32_t entry_index) noexcept;
using ActionConditionRecordByteEntry = std::uint8_t (__cdecl*)(
    const void* record) noexcept;
using ActionConditionIdentityEntry = std::uint32_t (__cdecl*)(
    const void* record) noexcept;
using ActionConditionScoreEntry = std::uint8_t (__fastcall*)(
    const void* action_record, void* owner) noexcept;

struct ActionConditionWeightDependencies {
  ActionConditionClassEntry class_byte_425ab0;
  ActionConditionTripleEntry action_byte_4065f0;
  ActionConditionClassifierEntry condition_class_40681a;
  ActionConditionRecordByteEntry record_byte_4065d0;
  ActionConditionIdentityEntry action_identity_45f670;
  ActionConditionScoreEntry action_score_4072bd;
};

ActionConditionWeightDependencies&
action_condition_weight_dependencies() noexcept;
void reset_action_condition_weight_dependencies() noexcept;

// Native function 0x0042128B. Gate on object dword 0x4A8, classify the action
// byte at the pointer stored in object+4, and require condition class two. For
// class bytes zero and one, compare the acting and selected-unit byte 0x2C
// values: equality yields weight three, acting greater yields two, and a lower
// acting value remains three. Class byte two directly yields three. The native
// score low byte is then multiplied by the weight and divided by ten.
std::uint32_t __fastcall action_condition_weight_42128b(
    const std::uint8_t* object, void* unused_edx) noexcept;

}  // namespace caocao::native
