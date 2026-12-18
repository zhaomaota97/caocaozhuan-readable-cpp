#include <caocao/native/character_output.hpp>

#include <cstdint>
#include <cstdlib>
#include <vector>

namespace {

std::vector<std::uint8_t> output;

void append_character(std::uint8_t value) {
  output.push_back(value);
}

void expect(bool condition) {
  if (!condition) std::exit(1);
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
  return 0;
}
