#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelInitFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionPanelInitCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelInitCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using ActionPanelInitSpecialEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelInitFillEntry = void(__cdecl*)(
    std::uint8_t* output, std::uint32_t count, std::uint8_t value) noexcept;
using ActionPanelInitExpandEntry = std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;
using ActionPanelInitPredicateEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionPanelInitStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;

struct ActionPanelInitializeDependencies {
  ActionPanelInitFieldEntry unit_class_45f670;
  ActionPanelInitCoordinateEntry coordinates_403360;
  ActionPanelInitCopyEntry copy_coordinates_4065a0;
  ActionPanelInitSpecialEntry special_class_407818;
  ActionPanelInitFillEntry fill_47fd13;
  ActionPanelInitExpandEntry expand_candidates_43652e;
  ActionPanelInitPredicateEntry state_zero_43ff54;
  ActionPanelInitPredicateEntry class_below_23_406710;
  ActionPanelInitStoreEntry store_44f960;
};

ActionPanelInitializeDependencies&
action_panel_initialize_dependencies() noexcept;
void reset_action_panel_initialize_dependencies() noexcept;

// Native function 0x004061FC. Initialize the action-panel receiver from the
// acting unit and target byte, copy the target coordinates, derive the class
// and action record, fill the four 0x74-byte candidate arrays, seed the list
// head with the target, expand the target's candidate list, initialize the
// panel state, and notify the fixed action state when the acting unit's byte
// +4 is below 0x23.
void __fastcall initialize_action_panel_4061fc(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept;

}  // namespace caocao::native
