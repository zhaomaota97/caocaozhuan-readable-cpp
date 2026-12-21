#include "support/unit_frame_rendering_fixture.hpp"

#include <string>

int main() {
  using namespace unit_frame_rendering_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_frame_rendering.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    const std::string expected =
        vector.address == 0x00432E21U ? "draw=" : "capture=";
    if (row.find(" events=lookup=container:004ae4c8 offset:" +
                 hex32(vector.table_offset) +
                 " first:00000000 count:00000004;" + expected) ==
        std::string::npos) {
      return 11;
    }
    if (row.find(expected + "x:" + hex32(vector.pointer_offset) +
                 " y:" + hex32(vector.y) +
                 " width:00000040 height:00000050 bitmap:00002000;") ==
        std::string::npos) {
      return 12;
    }
  }
  return 0;
}
