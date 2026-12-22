#include <settings_mode_button_draw_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       settings_mode_button_draw_test_support::load_vectors(argv[1])) {
    std::cout << settings_mode_button_draw_test_support::run(vector) << '\n';
  }
  return 0;
}
