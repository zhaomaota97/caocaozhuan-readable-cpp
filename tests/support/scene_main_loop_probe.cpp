#include <scene_main_loop_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = scene_main_loop_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << scene_main_loop_test_support::run(vector) << std::endl;
  }
  return 0;
}
