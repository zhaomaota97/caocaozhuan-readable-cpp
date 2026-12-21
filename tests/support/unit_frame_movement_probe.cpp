#include "unit_frame_movement_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       unit_frame_movement_test_support::load_vectors(argv[1])) {
    std::cout << unit_frame_movement_test_support::run(vector) << std::endl;
  }
  return 0;
}
