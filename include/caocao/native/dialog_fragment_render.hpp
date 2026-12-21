#pragma once

#include <cstdint>

namespace caocao::native {

using DialogFragmentSelectSurfaceEntry = void (__cdecl*)(
    std::int32_t surface) noexcept;
using DialogFragmentFrameEntry = void (__cdecl*)() noexcept;
using DialogFragmentWidthEntry = std::int32_t (__cdecl*)() noexcept;
using DialogFragmentFillEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept;
using DialogFragmentColorEntry = void (__cdecl*)(
    std::uint32_t color) noexcept;
using DialogFragmentTextEntry = std::int32_t (__cdecl*)(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept;

struct DialogFragmentRenderDependencies {
  DialogFragmentSelectSurfaceEntry select_surface;
  DialogFragmentFrameEntry retain_frame;
  DialogFragmentWidthEntry window_width;
  DialogFragmentFillEntry fill_rectangle;
  DialogFragmentColorEntry set_text_color;
  DialogFragmentTextEntry render_text;
  DialogFragmentFrameEntry release_frame;
};

DialogFragmentRenderDependencies&
dialog_fragment_render_dependencies() noexcept;
void reset_dialog_fragment_render_dependencies() noexcept;

// Native function 0x0046D43A. Select surface 0x14, retain a frame, fill the
// fixed background at (0x71, 0x1B) with width `windowWidth - 0x94` and height
// 0x40, then render fragments at x 0x0E from y 0x1F through y below 0x5B with
// row pitch 0x14. Release the frame and restore surface zero afterward.
void __fastcall render_dialog_fragment_46d43a(
    void* unused_receiver, void* unused_edx,
    const std::uint8_t* text) noexcept;

}  // namespace caocao::native
