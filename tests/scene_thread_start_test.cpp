#include "support/scene_thread_start_fixture.hpp"

#include <string>

int main() {
  using namespace scene_thread_start_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_thread_start.tsv");
  if (vectors.size() != 5U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" object=") == std::string::npos) return 11;
    const auto expected = vector.open_result == 0U ? 0U : 1U;
    if (row.find("result=" + hex32(expected)) == std::string::npos) return 12;
    if ((vector.open_result != 0U && vector.thread_handle != 0U) !=
        (row.find("priority=") != std::string::npos)) {
      return 13;
    }
  }
  return 0;
}
