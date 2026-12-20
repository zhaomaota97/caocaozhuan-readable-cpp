#include <caocao/native/character_output.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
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

  const char literal_message[] = {'A', 'B', 'C', '\0'};
  const char percent_message[] = {'%', '%', '\0'};
  const char char_message[] = {'%', 'c', '\0'};
  const char decimal_message[] = {'%', '3', 'd', '\0'};
  const char hex_message[] = {'%', '#', 'x', '\0'};
  const char string_message[] = {'%', 's', '\0'};
  const char star_message[] = {'%', '*', 'd', '\0'};
  std::uint32_t arguments[2] = {42, 0};

  output.clear();
  expect(format_message_480138(
      append_character, literal_message, arguments) == 3);
  const std::vector<std::uint8_t> literal_output{'A', 'B', 'C'};
  expect(output == literal_output);

  output.clear();
  expect(format_message_480138(
      append_character, percent_message, arguments) == 1);
  const std::vector<std::uint8_t> percent_output{'%'};
  expect(output == percent_output);

  output.clear();
  arguments[0] = 'Z';
  expect(format_message_480138(
      append_character, char_message, arguments) == 1);
  const std::vector<std::uint8_t> char_output{'Z'};
  expect(output == char_output);

  output.clear();
  arguments[0] = 42;
  expect(format_message_480138(
      append_character, decimal_message, arguments) == 1);
  const std::vector<std::uint8_t> decimal_output{' ', '4', '2'};
  expect(output == decimal_output);

  output.clear();
  arguments[0] = 0xab;
  expect(format_message_480138(
      append_character, hex_message, arguments) == -2);
  const std::vector<std::uint8_t> hex_output{'0', 'x', 'a', 'b'};
  expect(output == hex_output);

  output.clear();
  arguments[0] = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(field_text));
  expect(format_message_480138(
      append_character, string_message, arguments) == 3);
  const std::vector<std::uint8_t> string_output{'A', 'B', 'C'};
  expect(output == string_output);

  output.clear();
  arguments[0] = 4;
  arguments[1] = 42;
  expect(format_message_480138(
      append_character, star_message, arguments) == 2);
  const std::vector<std::uint8_t> star_output{' ', ' ', '4', '2'};
  expect(output == star_output);

  std::array<char, 64> buffer{};
  buffer.fill(static_cast<char>(0xa5));
  format_into_buffer_480422(buffer.data(), "%3u/%3u", 1U, 2U);
  expect(std::strcmp(buffer.data(), "  1/  2") == 0);

  buffer.fill(static_cast<char>(0xa5));
  format_into_buffer_480422(
      buffer.data(), "%s:%#x:%%", field_text, 0xabU);
  expect(std::strcmp(buffer.data(), "ABC:0xab:%") == 0);
  expect(buffer[10] == '\0');
  expect(static_cast<unsigned char>(buffer[11]) == 0xa5U);
  return 0;
}
