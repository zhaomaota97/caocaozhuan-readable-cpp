#include "bitmap_surface_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc < 2) return 2;
  const auto vectors = bitmap_surface_test_support::load_vectors(argv[1]);
  const std::string filter = argc > 2 ? argv[2] : "";
  for (const auto& vector : vectors) {
    if (filter.empty() || vector.name == filter) {
      std::cout << bitmap_surface_test_support::run(vector) << '\n';
    }
  }
  return 0;
}
