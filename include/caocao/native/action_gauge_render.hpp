#pragma once

#include <cstdint>

namespace caocao::native {

using ActionGaugeRenderVoidEntry = void (__cdecl*)() noexcept;
using ActionGaugeRenderFillEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept;
using ActionGaugeRenderLookupEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionGaugeRenderPaletteEntry = void (__cdecl*)(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t* source) noexcept;
using ActionGaugeRenderRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using ActionGaugeRenderTextSetterEntry = void (__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t value) noexcept;
using ActionGaugeRenderMoveEntry = void (__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionGaugeRenderScoreEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionGaugeRenderFormattedEntry = void (__cdecl*)(
    const void* ignored, const std::uint8_t* format, ...) noexcept;

struct ActionGaugeRenderDependencies {
  ActionGaugeRenderVoidEntry retain_frame_41e5db;
  ActionGaugeRenderFillEntry fill_rectangle_41e6a3;
  ActionGaugeRenderLookupEntry lookup_47fa40;
  ActionGaugeRenderPaletteEntry expand_palette_47d38d;
  ActionGaugeRenderRectangleEntry draw_rectangle_47dbc3;
  ActionGaugeRenderVoidEntry release_frame_41e5f6;
  ActionGaugeRenderTextSetterEntry set_surface_state_40ed36;
  ActionGaugeRenderTextSetterEntry set_shadow_enabled_40ed0a;
  ActionGaugeRenderTextSetterEntry set_tail_color_40ecbc;
  ActionGaugeRenderTextSetterEntry set_color_40ec84;
  ActionGaugeRenderTextSetterEntry set_shadow_index_40ecf4;
  ActionGaugeRenderMoveEntry move_text_40ebd7;
  ActionGaugeRenderScoreEntry limit_500_40721b;
  ActionGaugeRenderScoreEntry limit_250_40724a;
  ActionGaugeRenderFormattedEntry draw_formatted_text_40faa0;
};

ActionGaugeRenderDependencies& action_gauge_render_dependencies() noexcept;
void reset_action_gauge_render_dependencies() noexcept;

// Native function 0x00450ED5. Render the two-layer horizontal action gauge,
// swap the two layer values for modes three and four, select the four native
// palette offsets, overlay the two proportional fills and then draw the
// mode-zero/mode-one numeric label on the fixed text surface.
void __cdecl render_dual_action_gauge_450ed5(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* record, std::uint32_t first_value,
    std::uint32_t second_value, std::uint32_t label_mode) noexcept;

// Native function 0x0045119F. Render the single-layer action gauge using the
// fixed mode palette table, overlay its proportional fill, then draw the mode
// zero, one or two label. Mode two renders MAX for low-byte 0xFF.
void __cdecl render_action_gauge_45119f(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* record, std::uint32_t value) noexcept;

}  // namespace caocao::native
