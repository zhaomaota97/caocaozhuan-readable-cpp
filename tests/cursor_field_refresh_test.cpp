#include "support/cursor_field_refresh_fixture.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using cursor_field_refresh_test_support::hex32;
using cursor_field_refresh_test_support::hex_bytes;

std::string expected_output(
    const cursor_field_refresh_test_support::Vector& vector) {
  std::string events = "poll:tracker=00497fb0;";
  events += "x:tracker=00497fb0:value=" + hex32(vector.x) + ";";
  events += "y:tracker=00497fb0:value=" + hex32(vector.y) + ";";

  std::array<std::uint8_t, 0x1B78> object{};
  for (std::size_t index = 0x1B60; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(0xA0U + index);
  }
  std::memcpy(object.data() + 0x1B70, &vector.x, sizeof(vector.x));
  std::memcpy(object.data() + 0x1B74, &vector.y, sizeof(vector.y));
  return "name=" + vector.name + " events=" + events + "region=" +
      hex_bytes(object.data() + 0x1B60, 0x18);
}

}  // namespace

int main() {
  using namespace cursor_field_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/cursor_field_refresh.tsv");
  if (vectors.size() != 5U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
