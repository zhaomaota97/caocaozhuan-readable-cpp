#include "special_terrain_assembly_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  for (const auto& vector : special_terrain_assembly_test_support::load_vectors(
           argv[1])) {
    std::cout << special_terrain_assembly_test_support::run(vector) << '\n';
  }
  return 0;
}
