#include "draw_character_glyph_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         draw_character_glyph_test_support::load_vectors(argv[1])) {
      std::cout << draw_character_glyph_test_support::run(vector) << '\n';
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 3;
  }
}
