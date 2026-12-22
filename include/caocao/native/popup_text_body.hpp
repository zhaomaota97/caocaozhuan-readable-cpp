#pragma once

#include <cstdint>

namespace caocao::native {

struct TextLayoutCursor;
struct TextSurfaceColorState;

using PopupSurfaceSelectEntry = void (__cdecl*)(std::int32_t) noexcept;
using PopupSurfaceModeEntry = void (__cdecl*)(std::uint32_t) noexcept;
using PopupFrameEntry = void (__cdecl*)() noexcept;
using PopupTextCursorMoveEntry = void (__cdecl*)(
    TextLayoutCursor&, std::uint32_t, std::uint32_t) noexcept;
using PopupTextColorEntry = void (__cdecl*)(
    TextSurfaceColorState&, std::uint8_t) noexcept;
using PopupFormattedTextEntry = void (__cdecl*)(
    void*, const std::uint8_t*) noexcept;
using PopupRectangleFillEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::uint32_t) noexcept;

// The native routine reads its frame origin, width and height from these fixed
// globals. They remain explicit dependencies so differential cases can seed
// the complete 32-bit coordinate space without relying on process state.
struct PopupTextBodyDependencies {
  PopupSurfaceSelectEntry select_surface;
  PopupSurfaceModeEntry set_surface_mode;
  PopupFrameEntry retain_frame;
  PopupTextCursorMoveEntry move_text_cursor;
  PopupTextColorEntry set_text_color;
  PopupTextColorEntry set_text_tail_color;
  PopupFormattedTextEntry draw_formatted_text;
  PopupRectangleFillEntry fill_rectangle;
  PopupFrameEntry release_frame;
  std::int32_t frame_x_486870;
  std::int32_t frame_y_486874;
  std::int32_t frame_height_48687c;
};

PopupTextBodyDependencies& popup_text_body_dependencies() noexcept;
void reset_popup_text_body_dependencies() noexcept;

// Native function 0x00460BCB. Draw the popup body on surface nine, retain the
// render frame, place and color the fixed text cursor, format the supplied
// byte string, draw the mode-one separator band, then restore surface zero.
// The returned width is text_length*8+0x10 with native 32-bit wrapping.
std::int32_t __cdecl draw_popup_text_body(
    const std::uint8_t* text, std::int32_t text_length) noexcept;

}  // namespace caocao::native
