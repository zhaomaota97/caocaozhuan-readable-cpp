#include "surface_initialization_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    const auto vectors =
        surface_initialization_test_support::load_vectors(argv[1]);
    surface_initialization_test_support::ScopedEntries entries;
    for (const auto& vector : vectors) {
      if (argc == 3 && vector.name != argv[2]) continue;
      std::cout << surface_initialization_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
