#include <caocao/native/text_layout_cursor.hpp>

#include <cstdint>
#include <cstdlib>
#include <limits>

using caocao::native::advance_text_line;
using caocao::native::move_text_line_start_x;
using caocao::native::move_text_to;
using caocao::native::move_text_x;
using caocao::native::move_text_y;
using caocao::native::reset_text_right_limit;
using caocao::native::set_text_line_height;
using caocao::native::set_text_render_mode;
using caocao::native::set_text_right_limit;
using caocao::native::set_text_shadow_enabled;
using caocao::native::set_text_shadow_index;
using caocao::native::TextLayoutCursor;

namespace {

void check(bool value) {
  if (!value) std::exit(1);
}

TextLayoutCursor make_cursor() {
  TextLayoutCursor cursor;
  cursor.left = 2;
  cursor.right = 12;  // Inclusive width 11.
  cursor.top = 10;
  cursor.bottom = 80;
  cursor.line_start_x = 7;
  cursor.line_height = 14;
  return cursor;
}

}  // namespace

int main() {
  {
    auto cursor = make_cursor();
    move_text_x(cursor, 10);
    check(cursor.cursor_x == 12);
    move_text_x(cursor, 13);
    check(cursor.cursor_x == 4);
    move_text_x(cursor, 0);
    check(cursor.cursor_x == 2);
  }
  {
    auto cursor = make_cursor();
    move_text_y(cursor, 5);
    check(cursor.cursor_y == 15);
    move_text_y(cursor, 70);
    check(cursor.cursor_y == 80);
    move_text_y(cursor, 71);
    check(cursor.cursor_y == 80);
  }
  {
    auto cursor = make_cursor();
    cursor.bottom = 5;
    move_text_y(cursor, std::numeric_limits<std::uint32_t>::max() - 8);
    check(cursor.cursor_y == 1);
  }
  {
    auto cursor = make_cursor();
    move_text_to(cursor, 14, 6);
    check(cursor.cursor_x == 5);
    check(cursor.cursor_y == 16);
  }
  {
    auto cursor = make_cursor();
    move_text_line_start_x(cursor, 24);
    check(cursor.line_start_x == 4);
    check(cursor.cursor_x == 0);
  }
  {
    auto cursor = make_cursor();
    cursor.cursor_x = 99;
    cursor.cursor_y = 66;
    advance_text_line(cursor);
    check(cursor.cursor_x == 7);
    check(cursor.cursor_y == 80);
    advance_text_line(cursor);
    check(cursor.cursor_y == 80);
  }
  {
    auto cursor = make_cursor();
    cursor.cursor_y = 67;
    advance_text_line(cursor);
    check(cursor.cursor_y == 67);
  }
  {
    auto cursor = make_cursor();
    set_text_shadow_index(cursor, 0x2AU);
    set_text_shadow_enabled(cursor, 1);
    set_text_render_mode(cursor, 0x43U);
    check(cursor.shadow_index == 0x2AU);
    check(cursor.shadow_enabled == 1);
    check(cursor.render_mode == 0x43U);
  }
  {
    auto cursor = make_cursor();
    set_text_line_height(cursor, 0x3C8U);
    check(cursor.line_height == 0xC8U);
    set_text_line_height(cursor, 0x3C9U);
    check(cursor.line_height == 0xC8U);
  }
  {
    auto cursor = make_cursor();
    set_text_right_limit(cursor, 0x9FU);
    check(cursor.right == 0x9FU);
    set_text_right_limit(cursor, 0xA0U);
    check(cursor.right == 0x9FU);
    reset_text_right_limit(cursor);
    check(cursor.right == 0x9FU);
  }
  return 0;
}
