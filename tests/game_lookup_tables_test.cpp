#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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

  seed_differential_game_status_state(0x00426ff1U, 0U);
  expect_equal(assign_status_slot_426ff1(0xabcdefabU), 14);
  expect_equal(game_status_snapshot().state_bytes_49efb0[14], 0xab);
  seed_differential_game_status_state(0x00426ff1U, 1U);
  expect_equal(assign_status_slot_426ff1(0x123456cdU), 0);
  expect_equal(game_status_snapshot().state_bytes_49efb0[0], 0xcd);

  expect_equal(find_dword_table_index_479694(0), 0);
  expect_equal(find_dword_table_index_479694(0x11223344U), 0xffffU);
  set_differential_game_lookup_value(0x004b6cf0U + 5U * 4U,
                                     0x11223344U);
  expect_equal(find_dword_table_index_479694(0x11223344U), 5);
  set_differential_game_lookup_value(0x004b6cf0U + 511U * 4U,
                                     0x55667788U);
  expect_equal(find_dword_table_index_479694(0x55667788U), 511);

  for (std::uint32_t index = 0; index < 0xaeU; ++index) {
    auto* const record = differential_action_record_4a1b68(index);
    std::memset(record, 0x5a, 0x48);
    record[0x2a] = 1U;
  }
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    set_differential_game_lookup_value(0x004b6cf0U + index * 4U,
                                       0xaaaaaaaaU);
  }
  differential_action_record_4a1b68(0U)[0x2a] = 0U;
  differential_action_record_4a1b68(5U)[0x2a] = 0U;
  differential_action_record_4a1b68(0xadU)[0x2a] = 0U;
  expect_equal(rebuild_action_table_4768c0(), 3U);
  auto lookup = game_lookup_table_snapshot();
  expect_equal(lookup.dword_table_4b6cf0[0], 0U);
  expect_equal(lookup.dword_table_4b6cf0[1], 5U);
  expect_equal(lookup.dword_table_4b6cf0[2], 0xadU);
  expect_equal(lookup.dword_table_4b6cf0[3], 0xffffffffU);
  expect_equal(lookup.dword_table_4b6cf0[0x1ff], 0xffffffffU);

  seed_differential_unit_records_4b2c50(0U);
  expect_equal(find_unit_index_by_field_4796dc(0U), 0U);
  expect_equal(find_unit_index_by_field_4796dc(0x11223344U), 0xffffU);
  {
    auto* const record = differential_unit_record_4b2c50(0U);
    constexpr std::uint32_t identity = 0x11223344U;
    std::memcpy(record, &identity, sizeof(identity));
  }
  expect_equal(find_unit_index_by_field_4796dc(0x11223344U), 0U);
  seed_differential_unit_records_4b2c50(0U);
  {
    auto* const record = differential_unit_record_4b2c50(0x72U);
    constexpr std::uint32_t identity = 0x55667788U;
    std::memcpy(record, &identity, sizeof(identity));
  }
  expect_equal(find_unit_index_by_field_4796dc(0x55667788U), 0x72U);
  seed_differential_unit_records_4b2c50(0U);
  {
    auto* const first = differential_unit_record_4b2c50(5U);
    auto* const second = differential_unit_record_4b2c50(9U);
    constexpr std::uint32_t identity = 0x99aabbccU;
    std::memcpy(first, &identity, sizeof(identity));
    std::memcpy(second, &identity, sizeof(identity));
  }
  expect_equal(find_unit_index_by_field_4796dc(0x99aabbccU), 5U);
  seed_differential_unit_records_4b2c50(0U);
  {
    auto* const record = differential_unit_record_4b2c50(0x72U);
    constexpr std::uint32_t identity = 0xffffffffU;
    std::memcpy(record, &identity, sizeof(identity));
  }
  expect_equal(find_unit_index_by_field_4796dc(0x7fffffffU), 0xffffU);

  seed_differential_unit_records_4b2c50(0U);
  constexpr std::uint32_t identities[] = {
      300U, 100U, 200U, 50U, 400U, 500U};
  constexpr std::uint8_t status_bytes[] = {
      0x10U, 0x30U, 0x22U, 0x10U, 0x23U, 0x22U};
  constexpr std::uint8_t configurations[] = {2U, 2U, 2U, 1U, 2U, 2U};
  for (std::uint32_t index = 0; index < 6U; ++index) {
    auto* const record = differential_unit_record_4b2c50(index);
    std::memcpy(record, &identities[index], sizeof(identities[index]));
    record[0x04] = status_bytes[index];
    record[0x0c] = configurations[index];
  }

  expect_equal(rebuild_action_identity_table_47980d(1U), 3U);
  lookup = game_lookup_table_snapshot();
  expect_equal(lookup.dword_table_4b6cf0[0], 200U);
  expect_equal(lookup.dword_table_4b6cf0[1], 300U);
  expect_equal(lookup.dword_table_4b6cf0[2], 500U);
  expect_equal(lookup.dword_table_4b6cf0[3], 0xffffffffU);
  expect_equal(lookup.dword_table_4b6cf0[511], 0xffffffffU);

  expect_equal(rebuild_action_identity_table_47980d(0U), 2U);
  lookup = game_lookup_table_snapshot();
  expect_equal(lookup.dword_table_4b6cf0[0], 100U);
  expect_equal(lookup.dword_table_4b6cf0[1], 400U);
  expect_equal(lookup.dword_table_4b6cf0[2], 0xffffffffU);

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

  for (std::uint32_t index = 0; index < 10; ++index) {
    const auto base = 0x0048f348U + index * 12U;
    set_differential_registered_lookup_value(base, 0x100U + index);
    set_differential_registered_lookup_value(base + 4U, 0x200U + index);
    set_differential_registered_lookup_value(base + 8U, 0x300U + index);
  }
  set_differential_registered_lookup_value(0x0048f3c8U, 10U);
  const auto* primary_first = find_registered_primary_482f20(0x100U);
  const auto* primary_last = find_registered_primary_482f20(0x109U);
  const auto* secondary_first = find_registered_secondary_484de0(0x200U);
  const auto* secondary_last = find_registered_secondary_484de0(0x209U);
  expect_equal(primary_first->payload, 0x300U);
  expect_equal(primary_last->payload, 0x309U);
  expect_equal(secondary_first->payload, 0x300U);
  expect_equal(secondary_last->payload, 0x309U);
  expect_equal(find_registered_primary_482f20(0x10aU) == nullptr, 1);
  expect_equal(find_registered_secondary_484de0(0x20aU) == nullptr, 1);

  set_differential_registered_lookup_value(0x0048f348U + 5U * 12U,
                                           0x102U);
  set_differential_registered_lookup_value(0x0048f348U + 6U * 12U + 4U,
                                           0x203U);
  expect_equal(find_registered_primary_482f20(0x102U)->payload, 0x302U);
  expect_equal(find_registered_secondary_484de0(0x203U)->payload, 0x303U);

  set_differential_registered_lookup_value(0x0048f3c8U, 0U);
  expect_equal(find_registered_primary_482f20(0x100U) == nullptr, 1);
  expect_equal(find_registered_secondary_484de0(0x200U) == nullptr, 1);

  expect_equal(initialization_block_pointer_offset_40af14(0), 0x00086430U);
  expect_equal(initialization_block_pointer_offset_40af14(1), 0x00086438U);
  expect_equal(initialization_block_pointer_offset_40af14(2), 0x00086440U);
  expect_equal(initialization_block_pointer_offset_40af14(3), 0x00086448U);
  expect_equal(initialization_block_pointer_offset_40af14(4), 0x00086450U);
  expect_equal(initialization_block_pointer_offset_40af14(0x100U),
               0x00086430U);

  return 0;
}
