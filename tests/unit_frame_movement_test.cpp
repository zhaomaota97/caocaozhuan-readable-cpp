#include "support/unit_frame_movement_fixture.hpp"

#include <string>

int main() {
  using namespace unit_frame_movement_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_frame_movement.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("name=" + vector.name + " object=") != 0U) return 11;
    if (row.size() < std::string("name= object=").size() + kObjectSize * 2U) {
      return 12;
    }
    if (vector.operation == "move" && vector.identity != vector.lookup) {
      if (row.find(" events=") + 8U != row.size()) return 13;
    }
    if (vector.operation == "animation" && vector.prepare == 0U &&
        row.find("capture:") != std::string::npos) {
      return 14;
    }
    if (vector.operation == "animation" && vector.prepare != 0U &&
        row.find("width:record:") == std::string::npos) {
      return 15;
    }
    if (vector.operation == "animation" && vector.prepare != 0U &&
        vector.animate != 0U && row.find("amount=0000000f") ==
            std::string::npos) {
      return 16;
    }
    if (vector.operation == "hide" && vector.identity != vector.lookup) {
      if (row.find(" events=") + 8U != row.size()) return 17;
    }
    if (vector.operation == "show" && vector.width == 0 &&
        row.find(":animate=00000000") == std::string::npos) {
      return 18;
    }
    if (vector.operation == "show" && vector.width != 0 &&
        row.find(":animate=00000001") == std::string::npos) {
      return 19;
    }
  }
  return 0;
}
