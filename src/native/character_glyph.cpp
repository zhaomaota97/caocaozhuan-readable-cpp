#include <caocao/native/character_glyph.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/pixel_operations.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_runtime_helpers.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

constexpr std::array<std::uint8_t, 0x600> fixed_ascii_glyphs{
#include "fixed_ascii_glyphs.inc"
};

// The original image initializes these fields in its data section:
// state/0x0048ECF0 = 4, color/0x0048ECE8 = 0xF,
// tail/0x0048ECEC = 0 and enabled/0x0048ECF4 = 1.
constexpr std::uintptr_t kSurfaceColorAddress = 0x0048ece8U;
constexpr std::uintptr_t kSurfaceTailColorAddress = 0x0048ececU;
constexpr std::uintptr_t kSurfaceStateAddress = 0x0048ecf0U;
constexpr std::uintptr_t kMaskedDrawEnabledAddress = 0x0048ecf4U;
constexpr std::uintptr_t kNativeAsciiGlyphs = 0x0048ecf8U;

std::uint32_t surface_state_fallback = 4U;
std::uint32_t surface_color_fallback = 0xfU;
std::uint32_t surface_tail_color_fallback = 0U;
std::uint32_t masked_draw_enabled_fallback = 1U;

std::uint32_t& surface_state_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kSurfaceStateAddress);
  }
  return surface_state_fallback;
}

std::uint32_t& surface_color_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kSurfaceColorAddress);
  }
  return surface_color_fallback;
}

std::uint32_t& surface_tail_color_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kSurfaceTailColorAddress);
  }
  return surface_tail_color_fallback;
}

std::uint32_t& masked_draw_enabled_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kMaskedDrawEnabledAddress);
  }
  return masked_draw_enabled_fallback;
}

const std::uint8_t* ascii_glyph_table() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<const std::uint8_t*>(kNativeAsciiGlyphs);
  }
  return fixed_ascii_glyphs.data();
}

void __cdecl default_configure_character_glyph_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_secondary_surface(state, color, tail_color);
}

void __stdcall default_draw_character_glyph_mask(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  guarded_masked_draw(x, y, width, height, bitmap);
}

constexpr CharacterGlyphDrawDependencies kDefaultCharacterGlyphDependencies{
    &dispatch_double_byte_glyph,
    &default_configure_character_glyph_surface,
    &default_draw_character_glyph_mask,
};

CharacterGlyphDrawDependencies character_glyph_dependencies =
    kDefaultCharacterGlyphDependencies;

std::int32_t __stdcall system_pat_blt(
    void* device_context, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t operation) noexcept {
  return ::PatBlt(static_cast<HDC>(device_context), x, y, width, height,
                  operation);
}

std::int32_t __stdcall system_set_bk_mode(
    void* device_context, std::int32_t mode) noexcept {
  return ::SetBkMode(static_cast<HDC>(device_context), mode);
}

std::uint32_t __stdcall system_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

std::uint32_t __stdcall system_get_text_color(void* device_context) noexcept {
  return ::GetTextColor(static_cast<HDC>(device_context));
}

std::int32_t __stdcall system_text_out(
    void* device_context, std::int32_t x, std::int32_t y,
    const char* text, std::int32_t count) noexcept {
  return ::TextOutA(static_cast<HDC>(device_context), x, y, text, count);
}

std::int32_t __stdcall system_get_di_bits(
    void* device_context, void* bitmap, std::uint32_t start,
    std::uint32_t lines, void* bits, void* bitmap_info,
    std::uint32_t usage) noexcept {
  if (reinterpret_cast<std::uintptr_t>(bitmap_info) ==
      0x004b7580U) {
    bitmap_info = pre_renderer_state_address(0x004b7580U, 0x28U);
  }
  return ::GetDIBits(static_cast<HDC>(device_context),
                     static_cast<HBITMAP>(bitmap), start, lines, bits,
                     static_cast<BITMAPINFO*>(bitmap_info), usage);
}

std::int32_t __stdcall system_draw_text_ex(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    void* parameters) noexcept {
  return ::DrawTextExA(
      static_cast<HDC>(device_context), const_cast<char*>(text), count,
      reinterpret_cast<RECT*>(rectangle), flags,
      static_cast<LPDRAWTEXTPARAMS>(parameters));
}

PatBltEntry pat_blt_entry = &system_pat_blt;
SetBkModeEntry set_bk_mode_entry = &system_set_bk_mode;
SetTextColorEntry set_text_color_entry = &system_set_text_color;
GetTextColorEntry get_text_color_entry = &system_get_text_color;
TextOutEntry text_out_entry = &system_text_out;
GetDIBitsEntry get_di_bits_entry = &system_get_di_bits;
DrawTextExEntry draw_text_ex_entry = &system_draw_text_ex;

}  // namespace

BuildGlyphBitmapEntry build_glyph_bitmap_entry =
    &build_double_byte_glyph;

CharacterGlyphDrawDependencies& character_glyph_draw_dependencies() noexcept {
  return character_glyph_dependencies;
}

void reset_character_glyph_draw_dependencies() noexcept {
  character_glyph_dependencies = kDefaultCharacterGlyphDependencies;
}

CharacterGlyphSurfaceParameters character_glyph_surface_parameters() noexcept {
  return {surface_state_storage(), surface_color_storage(),
          surface_tail_color_storage()};
}

void set_character_glyph_surface_parameters(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  surface_state_storage() = state;
  surface_color_storage() = color;
  surface_tail_color_storage() = tail_color;
}

std::uint32_t character_glyph_masked_draw_enabled() noexcept {
  return masked_draw_enabled_storage();
}

void set_character_glyph_masked_draw_enabled(
    std::uint32_t enabled) noexcept {
  masked_draw_enabled_storage() = enabled;
}

void set_build_glyph_bitmap_entry(BuildGlyphBitmapEntry entry) noexcept {
  build_glyph_bitmap_entry = entry;
}

BuildGlyphBitmapEntry get_build_glyph_bitmap_entry() noexcept {
  return build_glyph_bitmap_entry;
}

void set_pat_blt_entry(PatBltEntry entry) noexcept {
  pat_blt_entry = entry;
}

PatBltEntry get_pat_blt_entry() noexcept {
  return pat_blt_entry;
}

void set_set_bk_mode_entry(SetBkModeEntry entry) noexcept {
  set_bk_mode_entry = entry;
}

SetBkModeEntry get_set_bk_mode_entry() noexcept {
  return set_bk_mode_entry;
}

void set_set_text_color_entry(SetTextColorEntry entry) noexcept {
  set_text_color_entry = entry;
}

SetTextColorEntry get_set_text_color_entry() noexcept {
  return set_text_color_entry;
}

void set_get_text_color_entry(GetTextColorEntry entry) noexcept {
  get_text_color_entry = entry;
}

GetTextColorEntry get_get_text_color_entry() noexcept {
  return get_text_color_entry;
}

void set_text_out_entry(TextOutEntry entry) noexcept {
  text_out_entry = entry;
}

TextOutEntry get_text_out_entry() noexcept {
  return text_out_entry;
}

void set_get_di_bits_entry(GetDIBitsEntry entry) noexcept {
  get_di_bits_entry = entry;
}

GetDIBitsEntry get_get_di_bits_entry() noexcept {
  return get_di_bits_entry;
}

void set_draw_text_ex_entry(DrawTextExEntry entry) noexcept {
  draw_text_ex_entry = entry;
}

DrawTextExEntry get_draw_text_ex_entry() noexcept {
  return draw_text_ex_entry;
}

void draw_native_text(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept {
  const auto adjust_rectangle = [rectangle](std::int32_t delta) noexcept {
    rectangle->top = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle->top) +
        static_cast<std::uint32_t>(delta));
    rectangle->bottom = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle->bottom) +
        static_cast<std::uint32_t>(delta));
    rectangle->right = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle->right) +
        static_cast<std::uint32_t>(delta));
    rectangle->left = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle->left) +
        static_cast<std::uint32_t>(delta));
  };
  (void)set_bk_mode_entry(device_context, 1);
  const auto original_color = get_text_color_entry(device_context);
  if (shadow_color != 0xffffffffU) {
    adjust_rectangle(1);
    (void)set_text_color_entry(device_context, shadow_color);
    (void)draw_text_ex_entry(device_context, text, count, rectangle, flags,
                             parameters);
    adjust_rectangle(-1);
  }
  (void)set_text_color_entry(device_context, text_color);
  (void)draw_text_ex_entry(device_context, text, count, rectangle, flags,
                           parameters);
  (void)set_text_color_entry(device_context, original_color);
}

void dispatch_double_byte_glyph(
    std::uint32_t character, void* output) noexcept {
  const auto reordered = ((character >> 8U) & 0xffU) * 0x100U +
                         (character & 0xffU);
  build_glyph_bitmap_entry(reordered, output);
}

void build_double_byte_glyph(
    std::uint32_t character, void* output) noexcept {
  std::memset(output, 0, 0x20);
  if (character == 0xa1a1U) return;

  const auto renderer = renderer_setup_snapshot();
  auto* device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(renderer.main_device_context));
  auto* bitmap = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(renderer.main_object_0));

  std::array<char, 2> text{
      static_cast<char>((character >> 8U) & 0xffU),
      static_cast<char>(character & 0xffU)};
  pat_blt_entry(device_context, 0, 0, 0x10, 0x10, 0x42U);
  set_bk_mode_entry(device_context, 1);
  set_text_color_entry(device_context, 0xffffffU);
  text_out_entry(device_context, 0, 0, text.data(), 2);

  std::array<std::uint8_t, 0x40> bitmap_data{};
  get_di_bits_entry(
      device_context, bitmap, 0, 0x10, bitmap_data.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b7580U)), 0);

  std::uint32_t end = 0;
  std::uint32_t top = 0;
  std::uint32_t start = 0;
  std::memcpy(&end, renderer.text_metrics.data() + 8, sizeof(end));
  std::memcpy(&top, renderer.text_metrics.data() + 0x10,
              sizeof(top));
  std::memcpy(&start, renderer.text_metrics.data(), sizeof(start));
  end = std::min(end, top);
  std::int32_t adjusted = std::bit_cast<std::int32_t>(end - start + 0x10U);
  if (adjusted < 0) adjusted = 0;

  auto* destination = static_cast<std::uint8_t*>(output) +
                      static_cast<std::size_t>((adjusted / 2) * 2);
  if (adjusted < 0x10) {
    const auto count = static_cast<std::uint32_t>(0x10 - adjusted);
    for (std::uint32_t index = 0; index < count; ++index) {
      std::uint16_t word = 0;
      std::memcpy(&word,
                  bitmap_data.data() + 0x3cU - index * 4U, sizeof(word));
      std::memcpy(destination + index * 2U, &word, sizeof(word));
    }
  }
}

void build_single_byte_glyph(
    std::uint32_t character, void* output) noexcept {
  std::memset(output, 0, 0x10);
  if (character == 0x20U) return;

  const auto renderer = renderer_setup_snapshot();
  auto* device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(renderer.main_device_context));
  auto* bitmap = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(renderer.main_object_0));

  const char text = static_cast<char>(character & 0xffU);
  pat_blt_entry(device_context, 0, 0, 0x10, 0x10, 0x42U);
  set_bk_mode_entry(device_context, 1);
  set_text_color_entry(device_context, 0xffffffU);
  text_out_entry(device_context, 0, 0, &text, 1);

  std::array<std::uint8_t, 0x40> bitmap_data{};
  get_di_bits_entry(
      device_context, bitmap, 0, 0x10, bitmap_data.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b7580U)), 0);

  std::uint32_t end = 0;
  std::uint32_t top = 0;
  std::uint32_t start = 0;
  std::memcpy(&end, renderer.text_metrics.data() + 8, sizeof(end));
  std::memcpy(&top, renderer.text_metrics.data() + 0x10,
              sizeof(top));
  std::memcpy(&start, renderer.text_metrics.data(), sizeof(start));
  end = std::min(end, top);
  std::int32_t adjusted = std::bit_cast<std::int32_t>(end - start + 0x10U);
  if (adjusted < 0) adjusted = 0;

  auto* destination = static_cast<std::uint8_t*>(output) +
                      static_cast<std::size_t>(adjusted / 2);
  if (adjusted < 0x10) {
    const auto count = static_cast<std::uint32_t>(0x10 - adjusted);
    for (std::uint32_t index = 0; index < count; ++index) {
      destination[index] = bitmap_data[0x3cU - index * 4U];
    }
  }
}

void __fastcall draw_character_glyph(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t character) noexcept {
  (void)receiver;
  (void)unused_edx;
  auto& dependencies = character_glyph_draw_dependencies();
  std::array<std::uint8_t, 0x20> glyph;
  std::uint32_t width = character;

  if (extended_ascii_range(character >> 8U) != 0U) {
    dependencies.dispatch_double_byte(character, glyph.data());
    stretch_palette_bytes(glyph.data(), 0);
    width = 0x10U;
  } else {
    const std::uint32_t low_byte = character & 0xffU;
    if (low_byte >= 0x20U && low_byte <= 0x7fU) {
      const auto offset = (character - 0x20U) * 0x10U;
      std::memcpy(glyph.data(), ascii_glyph_table() + offset, 0x10U);
      width = 8U;
    }
  }

  const auto surface = character_glyph_surface_parameters();
  dependencies.configure_surface(
      surface.state, surface.color, surface.tail_color);
  dependencies.draw_masked(x, y, width, 0x10, glyph.data());
}

}  // namespace caocao::native
