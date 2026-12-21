#include "unit_frame_rendering_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       unit_frame_rendering_test_support::load_vectors(argv[1])) {
    std::cout << unit_frame_rendering_test_support::run(vector) << '\n';
  }
  return 0;
}
