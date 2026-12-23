#include <caocao/native/dialog_action_query.hpp>

#include <array>
#include <cstdint>
#include <iostream>

namespace {

bool expect(bool condition, int code) {
  if (!condition) std::cerr << code << '\n';
  return condition;
}

}  // namespace

int main() {
  using caocao::native::dialog_action_query_row_y;
  using caocao::native::dialog_action_query_text_column;
  using caocao::native::dialog_action_query_hit_test;
  constexpr std::uint32_t panel_x = 0x40;
  constexpr std::array<std::uint32_t, 3> rows{0x30, 0x44, 0x58};
  bool ok = true;
  if (!expect(dialog_action_query_hit_test(
          panel_x, rows[0], panel_x, rows, 1) == 0, 1)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x + 0x11F, rows[0] + 0x11,
          panel_x, rows, 1) == 0, 2)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x + 0x120, rows[0], panel_x, rows, 1) == 0xFF, 3)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x, rows[0] + 0x12, panel_x, rows, 1) == 0xFF, 4)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x, rows[1] + 3, panel_x, rows, 2) == 1, 5)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x, rows[2] + 3, panel_x, rows, 3) == 2, 6)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x, rows[2] + 3, panel_x, rows, 2) == 0xFF, 7)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x - 1, rows[0], panel_x, rows, 3) == 0xFF, 8)) {
    ok = false;
  }
  if (!expect(dialog_action_query_hit_test(
          panel_x, rows[0], panel_x, rows, 9) == 0, 9)) {
    ok = false;
  }
  if (!expect(dialog_action_query_text_column(0x140U) == 0x1B, 10)) {
    ok = false;
  }
  if (!expect(dialog_action_query_text_column(0U) == -13, 11)) {
    ok = false;
  }
  if (!expect(dialog_action_query_text_column(0x80000000U) ==
                  0x0FFFFFF3, 12)) {
    ok = false;
  }
  if (!expect(dialog_action_query_row_y(0x100U, 0x1E) == 0x11D, 13)) {
    ok = false;
  }
  if (!expect(dialog_action_query_row_y(0xFFFFFFFFU, 0x1E) == 0x1C, 14)) {
    ok = false;
  }
  return ok ? 0 : 1;
}
