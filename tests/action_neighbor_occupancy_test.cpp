#include "support/action_neighbor_occupancy_fixture.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

namespace {

using action_neighbor_occupancy_test_support::hex32;

std::string expected_output(
    const action_neighbor_occupancy_test_support::Vector& vector) {
  const auto record = 0x004B2C50U +
      (vector.unit_index & 0xFFU) * 0x24U;
  std::string events = "position:record=" + hex32(record) + ";";
  const auto target = static_cast<std::uint8_t>(vector.target);
  std::uint32_t result = 0;
  if (target != 0xFFU) {
    for (std::uint32_t direction = 0; direction < 4U; ++direction) {
      events += "neighbor:direction=" + hex32(direction) + ";";
      const auto x = static_cast<std::uint8_t>(vector.neighbor_x[direction]);
      const auto y = static_cast<std::uint8_t>(vector.neighbor_y[direction]);
      events += "copy:coordinates=" + hex32(x) + "/" + hex32(y) + ";";
      if (x == 0xFFU) continue;
      const auto occupant = vector.occupant[direction];
      events += "occupant:coordinates=" + hex32(x) + "/" + hex32(y) +
          ":value=" + hex32(occupant) + ";";
      if ((occupant & 0xFFU) == target) {
        result = 1;
        break;
      }
    }
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace action_neighbor_occupancy_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_neighbor_occupancy.tsv");
  if (vectors.size() != 10U) return 10;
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
