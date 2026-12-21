#include "support/scene_resource_table_fixture.hpp"

#include <string>

int main() {
  using namespace scene_resource_table_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_resource_table.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" object=") == std::string::npos) return 11;
    const auto success = vector.state != 0U &&
        vector.allocation_fail == 0xFFFFFFFFU &&
        vector.short_read == 0xFFFFFFFFU &&
        vector.change_state_on_read == 0U;
    if (row.find("result=" + hex32(success ? 1U : 0U)) == std::string::npos) {
      return 12;
    }
    if (row.find("seek=00000008,") == std::string::npos) return 13;
  }
  return 0;
}
