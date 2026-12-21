#include "support/action_panel_main_render_fixture.hpp"

#include <iostream>
#include <string>

namespace {

std::size_t count(const std::string& text, const std::string& needle) {
  std::size_t result = 0;
  std::size_t offset = 0;
  while ((offset = text.find(needle, offset)) != std::string::npos) {
    ++result;
    offset += needle.size();
  }
  return result;
}

}  // namespace

int main() {
  const auto vectors = action_panel_main_render_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_main_render.tsv");
  if (vectors.size() < 14U) {
    std::cerr << "action-panel-main-render coverage is too small\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto output = action_panel_main_render_test_support::run(vector);
    if (output.find("retain/map=") == std::string::npos ||
        output.find("surface=00000000:00000012:0000001f") ==
            std::string::npos ||
        output.find("status=00000001") == std::string::npos ||
        count(output, "lookup=") != 2U ||
        count(output, "bitmap=") != 2U ||
        output.find("store-camera=00000001/release/") ==
            std::string::npos) {
      std::cerr << "action-panel-main-render invariant mismatch: " << output
                << '\n';
      return 2;
    }
  }
  std::cout << "O\n";
  return 0;
}
