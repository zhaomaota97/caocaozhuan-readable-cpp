#include <caocao/native/character_output.hpp>

#include <cstdint>
#include <cstdlib>
#include <vector>

namespace {

std::vector<std::uint8_t> output;
int check_number = 0;

void append_character(std::uint8_t value) {
  output.push_back(value);
}

void expect(bool condition) {
  ++check_number;
  if (!condition) std::exit(check_number);
}

}  // namespace

int main() {
  using namespace caocao::native;

  expect(repeat_character_47feb5(append_character, 3, 0xa5) == 3);
  const std::vector<std::uint8_t> repeated{0xa5, 0xa5, 0xa5};
  expect(output == repeated);

  output.clear();
  const char text[] = {'A', 'B', '\0'};
  expect(write_padded_string_47fe3c(append_character, text, 3) == 5);
  const std::vector<std::uint8_t> padded{'0', '0', '0', 'A', 'B'};
  expect(output == padded);

  output.clear();
  expect(write_sign_prefix_47fe77(append_character, '+', 0x20, 1) == 2);
  const std::vector<std::uint8_t> prefixed{'+', 'Y'};
  expect(output == prefixed);

  output.clear();
  expect(write_sign_prefix_47fe77(append_character, 0, 0, 0) == 0);
  expect(output.empty());

  output.clear();
  expect(format_number_47fee2(append_character, 42, 0, 7, 3, 10, 0) == 7);
  const std::vector<std::uint8_t> decimal_precision{
      ' ', ' ', ' ', ' ', '0', '4', '2'};
  expect(output == decimal_precision);

  output.clear();
  expect(format_number_47fee2(append_character, 42, 2, 5, 0, 10, 0) == 3);
  const std::vector<std::uint8_t> decimal_plus{' ', ' ', '+', '4', '2'};
  expect(output == decimal_plus);

  output.clear();
  expect(format_number_47fee2(append_character, 42, 4, 5, 0, 10, 0) == 3);
  const std::vector<std::uint8_t> zero_padded{'0', '0', '0', '4', '2'};
  expect(output == zero_padded);

  output.clear();
  expect(format_number_47fee2(append_character, 42, 1, 5, 0, 10, 0) == 3);
  const std::vector<std::uint8_t> left_aligned{'4', '2', ' ', ' ', ' '};
  expect(output == left_aligned);

  output.clear();
  expect(format_number_47fee2(append_character, 42, 0x80, 6, 0, 10, 0) == 4);
  const std::vector<std::uint8_t> centered{
      ' ', ' ', '4', '2', ' ', ' '};
  expect(output == centered);

  output.clear();
  expect(format_number_47fee2(append_character, 0xab, 0x30, 6, 0, 16, 0x20) == 4);
  const std::vector<std::uint8_t> lower_hex{' ', ' ', '0', 'x', 'a', 'b'};
  expect(output == lower_hex);

  output.clear();
  expect(format_number_47fee2(append_character, 0xab, 0x30, 6, 0, 16, 0) == 4);
  const std::vector<std::uint8_t> upper_hex{' ', ' ', '0', 'X', 'A', 'b'};
  expect(output == upper_hex);

  output.clear();
  const char field_text[] = {'A', 'B', 'C', '\0'};
  expect(write_string_field_480061(
      append_character, field_text, 0, 5, 0) == 5);
  const std::vector<std::uint8_t> default_field{' ', ' ', 'A', 'B', 'C'};
  expect(output == default_field);

  output.clear();
  expect(write_string_field_480061(
      append_character, field_text, 0, 5, 2) == 5);
  const std::vector<std::uint8_t> truncated_field{
      ' ', ' ', ' ', 'A', 'B'};
  expect(output == truncated_field);

  output.clear();
  expect(write_string_field_480061(
      append_character, field_text, 1, 5, 0) == 5);
  const std::vector<std::uint8_t> left_field{
      'A', 'B', 'C', ' ', ' '};
  expect(output == left_field);

  output.clear();
  expect(write_string_field_480061(
      append_character, field_text, 4, 5, 0) == 5);
  const std::vector<std::uint8_t> zero_field{'0', '0', 'A', 'B', 'C'};
  expect(output == zero_field);

  output.clear();
  expect(write_string_field_480061(
      append_character, field_text, 0x80, 7, 0) == 7);
  const std::vector<std::uint8_t> centered_field{
      ' ', ' ', 'A', 'B', 'C', ' ', ' '};
  expect(output == centered_field);

  output.clear();
  expect(write_string_field_480061(
      append_character, field_text, 0, 10, 8) == 10);
  const std::vector<std::uint8_t> long_precision_field{
      ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'A', 'B', 'C'};
  expect(output == long_precision_field);
  return 0;
}
