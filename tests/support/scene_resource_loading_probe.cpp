#include "scene_resource_loading_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       scene_resource_loading_test_support::load_vectors(argv[1])) {
    scene_resource_loading_test_support::Buffer buffer{};
    std::cout << scene_resource_loading_test_support::run(vector, buffer)
              << '\n';
  }
  return 0;
}
