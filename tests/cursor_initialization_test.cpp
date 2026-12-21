#include "support/cursor_initialization_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace cursor_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/cursor_initialization.tsv");
  if (vectors.size() != 6U) return 6;

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& input = vectors[index];
    const auto actual = run(input);
    if (actual.find("client-to-screen:" + hex32(input.game_window) +
                    ":00000140:000000f0:") == std::string::npos) {
      std::cerr << "client conversion mismatch at row " << index + 2U << '\n';
      return 12;
    }
    if (actual.find("set-cursor-pos:") == std::string::npos ||
        actual.find("set-cursor:") == std::string::npos) {
      std::cerr << "cursor call order mismatch at row " << index + 2U << '\n';
      return 13;
    }
    const auto expected_x = input.client_result == 0U ? 0x140U : input.client_x;
    const auto expected_y = input.client_result == 0U ? 0xF0U : input.client_y;
    if (receiver_field(input, 0) != input.game_window ||
        receiver_field(input, 2) != 0U || receiver_field(input, 3) != 0U ||
        receiver_field(input, 4) != expected_x ||
        receiver_field(input, 5) != expected_y ||
        receiver_field(input, 6) != 0x140U ||
        receiver_field(input, 7) != 0xF0U) {
      std::cerr << "receiver mismatch at row " << index + 2U << '\n';
      return 14;
    }
    if (actual.find("return=" + hex32(input.set_cursor_result)) ==
        std::string::npos) {
      std::cerr << "return mismatch at row " << index + 2U << '\n';
      return 15;
    }
  }
  return 0;
}
