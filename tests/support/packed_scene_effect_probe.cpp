#include "packed_scene_effect_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       packed_scene_effect_test_support::load_vectors(argv[1])) {
    std::cout << packed_scene_effect_test_support::run(vector) << '\n';
  }
  return 0;
}
