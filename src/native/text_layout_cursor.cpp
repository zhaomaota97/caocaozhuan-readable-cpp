#include <caocao/native/text_layout_cursor.hpp>

namespace caocao::native {
namespace {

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

}  // namespace caocao::native
