#include "action_three_slot_update_command_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors =
        action_three_slot_update_command_test_support::load_vectors(
            CAOCAO_SOURCE_DIR
            "/tests/vectors/action_three_slot_update_command.tsv");
    if (vectors.empty()) {
      std::cerr << "no action three-slot update vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual =
          action_three_slot_update_command_test_support::run(vector);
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
