#include "support/action_probability_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = action_probability_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/action_probability.tsv");
    if (vectors.size() < 40U) {
      std::cerr << "action-probability vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = action_probability_test_support::run(vector);
      const auto expected = " result=" +
          action_probability_test_support::detail::hex8(vector.expected);
      if (output.find(expected) == std::string::npos) {
        std::cerr << "action-probability mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
