#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelRenderEntry = void(__fastcall*)(void* receiver,
                                                void* unused_edx) noexcept;
using ActionPanelRenderSelectionEntry = void(__cdecl*)(
    std::uint8_t unit, std::uint8_t mode) noexcept;
using ActionPanelRenderRecordStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelRenderSpecialEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t index) noexcept;
using ActionPanelRenderStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using ActionPanelRenderCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelRenderFollowEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept;
using ActionPanelRenderRandomEntry = std::uint8_t(__cdecl*)(
    std::uint32_t threshold) noexcept;
using ActionPanelRenderFormatEntry = void(__cdecl*)(
    std::uint8_t* output, std::uint32_t unit) noexcept;
using ActionPanelRenderRefreshEntry = void(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelRenderRestoreEntry = void(__cdecl*)(
    const std::uint8_t* text, std::uint32_t unit) noexcept;

struct ActionPanelRenderDependencies {
  ActionPanelRenderEntry attack_preview;
  ActionPanelRenderRecordStateEntry record_state_action_panel_render_dependencies;
  ActionPanelRenderSelectionEntry select_unit_render_action_panel;
  ActionPanelRenderSpecialEntry special_preview;
  ActionPanelRenderStoreEntry store_record_byte;
  ActionPanelRenderCoordinateEntry coordinates_render_campaign_transition_second_page;
  ActionPanelRenderFollowEntry follow_unit;
  ActionPanelRenderRandomEntry random;
  ActionPanelRenderFormatEntry format_text_action_panel_render_dependencies;
  ActionPanelRenderRefreshEntry refresh_map_action_panel_render_dependencies;
  ActionPanelRenderRestoreEntry restore_unit;
  ActionPanelRenderEntry finish_action_panel_render_dependencies;
};

ActionPanelRenderDependencies& action_panel_render_dependencies() noexcept;
void reset_action_panel_render_dependencies() noexcept;

// Native function 0x00405744. Refresh the attack and special previews, copy
// the selected unit state into its record, follow the target coordinates, then
// conditionally format and display a restoration message before closing the
// action panel render.
void __fastcall render_action_panel_default_render_slot_2(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
