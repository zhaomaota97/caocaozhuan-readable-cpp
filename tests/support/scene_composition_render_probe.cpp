#include "scene_composition_render_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = scene_composition_render_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << scene_composition_render_test_support::run(vector) << '\n';
  }
  std::cout << scene_composition_render_test_support::run_exception_cleanup()
            << '\n';
  std::cout << scene_composition_render_test_support::run_final_cleanup()
            << '\n';
  return 0;
}
