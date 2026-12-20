#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

// Three bytes at offsets 0x00..0x02 of the native text-layout object. The
// color setters configure the selected secondary surface after storing them.
struct TextSurfaceColorState {
  std::uint8_t surface_state{0};
  std::uint8_t color{0};
  std::uint8_t tail_color{0};
};

// State used by the native text layout routines around Ekd5.exe 0x0040EB54.
// Offsets are intentionally documented because native differential traces will
// eventually compare this object byte-for-byte with the original process.
#pragma pack(push, 1)
struct TextLayoutCursor {
  // +0x00..+0x02. Also stores the renderer flags tested by 0x0040EDC0: 0x20
  // selects vertical advance, 0x40 doubles horizontal advance and 0xC0 adds
  // sixteen pixels to the vertical advance.
  TextSurfaceColorState surface;
  // +0x03, padding not named by the recovered instructions.
  std::uint8_t reserved_03{0};
  // +0x04
  std::uint32_t cursor_x{0};
  // +0x08
  std::uint32_t cursor_y{0};
  // +0x0C
  std::uint32_t left{0};
  // +0x10 (inclusive)
  std::uint32_t right{0};
  // +0x14
  std::uint32_t top{0};
  // +0x18
  std::uint32_t bottom{0};
  // +0x1C
  std::uint32_t line_start_x{0};
  // +0x20, consumed as the shadow palette index when shadowing is enabled.
  std::uint32_t shadow_index{0};
  // +0x24
  std::uint8_t line_height{0};
  // +0x25, high byte retained while decoding a two-byte character.
  std::uint8_t pending_character{0};
  // +0x26..+0x33, unmodified by the text-layout routines reconstructed here.
  std::array<std::uint8_t, 0x0E> reserved_26_33{};
  // +0x34, non-zero enables the shadow pass in native text drawing.
  std::uint32_t shadow_enabled{0};
  // +0x38, passed through to the native glyph renderer.
  std::uint32_t render_mode{0};
  // +0x3C, command-parser state used by 0x0040EDC0.
  std::uint32_t parser_state{0};
  // +0x40..+0x49.
  std::array<std::uint8_t, 0x0A> tail{};
};
#pragma pack(pop)

static_assert(sizeof(TextLayoutCursor) == 0x4A);

using TextCharacterRenderEntry = std::uint32_t(__fastcall* )(
    void* receiver, void*, std::uint32_t cursor_x,
    std::uint32_t cursor_y, std::uint32_t character,
    std::uint32_t render_mode) noexcept;
using TextParserNoticeEntry = void(__cdecl*)(std::uint32_t value) noexcept;

struct TextCharacterParserDependencies {
  TextCharacterRenderEntry render_character_40f548;
  TextParserNoticeEntry notice_w_42c540;
};

using GlyphBitmapBuildEntry = void(__cdecl*)(
    std::uint32_t character, void* output) noexcept;
using TextGlyphConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using TextGlyphDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;

struct TextGlyphRenderDependencies {
  GlyphBitmapBuildEntry build_single_byte_47e79b;
  GlyphBitmapBuildEntry build_double_byte_47e698;
  TextGlyphConfigureEntry configure_47d239;
  TextGlyphDrawEntry draw_47e382;
};

TextCharacterParserDependencies&
text_character_parser_dependencies() noexcept;
void reset_text_character_parser_dependencies() noexcept;
TextGlyphRenderDependencies& text_glyph_render_dependencies() noexcept;
void reset_text_glyph_render_dependencies() noexcept;

// Native function 0x0040EAB7. Initializes the native text-layout object while
// preserving the fields not named by the original instruction sequence.
void* initialize_text_layout_40eab7(void* object) noexcept;
void initialize_fixed_text_layout_40e480() noexcept;
void initialize_fixed_text_layout_40e48a() noexcept;
std::array<std::uint8_t, 0x4A> fixed_text_layout_state_snapshot() noexcept;
void set_differential_fixed_text_layout_value(
    std::uint32_t address, std::uint32_t value) noexcept;
// Mutable view of the complete fixed native text-layout object at 0x00492F38.
TextLayoutCursor& fixed_text_layout_cursor_492f38() noexcept;

// Native functions 0x0040EC84, 0x0040ECBC and 0x0040ED36. Each stores one
// byte and then reconfigures the selected secondary surface with all three.
void set_text_surface_color_40ec84(
    TextSurfaceColorState& state, std::uint8_t color) noexcept;
void set_text_surface_tail_color_40ecbc(
    TextSurfaceColorState& state, std::uint8_t tail_color) noexcept;
void set_text_surface_state_40ed36(
    TextSurfaceColorState& state, std::uint8_t surface_state) noexcept;

// Native functions 0x0040E499 and 0x0040E501. The signed helper uses native
// signed division, including its non-obvious output for negative values.
std::uint32_t write_signed_decimal_digits_40e499(
    std::uint8_t** cursor, std::int32_t value) noexcept;
std::uint32_t write_unsigned_decimal_digits_40e501(
    std::uint8_t** cursor, std::uint32_t value) noexcept;

// Native function 0x0040EB54. The original subtracts an unsigned inclusive
// width until the coordinate is smaller than that width, then adds the left
// bound with 32-bit wraparound.
void move_text_x(TextLayoutCursor& cursor, std::uint32_t x) noexcept;

// Native function 0x0040EB97. Both the addition and comparison are unsigned.
void move_text_y(TextLayoutCursor& cursor, std::uint32_t y) noexcept;

// Native function 0x0040EBD7. X is committed before Y.
void move_text_to(TextLayoutCursor& cursor, std::uint32_t x,
                  std::uint32_t y) noexcept;

// Native function 0x0040EBFC. Applies the horizontal wrapping rule to the
// saved start-of-line coordinate instead of the current coordinate.
void move_text_line_start_x(TextLayoutCursor& cursor,
                            std::uint32_t x) noexcept;

// Native function 0x0040EC3F. Commits the line-start X and advances Y by the
// unsigned byte at +0x24 only when the result does not exceed the bottom.
void advance_text_line(TextLayoutCursor& cursor) noexcept;

// Native function 0x0040ECF4.
void set_text_shadow_index(TextLayoutCursor& cursor,
                           std::uint32_t index) noexcept;

// Native function 0x0040ED0A.
void set_text_shadow_enabled(TextLayoutCursor& cursor,
                             std::uint32_t enabled) noexcept;

// Native function 0x0040ED20.
void set_text_render_mode(TextLayoutCursor& cursor,
                          std::uint32_t mode) noexcept;

// Native function 0x0040ED6D. Values above 0x3C8 are ignored; accepted values
// are truncated to the native one-byte field.
void set_text_line_height(TextLayoutCursor& cursor,
                          std::uint32_t height) noexcept;

// Native function 0x0040ED8C. Values above 0x9F are ignored.
void set_text_right_limit(TextLayoutCursor& cursor,
                          std::uint32_t right) noexcept;

// Native function 0x0040EDAB.
void reset_text_right_limit(TextLayoutCursor& cursor) noexcept;

// Native function 0x0040EDC0. Parse one byte through the command state at
// +0x3C and the two-byte character accumulator at +0x25. The second native
// stack argument is the render mode copied from +0x38 at function entry.
std::uint32_t process_text_character_40edc0(
    TextLayoutCursor& cursor, std::uint8_t character,
    std::uint32_t render_mode) noexcept;

// Native function 0x0040F279. Copy a packed glyph and dilate it in both axes
// with the native word/byte passes used to build the shadow bitmap.
void dilate_text_glyph_40f279(
    const void* source, void* destination,
    std::uint32_t glyph_width) noexcept;

// Native function 0x0040F548. Build or copy the selected glyph, optionally
// dilate and draw its shadow, then perform the native primary and tail-color
// passes. The return value is always zero.
std::uint32_t __fastcall render_text_glyph_40f548(
    TextLayoutCursor& cursor, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t character, std::uint32_t render_mode) noexcept;

}  // namespace caocao::native
