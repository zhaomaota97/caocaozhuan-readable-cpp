#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionUnitWordEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionTargetRecordEntry = std::uintptr_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionTargetCodeEntry = std::uint8_t(__cdecl*)(
    const void* record) noexcept;
using ActionGroupEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using ActionTargetRangeEntry = std::uint32_t(__cdecl*)(
    std::uint8_t action, std::uint32_t unit) noexcept;
using ActionMaskedByteEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using ActionSingleByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionStatusEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionMessageEntry = std::uint32_t(__cdecl*)(
    std::int32_t level, const char* format) noexcept;

struct ActionValidationDependencies {
  ActionUnitByteEntry unit_state;
  ActionUnitWordEntry unit_action_index;
  ActionTargetRecordEntry target_small_record;
  ActionTargetCodeEntry target_action_code;
  ActionGroupEntry first_action_group;
  ActionGroupEntry editable_key_group;
  ActionGroupEntry second_action_group;
  ActionGroupEntry selection_key_group;
  ActionMessageEntry message;
  ActionTargetRangeEntry target_range;
  ActionUnitWordEntry unit_field_action_validation_dependencies_slot_1;
  ActionUnitWordEntry unit_field_action_validation_dependencies_slot_2;
  ActionUnitWordEntry projected_field_5;
  ActionUnitWordEntry projected_field_6;
  ActionMaskedByteEntry target_record_mask;
  ActionMaskedByteEntry target_mask_is_set;
  ActionSingleByteEntry target_byte_1e;
  ActionStatusEntry target_byte_05_is_zero;
};

ActionValidationDependencies& action_validation_dependencies() noexcept;
void reset_action_validation_dependencies() noexcept;

std::uint32_t __cdecl validate_action_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept;

}  // namespace caocao::native
