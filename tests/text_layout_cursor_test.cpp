#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <limits>

using caocao::native::advance_text_line;
using caocao::native::fixed_text_layout_state_snapshot;
using caocao::native::initialize_text_layout_40eab7;
using caocao::native::initialize_fixed_text_layout_40e480;
using caocao::native::initialize_fixed_text_layout_40e48a;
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
using caocao::native::set_differential_fixed_text_layout_value;
using caocao::native::set_text_surface_color_40ec84;
using caocao::native::set_text_surface_state_40ed36;
using caocao::native::set_text_surface_tail_color_40ecbc;
using caocao::native::TextLayoutCursor;
using caocao::native::TextSurfaceColorState;
using caocao::native::write_signed_decimal_digits_40e499;
using caocao::native::write_unsigned_decimal_digits_40e501;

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
    std::array<std::uint8_t, 0x60> object{};
    object.fill(0xCC);
    check(initialize_text_layout_40eab7(object.data()) == object.data());
    check(object[0x04] == 0 && object[0x08] == 0 &&
          object[0x0C] == 0 && object[0x14] == 0);
    check(object[0x10] == 0x9F && object[0x18] == 0xD8 &&
          object[0x19] == 0x03 && object[0x1C] == 8);
    check(object[0x20] == 0 && object[0x24] == 0x12 &&
          object[0x25] == 0 && object[0x34] == 0 &&
          object[0x38] == 0 && object[0x3C] == 0);
    for (std::size_t offset = 0x40; offset < 0x4A; ++offset) {
      check(object[offset] == 0);
    }
    check(object[0x03] == 0xCC && object[0x26] == 0xCC &&
          object[0x4A] == 0xCC);
  }
  {
    set_differential_fixed_text_layout_value(
        0x00492f5eU, 0x11223344U);
    initialize_fixed_text_layout_40e480();
    initialize_fixed_text_layout_40e48a();
    const auto state = fixed_text_layout_state_snapshot();
    check(state[0x26] == 0x44 && state[0x27] == 0x33 &&
          state[0x28] == 0x22 && state[0x29] == 0x11);
    check(state[0x10] == 0x9F && state[0x18] == 0xD8 &&
          state[0x19] == 0x03 && state[0x1C] == 8);
    for (std::size_t offset = 0x40; offset < 0x4A; ++offset) {
      check(state[offset] == 0);
    }
  }
  {
    TextSurfaceColorState state{};
    set_text_surface_state_40ed36(state, 0xAAU);
    set_text_surface_color_40ec84(state, 0xBCU);
    set_text_surface_tail_color_40ecbc(state, 0xDEU);
    check(state.surface_state == 0xAA && state.color == 0xBC &&
          state.tail_color == 0xDE);
    const auto renderer = caocao::native::renderer_global_state_snapshot();
    check(renderer.secondary_surface_state_4b75c0 == 0xAA);
    check(renderer.secondary_color_4b80e8 == 0x1C);
    check(renderer.secondary_tail_color_4b8408 == 0x1E);
  }
  {
    std::array<std::uint8_t, 32> output{};
    output.fill(0xCC);
    std::uint8_t* cursor = output.data();
    check(write_unsigned_decimal_digits_40e501(&cursor, 0U) == 1);
    check(cursor == output.data() + 1 && output[0] == '0');
    cursor = output.data();
    check(write_unsigned_decimal_digits_40e501(
              &cursor, std::numeric_limits<std::uint32_t>::max()) == 10);
    const std::array<std::uint8_t, 10> expected{
        '4', '2', '9', '4', '9', '6', '7', '2', '9', '5'};
    check(cursor == output.data() + 10);
    for (std::size_t index = 0; index < 10; ++index) {
      check(output[index] == expected[index]);
    }
  }
  {
    std::array<std::uint8_t, 32> output{};
    output.fill(0xCC);
    std::uint8_t* cursor = output.data();
    check(write_signed_decimal_digits_40e499(&cursor, 123) == 3);
    const std::array<std::uint8_t, 3> expected{'1', '2', '3'};
    check(cursor == output.data() + 3);
    for (std::size_t index = 0; index < 3; ++index) {
      check(output[index] == expected[index]);
    }
    cursor = output.data();
    check(write_signed_decimal_digits_40e499(&cursor, -11) == 1);
    check(output[0] == '%' && cursor == output.data() + 1);
  }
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
