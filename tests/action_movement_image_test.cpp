#include "support/action_movement_image_fixture.hpp"

#include <string>

int main() {
  using namespace action_movement_image_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_movement_image.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("icon=") == std::string::npos ||
        row.find("open=UNIT_MOV.E5;") == std::string::npos ||
        row.find("copy=22000000:") == std::string::npos ||
        row.find(":00006300;") == std::string::npos ||
        row.find("destroy;") == std::string::npos) return 11;
    if ((vector.initial_bits & 8U) != 0U) {
      if (row.find("reverse=00000030:00000060:") == std::string::npos ||
          row.find("reverse=00000030:00000030:") == std::string::npos ||
          row.find("set=00000008;") == std::string::npos) return 12;
    } else if (row.find("container=004aab80:00002400:") != std::string::npos) {
      return 13;
    }
  }
  return 0;
}
