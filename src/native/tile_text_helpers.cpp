#include <caocao/native/tile_text_helpers.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unavailable_configure(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_draw(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_walk(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_no_arg() noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_append(
    void*, const std::uint8_t*) noexcept {
  return 0;
}

constexpr TileTextHelperDependencies kDefaultDependencies = {
    &unavailable_configure,
    &unavailable_draw,
    &unavailable_walk,
    &unavailable_no_arg,
    &unavailable_append,
    &unavailable_no_arg,
};

TileTextHelperDependencies dependencies = kDefaultDependencies;

}  // namespace

TileTextHelperDependencies& tile_text_helper_dependencies() noexcept {
  return dependencies;
}

void reset_tile_text_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl configure_and_draw_tile_40f501(
    std::uint32_t x, std::uint32_t y, std::uint32_t width_blocks,
    std::uint32_t height_blocks, std::uint32_t mode,
    std::uint32_t bitmap) noexcept {
  auto& current = tile_text_helper_dependencies();
  (void)current.configure_47d239(
      (mode & 0xFF00U) >> 8U, mode & 0xFFU, 0U);
  return current.draw_47e382(
      x << 3U, y, width_blocks << 3U, height_blocks, bitmap);
}

std::uint32_t __cdecl append_text_bytes_40f9cf(
    void* object, const std::uint8_t* text) noexcept {
  std::uint32_t result = 0;
  while (*text != 0U) {
    result = tile_text_helper_dependencies().walk_byte_40edc0(
        object, nullptr, *text, 0U);
    ++text;
    if (result != 0U) break;
  }
  return result;
}

std::uint32_t __cdecl process_text_bytes_40fa1a(
    void* object, const std::uint8_t* text) noexcept {
  auto& current = tile_text_helper_dependencies();
  (void)current.begin_41e5db();
  (void)current.append_40f9cf(object, text);
  return current.end_41e5f6();
}

void __cdecl center_and_process_text_40fa39(
    void* object, std::uint32_t width, const std::uint8_t* text) noexcept {
  const auto length = string_length_47fc5a(
      reinterpret_cast<const char*>(text));
  const std::uint32_t padding =
      width > length ? (width - length) >> 1U : 0U;
  auto& cursor = *static_cast<TextLayoutCursor*>(object);
  move_text_x(cursor, cursor.cursor_x + padding);
  auto& current = tile_text_helper_dependencies();
  (void)current.begin_41e5db();
  (void)current.append_40f9cf(object, text);
  (void)current.end_41e5f6();
}

}  // namespace caocao::native
