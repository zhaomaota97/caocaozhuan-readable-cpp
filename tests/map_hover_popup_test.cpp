#include <map_hover_popup_fixture.hpp>

#include <caocao/native/window_object_state.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    caocao::native::reset_window_object_control_dependencies();
    if (caocao::native::map_hover_popup_dependencies().popup_height() != 0x14) {
      return 3;
    }
    caocao::native::window_object_control_dependencies().frame_height = 0x2a;
    if (caocao::native::map_hover_popup_dependencies().popup_height() != 0x2a) {
      return 4;
    }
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
