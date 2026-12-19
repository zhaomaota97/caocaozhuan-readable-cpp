#pragma once

#include <cstdint>

namespace caocao::native {

using DialogSupportConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using DialogSupportRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using DialogSupportReverseRowEntry = void (__cdecl*)(
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint32_t count) noexcept;
using DialogSupportWindowPrepareEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept;
using DialogSupportWindowDrawEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept;
using DialogSupportByteEntry = std::uint8_t (__cdecl*)() noexcept;

struct DialogSupportDependencies {
  DialogSupportConfigureEntry configure_surface;
  DialogSupportRectangleEntry draw_rectangle;
  DialogSupportReverseRowEntry reverse_row;
  DialogSupportWindowPrepareEntry prepare_window;
  DialogSupportWindowDrawEntry draw_window;
  DialogSupportByteEntry action_record_byte_11;
  DialogSupportByteEntry action_record_byte_06;
};

DialogSupportDependencies& dialog_support_dependencies() noexcept;
void reset_dialog_support_dependencies() noexcept;

// Native function 0x0041E6A3. Configure the selected primary surface and draw
// an inclusive rectangle whose right and bottom coordinates are reduced by one.
void __cdecl fill_dialog_rectangle_41e6a3(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept;

// Native function 0x0041EE53. Reverse each row independently, with the native
// 16-bit loop counter and 16-bit source row width.
void __cdecl reverse_dialog_rows_41ee53(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept;

// Native function 0x004735BB. Prepare the fixed dialog-window object, then draw
// its background using the supplied geometry and style.
void __fastcall draw_dialog_window_4735bb(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept;

// Native function 0x004075A7. Select the native width used for a unit name
// from the record identifier, its condition flags and the current action word.
std::int32_t __fastcall dialog_record_width_4075a7(
    const void* record, void*) noexcept;

}  // namespace caocao::native
