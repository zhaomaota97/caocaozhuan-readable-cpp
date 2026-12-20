#include "support/scene_header_restore_fixture.hpp"

#include <string>

int main() {
  using namespace scene_header_restore_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_header_restore.tsv");
  if (vectors.size() != 11U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" object=") == std::string::npos) return 11;
    if (vector.operation == 0x00419184U &&
        row.find("result=" + hex32(vector.second_result)) ==
            std::string::npos) {
      return 12;
    }
    if (vector.operation == 0x00402805U &&
        row.find("result=" +
                 hex32(vector.second_result == 0x14U ? 1U : 0U)) ==
            std::string::npos) {
      return 13;
    }
  }
  return 0;
}
