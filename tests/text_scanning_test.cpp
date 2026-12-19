#include <caocao/native/text_scanning.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

void expect(bool condition) {
  if (!condition) std::exit(1);
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<std::uint8_t, 16> formatted{};
  const auto end = format_radix_47fbf4(0x1234U, formatted.data(), 16);
  expect(end == formatted.data() + 4);
  const std::array<char, 5> expected_number{'1', '2', '3', '4', 0};
  expect(std::strcmp(reinterpret_cast<const char*>(formatted.data()),
                     expected_number.data()) == 0);

  std::array<std::uint8_t, 16> signed_format{};
  expect(format_signed_radix_47fbc3(
             0xffffffffU, signed_format.data(), 10) == signed_format.data());
  const std::array<char, 3> expected_signed_negative{'-', '1', 0};
  expect(std::strcmp(reinterpret_cast<const char*>(signed_format.data()),
                     expected_signed_negative.data()) == 0);
  expect(format_signed_radix_47fbc3(
             0xffffffffU, signed_format.data(), 16) == signed_format.data());
  const std::array<char, 9> expected_signed_hex{
      'f', 'f', 'f', 'f', 'f', 'f', 'f', 'f', 0};
  expect(std::strcmp(reinterpret_cast<const char*>(signed_format.data()),
                     expected_signed_hex.data()) == 0);

  std::array<std::uint8_t, 16> forwarding_format{};
  expect(format_signed_radix_4758d0(
             0xffffffffU, forwarding_format.data(), 10) ==
         forwarding_format.data());
  expect(std::strcmp(reinterpret_cast<const char*>(forwarding_format.data()),
                     expected_signed_negative.data()) == 0);

  std::array<char, 32> appended{'a', 'b', 0};
  const std::array<char, 3> append_source{'c', 'd', 0};
  expect(append_zero_string_47fca0(appended.data(), append_source.data()) ==
         appended.data());
  const std::array<char, 5> expected_appended{'a', 'b', 'c', 'd', 0};
  expect(std::strcmp(appended.data(), expected_appended.data()) == 0);

  std::array<char, 6> option_text{' ', '-', '0', '=', 'x', 0};
  const char* options = option_text.data();
  expect(scan_option_flags_47fd40(&options) == 0x89U);
  expect(options == option_text.data() + 4);

  std::array<char, 7> decimal_text{'1', '2', '3', '4', '5', 'x', 0};
  const char* decimal = decimal_text.data();
  expect(scan_decimal_or_star_47fda3(&decimal) == 12345);
  expect(decimal[0] == 'x');
  std::array<char, 3> star_text{'*', 'x', 0};
  const char* star = star_text.data();
  expect(scan_decimal_or_star_47fda3(&star) == -1);
  expect(star[0] == 'x');

  std::array<char, 5> dotted_text{'.', '4', '2', 'x', 0};
  const char* dotted = dotted_text.data();
  expect(scan_optional_dot_decimal_47fde2(&dotted) == 42);
  expect(dotted[0] == 'x');
  std::array<char, 3> plain_text{'4', '2', 0};
  const char* plain = plain_text.data();
  expect(scan_optional_dot_decimal_47fde2(&plain) == 0);
  expect(plain[0] == '4');

  std::array<char, 3> suffix_f_text{'F', 'x', 0};
  const char* suffix_f = suffix_f_text.data();
  expect(scan_single_suffix_47fdff(&suffix_f) == 2);
  expect(suffix_f[0] == 'x');
  std::array<char, 2> suffix_l_text{'l', 0};
  const char* suffix_l = suffix_l_text.data();
  expect(scan_single_suffix_47fdff(&suffix_l) == 1);
  expect(suffix_l[0] == 0);
  std::array<char, 2> unknown_text{'q', 0};
  const char* suffix_unknown = unknown_text.data();
  expect(scan_single_suffix_47fdff(&suffix_unknown) == 0);
  expect(suffix_unknown[0] == 'q');
  return 0;
}
