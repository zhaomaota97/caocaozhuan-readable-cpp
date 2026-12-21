#include "scene_surface_composition_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  auto vectors =
      scene_surface_composition_test_support::load_vectors(argv[1]);
  if (argc == 3) {
    vectors.resize(static_cast<std::size_t>(std::stoull(argv[2])));
  }
  for (const auto& vector : vectors) {
    std::cout << scene_surface_composition_test_support::run(vector) << '\n';
  }
  return 0;
}
