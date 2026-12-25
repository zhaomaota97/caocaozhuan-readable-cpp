#include <caocao/native/tile_text_helpers.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl configure_selected_secondary_surface_adapter(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  configure_selected_secondary_surface(first, second, third);
  return 0U;
}

std::uint32_t __cdecl draw_surface_masked_bitmap_adapter(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  draw_surface_masked_bitmap(
      static_cast<std::int32_t>(first), static_cast<std::int32_t>(second),
      third, static_cast<std::int32_t>(fourth),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(fifth)));
  return 0U;
}

std::uint32_t __fastcall process_text_character_adapter(
    void* receiver, void*, std::uint32_t byte,
    std::uint32_t) noexcept {
  auto& cursor = *static_cast<TextLayoutCursor*>(receiver);
  return process_text_character(
      cursor, static_cast<std::uint8_t>(byte), cursor.render_mode);
}

std::uint32_t __cdecl retain_render_frame_adapter() noexcept {
  retain_render_frame();
  return 0U;
}

std::uint32_t __cdecl release_render_frame_adapter() noexcept {
  release_render_frame();
  return 0U;
}

constexpr TileTextHelperDependencies kDefaultDependencies = {
    &configure_selected_secondary_surface_adapter,
    &draw_surface_masked_bitmap_adapter,
    &process_text_character_adapter,
    &retain_render_frame_adapter,
    &append_text_bytes,
    &release_render_frame_adapter,
};

TileTextHelperDependencies dependencies = kDefaultDependencies;

}  // namespace

TileTextHelperDependencies& tile_text_helper_dependencies() noexcept {
  return dependencies;
}

void reset_tile_text_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl configure_and_draw_tile(
    std::uint32_t x, std::uint32_t y, std::uint32_t width_blocks,
    std::uint32_t height_blocks, std::uint32_t mode,
    std::uint32_t bitmap) noexcept {
  auto& current = tile_text_helper_dependencies();
  (void)current.configure_render_text_glyph(
      (mode & 0xFF00U) >> 8U, mode & 0xFFU, 0U);
  return current.draw_render_text_glyph(
      x << 3U, y, width_blocks << 3U, height_blocks, bitmap);
}

std::uint32_t __cdecl append_text_bytes(
    void* object, const std::uint8_t* text) noexcept {
  std::uint32_t result = 0;
  while (*text != 0U) {
    result = tile_text_helper_dependencies().walk_byte(
        object, nullptr, *text, 0U);
    ++text;
    if (result != 0U) break;
  }
  return result;
}

std::uint32_t __cdecl process_text_bytes(
    void* object, const std::uint8_t* text) noexcept {
  auto& current = tile_text_helper_dependencies();
  (void)current.begin();
  (void)current.append(object, text);
  return current.end();
}

void __cdecl center_and_process_text(
    void* object, std::uint32_t width, const std::uint8_t* text) noexcept {
  const auto length = string_length(
      reinterpret_cast<const char*>(text));
  const std::uint32_t padding =
      width > length ? (width - length) >> 1U : 0U;
  auto& cursor = *static_cast<TextLayoutCursor*>(object);
  move_text_x(cursor, cursor.cursor_x + padding);
  auto& current = tile_text_helper_dependencies();
  (void)current.begin();
  (void)current.append(object, text);
  (void)current.end();
}

}  // namespace caocao::native
