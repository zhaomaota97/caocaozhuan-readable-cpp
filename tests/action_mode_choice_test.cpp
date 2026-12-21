#include "support/action_mode_choice_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_mode_choice_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_mode_choice.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    const auto low = vector.mode & 0xffU;
    if (low < 4U) {
      if (row.find("reset;") != std::string::npos ||
          row.find("title=") != std::string::npos ||
          row.find("field5=" + hex(low, 2)) == std::string::npos) {
        std::cerr << vector.name << ": wrong direct mode path\n";
        return 11;
      }
    } else {
      if (row.find("reset;title=00000000:format=0048e030:value=12345678;") ==
              std::string::npos ||
          row.find("field5=" + hex(vector.initial, 2)) == std::string::npos) {
        std::cerr << vector.name << ": wrong reset path\n";
        return 12;
      }
    }
  }
  return 0;
}
