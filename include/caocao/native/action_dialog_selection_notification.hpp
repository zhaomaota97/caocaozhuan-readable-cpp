#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogSelectionGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogSelectionMessageEntry = std::int32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept;
using ActionDialogSelectionEnableEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t enabled) noexcept;
using ActionDialogSelectionSetEnabledEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t enabled) noexcept;
using ActionDialogSelectionFocusEntry = void*(__stdcall*)() noexcept;
using ActionDialogSelectionSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound) noexcept;
using ActionDialogSelectionOverviewEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogSelectionContainerEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionDialogSelectionWidthEntry = std::int32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionDialogSelectionDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output) noexcept;
using ActionDialogSelectionSurfaceEntry = void(__cdecl*)(
    std::int32_t surface) noexcept;
using ActionDialogSelectionModeEntry = void(__cdecl*)(
    std::uint32_t mode) noexcept;
using ActionDialogSelectionConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using ActionDialogSelectionProbeEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionDialogSelectionDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using ActionDialogSelectionDimensionEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionDialogSelectionDetailsEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t slot) noexcept;
using ActionDialogSelectionVirtualEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct ActionDialogSelectionNotificationDependencies {
  ActionDialogSelectionGetItemEntry get_dialog_item;
  ActionDialogSelectionMessageEntry send_message;
  ActionDialogSelectionEnableEntry enable_window;
  ActionDialogSelectionSetEnabledEntry set_enabled;
  ActionDialogSelectionFocusEntry get_focus;
  ActionDialogSelectionSoundEntry sound_commit_action_dialog_action;
  ActionDialogSelectionOverviewEntry overview;
  ActionDialogSelectionContainerEntry container;
  ActionDialogSelectionWidthEntry record_width;
  ActionDialogSelectionDecodeEntry decode;
  ActionDialogSelectionSurfaceEntry select_surface;
  ActionDialogSelectionModeEntry set_surface_mode;
  ActionDialogSelectionConfigureEntry configure_surface_render_title_list_row;
  ActionDialogSelectionProbeEntry probe;
  ActionDialogSelectionDrawEntry draw_bitmap_draw_map_viewport_border;
  ActionDialogSelectionDimensionEntry surface_width;
  ActionDialogSelectionDimensionEntry surface_height;
  ActionDialogSelectionDetailsEntry update_details;
  ActionDialogSelectionVirtualEntry invoke_virtual_54;
};

ActionDialogSelectionNotificationDependencies&
action_dialog_selection_notification_dependencies() noexcept;
void reset_action_dialog_selection_notification_dependencies() noexcept;

// Native function 0x00469ECB. Handle action-dialog codes 7, 9 and 10. Code 7
// plays sound 0; code 10 plays sound 1 only when the resolved owner has focus;
// code 9 updates navigation state, selection, overview artwork, three detail
// slots and the secondary object's virtual slot 0x54.
void __fastcall notify_action_dialog_selection(
    void* receiver, void* unused_edx, std::int32_t code, void* window) noexcept;

}  // namespace caocao::native
