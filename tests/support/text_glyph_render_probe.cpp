#include "text_glyph_render_fixture.hpp"

#include <iostream>

int main(int argc, char* argv[]) {
  if (argc != 2) return 2;
  const auto vectors = text_glyph_render_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    std::cout << text_glyph_render_test_support::run(vector) << '\n';
  }
  return 0;
}
