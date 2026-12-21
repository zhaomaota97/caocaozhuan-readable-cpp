#include "map_selection_interaction_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      map_selection_interaction_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << map_selection_interaction_test_support::format(
        vector, map_selection_interaction_test_support::run(vector)) << '\n';
  }
  return 0;
}
