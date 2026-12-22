#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordStatClassEntry = std::uint32_t(__cdecl*)(
    std::uint32_t entry_index) noexcept;
using ActionRecordStatBoolEntry = std::uint32_t(__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionRecordStatByteEntry = std::uint8_t(__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionRecordStatScaledEntry = std::uint8_t(__fastcall*)(
    const void* entry, void* unused_edx, std::uint32_t unit) noexcept;

struct ActionRecordStatValueDependencies {
  ActionRecordStatClassEntry condition_class;
  ActionRecordStatBoolEntry band_below_two;
  ActionRecordStatByteEntry value_15;
  ActionRecordStatScaledEntry scaled_value;
  ActionRecordStatBoolEntry early_state_flag;
  ActionRecordStatClassEntry branch_class;
  ActionRecordStatByteEntry value_16;
};

ActionRecordStatValueDependencies&
action_record_stat_value_dependencies() noexcept;
void reset_action_record_stat_value_dependencies() noexcept;

// Native function 0x00461E1B. Calculate one class-specific condition value for
// an action record. The class and branch checks compare only their low bytes;
// all returned and accumulated values remain 32-bit.
std::uint32_t __cdecl action_record_stat_value(
    std::int32_t action, std::uint8_t unit,
    std::uint32_t class_code) noexcept;

}  // namespace caocao::native
