#include "tile_text_helpers_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       tile_text_helpers_test_support::load_vectors(argv[1])) {
    std::cout << tile_text_helpers_test_support::run(vector) << '\n';
  }
  return 0;
}
