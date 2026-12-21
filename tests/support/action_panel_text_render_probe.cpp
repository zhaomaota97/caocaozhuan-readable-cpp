#include "action_panel_text_render_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_panel_text_render_test_support::load_vectors(argv[1])) {
    std::cout << action_panel_text_render_test_support::run(vector) << '\n';
  }
  return 0;
}
