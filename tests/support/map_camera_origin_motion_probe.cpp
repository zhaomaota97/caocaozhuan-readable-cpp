#include "map_camera_origin_motion_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       map_camera_origin_motion_test_support::load_vectors(argv[1])) {
    std::cout << map_camera_origin_motion_test_support::run(vector) << '\n';
  }
  return 0;
}
