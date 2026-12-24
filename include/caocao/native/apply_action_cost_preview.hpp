#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCostPreviewEntryByteEntry = std::uint8_t(__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionCostPreviewMarkerEntry = std::uint32_t(__fastcall*)(
    const void* unit, void* unused_edx, std::uint32_t marker) noexcept;
using ActionCostPreviewDivisorEntry = std::uint8_t(__fastcall*)(
    const void* unit, void* unused_edx, std::uint32_t marker) noexcept;
using ActionCostPreviewFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionCostPreviewCardEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t secondary,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept;
using ActionCostPreviewApplyCapEntry = void(__fastcall*)(
    std::uint32_t* unit, void* unused_edx, std::uint32_t limit) noexcept;
using ActionCostPreviewDigitEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value,
    std::int32_t refresh) noexcept;
using ActionCostPreviewSecondaryEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mode,
    std::int32_t value) noexcept;
using ActionCostPreviewAlignEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t unit,
    std::uint32_t mode) noexcept;
using ActionCostPreviewToggleEntry = void(__cdecl*)(
    std::uint32_t action) noexcept;

struct ActionCostPreviewDependencies {
  ActionCostPreviewEntryByteEntry entry_byte;
  ActionCostPreviewMarkerEntry has_marker;
  ActionCostPreviewDivisorEntry marker_divisor;
  ActionCostPreviewFieldEntry action_score_500;
  ActionCostPreviewFieldEntry action_score_250;
  ActionCostPreviewFieldEntry unit_attack;
  ActionCostPreviewFieldEntry unit_movement;
  ActionCostPreviewCardEntry draw_card;
  ActionCostPreviewApplyCapEntry apply_attack_cap;
  ActionCostPreviewApplyCapEntry apply_movement_cap;
  ActionCostPreviewDigitEntry set_action_digit;
  ActionCostPreviewSecondaryEntry set_action_secondary_digit;
  ActionCostPreviewFieldEntry unit_action;
  ActionCostPreviewToggleEntry toggle_action_selection;
  ActionCostPreviewAlignEntry align_camera;
};

ActionCostPreviewDependencies& action_cost_preview_dependencies() noexcept;
void reset_action_cost_preview_dependencies() noexcept;

// Resolve the selected action speed from the 0x46-byte class row and the
// selected action record's marker 0x31 divisor, then derive the native attack
// deltas. Classes 0x14 and 0x16 use their distinct repeated-read clamp paths;
// every other class keeps the unsigned movement remainder. Update the camera,
// eight-argument unit card, class-five/class-six score caps, primary and
// secondary digits, and finally toggle the selected unit action.
void __fastcall apply_action_cost_preview(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
