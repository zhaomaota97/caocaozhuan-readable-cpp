#include "scene_thread_start_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       scene_thread_start_test_support::load_vectors(argv[1])) {
    std::cout << scene_thread_start_test_support::run(vector) << '\n';
  }
  return 0;
}
