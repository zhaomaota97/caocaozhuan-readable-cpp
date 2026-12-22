#include "support/action_candidate_filter_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = action_candidate_filter_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/action_candidate_filter.tsv");
    if (vectors.size() < 14U) {
      std::cerr << "action-candidate-filter vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = action_candidate_filter_test_support::run(vector);
      const auto expected = "accepted=" +
          action_candidate_filter_test_support::detail::hex8(vector.expected);
      if (output.find(expected) == std::string::npos) {
        std::cerr << "action-candidate-filter mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
