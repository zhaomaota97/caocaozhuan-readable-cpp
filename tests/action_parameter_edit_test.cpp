#include "action_parameter_edit_fixture.hpp"

#include <exception>
#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors =
        action_parameter_edit_test_support::load_vectors(
            CAOCAO_SOURCE_DIR "/tests/vectors/action_parameter_edit.tsv");
    if (vectors.empty()) {
      std::cerr << "no action-parameter vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = action_parameter_edit_test_support::run(vector);
      const auto expected = "name=" + vector.name + " " + vector.expected;
      if (actual != expected) {
        std::cerr << "vector mismatch: " << vector.name << "\nactual:   "
                  << actual << "\nexpected: " << expected << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
