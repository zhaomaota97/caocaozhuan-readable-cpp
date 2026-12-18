#include <caocao/native/text_layout_cursor.hpp>

#include <caocao/native/exact_helpers.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

void store_u32_le(std::uint8_t* bytes, std::size_t offset,
                  std::uint32_t value) noexcept {
  for (unsigned shift = 0; shift != 32; shift += 8) {
    bytes[offset++] = static_cast<std::uint8_t>(value >> shift);
  }
}

// Precondition retained from the native object: right >= left, so the
// inclusive width is non-zero. A malformed range makes the original loop
// non-terminating; callers must not manufacture that invalid state.
[[nodiscard]] std::uint32_t wrap_x(const TextLayoutCursor& cursor,
                                  std::uint32_t x) noexcept {
  const std::uint32_t width = cursor.right - cursor.left + 1U;
  while (width <= x) {
    x -= width;
  }
  return x;
}

}  // namespace

void* initialize_text_layout_40eab7(void* object) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(object);
  store_u32_le(bytes, 0x04, 0);
  store_u32_le(bytes, 0x08, 0);
  store_u32_le(bytes, 0x0C, 0);
  store_u32_le(bytes, 0x10, 0x9F);
  store_u32_le(bytes, 0x14, 0);
  store_u32_le(bytes, 0x18, 0x3D8);
  store_u32_le(bytes, 0x1C, 8);
  store_u32_le(bytes, 0x20, 0);
  bytes[0x24] = 0x12;
  bytes[0x25] = 0;
  store_u32_le(bytes, 0x34, 0);
  store_u32_le(bytes, 0x38, 0);
  store_u32_le(bytes, 0x3C, 0);
  fill_u32_47fd13(bytes + 0x40, 10, 0);
  return object;
}

void move_text_x(TextLayoutCursor& cursor, std::uint32_t x) noexcept {
  cursor.cursor_x = wrap_x(cursor, x) + cursor.left;
}

void move_text_y(TextLayoutCursor& cursor, std::uint32_t y) noexcept {
  const std::uint32_t candidate = y + cursor.top;
  cursor.cursor_y = candidate < cursor.bottom ? candidate : cursor.bottom;
}

void move_text_to(TextLayoutCursor& cursor, std::uint32_t x,
                  std::uint32_t y) noexcept {
  move_text_x(cursor, x);
  move_text_y(cursor, y);
}

void move_text_line_start_x(TextLayoutCursor& cursor,
                            std::uint32_t x) noexcept {
  cursor.line_start_x = wrap_x(cursor, x) + cursor.left;
}

void advance_text_line(TextLayoutCursor& cursor) noexcept {
  cursor.cursor_x = cursor.line_start_x;
  const std::uint32_t candidate =
      cursor.cursor_y + static_cast<std::uint32_t>(cursor.line_height);
  if (candidate <= cursor.bottom) {
    cursor.cursor_y = candidate;
  }
}

void set_text_shadow_index(TextLayoutCursor& cursor,
                           std::uint32_t index) noexcept {
  cursor.shadow_index = index;
}

void set_text_shadow_enabled(TextLayoutCursor& cursor,
                             std::uint32_t enabled) noexcept {
  cursor.shadow_enabled = enabled;
}

void set_text_render_mode(TextLayoutCursor& cursor,
                          std::uint32_t mode) noexcept {
  cursor.render_mode = mode;
}

void set_text_line_height(TextLayoutCursor& cursor,
                          std::uint32_t height) noexcept {
  if (height <= 0x3C8U) {
    cursor.line_height = static_cast<std::uint8_t>(height);
  }
}

void set_text_right_limit(TextLayoutCursor& cursor,
                          std::uint32_t right) noexcept {
  if (right < 0xA0U) {
    cursor.right = right;
  }
}

void reset_text_right_limit(TextLayoutCursor& cursor) noexcept {
  cursor.right = 0x9FU;
}

}  // namespace caocao::native
