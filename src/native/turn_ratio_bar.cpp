#include <caocao/native/turn_ratio_bar.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/window_module_state.hpp>

#include <bit>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextureContainer = 0x004AEB50U;
constexpr std::uint32_t kTrackPaletteOffset = 0x1B4C0U;
constexpr std::uint32_t kFillPaletteOffset = 0x1B550U;
constexpr std::uint8_t kTurnFormat[] = {
    0xBB, 0xD8, 0xBA, 0xCF, 0xCA, 0xFD, 0x20, 0x20,
    0x25, 0x33, 0x64, 0x2F, 0x25, 0x32, 0x64, 0x00,
};

void __cdecl default_select_surface(std::uint32_t surface) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(surface));
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode(mode);
}

void __cdecl default_draw_formatted_text(
    const void* ignored, const std::uint8_t* format, ...) noexcept {
  draw_formatted_text(ignored, format);
}

void __fastcall default_set_text_state(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_tail_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_move_text(
    void* surface, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(surface), x, y);
}

constexpr TurnRatioBarDependencies kDefaultDependencies = {
    &default_select_surface,
    &retain_render_frame,
    &default_set_surface_mode,
    &container_extent_pointer,
    &expand_draw_palette,
    &draw_surface_rectangle,
    &configure_selected_primary_surface,
    &default_set_text_state,
    &default_move_text,
    &default_set_text_color,
    &default_set_text_tail_color,
    &default_draw_formatted_text,
    &release_render_frame,
};

TurnRatioBarDependencies dependencies = kDefaultDependencies;

std::int32_t signed_u32(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint32_t resolve_palette(
    TurnRatioBarDependencies& hooks, std::uint32_t offset) noexcept {
  return hooks.resolve_palette(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kTextureContainer)),
      offset, 0U, 4U);
}

}  // namespace

TurnRatioBarDependencies& turn_ratio_bar_dependencies() noexcept {
  return dependencies;
}

void reset_turn_ratio_bar_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_turn_ratio_bar(
    std::uint32_t first, std::uint32_t second) noexcept {
  char formatted[0x20]{};
  const auto first_byte = first & 0xFFU;
  const auto second_byte = second & 0xFFU;
  (void)::wsprintfA(
      formatted, reinterpret_cast<const char*>(kTurnFormat),
      first_byte, second_byte);
  const auto ratio = ::MulDiv(
      static_cast<std::int32_t>(first_byte), 0x80,
      static_cast<std::int32_t>(second_byte));

  auto& hooks = turn_ratio_bar_dependencies();
  hooks.select_surface(0x13U);
  hooks.retain_frame();
  hooks.set_surface_mode(7U);

  const auto track_palette = resolve_palette(hooks, kTrackPaletteOffset);
  hooks.expand_palette(
      8U, 0x12,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(track_palette)));
  const auto height = signed_u32(
      window_module_metrics().value_window_module_metrics_slot_10 - 1U);
  hooks.draw_rectangle(0, 0, 0x7F, height, 2);

  const auto fill_palette = resolve_palette(hooks, kFillPaletteOffset);
  hooks.expand_palette(
      8U, 0x12,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(fill_palette)));
  hooks.draw_rectangle(
      0, 0, signed_u32(static_cast<std::uint32_t>(ratio) - 1U),
      height, 2);

  hooks.configure_text_surface(4U, 0x1FU, 0U);
  auto* const text = &fixed_text_layout_cursor();
  hooks.set_text_state(text, nullptr, 4U);
  hooks.move_text(text, nullptr, 1U, 1U);
  hooks.set_text_color(text, nullptr, 0x12U);
  hooks.set_text_tail_color(text, nullptr, 0U);
  hooks.draw_formatted_text(
      text, reinterpret_cast<const std::uint8_t*>(formatted));
  hooks.release_frame();
  hooks.select_surface(0U);
}

}  // namespace caocao::native
