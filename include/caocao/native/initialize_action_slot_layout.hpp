#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSlotSelectionEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t) noexcept;
using ActionSlotValidationEntry = std::uint32_t (__cdecl*)(
    std::uint8_t, std::uint8_t, std::uint8_t, std::uint32_t) noexcept;
using ActionSlotMethodEntry = void (__fastcall*)(void*, void*) noexcept;
using ActionSlotRefreshEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using ActionSlotVisualEntry = std::uint32_t (__fastcall*)(
    void*, void*, const void*, std::uint32_t, std::uint8_t) noexcept;
using ActionSlotByteQueryEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint8_t) noexcept;
using ActionSlotQueryEntry = std::uint32_t (__fastcall*)(void*, void*) noexcept;

struct ActionSlotLayoutDependencies {
  ActionSlotSelectionEntry select_action;
  ActionSlotValidationEntry validate_action;
  ActionSlotRefreshEntry refresh_action_candidates;
  ActionSlotVisualEntry initialize_candidate_visual;
  ActionSlotByteQueryEntry compute_delay_score;
  ActionSlotQueryEntry compute_selection_score;
  ActionSlotByteQueryEntry compute_candidate_score;
  ActionSlotMethodEntry prepare_visual_state;
  ActionSlotMethodEntry prepare_sequence_state;
};

ActionSlotLayoutDependencies& action_slot_layout_dependencies() noexcept;
void reset_action_slot_layout_dependencies() noexcept;

// Select and validate the active action, then initialize every candidate slot.
// Candidate scoring follows the native query and maximum-update order before
// the visual and sequence state are committed.
void __fastcall initialize_action_slot_layout(void* object, void*) noexcept;

}  // namespace caocao::native
