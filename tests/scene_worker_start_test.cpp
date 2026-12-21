#include "support/scene_worker_start_fixture.hpp"

#include <string>

int main() {
  using namespace scene_worker_start_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_worker_start.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" object=") == std::string::npos) return 11;
    if (vector.operation == 0x004026BAU) {
      const auto expected = vector.header_result == 0U ? 0U : 1U;
      if (row.find("result=" + hex32(expected)) == std::string::npos) return 12;
      if (vector.header_result == 0U &&
          row.find("events=restore=") == std::string::npos) return 13;
      if (vector.populate_result == 0U && vector.allocation_result != 0U &&
          row.find("destroy=00000080,flag:00000001") == std::string::npos) {
        return 14;
      }
    } else {
      const auto expected = vector.begin_result == 0U ? vector.initial_state : 2U;
      if (row.find("result=" + hex32(expected)) == std::string::npos) return 15;
      if (row.find("exit=") == std::string::npos) return 16;
    }
  }
  return 0;
}
