#include "support/window_paint_tile_resource_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_paint_tile_resource_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_paint_tile_resource.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto output =
        window_paint_tile_resource_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" bitmap=") == std::string::npos ||
        output.find(" descriptors=") == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
