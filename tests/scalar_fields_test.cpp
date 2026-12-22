#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::abort();
}

void expect_byte(const std::array<std::uint8_t, 0x2200>& object,
                 std::size_t offset, std::uint8_t expected) {
  if (object[offset] != expected) std::abort();
}

void put_u32(std::array<std::uint8_t, 0x2200>& object, std::size_t offset,
             std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<std::uint8_t, 0x2200> object{};
  object.fill(0xcc);

  initialize_triangle_table_427b5c();
  const auto& triangle = triangle_table_snapshot();
  expect_equal(static_cast<std::uint16_t>(triangle[0]), 0);
  expect_equal(static_cast<std::uint16_t>(triangle[1]), 1);
  expect_equal(static_cast<std::uint16_t>(triangle[2]), 3);
  expect_equal(static_cast<std::uint16_t>(triangle[99]), 4950);
  expect_equal(static_cast<std::uint16_t>(triangle[100]), 2);
  expect_equal(static_cast<std::uint16_t>(triangle[101]), 4);
  expect_equal(static_cast<std::uint16_t>(triangle[102]), 7);

  expect_equal(classify_direction_42855f(0, 0, 10, 2), 1U);
  expect_equal(classify_direction_42855f(0, 0, 2, 10), 2U);
  expect_equal(classify_direction_42855f(0, 10, 2, 0), 0U);
  expect_equal(classify_direction_42855f(0, 10, 20, 0), 1U);
  expect_equal(classify_direction_42855f(10, 0, 0, 2), 3U);
  expect_equal(classify_direction_42855f(10, 0, 0, 20), 2U);
  expect_equal(classify_direction_42855f(10, 10, 0, 0), 3U);
  expect_equal(classify_direction_42855f(0, 10, 10, 0), 1U);
  expect_equal(classify_direction_42855f(0, 0, 0, 10), 2U);
  expect_equal(classify_direction_42855f(0, 0, 10, 0), 1U);
  expect_equal(classify_direction_42855f(0, 0, 0, 0), 3U);
  expect_equal(classify_direction_42855f(
                   std::int16_t{32767}, 0, std::int16_t{-32768}, 1), 3U);

  object.fill(0xcc);
  put_u32(object, 0x50, 1);
  object[0x44] = 2;
  object[0x45] = 3;
  object[0x46] = 4;
  object[0x47] = 5;
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), 96, 144), 1);
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), 287, 239), 1);
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), 288, 144), 0);
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), 96, 384), 0);
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), 95, 144), 0);
  object[0x44] = 0xff;
  object[0x45] = 0;
  object[0x46] = 1;
  object[0x47] = 1;
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), -49, 0), 1);
  put_u32(object, 0x50, 0);
  expect_equal(point_in_tile_rectangle_453b6d(object.data(), 96, 144), 0);

  object[0x21] = 0;
  object[0x22] = 0x18;
  object[0x23] = 0x19;
  object[0x24] = 0x22;
  object[0x25] = 0x23;
  expect_equal(field_tier_4072fc(object.data(), 0), 1);
  expect_equal(field_tier_4072fc(object.data(), 1), 1);
  expect_equal(field_tier_4072fc(object.data(), 2), 2);
  expect_equal(field_tier_4072fc(object.data(), 3), 2);
  expect_equal(field_tier_4072fc(object.data(), 4), 3);
  object[0x25] = 0x2d;
  expect_equal(field_tier_4072fc(object.data(), 4), 4);
  expect_equal(field_tier_4072fc(object.data(), 5), 0);
  expect_equal(field_tier_4072fc(object.data(), 0xffffffffU), 0);

  object.fill(0xcc);
  put_u32(object, 0x64, 0xa1b2c3d4U);
  expect_equal(field_u32_451c19(object.data()), 0xa1b2c3d4U);
  initialize_primary_checkerboard_451c2a(object.data(), 0x123456a5U);
  expect_byte(object, 0x6c, 0xa5);
  expect_byte(object, 0x6f, 0xa5);
  expect_byte(object, 0x70, 0x00);
  expect_byte(object, 0x6f + 0x30 + 1, 0xa5);
  expect_byte(object, 0x6f + 0x8ff, 0xa5);

  object.fill(0xcc);
  initialize_secondary_checkerboard_451cea(object.data(), 0);
  expect_byte(object, 0x6d, 0x00);
  expect_byte(object, 0x96f, 0x1f);
  expect_byte(object, 0x970, 0x00);
  expect_byte(object, 0x96f + 0x30 + 1, 0x1f);
  expect_byte(object, 0x96f + 0x8ff, 0x1f);
  initialize_secondary_checkerboard_451cea(object.data(), 0x1234565aU);
  expect_byte(object, 0x6d, 0x5a);
  expect_byte(object, 0x96f, 0x5a);
  expect_byte(object, 0x970, 0x00);

  if (clear_first_u32_403320(object.data()) != object.data()) std::abort();
  expect_byte(object, 0x00, 0x00);
  expect_byte(object, 0x03, 0x00);
  expect_byte(object, 0x04, 0xcc);

  store_u16_42aa40(object.data(), 0xa1b2c3d4U);
  expect_byte(object, 0x08, 0xd4);
  expect_byte(object, 0x09, 0xc3);
  expect_byte(object, 0x0a, 0xcc);

  std::uint32_t clamped_value = 0;
  put_u32(object, 0x0c, 100U);
  add_to_clamped_value_40dbed(object.data(), 23U);
  std::memcpy(&clamped_value, object.data() + 0x0c, sizeof(clamped_value));
  expect_equal(clamped_value, 123U);
  put_u32(object, 0x0c, 999998U);
  add_to_clamped_value_40dbed(object.data(), 10U);
  std::memcpy(&clamped_value, object.data() + 0x0c, sizeof(clamped_value));
  expect_equal(clamped_value, 999999U);
  put_u32(object, 0x0c, 0xfffffffeU);
  add_to_clamped_value_40dbed(object.data(), 10U);
  std::memcpy(&clamped_value, object.data() + 0x0c, sizeof(clamped_value));
  expect_equal(clamped_value, 8U);

  put_u32(object, 0x0c, 100U);
  subtract_from_clamped_value_40dc23(object.data(), 40U);
  std::memcpy(&clamped_value, object.data() + 0x0c, sizeof(clamped_value));
  expect_equal(clamped_value, 60U);
  subtract_from_clamped_value_40dc23(object.data(), 60U);
  std::memcpy(&clamped_value, object.data() + 0x0c, sizeof(clamped_value));
  expect_equal(clamped_value, 0U);
  put_u32(object, 0x0c, 40U);
  subtract_from_clamped_value_40dc23(object.data(), 50U);
  std::memcpy(&clamped_value, object.data() + 0x0c, sizeof(clamped_value));
  expect_equal(clamped_value, 0U);

  object.fill(0xcc);
  object[0x13 + 5 * 3] = 0x21;
  object[0x14 + 5 * 3] = 0x22;
  object[0x15 + 5 * 3] = 0x23;
  expect_equal(find_packed_triplet_40d6bf(object.data(), 0x00232221U), 5U);
  expect_equal(find_packed_triplet_40d6bf(object.data(), 0x00242221U), 200U);

  object.fill(0xff);
  expect_equal(triplet_table_has_free_entry_40d931(object.data()), 1U);
  for (std::uint32_t index = 0; index < 200; ++index) {
    object[0x13 + index * 3] = 0;
  }
  expect_equal(triplet_table_has_free_entry_40d931(object.data()), 0U);
  object[0x13 + 199 * 3] = 0xff;
  expect_equal(triplet_table_has_free_entry_40d931(object.data()), 1U);

  object[0x00] = 0x34;
  object[0x01] = 0x12;
  write_global_4b0770(0x0800U);
  enable_global_triplet_bits_40dba3(object.data(), 0xa1b20500U);
  expect_equal(read_global_4b0770(), 0x1734U);
  disable_global_triplet_bits_40dbc6(object.data(), 0x11220300U);
  expect_equal(read_global_4b0770(), 0x1034U);

  store_indexed_u32_4184d1(object.data(), 3, 0x11223344U);
  std::uint32_t value = 0;
  std::memcpy(&value, object.data() + 0x44, sizeof(value));
  expect_equal(value, 0x11223344U);

  store_u32_4184eb(object.data(), 0x55667788U);
  expect_equal(field_u32_418504(object.data()), 0x55667788U);
  store_u32_418518(object.data(), 0x99aabbccU);
  expect_equal(field_u32_418531(object.data()), 0x99aabbccU);
  put_u32(object, 0x520, 0x76543210U);
  expect_equal(field_u32_44f920(object.data()), 0x76543210U);
  store_u8_451ea0(object.data(), 0xa1b2c3e9U);
  expect_equal(field_u8_451eb9(object.data()), 0xe9U);
  store_u32_455d6a(object.data(), 0x13579bdfU);
  expect_byte(object, 0x1b78, 0xdf);
  expect_byte(object, 0x1b7b, 0x13);
  store_u16_42af50(object.data(), 0xa1b2d4c3U);
  expect_byte(object, 0x2e, 0xc3);
  expect_byte(object, 0x2f, 0xd4);
  put_u32(object, 0x24, 7);
  put_u32(object, 0x28, 9);
  expect_equal(product_fields_4036c0(object.data()), 63);
  expect_equal(record_divisor_40be7d(0x004a1bb0U), 1);
  expect_equal(record_divisor_40be7d(0x004a1b67U), 0);
  expect_equal(record_stride_45d415(0xffffffffU), 0xffffffc1U);
  object[0x07] = 0xff;
  increment_byte_418e30(object.data());
  expect_byte(object, 0x07, 0x00);
  object[0x08] = 0x5a;
  expect_equal(indexed_byte_472c30(object.data(), 0), 0x5aU);
  store_indexed_u32_45f810(object.data(), 3, 0x2468ace0U);
  std::memcpy(&value, object.data() + 0x98, sizeof(value));
  expect_equal(value, 0x2468ace0U);

  put_u32(object, 0x00, 0xa1b2d000U);
  expect_equal(high_nibble_42a930(object.data()), 0xd000U);
  expect_equal(nonnegative_472dc0(0x80000000U), 0);
  expect_equal(nonnegative_472dc0(0), 1);
  expect_equal(nonnegative_472dc0(0x7fffffffU), 1);

  put_u32(object, 0x10, 0xffffffffU);
  put_u32(object, 0x14, 0xffffffffU);
  object[0x18] = 0xcc;
  if (clear_u32_pair_41f980(object.data()) != object.data()) std::abort();
  expect_byte(object, 0x10, 0x00);
  expect_byte(object, 0x17, 0x00);
  expect_byte(object, 0x18, 0xcc);

  put_u32(object, 0x00, 0xffffffffU);
  put_u32(object, 0x04, 0xffffffffU);
  if (initialize_u32_pair_474ac0(object.data()) != object.data()) std::abort();
  expect_byte(object, 0x00, 0xff);
  expect_byte(object, 0x03, 0xff);
  expect_byte(object, 0x04, 0x00);
  expect_byte(object, 0x07, 0x00);
  expect_byte(object, 0x08, 0x5a);

  object.fill(0xcc);
  set_differential_global_value(0x004abf9cU, 0xa5a5a5a5U);
  if (initialize_eight_records_43327a(object.data()) != object.data()) {
    std::abort();
  }
  for (std::uint32_t index = 0; index < 8; ++index) {
    const std::size_t offset = index * 0x0cU;
    expect_byte(object, offset, 0xff);
    expect_byte(object, offset + 1, 0xff);
    expect_byte(object, offset + 2, 0x00);
    expect_byte(object, offset + 3, 0x00);
    for (std::size_t tail = 4; tail < 0x0c; ++tail) {
      expect_byte(object, offset + tail, 0x00);
    }
  }
  std::memcpy(&value, object.data() + 0x60, sizeof(value));
  expect_equal(value, 8U);
  std::memcpy(&value, object.data() + 0x64, sizeof(value));
  expect_equal(value, 0x170U);
  std::memcpy(&value, object.data() + 0x68, sizeof(value));
  expect_equal(value, 1U);
  expect_byte(object, 0x6c, 0xcc);
  expect_equal(global_state_snapshot().value_4abf9c, 0U);

  object.fill(0xcc);
  if (initialize_u32_pair_40b73e(object.data(), 0x11223344U,
                                 0xa1b2c3d4U) != object.data()) {
    std::abort();
  }
  std::memcpy(&value, object.data() + 0x00, sizeof(value));
  expect_equal(value, 0x11223344U);
  std::memcpy(&value, object.data() + 0x04, sizeof(value));
  expect_equal(value, 0xa1b2c3d4U);
  expect_byte(object, 0x08, 0xcc);

  object[0x07] = 0xff;
  expect_equal(unsigned_byte_half_40d28f(object.data()), 0x7fU);
  object[0x00] = 0x34;
  object[0x01] = 0x12;
  expect_equal(word_mask_nonzero_40db83(object.data(), nullptr, 0x0200U), 1U);
  expect_equal(word_mask_nonzero_40db83(object.data(), nullptr, 0x1234U), 1U);
  expect_equal(word_mask_nonzero_40db83(object.data(), nullptr, 0x0800U), 0U);

  object.fill(0xcc);
  expect_equal(initialize_fields_41023c(object.data()), 1U);
  expect_byte(object, 0x04, 0x00);
  expect_byte(object, 0x07, 0x00);
  expect_byte(object, 0x08, 0x00);
  expect_byte(object, 0x0b, 0x00);
  expect_byte(object, 0x0c, 0xcc);
  expect_byte(object, 0x10, 0xff);
  expect_byte(object, 0x11, 0xff);
  expect_byte(object, 0x12, 0xcc);
  expect_byte(object, 0x14, 0xff);
  expect_byte(object, 0x17, 0xff);
  expect_byte(object, 0x18, 0xcc);

  object.fill(0xcc);
  if (initialize_fields_410910(object.data()) != object.data()) std::abort();
  expect_byte(object, 0x00, 0xff);
  expect_byte(object, 0x07, 0xff);
  expect_byte(object, 0x08, 0x00);
  expect_byte(object, 0x0b, 0x00);
  expect_byte(object, 0x0c, 0xff);
  expect_byte(object, 0x0d, 0xff);
  expect_byte(object, 0x0e, 0xcc);
  expect_byte(object, 0x10, 0xff);
  expect_byte(object, 0x13, 0xff);
  expect_byte(object, 0x14, 0xcc);

  object.fill(0xcc);
  expect_equal(initialize_three_461448(object.data(), 0x11111111U,
                                       0x22222222U, 0x33333333U),
               0x22222222U);
  std::memcpy(&value, object.data() + 0x00, sizeof(value));
  expect_equal(value, 0x11111111U);
  std::memcpy(&value, object.data() + 0x04, sizeof(value));
  expect_equal(value, 0x22222222U);
  std::memcpy(&value, object.data() + 0x08, sizeof(value));
  expect_equal(value, 0x33333333U);

  object.fill(0xcc);
  if (initialize_three_4624a4(object.data(), 0x44444444U, 0x55555555U) !=
      object.data()) {
    std::abort();
  }
  std::memcpy(&value, object.data() + 0x00, sizeof(value));
  expect_equal(value, 0);
  std::memcpy(&value, object.data() + 0x04, sizeof(value));
  expect_equal(value, 0x44444444U);
  std::memcpy(&value, object.data() + 0x08, sizeof(value));
  expect_equal(value, 0x55555555U);

  object.fill(0xcc);
  if (clear_u32_5_47c260(object.data()) != object.data()) std::abort();
  expect_byte(object, 0x00, 0x00);
  expect_byte(object, 0x03, 0x00);
  expect_byte(object, 0x04, 0xcc);
  expect_byte(object, 0x08, 0x00);
  expect_byte(object, 0x0b, 0x00);
  expect_byte(object, 0x0c, 0x00);
  expect_byte(object, 0x0f, 0x00);
  expect_byte(object, 0x10, 0x00);
  expect_byte(object, 0x13, 0x00);
  expect_byte(object, 0x14, 0x00);
  expect_byte(object, 0x17, 0x00);
  expect_byte(object, 0x18, 0xcc);

  std::array<std::uint8_t, 16> indirect{};
  for (std::size_t index = 0; index < indirect.size(); ++index) {
    indirect[index] = static_cast<std::uint8_t>(index * 11U + 5U);
  }
  object.fill(0xcc);
  auto indirect_address =
      reinterpret_cast<std::uintptr_t>(indirect.data());
  std::memcpy(object.data() + 0x0c, &indirect_address,
              sizeof(indirect_address));
  expect_equal(byte_from_object_pointer_40fd82(object.data(), 0),
               indirect[0]);
  expect_equal(byte_from_object_pointer_40fd82(object.data(), 15),
               indirect[15]);

  object[0x2e] = 0x11;
  object[0x2f] = 0x22;
  object[0x30] = 0x33;
  object[0x31] = 0x44;
  std::array<std::uint8_t, 4> copied_bytes{0xcc, 0xcc, 0xcc, 0xcc};
  if (copy_three_40e030(object.data(), copied_bytes.data(), 0) !=
      copied_bytes.data()) {
    std::abort();
  }
  expect_equal(copied_bytes[0], 0x11);
  expect_equal(copied_bytes[1], 0x22);
  expect_equal(copied_bytes[2], 0x33);
  expect_equal(copied_bytes[3], 0xcc);

  object[0x09] = 0x34;
  object[0x0a] = 0x12;
  std::array<std::uint8_t, 4> copied_word{0xcc, 0xcc, 0xcc, 0xcc};
  auto* copied_word_start =
      reinterpret_cast<std::uint16_t*>(copied_word.data());
  if (copy_word_43b490(object.data(), copied_word_start) !=
      copied_word_start) {
    std::abort();
  }
  expect_equal(copied_word[0], 0x34);
  expect_equal(copied_word[1], 0x12);
  expect_equal(copied_word[2], 0xcc);

  const std::array<std::uint32_t, 4> indirect_words = {
      0x11223344U, 0xa1b2c3d4U, 0x01020304U, 0xdeadbeefU,
  };
  indirect_address =
      reinterpret_cast<std::uintptr_t>(indirect_words.data());
  std::memcpy(object.data() + 0x00, &indirect_address,
              sizeof(indirect_address));
  expect_equal(u32_from_object_pointer_45f830(object.data(), 2),
               0x01020304U);

  const std::array<std::uint32_t, 5> copied_words = {
      0x11223344U, 0x55667788U, 0x99aabbccU, 0xddeeff00U, 0x10203040U,
  };
  object.fill(0xcc);
  copy_u32_5_from_40fc1a(object.data(), copied_words.data());
  expect_byte(object, 0x03, 0xcc);
  expect_byte(object, 0x04, 0x44);
  expect_byte(object, 0x14, 0x40);
  expect_byte(object, 0x17, 0x10);
  expect_byte(object, 0x18, 0xcc);
  std::array<std::uint32_t, 5> copied_words_output{};
  copy_u32_5_to_40fc66(object.data(), copied_words_output.data());
  for (std::size_t index = 0; index < copied_words.size(); ++index) {
    expect_equal(copied_words_output[index], copied_words[index]);
  }

  object.fill(0xcc);
  store_word_pair_426759(object.data(), 0xa1b2c3d4U, 0x10203040U);
  expect_byte(object, 0x38, 0xd4);
  expect_byte(object, 0x3b, 0xa1);
  expect_byte(object, 0x3c, 0x40);
  expect_byte(object, 0x3f, 0x10);

  object.fill(0xcc);
  store_word_pair_42ae60(object.data(), 0xa1b2c3d4U, 0xd4c3b2a1U);
  expect_byte(object, 0x1d, 0xcc);
  expect_byte(object, 0x1e, 0xd4);
  expect_byte(object, 0x1f, 0xc3);
  expect_byte(object, 0x20, 0xa1);
  expect_byte(object, 0x21, 0xb2);
  expect_byte(object, 0x22, 0xcc);

  std::array<std::uint16_t, 2> words{};
  copy_word_pair_42ae90(object.data(), &words[0], &words[1]);
  expect_equal(words[0], 0xc3d4U);
  expect_equal(words[1], 0xb2a1U);
  store_word_pair_42aec0(object.data(), 0x11223344U, 0x55667788U);
  expect_byte(object, 0x22, 0x44);
  expect_byte(object, 0x23, 0x33);
  expect_byte(object, 0x24, 0x88);
  expect_byte(object, 0x25, 0x77);
  object[0x1e] = 0x34;
  object[0x1f] = 0x12;
  object[0x20] = 0x78;
  object[0x21] = 0x56;
  copy_word_pair_42b040(object.data());
  expect_byte(object, 0x22, 0x34);
  expect_byte(object, 0x23, 0x12);
  expect_byte(object, 0x24, 0x78);
  expect_byte(object, 0x25, 0x56);

  put_u32(object, 0x38, 0);
  expect_equal(indexed_u32_nonzero_4184b2(object.data(), 0), 0);
  put_u32(object, 0x38, 1);
  expect_equal(indexed_u32_nonzero_4184b2(object.data(), 0), 1);
  object[0x05] = 0;
  expect_equal(byte_is_zero_43ff54(object.data()), 1);
  object[0x05] = 1;
  expect_equal(byte_is_zero_43ff54(object.data()), 0);
  object[0x16] = 0;
  expect_equal(byte_nonzero_474330(object.data()), 0);
  object[0x16] = 0xff;
  expect_equal(byte_nonzero_474330(object.data()), 1);
  object[0x78] = 0;
  expect_equal(byte_nonzero_41c390(object.data()), 0);
  object[0x78] = 0x80;
  expect_equal(byte_nonzero_41c390(object.data()), 1);

  expect_equal(word_divide_by_8_42787c(0xffffU), 0x1fffU);
  expect_equal(word_divide_by_8_42787c(0xfff8U), 0x1fffU);
  expect_equal(word_divide_by_8_42787c(8), 1);
  expect_equal(word_divide_by_8_42787c(0x8000U), 0x1000U);
  expect_equal(unsigned_remainder_45d3f4(0xffffffffU), 0x15fU);
  expect_equal(saturating_byte_sum_47fab5(0x120, 0x34, 0x80), 0x54U);
  expect_equal(saturating_byte_sum_47fab5(0xff, 0xff, 0x10), 0x10U);
  expect_equal(extended_ascii_range_47fc3c(0x7f), 0);
  expect_equal(extended_ascii_range_47fc3c(0x80), 1);
  expect_equal(extended_ascii_range_47fc3c(0xfe), 1);
  expect_equal(extended_ascii_range_47fc3c(0xff), 0);

  expect_equal(argument_is_zero_426886(0), 1);
  expect_equal(argument_is_zero_426886(1), 0);
  expect_equal(signed_saturating_sum_47fa89(5, 5, 7), 7);
  expect_equal(signed_saturating_sum_47fa89(5, 5, 20), 10);
  expect_equal(unsigned_saturating_subtract_47fa9e(10, 3), 7);
  expect_equal(unsigned_saturating_subtract_47fa9e(3, 3), 0);
  expect_equal(unsigned_saturating_subtract_47fa9e(2, 3), 0);
  expect_equal(byte_saturating_subtract_47fad0(0x150, 0x34), 0x1c);
  expect_equal(byte_saturating_subtract_47fad0(3, 5), 0);

  put_u32(object, 0x00, 0);
  expect_equal(first_u32_is_zero_41a0a4(object.data()), 1);
  put_u32(object, 0x00, 1);
  expect_equal(first_u32_is_zero_41a0a4(object.data()), 0);
  put_u32(object, 0x28, 1);
  expect_equal(field_u32_equals_1_426317(object.data()), 1);
  put_u32(object, 0x28, 3);
  expect_equal(field_u32_equals_3_426334(object.data()), 1);
  put_u32(object, 0x30, 2);
  expect_equal(field_u32_equals_2_426351(object.data()), 1);
  put_u32(object, 0x30, 4);
  expect_equal(field_u32_equals_4_42636e(object.data()), 1);
  put_u32(object, 0x28, 5);
  expect_equal(field_u32_equals_5_42638b(object.data()), 1);
  put_u32(object, 0x30, 6);
  expect_equal(field_u32_equals_6_4263a8(object.data()), 1);

  object[0x0e] = 0xcc;
  store_byte_if_at_most_seven_442669(object.data(), 7);
  expect_byte(object, 0x0e, 7);
  object[0x0e] = 0xcc;
  store_byte_if_at_most_seven_442669(object.data(), 8);
  expect_byte(object, 0x0e, 0xcc);
  put_u32(object, 0x04, 0x11223344);
  put_u32(object, 0x08, 0x55667788);
  copy_u32_pair_455719(object.data());
  std::uint32_t copied = 0;
  std::memcpy(&copied, object.data() + 0x48, sizeof(copied));
  expect_equal(copied, 0x11223344);
  std::memcpy(&copied, object.data() + 0x4c, sizeof(copied));
  expect_equal(copied, 0x55667788);

  const char sample[] = {0x61, 0x62, 0x63, 0};
  expect_equal(string_length_47fc5a(sample), 3);
  std::array<char, 8> copied_text{};
  if (string_copy_47fc7d(copied_text.data(), sample) != copied_text.data()) {
    std::abort();
  }
  expect_equal(copied_text[0], 0x61);
  expect_equal(copied_text[3], 0);

  expect_equal(static_cast<std::uint32_t>(pointer_offset_461c70(object.data())),
               static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(object.data()) + 0x508));

  object[0x40] = 1;
  object[0x58] = 0;
  expect_equal(state_allows_action_403262(object.data()), 1);
  object[0x40] = 2;
  expect_equal(state_allows_action_403262(object.data()), 0);
  object[0x40] = 3;
  expect_equal(state_allows_action_403262(object.data()), 1);
  object[0x58] = 1;
  object[0x40] = 2;
  expect_equal(state_allows_action_403262(object.data()), 0);

  object.fill(0xcc);
  if (initialize_render_state_403420(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x00, 0x00);
  expect_byte(object, 0x04, 0x32);
  expect_byte(object, 0x07, 0x00);
  expect_byte(object, 0x08, 0x00);
  expect_byte(object, 0x0b, 0x00);
  expect_byte(object, 0x0c, 0x00);
  expect_byte(object, 0x0f, 0x00);
  expect_byte(object, 0x10, 0x00);
  expect_byte(object, 0x11, 0xcc);

  object.fill(0xcc);
  if (initialize_palette_state_403600(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x00, 0xff);
  expect_byte(object, 0x03, 0x10);
  expect_byte(object, 0x04, 0x00);
  expect_byte(object, 0x0f, 0x00);
  expect_byte(object, 0x10, 0x00);
  expect_byte(object, 0x11, 0xcc);

  for (const auto state : {0U, 0x26U, 0x27U, 0x34U, 0x35U, 0xffU}) {
    object[0x2b] = static_cast<std::uint8_t>(state);
    const auto expected = state <= 0x26U ? state / 3U
        : (state < 0x35U ? state - 0x1aU : 0x1bU);
    expect_equal(class_from_state_4077d0(object.data()), expected);
  }

  object.fill(0xcc);
  store_indexed_triplet_407d78(object.data(), 0x101U, 0x11U, 0x22U, 0x33U);
  expect_byte(object, 0x31, 0x11);
  expect_byte(object, 0x32, 0x22);
  expect_byte(object, 0x33, 0x33);
  store_indexed_triplet_40d4a7(object.data(), 0x102U, 0x44U, 0x55U, 0x66U);
  expect_byte(object, 0x19, 0x44);
  expect_byte(object, 0x1a, 0x55);
  expect_byte(object, 0x1b, 0x66);
  fill_indexed_triplet_ff_40d4f3(object.data(), 0x103U);
  expect_byte(object, 0x1c, 0xff);
  expect_byte(object, 0x1d, 0xff);
  expect_byte(object, 0x1e, 0xff);

  object.fill(0xcc);
  put_u32(object, 0x04, 4);
  object[0x0a] = 0x18;
  object[0x0b] = 0x17;
  object[0x0c] = 0x19;
  put_u32(object, 0x108, 4);
  object[0x28] = 0x28;
  object[0x29] = 0x29;
  object[0x2a] = 0x2a;
  expect_equal(find_indexed_byte_45d2bd(object.data(), 0x17), 1);
  expect_equal(find_indexed_byte_45d2bd(object.data(), 0x20), 0xff);
  expect_equal(find_indexed_byte_45d305(object.data(), 0x2a), 2);
  expect_equal(find_indexed_byte_45d305(object.data(), 0x30), 0xff);

  object.fill(0xcc);
  if (initialize_window_state_474a70(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x00, 0x01);
  expect_byte(object, 0x04, 0xff);
  expect_byte(object, 0x08, 0x44);
  expect_byte(object, 0x09, 0xcc);
  expect_byte(object, 0x0c, 0x00);
  expect_byte(object, 0x10, 0x00);
  expect_byte(object, 0x20, 0xff);
  expect_byte(object, 0x21, 0xff);
  expect_byte(object, 0x22, 0x00);
  expect_byte(object, 0x24, 0xcc);

  object.fill(0xcc);
  initialize_rectangle_42fab0(object.data(), 0x20000001U, 0x11223344U,
                              0x40000002U, 0x55667788U, 0x99aabbccU,
                              0xddeeU, 0xff00U);
  expect_byte(object, 0x00, 0x08);
  expect_byte(object, 0x04, 0x44);
  expect_byte(object, 0x08, 0x10);
  expect_byte(object, 0x0c, 0x88);
  expect_byte(object, 0x10, 0xcc);
  expect_byte(object, 0x14, 0xee);
  expect_byte(object, 0x15, 0x00);
  expect_byte(object, 0x16, 0xcc);

  object.fill(0xcc);
  if (initialize_seven_dwords_40b830(object.data()) != object.data()) {
    std::abort();
  }
  for (std::size_t offset = 0; offset < 0x1c; ++offset) {
    expect_byte(object, offset, 0x00);
  }
  expect_byte(object, 0x1c, 0xcc);

  object.fill(0xcc);
  put_u32(object, 0x18, 0x12345678);
  expect_equal(find_stride_twelve_entry_432aa1(object.data(), 0x12345678), 2);
  expect_equal(find_stride_twelve_entry_432aa1(object.data(), 0x87654321), 0xff);

  object.fill(0x00);
  expect_equal(any_nonzero_byte_40d9ee(object.data()), 0);
  object[0x26b + 0x10] = 1;
  expect_equal(any_nonzero_byte_40d9ee(object.data()), 1);

  object.fill(0xcc);
  clear_list_state_45d7f4(object.data());
  expect_byte(object, 0x28, 0xff);
  expect_byte(object, 0x36, 0xff);
  expect_byte(object, 0x37, 0xcc);
  expect_byte(object, 0x8c, 0x00);
  expect_byte(object, 0x103, 0x00);
  expect_byte(object, 0x104, 0xcc);
  expect_byte(object, 0x108, 0x00);
  expect_byte(object, 0x10b, 0x00);
  expect_byte(object, 0x10c, 0xcc);

  object.fill(0xcc);
  clear_six_stride_state_473179(object.data());
  expect_byte(object, 0x00, 0x00);
  expect_byte(object, 0x14, 0x00);
  expect_byte(object, 0x18, 0x00);
  expect_byte(object, 0x2c, 0x00);
  expect_byte(object, 0x30, 0x00);
  expect_byte(object, 0x74, 0x00);
  expect_byte(object, 0x78, 0x00);
  expect_byte(object, 0x79, 0xcc);

  object.fill(0xcc);
  object[0x15] = 0x10;
  object[0x16] = 0x11;
  object[0x17] = 0x12;
  object[0x18] = 0x13;
  object[0x19] = 0x14;
  put_u32(object, 0x1c, 0xa1b2c3d4);
  object[0x20] = 0x20;
  expect_equal(selector_byte_or_word_406d87(object.data(), 0x100), 0x10);
  expect_equal(selector_byte_or_word_406d87(object.data(), 4), 0x14);
  expect_equal(selector_byte_or_word_406d87(object.data(), 5), 0xa1b2c3d4);
  expect_equal(selector_byte_or_word_406d87(object.data(), 6), 0x20);
  expect_equal(selector_byte_or_word_406d87(object.data(), 7), 0);

  object.fill(0xcc);
  if (initialize_selector_word_42aa80(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x00, 0x00);
  expect_byte(object, 0x01, 0x30);
  expect_byte(object, 0x02, 0xcc);
  expect_byte(object, 0x03, 0xcc);
  expect_byte(object, 0x04, 0x00);
  expect_byte(object, 0x05, 0xcc);

  object[0x21] = 0x81;
  object[0x25] = 0x7f;
  expect_equal(doubled_selector_byte_40709a(object.data(), 0, 0), 0x81);
  expect_equal(doubled_selector_byte_40709a(object.data(), 0, 1), 0x02);
  expect_equal(doubled_selector_byte_40709a(object.data(), 4, 0), 0x7f);
  expect_equal(doubled_selector_byte_40709a(object.data(), 5, 1), 0);
  const auto selector_snapshot = object;
  expect_equal(query_doubled_selector_0_41de30(object.data(), 0), 0x81U);
  expect_equal(query_doubled_selector_1_41de70(object.data(), 1), 0x98U);
  expect_equal(query_doubled_selector_2_41deb0(object.data(), 0), 0xccU);
  expect_equal(query_doubled_selector_4_41def0(object.data(), 1), 0xfeU);
  expect_equal(query_doubled_selector_3_41df30(object.data(), 0), 0xccU);
  if (object != selector_snapshot) std::abort();

  object.fill(0x00);
  const char mixed[] = {'a', '1', 'b', '2', 'c', '\0'};
  std::memcpy(object.data() + 8, mixed, sizeof(mixed));
  auto* nondigits = copy_nondigits_407757(object.data());
  if (nondigits != object.data() + 0x37) std::abort();
  expect_byte(object, 0x37, 'a');
  expect_byte(object, 0x38, 'b');
  expect_byte(object, 0x39, 'c');
  expect_byte(object, 0x3a, 0x00);

  std::array<std::uint8_t, 4> source{1, 9, 2, 9};
  std::array<std::uint8_t, 4> output{0xaa, 0xbb, 0xcc, 0xdd};
  masked_byte_copy_430a07(output.data(), source.data(), 2, 2, 9);
  expect_equal(output[0], 9);
  expect_equal(output[1], 0xbb);
  expect_equal(output[2], 9);
  expect_equal(output[3], 0xdd);
  expect_equal(source[0], 1);
  expect_equal(source[3], 9);

  object.fill(0x00);
  put_u32(object, 0x04, 0x30);
  put_u32(object, 0x08, 0x70);
  put_u32(object, 0x0c, 0x10);
  put_u32(object, 0x10, 0x30);
  expect_equal(clamped_progress_4742c0(object.data(), 0x70), 24);
  expect_equal(clamped_progress_4742c0(object.data(), 0x100), 32);

  std::array<std::uint8_t, 0x30> nested{};
  std::memcpy(object.data(), nested.data(), sizeof(nested));
  put_u32(object, 0x00, 0);
  expect_equal(nested_allocation_size_409c47(object.data()), 0);
  const auto nested_address =
      reinterpret_cast<std::uintptr_t>(nested.data());
  std::memcpy(object.data() + 0x00, &nested_address, sizeof(nested_address));
  const std::uint32_t nested_width_bytes = 10;
  const std::uint32_t nested_rows = 7;
  const std::uint16_t nested_width = 3;
  const std::uint32_t zero_size = 0;
  std::memcpy(nested.data() + 0x04, &nested_width_bytes, sizeof(nested_width_bytes));
  std::memcpy(nested.data() + 0x08, &nested_rows, sizeof(nested_rows));
  std::memcpy(nested.data() + 0x0e, &nested_width, sizeof(nested_width));
  std::memcpy(nested.data() + 0x14, &zero_size, sizeof(zero_size));
  expect_equal(nested_allocation_size_409c47(object.data()), 28);
  const std::uint32_t explicit_size = 123;
  std::memcpy(nested.data() + 0x14, &explicit_size, sizeof(explicit_size));
  expect_equal(nested_allocation_size_409c47(object.data()), 123);

  object.fill(0x00);
  put_u32(object, 0x108, 16);
  object[0x28 + 9] = 0x5a;
  expect_equal(grid_byte_45c614(object.data(), 0x32, 0x40), 0x5a);
  expect_equal(grid_byte_45c614(object.data(), 0x190, 0), 0xff);
  expect_equal(grid_byte_45c614(object.data(), 0, 0x80), 0xff);
  put_u32(object, 0x108, 9);
  expect_equal(grid_byte_45c614(object.data(), 0x32, 0x40), 0xff);

  std::array<char, 24> appended{'a', 'b', 'c', '\0'};
  append_decimal_42f090(appended.data(), 0);
  expect_equal(appended[3], '0');
  expect_equal(appended[4], 0);
  append_decimal_42f090(appended.data(), 99999999U);
  expect_equal(appended[4], '9');
  expect_equal(appended[11], '9');
  expect_equal(appended[12], 0);

  std::array<std::uint8_t, 8> palette{0x12, 0x00, 0x1f, 0xee,
                                      0x12, 0x1f, 0x28, 0x3a};
  transform_palette_bytes_42e42b(palette.data(), 2, 2, 1);
  expect_equal(palette[0], 0x12);
  expect_equal(palette[1], 0x28);
  expect_equal(palette[2], 0x28);
  expect_equal(palette[3], 0x28);
  transform_palette_bytes_42e42b(palette.data() + 4, 2, 2, 0);
  expect_equal(palette[4], 0x3a);
  expect_equal(palette[5], 0x12);
  expect_equal(palette[6], 0x3a);
  expect_equal(palette[7], 0x3a);

  object.fill(0xcc);
  const std::int16_t imported[5] = {-2, -3, 0x1234, -5, -6};
  expect_equal(import_short_fields_410506(object.data(), nullptr), 0x400);
  expect_equal(import_short_fields_410506(object.data(), imported), 10);
  expect_byte(object, 0x04, 0xfe);
  expect_byte(object, 0x07, 0xff);
  expect_byte(object, 0x08, 0xfd);
  expect_byte(object, 0x10, 0x34);
  expect_byte(object, 0x11, 0x12);
  expect_byte(object, 0x14, 0xfb);
  expect_byte(object, 0x24, 0xfa);

  put_u32(object, 0x04, 0x11223344);
  put_u32(object, 0x08, 0x55667788);
  object[0x10] = 0xaa;
  object[0x11] = 0xbb;
  put_u32(object, 0x14, 0xccddeeff);
  put_u32(object, 0x24, 0x01020304);
  std::array<std::uint16_t, 5> exported{};
  expect_equal(export_short_fields_410470(object.data(), nullptr), 0x400);
  expect_equal(export_short_fields_410470(object.data(), exported.data()), 10);
  expect_equal(exported[0], 0x3344);
  expect_equal(exported[1], 0x7788);
  expect_equal(exported[2], 0xbbaa);
  expect_equal(exported[3], 0xeeff);
  expect_equal(exported[4], 0x0304);

  std::array<std::uint8_t, 12> rows{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
  reverse_rows_41ed5c(rows.data(), 4, 3);
  expect_equal(rows[0], 8);
  expect_equal(rows[3], 11);
  expect_equal(rows[4], 4);
  expect_equal(rows[7], 7);
  expect_equal(rows[8], 0);
  expect_equal(rows[11], 3);

  object.fill(0xcc);
  object[0x13 + 5 * 3] = 0x81;
  object[0x14 + 5 * 3] = 0x82;
  object[0x15 + 5 * 3] = 0x83;
  expect_equal(find_triplet_40d623(object.data(), 0x81, 0x82, 0x83), 5);
  expect_equal(find_triplet_40d623(object.data(), 0x81, 0x82, 0x84), 200);

  object.fill(0xcc);
  if (initialize_surface_state_41f8e0(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x08, 0x00);
  expect_byte(object, 0x10, 0x40);
  expect_byte(object, 0x11, 0x01);
  expect_byte(object, 0x18, 0x40);
  expect_byte(object, 0x19, 0x01);
  expect_byte(object, 0x1c, 0xf0);
  expect_byte(object, 0x20, 0x00);
  expect_byte(object, 0x3c, 0x00);
  expect_byte(object, 0x40, 0xcc);

  object.fill(0xcc);
  std::array<std::uint8_t, 32> prefix{};
  for (std::size_t index = 0; index < prefix.size(); ++index) {
    prefix[index] = static_cast<std::uint8_t>(index + 1);
  }
  auto* prefix_end = copy_record_prefix_4093ef(object.data(), prefix.data());
  if (prefix_end != prefix.data() + 27) std::abort();
  for (std::size_t index = 0; index < 27; ++index) {
    expect_byte(object, index, static_cast<std::uint8_t>(index + 1));
  }
  expect_byte(object, 27, 0xcc);

  object.fill(0x00);
  put_u32(object, 0x04, 28);
  object[0x0a + 8] = 0x77;
  expect_equal(grid_byte_45c57a(object.data(), 8 + 0x38, 8 + 0x48), 0x77);
  expect_equal(grid_byte_45c57a(object.data(), 8 + 7 * 0x38, 8), 0xff);
  expect_equal(grid_byte_45c57a(object.data(), 8, 8 + 4 * 0x48), 0xff);
  put_u32(object, 0x04, 8);
  expect_equal(grid_byte_45c57a(object.data(), 8 + 0x38, 8 + 0x48), 0xff);

  object[0x11] = 0x11;
  if (!nested_state_band_is_not_three_40c72a(object.data()) ||
      !nested_state_band_is_below_two_40c74c(object.data()) ||
      !nested_early_state_flag_40c76e(object.data())) {
    std::abort();
  }
  object[0x11] = 0x12;
  if (!nested_state_band_is_not_three_40c72a(object.data()) ||
      nested_state_band_is_below_two_40c74c(object.data()) ||
      nested_early_state_flag_40c76e(object.data())) {
    std::abort();
  }
  object[0x11] = 0x3f;
  if (nested_state_band_is_not_three_40c72a(object.data()) ||
      nested_state_band_is_below_two_40c74c(object.data()) ||
      nested_early_state_flag_40c76e(object.data())) {
    std::abort();
  }
  object[0x11] = 0x10;
  if (nested_early_state_flag_40c76e(object.data())) std::abort();

  object.fill(0);
  object[0] = 4;
  const auto object_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object.data()));
  for (std::uint32_t index = 0; index < 4; ++index) {
    put_u32(object, 0x14U + index * 4U,
            object_address + 0x240U + index * 0x20U);
  }
  object[0x250] = 2;
  object[0x270] = 3;
  object[0x290] = 2;
  object[0x2b0] = 1;
  expect_equal(selection_state_allowed_4031e8(object.data(), 0), 0);
  expect_equal(selection_state_allowed_4031e8(object.data(), 1), 1);
  expect_equal(selection_state_allowed_4031e8(object.data(), 2), 0);
  expect_equal(selection_state_allowed_4031e8(object.data(), 3), 0);
  expect_equal(selection_state_allowed_4031e8(object.data(), 4), 0);
  object[0x250] = 3;
  expect_equal(selection_state_allowed_4031e8(object.data(), 0), 1);
  object[0x250] = 2;
  object[0x250] = 1;
  expect_equal(selection_state_allowed_4031e8(object.data(), 0), 1);
  return 0;
}
