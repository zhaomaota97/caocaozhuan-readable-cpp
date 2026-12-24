#include <map_hover_popup_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors = map_hover_popup_test_support::load_vectors(argv[1]);
    for (const auto& vector : vectors) {
      if (map_hover_popup_test_support::run(vector).empty()) return 1;
    }
    std::cout << vectors.size() << " map hover popup vectors execute\\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
