#pragma once

#include <cstdint>

namespace caocao::native {

struct ListControlInitializePoint {
  std::int32_t x;
  std::int32_t y;
};

using ListControlInitializeStoreEntry = void(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using ListControlInitializeDialogEntry = void(__fastcall*)(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept;
using ListControlInitializeSurfaceEntry = void(__cdecl*)(std::int32_t) noexcept;
using ListControlInitializeFrameEntry = void(__cdecl*)() noexcept;
using ListControlInitializeContainerEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept;
using ListControlInitializeRecordWidthEntry = std::int32_t(__fastcall*)(
    const void*, void*) noexcept;
using ListControlInitializeDecodeEntry = std::uint32_t(__fastcall*)(
    void*, std::int32_t index, std::uint8_t* output) noexcept;
using ListControlInitializeProbeEntry = std::uint32_t(__fastcall*)(void*) noexcept;
using ListControlInitializeBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using ListControlInitializeColorEntry = void(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using ListControlInitializeMoveTextEntry = void(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t) noexcept;
using ListControlInitializeNondigitsEntry = std::uint8_t*(__fastcall*)(void*, void*) noexcept;
using ListControlInitializeFormatEntry = void(__cdecl*)(
    const void*, const std::uint8_t*, std::uint32_t) noexcept;
using ListControlInitializePrimaryEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail_color) noexcept;
using ListControlInitializeFillEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept;
using ListControlInitializeSetParentEntry = void*(__stdcall*)(void*, void*) noexcept;
using ListControlInitializeMoveWindowEntry = std::int32_t(__stdcall*)(
    void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t) noexcept;
using ListControlInitializeShowWindowEntry = std::int32_t(__stdcall*)(void*, std::int32_t) noexcept;
using ListControlInitializeClientToScreenEntry = std::int32_t(__stdcall*)(
    void*, ListControlInitializePoint*) noexcept;
using ListControlInitializeSetWindowPosEntry = std::int32_t(__stdcall*)(
    void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::uint32_t) noexcept;
using ListControlInitializeListWindowEntry = void*(__cdecl*)() noexcept;
using ListControlInitializeDimensionEntry = std::int32_t(__cdecl*)() noexcept;

struct ListControlInitializationDependencies {
  ListControlInitializeStoreEntry store_object;
  ListControlInitializeDialogEntry draw_dialog;
  ListControlInitializeSurfaceEntry select_surface;
  ListControlInitializeFrameEntry retain_frame;
  ListControlInitializeContainerEntry container_extent;
  ListControlInitializeRecordWidthEntry record_width;
  ListControlInitializeDecodeEntry decode_resource;
  ListControlInitializeProbeEntry probe_container;
  ListControlInitializeBitmapEntry draw_bitmap;
  ListControlInitializeColorEntry set_text_color;
  ListControlInitializeColorEntry set_text_tail_color;
  ListControlInitializeMoveTextEntry move_text;
  ListControlInitializeNondigitsEntry copy_nondigits;
  ListControlInitializeFormatEntry format_text;
  ListControlInitializePrimaryEntry configure_primary;
  ListControlInitializeFillEntry fill_rectangle;
  ListControlInitializeFrameEntry release_frame;
  ListControlInitializeListWindowEntry list_window;
  ListControlInitializeListWindowEntry main_window;
  ListControlInitializeSetParentEntry set_parent;
  ListControlInitializeMoveWindowEntry move_window;
  ListControlInitializeShowWindowEntry show_window;
  ListControlInitializeClientToScreenEntry client_to_screen;
  ListControlInitializeSetWindowPosEntry set_window_pos;
  ListControlInitializeDimensionEntry width;
  ListControlInitializeDimensionEntry height;
};

ListControlInitializationDependencies&
list_control_initialization_dependencies() noexcept;
void reset_list_control_initialization_dependencies() noexcept;

// Native function 0x0046D749. Draw the fixed list-control background and
// contents, recreate the selected record header bitmaps, reparent and size the
// fixed list window, then position the receiver window against screen point
// (0x10, 0x38). The returned value is the final SetWindowPos result in EAX.
std::int32_t __fastcall initialize_list_control_46d749(void* object) noexcept;

}  // namespace caocao::native
