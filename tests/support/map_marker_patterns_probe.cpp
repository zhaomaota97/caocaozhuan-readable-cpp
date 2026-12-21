#include "map_marker_patterns_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       map_marker_patterns_test_support::load_vectors(argv[1])) {
    std::cout << map_marker_patterns_test_support::run(vector) << '\n';
  }
  return 0;
}
