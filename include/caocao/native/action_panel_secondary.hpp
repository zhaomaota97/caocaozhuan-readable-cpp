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
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t score, std::int32_t delayed) noexcept;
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
  ActionPanelSecondaryMarkerEntry record_has_marker;
  ActionPanelSecondaryBitsEntry set_bits_update_action_panel_secondary;
  ActionPanelSecondaryByteEntry record_byte_2b;
  ActionPanelSecondaryRandomEntry random_less_than;
  ActionPanelSecondaryDrawEntry draw_action_panel_secondary_dependencies;
  ActionPanelSecondaryFieldEntry attack_value;
  ActionPanelSecondaryLimitEntry apply_attack_limit;
  ActionPanelSecondaryFieldEntry movement_value;
  ActionPanelSecondaryLimitEntry apply_movement_limit;
  ActionPanelSecondaryClassEntry class_id;
  ActionPanelSecondaryDigitEntry set_secondary_digit;
  ActionPanelSecondaryZeroEntry record_byte_5_is_zero;
  ActionPanelSecondaryBindingEntry configuration_binding;
  ActionPanelSecondarySoundEntry dispatch_sound;
  ActionPanelSecondaryBitsEntry clear_bits;
};

ActionPanelSecondaryDependencies&
action_panel_secondary_dependencies() noexcept;
void reset_action_panel_secondary_dependencies() noexcept;

// Native function 0x00405889. Walk the receiver's candidate-unit byte list,
// apply the six marker/state action masks, render every row, cap its attack and
// movement values against the selected unit record, populate the matching
// action-record value lane, optionally dispatch sound 0x57 for eligible target
// rows, then clear mask 0x20 before advancing.
void __fastcall update_action_panel_secondary(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
