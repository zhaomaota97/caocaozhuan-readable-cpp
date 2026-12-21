#include "support/scene_layer_load_fixture.hpp"

#include <string>

int main() {
  using namespace scene_layer_load_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_layer_load.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" object=") == std::string::npos) return 11;
    const auto success = vector.header_read == 0x14U &&
        vector.primary_read == 4U &&
        (vector.secondary_present == 0U || vector.secondary_read == 4U) &&
        (vector.terrain_index == 0xffU || vector.terrain_read == 0x300U);
    if (row.find("result=" + hex32(success ? 1U : 0U)) == std::string::npos) {
      return 12;
    }
    if (row.find("seek=00000008,") == std::string::npos) return 13;
  }
  return 0;
}
