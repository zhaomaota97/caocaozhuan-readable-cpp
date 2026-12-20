#include "window_hover_renderer_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      window_hover_renderer_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << window_hover_renderer_test_support::run(vector) << '\n';
  }
  return 0;
}
