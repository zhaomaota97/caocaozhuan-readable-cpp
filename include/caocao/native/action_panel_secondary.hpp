#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelSecondaryEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionPanelSecondaryMarkerEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ActionPanelSecondaryBitsEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionPanelSecondaryByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelSecondaryRandomEntry = std::uint8_t(__cdecl*)(
    std::uint32_t threshold) noexcept;
using ActionPanelSecondaryDrawEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t mode, std::uint32_t attack,
    std::uint32_t movement, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t score, std::uint32_t special_zero) noexcept;
using ActionPanelSecondaryFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelSecondaryLimitEntry = void(__fastcall*)(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept;
using ActionPanelSecondaryClassEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelSecondaryDigitEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mode,
    std::int32_t value) noexcept;
using ActionPanelSecondaryZeroEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelSecondaryBindingEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t value) noexcept;
using ActionPanelSecondarySoundEntry = std::uint32_t(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit, std::int32_t zero, std::int32_t restart) noexcept;

struct ActionPanelSecondaryDependencies {
  ActionPanelSecondaryMarkerEntry record_has_marker_407a09;
  ActionPanelSecondaryBitsEntry set_bits_4066c0;
  ActionPanelSecondaryByteEntry record_byte_2b_406610;
  ActionPanelSecondaryRandomEntry random_less_than_47fb32;
  ActionPanelSecondaryDrawEntry draw_450984;
  ActionPanelSecondaryFieldEntry attack_value_472c90;
  ActionPanelSecondaryLimitEntry apply_attack_limit_43f6cd;
  ActionPanelSecondaryFieldEntry movement_value_472840;
  ActionPanelSecondaryLimitEntry apply_movement_limit_43f70e;
  ActionPanelSecondaryClassEntry class_id_45f670;
  ActionPanelSecondaryDigitEntry set_secondary_digit_4082d6;
  ActionPanelSecondaryZeroEntry record_byte_5_is_zero_43ff54;
  ActionPanelSecondaryBindingEntry configuration_binding_40db3e;
  ActionPanelSecondarySoundEntry dispatch_sound_41dc43;
  ActionPanelSecondaryBitsEntry clear_bits_406690;
};

ActionPanelSecondaryDependencies&
action_panel_secondary_dependencies() noexcept;
void reset_action_panel_secondary_dependencies() noexcept;

// Native function 0x00405889. Walk the receiver's candidate-unit byte list,
// apply the six marker/state action masks, render every row, cap its attack and
// movement values against the selected unit record, populate the matching
// action-record value lane, optionally dispatch sound 0x57 for eligible target
// rows, then clear mask 0x20 before advancing.
void __fastcall update_action_panel_secondary_405889(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
