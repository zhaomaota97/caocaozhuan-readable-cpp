#include "fixed_scene_unit_mode_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         fixed_scene_unit_mode_test_support::load_vectors(argv[1])) {
      std::cout << fixed_scene_unit_mode_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
