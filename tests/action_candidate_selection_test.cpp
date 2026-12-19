#include "support/action_candidate_selection_fixture.hpp"

#include <iostream>

int main() {
  try {
    const auto vectors = action_candidate_selection_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/action_candidate_selection.tsv");
    for (const auto& vector : vectors) {
      const auto observed = action_candidate_selection_test_support::run(vector);
      const auto expected = "name=" + vector.name + " result=" +
          action_candidate_selection_test_support::detail::hex8(
              vector.expected) + " events=";
      if (observed.compare(0, expected.size(), expected) != 0 ||
          observed.find("missing:") != std::string::npos) {
        std::cerr << vector.name << ": expected " << expected
                  << ", observed " << observed << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
