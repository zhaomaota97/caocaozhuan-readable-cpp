#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <string>
#include <iostream>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected,
                  const std::source_location& location =
                      std::source_location::current()) {
  if (actual != expected) {
    std::fputs(std::to_string(location.line()).c_str(), stderr);
    std::fputc(' ', stderr);
    std::fputs(std::to_string(expected).c_str(), stderr);
    std::fputc(' ', stderr);
    std::fputs(std::to_string(actual).c_str(), stderr);
    std::fputc('\n', stderr);
    std::fflush(stderr);
    std::abort();
  }
}

}  // namespace

int main() {
  using namespace caocao::native;

  expect_equal(round_up_word_multiple_4269a5(10, 0), 0);
  expect_equal(round_up_word_multiple_4269a5(10, 1), 10);
  expect_equal(round_up_word_multiple_4269a5(10, 9), 10);
  expect_equal(round_up_word_multiple_4269a5(10, 10), 10);
  expect_equal(round_up_word_multiple_4269a5(10, 11), 20);
  expect_equal(round_up_word_multiple_4269a5(0x10010, 0x12345), 0x2350);
  expect_equal(round_up_word_multiple_4269a5(0xffff, 0xffff), 0xffff);

  expect_equal(find_state_slot_426efe(0), 0);
  expect_equal(find_state_slot_426efe(0x11), 15);
  set_differential_game_lookup_value(0x0049efb3U, 0xaabbcc11U);
  expect_equal(find_state_slot_426efe(0x11), 3);
  expect_equal(find_state_slot_426efe(0x10011U), 3);
  expect_equal(find_state_slot_426efe(0x12), 15);
  query_state_slot_sentinel_42702e();
  expect_equal(find_state_slot_426efe(0x11), 3);

  expect_equal(find_dword_table_index_479694(0), 0);
  expect_equal(find_dword_table_index_479694(0x11223344U), 0xffffU);
  set_differential_game_lookup_value(0x004b6cf0U + 5U * 4U,
                                     0x11223344U);
  expect_equal(find_dword_table_index_479694(0x11223344U), 5);
  set_differential_game_lookup_value(0x004b6cf0U + 511U * 4U,
                                     0x55667788U);
  expect_equal(find_dword_table_index_479694(0x55667788U), 511);

  set_differential_global_value(0x004bcdf0U, 0x00000004U);
  expect_equal(font_attribute_test_482f90(7, 0, 4), 1);
  expect_equal(font_attribute_test_482f90(8, 0, 0), 0);
  expect_equal(font_attribute_test_482f90(9, 8, 0), 1);
  expect_equal(font_attribute_test_482f90(140, 0xffff0001U, 0), 0);
  set_differential_game_lookup_value(0x0049159aU + 10U * 2U,
                                     0x00030002U);
  expect_equal(font_attribute_test_482f90(10, 2, 0), 1);
  expect_equal(font_attribute_test_482f90(11, 2, 0), 1);
  expect_equal(font_attribute_test_482f90(12, 0, 0), 0);
  set_differential_global_value(0x004bcdf0U + 6U, 0x00000200U);
  expect_equal(font_attribute_test_482f90(14, 0, 2), 1);
  test_low_font_attribute_482f70(7);
  test_low_font_attribute_482f70(0x12345607U);

  expect_equal(initialization_block_pointer_offset_40af14(0), 0x00086430U);
  expect_equal(initialization_block_pointer_offset_40af14(1), 0x00086438U);
  expect_equal(initialization_block_pointer_offset_40af14(2), 0x00086440U);
  expect_equal(initialization_block_pointer_offset_40af14(3), 0x00086448U);
  expect_equal(initialization_block_pointer_offset_40af14(4), 0x00086450U);
  expect_equal(initialization_block_pointer_offset_40af14(0x100U),
               0x00086430U);

  return 0;
}
