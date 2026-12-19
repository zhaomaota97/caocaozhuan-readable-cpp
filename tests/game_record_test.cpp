#include <caocao/native/game_record.hpp>

#include <array>
#include <cstdlib>
#include <iostream>

namespace {

void check_impl(bool value, int line) {
  if (!value) {
    std::cerr << "game_record check failed at line " << line << '\n';
    std::exit(1);
  }
}

#define check(value) check_impl((value), __LINE__)

}  // namespace

int main() {
  std::array<std::uint8_t, 0x4000> record{};
  std::array<std::uint8_t, 0x60> binary_source{};
  std::array<std::uint8_t, 0x60> binary_output{};
  binary_output.fill(0xCC);
  for (std::size_t index = 0; index < binary_source.size(); ++index) {
    binary_source[index] = static_cast<std::uint8_t>(index * 3U + 1U);
  }
  auto* const header_end = caocao::native::decode_binary_record_header_40dcce(
      binary_output.data(), binary_source.data());
  check(header_end == binary_source.data() + 0x24);
  check(binary_output[0x00] == binary_source[0x00]);
  check(binary_output[0x01] == binary_source[0x01]);
  check(binary_output[0x02] == 0);
  check(binary_output[0x04] == binary_source[0x02]);
  check(binary_output[0x07] == 0);
  for (std::size_t index = 0; index < 0x10; ++index) {
    check(binary_output[0x08 + index] == binary_source[0x04 + index]);
    check(binary_output[0x18 + index] == binary_source[0x14 + index]);
  }
  check(binary_output[0x28] == 0xCC);

  binary_output.fill(0xCC);
  auto* const body_end = caocao::native::decode_binary_record_body_40ddaf(
      binary_output.data(), binary_source.data());
  check(body_end == binary_source.data() + 0x46);
  for (std::size_t index = 0; index < 10; ++index) {
    check(binary_output[index] == binary_source[index]);
  }
  check(binary_output[0x0A] == 0);
  check(binary_output[0x0B] == binary_source[0x0C]);
  check(binary_output[0x0C] == binary_source[0x0D]);
  check(binary_output[0x0D] == binary_source[0x0E]);
  check(binary_output[0x0E] == binary_source[0x0F]);
  check(binary_output[0x0F] == binary_source[0x0B]);
  check(binary_output[0x10] == binary_source[0x10]);
  for (std::size_t index = 0; index < 0x35; ++index) {
    check(binary_output[0x11 + index] == binary_source[0x11 + index]);
  }
  check(binary_output[0x46] == 0xCC);

  std::array<std::uint8_t, 0x40> unit_source{};
  std::array<std::uint8_t, 0x38> unit_record{};
  std::array<std::uint8_t, 654> serialized_source{};
  std::array<std::uint8_t, 655> serialized_output{};
  std::array<std::uint8_t, 0x1900> entry_table{};
  unit_record.fill(0xCC);
  for (std::size_t index = 0; index < unit_source.size(); ++index) {
    unit_source[index] = static_cast<std::uint8_t>(index);
  }
  unit_source[13] = 0x34;
  unit_source[14] = 0x12;
  unit_source[24] = 0x01;
  auto* const unit_end = caocao::native::decode_unit_record_408be3(
      unit_record.data(), 0xEFFFU, unit_source.data(), 0);
  check(unit_end == unit_source.data() + 0x20);
  check(unit_record[0] == 0xFF);
  check(unit_record[1] == 0xFF);
  check(unit_record[2] == 0x0F);
  check(unit_record[4] == 0x34);
  check(unit_record[5] == 0x12);
  for (std::size_t index = 0; index < 12; ++index) {
    check(unit_record[8 + index] == unit_source[index]);
  }
  check(unit_record[20] == 0);
  check(unit_record[0x15] == 0x12);
  check(unit_record[0x16] == 0x13);
  check(unit_record[0x17] == 0x14);
  check(unit_record[0x18] == 0x15);
  check(unit_record[0x19] == 0x16);
  check(unit_record[0x21] == 0x12);
  check(unit_record[0x22] == 0x13);
  check(unit_record[0x23] == 0x14);
  check(unit_record[0x24] == 0x15);
  check(unit_record[0x25] == 0x16);
  check(unit_record[0x26] == 0x10);
  check(unit_record[0x2A] == 0x11);
  check(unit_record[0x1C] == 0x17);
  check(unit_record[0x1D] == 0x01);
  check(unit_record[0x1E] == 0);
  check(unit_record[0x1F] == 0);
  check(unit_record[0x20] == 0x19);
  check(unit_record[0x27] == 0);
  check(unit_record[0x28] == 0);
  check(unit_record[0x29] == 0);
  check(unit_record[0x2B] == 0x1A);
  check(unit_record[0x2C] == 0x1B);
  check(unit_record[0x2D] == 0x1C);
  check(unit_record[0x2E] == 0x1D);
  check(unit_record[0x2F] == 1);
  check(unit_record[0x30] == 0);
  check(unit_record[0x31] == 0x1E);
  check(unit_record[0x32] == 1);
  check(unit_record[0x33] == 0);
  check(unit_record[0x34] == 0x1F);
  check(unit_record[0x35] == 0xFF);
  check(unit_record[0x36] == 0xFF);
  check(unit_record[0x37] == 0xCC);

  unit_record.fill(0xCC);
  unit_source[23] = 0xF5;
  unit_source[24] = 0x02;
  unit_source[25] = 0xFB;
  unit_source[27] = 0;
  unit_source[29] = 0xFF;
  unit_source[30] = 0x7F;
  caocao::native::decode_unit_record_408be3(
      unit_record.data(), 0x1000U, unit_source.data(), 1);
  check(unit_record[2] == 0xCC);
  check(unit_record[4] == 0xCC);
  check(unit_record[5] == 0xCC);
  check(unit_record[0x1C] == 0xF4);
  check(unit_record[0x1D] == 0x01);
  check(unit_record[0x1E] == 0);
  check(unit_record[0x1F] == 0);
  check(unit_record[0x20] == 0xFA);
  check(unit_record[0x2C] == 1);
  check(unit_record[0x2E] == 0xFF);
  check(unit_record[0x2F] == 0xFF);
  check(unit_record[0x30] == 0xFF);
  check(unit_record[0x31] == 0x7F);
  check(unit_record[0x32] == 1);
  check(unit_record[0x33] == 0);

  std::array<std::uint8_t, 0x400> serialized_record{};
  serialized_record.fill(0xCC);
  for (std::size_t index = 0; index < serialized_source.size(); ++index) {
    serialized_source[index] = static_cast<std::uint8_t>(index);
  }
  serialized_source[0] = 0x11;
  serialized_source[1] = 0x22;
  serialized_source[2] = 0x33;
  serialized_source[3] = 0x44;
  serialized_source[4] = 0x55;
  serialized_source[5] = 0x34;
  serialized_source[6] = 0x12;
  serialized_source[7] = 0x78;
  serialized_source[8] = 0x56;
  serialized_source[9] = 0x9A;
  serialized_source[10] = 0xBC;
  serialized_source[11] = 0xDE;
  serialized_source[12] = 0x01;
  serialized_source[13] = 0x23;
  serialized_source[14] = 0x45;
  serialized_source[15] = 0x67;
  for (std::size_t index = 0; index < 10; ++index) {
    serialized_source[16 + index] = static_cast<std::uint8_t>(index + 1);
    serialized_source[26 + index] = static_cast<std::uint8_t>(0x11 + index);
  }
  serialized_source[36] = 0xAB;
  auto* const serialized_end =
      caocao::native::decode_serialized_unit_record_40cc65(
          serialized_record.data(), serialized_source.data());
  check(serialized_end == serialized_source.data() + 654);
  check(serialized_record[0x0C] == 0x11);
  check(serialized_record[0x0D] == 0x22);
  check(serialized_record[0x0E] == 0x33);
  check(serialized_record[0x0F] == 0x44);
  check(serialized_record[0x05] == 0x55);
  check(serialized_record[0x00] == 0x34);
  check(serialized_record[0x01] == 0x12);
  check(serialized_record[0x02] == 0x78);
  check(serialized_record[0x03] == 0x56);
  check(serialized_record[0x04] == 0x9A);
  check(serialized_record[0x11] == 0xBC);
  check(serialized_record[0x06] == 0xDE);
  check(serialized_record[0x07] == 0x01);
  check(serialized_record[0x08] == 0x23);
  check(serialized_record[0x10] == 0x45);
  check(serialized_record[0x27C] == 0x67);
  check(serialized_record[0x280] == 0x01);
  check(serialized_record[0x281] == 0x02);
  check(serialized_record[0x282] == 0);
  check(serialized_record[0x283] == 0);
  check(serialized_record[0x290] == 0x09);
  check(serialized_record[0x291] == 0x0A);
  check(serialized_record[0x294] == 0x11);
  check(serialized_record[0x295] == 0x12);
  check(serialized_record[0x2A4] == 0x19);
  check(serialized_record[0x2A5] == 0x1A);
  check(serialized_record[0x12] == 0xAB);
  check(serialized_record[0x13] == 0x25);
  check(serialized_record[0x26A] == serialized_source[636]);
  check(serialized_record[0x26B] == serialized_source[637]);
  check(serialized_record[0x27B] == serialized_source[653]);
  check(serialized_record[0x09] == 0xCC);
  check(serialized_record[0x0A] == 0xCC);
  check(serialized_record[0x0B] == 0xCC);
  check(serialized_record[0x0D] == 0x22);
  check(serialized_record[0x12] == 0xAB);
  check(serialized_record[0x27D] == 0xCC);

  serialized_output.fill(0xCC);
  auto* const encoded_end =
      caocao::native::encode_serialized_unit_record_40cf6a(
          serialized_record.data(), serialized_output.data());
  check(encoded_end == serialized_output.data() + 654);
  for (std::size_t index = 0; index < serialized_source.size(); ++index) {
    check(serialized_output[index] == serialized_source[index]);
  }
  check(serialized_output[654] == 0xCC);

  serialized_record[0x280] = 0xDD;
  serialized_record[0x281] = 0xCC;
  serialized_record[0x282] = 0xBB;
  serialized_record[0x283] = 0xAA;
  serialized_record[0x294] = 0x44;
  serialized_record[0x295] = 0x33;
  serialized_record[0x296] = 0x22;
  serialized_record[0x297] = 0x11;
  caocao::native::encode_serialized_unit_record_40cf6a(
      serialized_record.data(), serialized_output.data());
  check(serialized_output[16] == 0xDD);
  check(serialized_output[17] == 0xCC);
  check(serialized_output[26] == 0x44);
  check(serialized_output[27] == 0x33);

  entry_table[0x11] = 0x0C;
  entry_table[0x12] = 4;
  check(caocao::native::unit_condition_value_40c7a9(
            entry_table.data(), 0) == 150);
  check(caocao::native::unit_condition_value_40c7a9(
            entry_table.data(), 1) == 300);
  entry_table[0x11] = 0x0E;
  check(caocao::native::unit_condition_value_40c7a9(
            entry_table.data(), 0) == 150);
  entry_table[0x11] = 0x12;
  check(caocao::native::unit_condition_value_40c7a9(
            entry_table.data(), 3) == 300);
  entry_table[0x12] = 0xFF;
  check(caocao::native::unit_condition_value_40c7a9(
            entry_table.data(), 3) == 0xFFFF);

  constexpr std::array<std::uint8_t, 17> expected_icons = {
      0x67, 0xFF, 0x62, 0xFF, 0x66, 0xFF, 0x66, 0xFF,
      0x62, 0xFF, 0x63, 0xFF, 0x63, 0xFF, 0x64, 0xFF, 0x65};
  for (std::uint8_t code = 0; code <= 16; ++code) {
    const std::size_t entry_offset = 5U * 0x19U;
    entry_table.fill(0);
    entry_table[entry_offset + 0x11] = code;
    entry_table[entry_offset + 0x12] = 4;
    record[0x19] = 5;
    record[0x1A] = 3;
    record[0x1B] = 0xAA;
    check(caocao::native::unit_action_icon_40d51b(
              record.data(), entry_table.data(), 2) == expected_icons[code]);
    check(record[0x19] == 0xFF);
    check(record[0x1A] == 0xFF);
    check(record[0x1B] == 0xFF);
  }
  entry_table.fill(0);
  entry_table[5U * 0x19U + 0x11] = 0;
  entry_table[5U * 0x19U + 0x12] = 4;
  record[0x19] = 5;
  record[0x1A] = 2;
  check(caocao::native::unit_action_icon_40d51b(
            record.data(), entry_table.data(), 2) == 0xFF);
  record[0x19] = 5;
  record[0x1A] = 3;
  entry_table[5U * 0x19U + 0x11] = 0x0D;
  check(caocao::native::unit_action_icon_40d51b(
            record.data(), entry_table.data(), 2) == 0xFF);
  entry_table[5U * 0x19U + 0x11] = 0x12;
  record[0x19] = 5;
  record[0x1A] = 3;
  check(caocao::native::unit_action_icon_40d51b(
            record.data(), entry_table.data(), 2) == 0xFF);

  entry_table.fill(0);
  record[0x26B] = 41;
  check(caocao::native::adjust_record_key_or_condition_40da45(
            record.data(), entry_table.data(), 0x57) == 42);
  check(record[0x26B] == 42);
  const std::size_t condition_entry = 0x56U * 0x19U;
  entry_table[condition_entry + 0x11] = 0x0C;
  entry_table[condition_entry + 0x12] = 4;
  record[0x0C] = 100;
  check(caocao::native::adjust_record_key_or_condition_40da45(
            record.data(), entry_table.data(), 0x56) == 0);
  check(record[0x0C] == 250);
  const std::size_t saturated_entry = 0x57U * 0x19U;
  entry_table[saturated_entry + 0x11] = 0x0C;
  entry_table[saturated_entry + 0x12] = 4;
  check(caocao::native::unit_condition_value_40c7a9(
            entry_table.data() + saturated_entry, 0) == 150);
  record[0x26B] = 99;
  record[0x0C] = 0xDC;
  record[0x0D] = 0x41;
  record[0x0E] = 0x0F;
  record[0x0F] = 0;
  check(caocao::native::adjust_record_key_or_condition_40da45(
            record.data(), entry_table.data(), 0x57) == 0);
  check(record[0x26B] == 99);
  check(record[0x0C] == 0x3F);
  check(record[0x0D] == 0x42);
  check(record[0x0E] == 0x0F);
  check(record[0x0F] == 0);

  record[0x2B] = 11;
  record[0x2C] = 12;
  record[0x2D] = 13;
  record[0x3D06] = 0x34;
  record[0x3D07] = 0x12;
  record[0x2E] = 21;
  record[0x31] = 22;
  record[0x04] = 0x22;
  record[0x05] = 7;
  record[0x0D] = 0xFF;
  record[0x1E] = 0xA5;
  record[0x100] = 0x56;
  record[0x101] = 0x78;

  check(caocao::native::copy_record_prefix(record.data(), record.data() + 0x100) ==
        record.data());
  check(record[0] == 0x56);
  check(record[1] == 0x78);
  check(caocao::native::record_byte_2b(record.data()) == 11);
  check(caocao::native::record_byte_2c(record.data()) == 12);
  check(caocao::native::record_byte_2d(record.data()) == 13);
  check(caocao::native::record_word_3d06(record.data()) == 0x1234);
  check(caocao::native::record_triple_2e(record.data(), 0) == 21);
  check(caocao::native::record_triple_2e(record.data(), 1) == 22);
  check(caocao::native::record_triple_2e(record.data(), 0x101) == 22);
  check(caocao::native::record_byte_04_is_below_23(record.data()));
  record[0x04] = 0x23;
  check(!caocao::native::record_byte_04_is_below_23(record.data()));

  caocao::native::increment_record_byte_05_mod8(record.data());
  check(record[0x05] == 0);
  caocao::native::clear_record_bits_0d(record.data(), 0xF0);
  check(record[0x0D] == 0x0F);
  caocao::native::set_record_bits_1e(record.data(), 0x08);
  check(record[0x1E] == 0xAD);
  check(caocao::native::test_record_bits_1e(record.data(), 0x18) == 0x08);
  caocao::native::set_record_byte_0f(record.data(), 0x1AB);
  check(record[0x0F] == 0xAB);
  check(caocao::native::clear_record_selector_bits(0xFFFFFFFFU) ==
        0xFFFF0FFFU);

  record[0] = 0x34;
  record[1] = 0x52;
  check(caocao::native::record_word_mask_0fff(record.data()) == 0x234);
  record[0x14] = 14;
  record[0x11] = 17;
  record[0x06] = 6;
  record[0x18] = 24;
  record[0x1A] = 17;
  record[0x10] = 17;
  record[0x12] = 17;
  record[0x2F] = 17;
  check(caocao::native::record_byte_14(record.data()) == 14);
  check(caocao::native::record_byte_11(record.data()) == 17);
  check(caocao::native::record_byte_06(record.data()) == 6);
  check(caocao::native::record_byte_18(record.data()) == 24);
  check(caocao::native::record_indexed_byte_11(record.data(), 9) == 17);
  check(caocao::native::record_indexed_byte_02(record.data(), 14) == 17);
  check(caocao::native::record_indexed_byte_09(record.data(), 8) == 17);
  check(caocao::native::record_triple_2f(record.data(), 0) == 17);
  caocao::native::set_record_triple_2f(record.data(), 2, 0x1AB);
  check(record[0x35] == 0xAB);
  caocao::native::set_record_triple_30(record.data(), 2, 0x1CD);
  check(record[0x36] == 0xCD);
  check(caocao::native::record_triple_30(record.data(), 2) == 0xCD);

  record[0x26B] = 2;
  caocao::native::decrement_record_key_binding_40d955(record.data(), 0x57);
  check(record[0x26B] == 1);
  caocao::native::decrement_record_key_binding_40d955(record.data(), 0x56);
  check(record[0x26B] == 1);
  record[0x26B] = 0;
  caocao::native::decrement_record_key_binding_40d955(record.data(), 0x57);
  check(record[0x26B] == 0);
  caocao::native::set_record_key_binding_40dafb(
      record.data(), 0x57, 0x1CD);
  check(record[0x26B] == 0xCD);
  caocao::native::set_record_key_binding_40dafb(
      record.data(), 0x56, 0x44);
  check(record[0x26B] == 0xCD);
  check(caocao::native::record_key_binding_40db3e(record.data(), 0x57) ==
        0xCD);
  check(caocao::native::record_key_binding_40db3e(record.data(), 0x56) ==
        0xFF);
  check(!caocao::native::record_key_binding_is_below_63_40dad3(
      record.data(), 0x57));
  record[0x26B] = 98;
  check(caocao::native::record_key_binding_is_below_63_40dad3(
      record.data(), 0x57));
  record[0x26B] = 99;
  check(!caocao::native::record_key_binding_is_below_63_40dad3(
      record.data(), 0x57));

  record[0x02] = 1;
  record[0x06] = 2;
  record[0x0C] = 3;
  record[0x12] = 4;
  record[0x2A] = 5;
  record[0x1E] = 0xFF;
  check(caocao::native::configuration_constant_zero() == 0);
  check(caocao::native::configuration_byte_12(record.data()) == 4);
  check(caocao::native::configuration_byte_0c(record.data()) == 3);
  check(caocao::native::configuration_byte_2a(record.data()) == 5);
  caocao::native::set_configuration_byte_02(record.data(), 0x12A);
  caocao::native::set_configuration_byte_06(record.data(), 0x12B);
  caocao::native::set_configuration_byte_04(record.data(), 0x12C);
  caocao::native::set_configuration_byte_07(record.data(), 0x12D);
  caocao::native::set_configuration_byte_11(record.data(), 0x12E);
  caocao::native::set_configuration_byte_12(record.data(), 0x12F);
  caocao::native::set_configuration_byte_3d0e(record.data(), 0x13A);
  check(record[0x02] == 0x2A);
  check(record[0x06] == 0x2B);
  check(record[0x04] == 0x2C);
  check(record[0x07] == 0x2D);
  check(record[0x11] == 0x2E);
  check(record[0x12] == 0x2F);
  check(record[0x3D0E] == 0x3A);
  caocao::native::set_configuration_word_20(record.data(), 0xA1B2C3D4U);
  check(record[0x20] == 0xD4);
  check(record[0x23] == 0xA1);
  check(caocao::native::set_configuration_pair(record.data(), 0x12, 0x34) ==
        record.data());
  check(record[0] == 0x12);
  check(record[1] == 0x34);
  caocao::native::clear_configuration_bits_1e(record.data(), 0x0F);
  check(record[0x1E] == 0xF0);
  check(caocao::native::configuration_nested_record(record.data(), 3) ==
        record.data() + 0x2104);
  check(caocao::native::configuration_nested_record(record.data(), 0x04000000U) ==
        record.data() + 0x2044);

  record.fill(0xCC);
  std::array<std::uint8_t, 0x30> header_source{};
  for (std::size_t index = 0; index < header_source.size(); ++index) {
    header_source[index] = static_cast<std::uint8_t>(index * 5U + 1U);
  }
  auto* const parsed_end = caocao::native::parse_record_header_40c537(
      record.data(), nullptr, header_source.data());
  check(parsed_end == header_source.data() + 0x19);
  for (std::size_t index = 0; index < 0x10; ++index) {
    check(record[index] == header_source[index]);
  }
  check(record[0x10] == 0);
  check(record[0x11] == header_source[0x11]);
  check(record[0x14] == header_source[0x12]);
  check(record[0x12] == header_source[0x13]);
  check(record[0x13] == header_source[0x14]);
  for (std::size_t index = 0x15; index <= 0x18; ++index) {
    check(record[index] == header_source[index]);
  }
  check(record[0x19] == 0xCC);

  record.fill(0);
  record[0x11] = 0;
  record[0x15] = 10;
  record[0x17] = 5;
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 0) == 10);
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 1) == 10);
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 2) == 15);
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 0x103) == 20);
  record[0x15] = 250;
  record[0x17] = 10;
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 3) == 0xFF);
  record[0x11] = 0x0E;
  record[0x15] = 20;
  record[0x17] = 5;
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 2) == 25);
  record[0x11] = 0x12;
  record[0x15] = 20;
  check(caocao::native::scaled_state_value_40c674(
            record.data(), nullptr, 3) == 20);

  record[0x11] = 0x0D;
  record[0x14] = 3;
  check(caocao::native::state_value_minus_18_40c812(
            record.data(), nullptr) == -15);
  record[0x11] = 0x0E;
  record[0x14] = 0x21;
  check(caocao::native::state_value_minus_18_40c812(
            record.data(), nullptr) == 15);
  record[0x11] = 0x12;
  record[0x14] = 0;
  check(caocao::native::state_value_minus_18_40c812(
            record.data(), nullptr) == 0);

  record.fill(0xCC);
  caocao::native::initialize_action_record_40cb81(record.data());
  check(record[0x00] == 0x00);
  check(record[0x01] == 0xF8);
  check(record[0x02] == 0x01);
  check(record[0x03] == 0x00);
  check(record[0x04] == 0xFF);
  check(record[0x05] == 0);
  check(record[0x06] == 0);
  check(record[0x07] == 0);
  check(record[0x08] == 1);
  check(record[0x09] == 0xCC);
  check(record[0x0A] == 0xCC);
  check(record[0x0B] == 0xCC);
  for (std::size_t index = 0x0C; index <= 0x0F; ++index) {
    check(record[index] == 0);
  }
  check(record[0x10] == 1);
  check(record[0x11] == 0xCC);
  check(record[0x12] == 0);
  for (std::size_t index = 0x13; index <= 0x26A; ++index) {
    check(record[index] == 0xFF);
  }
  for (std::size_t index = 0x26B; index <= 0x27B; ++index) {
    check(record[index] == 0);
  }
  check(record[0x27C] == 1);
  check(record[0x27D] == 0xCC);
  for (std::size_t index = 0x280; index <= 0x2A7; ++index) {
    check(record[index] == 0xFF);
  }
  check(record[0x2A8] == 0xCC);
  return 0;
}
