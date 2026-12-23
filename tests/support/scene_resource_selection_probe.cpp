#include <scene_resource_selection_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      scene_resource_selection_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << scene_resource_selection_test_support::run(vector)
              << std::endl;
  }
  return 0;
}
