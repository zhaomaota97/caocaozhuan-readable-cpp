#include "support/candidate_expansion_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = candidate_expansion_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/candidate_expansion.tsv");
    if (vectors.size() < 12U) {
      std::cerr << "candidate-expansion vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = candidate_expansion_test_support::run(vector);
      if (output.find("result=00000000") == std::string::npos) {
        std::cerr << "candidate-expansion return mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
