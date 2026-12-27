#include "support/action_unit_card_draw_fixture.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace {

std::uint64_t fnv1a(std::string_view text) {
  std::uint64_t value = 14695981039346656037ULL;
  for (const auto byte : text) {
    value ^= static_cast<unsigned char>(byte);
    value *= 1099511628211ULL;
  }
  return value;
}

}  // namespace

int main() {
  const auto vectors = action_unit_card_draw_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_card_draw.tsv");
  if (vectors.size() != 17U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }

  std::ostringstream output;
  for (const auto& vector : vectors) {
    output << action_unit_card_draw_test_support::run_vector(vector)
           << '\n';
  }
  const std::string text = output.str();
  if (text.size() != 25139U || fnv1a(text) != 0x64545CA9EB2DD01DULL) {
    std::cerr << "snapshot mismatch: size=" << text.size()
              << " fnv1a=0x" << std::hex << fnv1a(text) << std::dec
              << '\n';
    std::cerr << output.str();
    return 1;
  }
  return 0;
}
