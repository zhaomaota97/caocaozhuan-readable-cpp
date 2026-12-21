#include "unit_action_selection_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = unit_action_selection_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << unit_action_selection_test_support::format(
        vector, unit_action_selection_test_support::run(vector)) << std::endl;
  }
  return 0;
}
