#include "support/command_line_tokenizer_fixture.hpp"

#include <iostream>

int main() {
  using namespace command_line_tokenizer_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/command_line_tokenizer.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: command-line vector file is empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected_trace) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected_trace << '\n';
      return 1;
    }
  }
  std::cout << "Command-line tokenizer tests passed\n";
  return 0;
}
