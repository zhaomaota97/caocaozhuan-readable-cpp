#include "support/save_prompt_sequence_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace save_prompt_sequence_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/save_prompt_sequence.tsv");
  if (vectors.size() != 4U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual.find("events=refresh-surface;refresh-palette;store:") ==
        std::string::npos) {
      std::cerr << "initial sequence mismatch at row " << index + 2U << '\n';
      return 12;
    }
    const bool saved = actual.find(";save;initialize-text;") != std::string::npos;
    if (saved != (vectors[index].prompt_result != 0U)) {
      std::cerr << "prompt branch mismatch at row " << index + 2U << '\n';
      return 13;
    }
    if (actual.find("prompt:00000001:") == std::string::npos) {
      std::cerr << "prompt mode mismatch at row " << index + 2U << '\n';
      return 14;
    }
  }
  return 0;
}
