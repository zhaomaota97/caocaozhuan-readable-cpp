#include "support/startup_unit_gallery_fixture.hpp"

#include <string>

int main() {
  const auto vectors = startup_unit_gallery_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_unit_gallery.tsv");
  if (vectors.size() != 2U) return 10;
  for (const auto& vector : vectors) {
    const auto output = startup_unit_gallery_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" frames=") == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
