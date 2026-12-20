#include "scene_group_record_addition_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       scene_group_record_addition_test_support::load_vectors(argv[1])) {
    scene_group_record_addition_test_support::Buffer buffer{};
    std::cout << scene_group_record_addition_test_support::run(
        vector, buffer) << '\n';
  }
  return 0;
}
