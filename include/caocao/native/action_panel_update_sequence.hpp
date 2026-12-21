#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelUpdateConfigureEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x, std::uint8_t y) noexcept;
using ActionPanelUpdateCursorEntry = void(__fastcall*)(
    void* map, void* unused_edx, const std::uint8_t* coordinate) noexcept;
using ActionPanelUpdateMaskEntry = std::uint32_t(__fastcall*)(
    const void* receiver, void* unused_edx, std::uint32_t mask) noexcept;
using ActionPanelUpdateReceiverEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionPanelUpdateStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using ActionPanelUpdateVariantEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* action_record, void* unused_edx) noexcept;
using ActionPanelUpdateDisplayEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint16_t coordinate,
    std::uint8_t value, std::uint32_t selection) noexcept;
using ActionPanelUpdateMapEntry = void(__fastcall*)(
    void* map, void* unused_edx) noexcept;
using ActionPanelUpdateAlignEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t unit_index,
    std::uint32_t selection) noexcept;
using ActionPanelUpdateUnitEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t unit_index) noexcept;
using ActionPanelUpdateRenderEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;
using ActionPanelUpdateIncrementEntry = void(__fastcall*)(
    std::uint8_t* record, void* unused_edx) noexcept;
using ActionPanelUpdateCursorCodeEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionPanelUpdateDelayEntry = void(__cdecl*)(
    std::int32_t iterations) noexcept;
using ActionPanelUpdateItemEntry = std::uint8_t(__fastcall*)(
    const void* item_record, void* unused_edx) noexcept;
using ActionPanelUpdateModeEntry = std::uint8_t(__cdecl*)(
    std::uint32_t selected_index) noexcept;

struct ActionPanelUpdateDependencies {
  ActionPanelUpdateConfigureEntry configure_map_45503f;
  ActionPanelUpdateCursorEntry update_cursor_4544d3;
  ActionPanelUpdateMaskEntry mask_425af0;
  ActionPanelUpdateReceiverEntry reset_panel_44049e;
  ActionPanelUpdateStoreEntry store_4350f0;
  ActionPanelUpdateVariantEntry variant_43f8be;
  ActionPanelUpdateDisplayEntry display_action_4539dc;
  ActionPanelUpdateMapEntry refresh_state_453e32;
  ActionPanelUpdateAlignEntry align_map_454f10;
  ActionPanelUpdateUnitEntry select_unit_453a40;
  ActionPanelUpdateRenderEntry render_4404bd;
  ActionPanelUpdateIncrementEntry increment_406730;
  ActionPanelUpdateMapEntry refresh_region_453b13;
  ActionPanelUpdateCursorCodeEntry cursor_code_42c56b;
  ActionPanelUpdateDelayEntry delay_42c646;
  ActionPanelUpdateMapEntry close_45461c;
  ActionPanelUpdateItemEntry item_value_418c90;
  ActionPanelUpdateModeEntry selected_mode_44171e;
};

ActionPanelUpdateDependencies& action_panel_update_dependencies() noexcept;
void reset_action_panel_update_dependencies() noexcept;

// Native function 0x00441488. Configure and animate the selected action-panel
// map preview for two update ticks, preserving the distinct mode-zero,
// mode-one and mode-two display/render branches and the early cursor break,
// then erase the preview and restore the resident map.
void __fastcall update_action_panel_441488(
    void* receiver, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;

}  // namespace caocao::native
