#include "support/action_value_record_draw_fixture.hpp"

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
  const auto vectors = action_value_record_draw_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_value_record_draw.tsv");
  if (vectors.size() != 16U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }

  std::ostringstream output;
  for (const auto& vector : vectors) {
    output << action_value_record_draw_test_support::run_vector(vector)
           << '\n';
  }
  const std::string text = output.str();
  std::string native_text;
  native_text.reserve(text.size() + vectors.size());
  for (const char byte : text) {
    if (byte == '\n') native_text += '\r';
    native_text += byte;
  }
  if (native_text.size() != 42037U ||
      fnv1a(native_text) != 0x6564B7343BF7048AULL) {
    std::cerr << "digest size=" << native_text.size() << " fnv1a=0x"
              << std::hex << fnv1a(native_text) << std::dec << '\n';
    std::cerr << output.str();
    return 1;
  }
  return 0;
}
