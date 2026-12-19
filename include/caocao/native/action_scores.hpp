#pragma once

#include <cstdint>

namespace caocao::native {

using ActionScoreUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionScoreUnitIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionScoreUnitMaskEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionScoreUnitStatEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionScoreValidationEntry = std::uint32_t(__cdecl*)(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept;
using ActionScoreActionStateEntry = std::uint8_t(__cdecl*)(
    std::uint8_t action) noexcept;
using ActionScoreRecordMarkerEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint8_t marker) noexcept;
using ActionScoreRecordValueEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint8_t marker) noexcept;
using ActionScoreActionClassEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionScoreGlobalWordEntry = std::uint16_t(__cdecl*)() noexcept;

struct ActionScoreDependencies {
  ActionScoreUnitByteEntry unit_is_friendly;
  ActionScoreUnitIndexEntry unit_action_index;
  ActionScoreUnitMaskEntry unit_mask;
  ActionScoreUnitStatEntry unit_stat_2;
  ActionScoreUnitStatEntry unit_stat_4;
  ActionScoreValidationEntry validate_target;
  ActionScoreActionStateEntry action_state;
  ActionScoreRecordMarkerEntry record_has_marker;
  ActionScoreRecordValueEntry record_marker_value;
  ActionScoreActionClassEntry action_class;
  ActionScoreUnitByteEntry special_unit_flag;
  ActionScoreGlobalWordEntry global_word;
};

ActionScoreDependencies& action_score_dependencies() noexcept;
void reset_action_score_dependencies() noexcept;

// Native function 0x0043B73F. Compute the action priority from unit stats,
// action validation, record markers and the exact native action-class switch.
std::uint32_t __fastcall action_score_43b73f(
    const void* acting_record, void* unused_edx, std::int32_t swapped,
    const void* enemy_record, std::uint8_t action) noexcept;

}  // namespace caocao::native
