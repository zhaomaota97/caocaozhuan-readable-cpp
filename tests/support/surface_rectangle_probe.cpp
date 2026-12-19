#include "surface_rectangle_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2) return 2;
  const auto vectors = surface_rectangle_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    if (argc >= 3 && vector.name != argv[2]) continue;
    std::cout << surface_rectangle_test_support::run(vector) << '\n';
  }
  return 0;
}
