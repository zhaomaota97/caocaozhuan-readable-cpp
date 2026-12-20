#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct ActionTerrainRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using ActionTerrainGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionTerrainSetDlgItemTextEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, const char* text) noexcept;
using ActionTerrainSetDlgItemIntEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionTerrainRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx, std::int32_t index) noexcept;
using ActionTerrainDescriptionEntry = void (__cdecl*)(
    char* output, std::uint32_t class_index) noexcept;
using ActionTerrainFirstByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionTerrainHitShapeEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionTerrainIdentityEntry = std::uint16_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionTerrainActionIconEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionTerrainFindUnitEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* record, void* unused_edx) noexcept;
using ActionTerrainModeEntry = bool (__cdecl*)() noexcept;
using ActionTerrainUnitStateEntry = std::uint8_t (__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using ActionTerrainResourceResetEntry = void* (__fastcall*)(
    void* resource) noexcept;
using ActionTerrainResourceOpenEntry = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ActionTerrainResourceDecodeEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using ActionTerrainResourceCloseEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* resource) noexcept;
using ActionTerrainMovementOverlayEntry = void* (__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionTerrainContainerEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionTerrainSurfaceSelectEntry = void (__cdecl*)(
    std::int32_t surface_index) noexcept;
using ActionTerrainSurfaceModeEntry = void (__cdecl*)(
    std::uint32_t mode) noexcept;
using ActionTerrainSurfaceConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using ActionTerrainDrawEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using ActionTerrainGlobalValueEntry = std::uint32_t (__cdecl*)(
    std::uint32_t native_address) noexcept;
using ActionTerrainWindowEntry = void* (__cdecl*)() noexcept;
using ActionTerrainSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using ActionTerrainSetWindowPosEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using ActionTerrainMoveWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;
using ActionTerrainShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionTerrainClientRectEntry = std::int32_t (__cdecl*)(
    void* window, ActionTerrainRectangle* rectangle) noexcept;

struct ActionTerrainPanelDependencies {
  ActionTerrainGetDlgItemEntry get_dlg_item;
  ActionTerrainSetDlgItemTextEntry set_dlg_item_text;
  ActionTerrainSetDlgItemIntEntry set_dlg_item_int;
  ActionTerrainRecordByteEntry record_byte_02;
  ActionTerrainRecordByteEntry record_byte_09;
  ActionTerrainDescriptionEntry format_description;
  ActionTerrainFirstByteEntry first_byte;
  ActionTerrainHitShapeEntry hit_shape;
  ActionTerrainIdentityEntry identify_unit;
  ActionTerrainActionIconEntry action_icon;
  ActionTerrainFindUnitEntry find_unit;
  ActionTerrainModeEntry mode_is_three;
  ActionTerrainUnitStateEntry unit_state;
  ActionTerrainResourceResetEntry reset_resource;
  ActionTerrainResourceOpenEntry open_resource;
  ActionTerrainResourceDecodeEntry decode_resource;
  ActionTerrainResourceCloseEntry close_resource;
  ActionTerrainResourceCloseEntry destroy_resource;
  ActionTerrainMovementOverlayEntry movement_overlay;
  ActionTerrainContainerEntry container;
  ActionTerrainSurfaceSelectEntry select_surface;
  ActionTerrainSurfaceModeEntry set_surface_mode;
  ActionTerrainSurfaceConfigureEntry configure_surface;
  ActionTerrainDrawEntry draw_bitmap;
  ActionTerrainGlobalValueEntry global_value;
  ActionTerrainWindowEntry unit_icon_window;
  ActionTerrainWindowEntry hit_area_window;
  ActionTerrainSetParentEntry set_parent;
  ActionTerrainSetWindowPosEntry set_window_pos;
  ActionTerrainMoveWindowEntry move_window;
  ActionTerrainShowWindowEntry show_window;
  ActionTerrainClientRectEntry client_rect_in_parent;
};

ActionTerrainPanelDependencies& action_terrain_panel_dependencies() noexcept;
void reset_action_terrain_panel_dependencies() noexcept;

// Native function 0x00477B62. Gate on control 0x5A6, then refresh the class
// identity, equipment compatibility and five ranged ratings, movement value,
// class description and unit-action bitmap. The bitmap selector preserves the
// native mode-three state branch, decodes UNIT_MOV.E5 or uses the tinted unit
// overlay, paints and centers both the action icon and HITAREA.E5 image, and
// completes through surface zero.
void __fastcall refresh_action_terrain_panel_477b62(
    void* action_record, void* unused_edx, void* dialog) noexcept;

}  // namespace caocao::native
