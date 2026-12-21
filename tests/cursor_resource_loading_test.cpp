#include "support/cursor_resource_loading_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main() {
  using namespace cursor_resource_loading_test_support;
  constexpr std::array<std::uint32_t, 24> kIdentifiers = {
      0x7B,   0x7F,   0x79,   0x78,   0x7A,   0x75,
      0x76,   0x74,   0x73,   0x77,   0x7D,   0x7E,
      0x7F00, 0x7F01, 0x7F02, 0x7F03, 0x7F04, 0x7F82,
      0x7F83, 0x7F84, 0x7F85, 0x7F86, 0x7F88, 0x7F8A,
  };
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/cursor_resource_loading.tsv");
  if (vectors.size() != 6U) return 6;

  for (std::size_t row = 0; row < vectors.size(); ++row) {
    const auto& input = vectors[row];
    const auto actual = run(input);
    std::size_t search_from = 0;
    bool stopped = false;
    for (std::size_t index = 0; index < kIdentifiers.size(); ++index) {
      const auto expected_instance = index < 12U ? input.instance : 0U;
      const auto expected = "load:" + hex32(expected_instance) + ':' +
                            hex32(kIdentifiers[index]) + ':';
      const auto position = actual.find(expected, search_from);
      if (position == std::string::npos) {
        std::cerr << "resource sequence mismatch at row " << row + 2U
                  << " index " << index << '\n';
        return 12;
      }
      search_from = position + expected.size();
      const auto success = ((input.success_mask >> index) & 1U) != 0U;
      if (success) {
        if (context().cursor_table[index] !=
            cursor_value(input, index)) {
          std::cerr << "loaded cursor mismatch at row " << row + 2U
                    << " index " << index << '\n';
          return 13;
        }
      } else {
        if (context().cursor_table[index] != 0U) {
          std::cerr << "failed cursor mismatch at row " << row + 2U << '\n';
          return 14;
        }
        stopped = true;
        break;
      }
    }
    const auto expected_return =
        input.success_mask == 0x00FFFFFFU ? 1U : 0U;
    if (actual.find("return=" + hex32(expected_return)) == std::string::npos) {
      std::cerr << "return mismatch at row " << row + 2U << '\n';
      return 15;
    }
    if (!stopped && input.success_mask != 0x00FFFFFFU) {
      std::cerr << "missing failure path at row " << row + 2U << '\n';
      return 16;
    }
  }
  return 0;
}
