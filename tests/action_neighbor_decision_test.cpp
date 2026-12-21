#include "support/action_neighbor_decision_fixture.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

namespace {

using action_neighbor_decision_test_support::hex32;
using action_neighbor_decision_test_support::hex_bytes;

std::string expected_output(
    const action_neighbor_decision_test_support::Vector& vector) {
  std::array<std::uint8_t, 0x14> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(0x40U + index);
  }
  object[4] = static_cast<std::uint8_t>(vector.unit_index);
  object[6] = static_cast<std::uint8_t>(vector.position_x);
  object[7] = static_cast<std::uint8_t>(vector.position_y);
  object[8] = static_cast<std::uint8_t>(vector.target);
  object[9] = static_cast<std::uint8_t>(vector.alternate_x);
  object[10] = static_cast<std::uint8_t>(vector.alternate_y);
  object[0x0E] = static_cast<std::uint8_t>(vector.first_state);

  std::string events;
  std::uint32_t result = 0;
  if (object[8] != 0xFFU) {
    events += "occupancy:first_low=" + hex32(object[4]) +
        ":first_high=00000001:target_low=" + hex32(object[8]) +
        ":target_high=00000001:result=" +
        hex32(vector.occupancy_result) + ";";
    result = vector.occupancy_result != 0U ? 1U : 0U;
  } else {
    events += "compare:left=" + hex32(object[9]) + "/" +
        hex32(object[10]) + ":right=" + hex32(object[6]) + "/" +
        hex32(object[7]) + ":result=" + hex32(vector.compare_result) + ";";
    if (vector.compare_result != 0U) {
      events += "state:call=00000000:value=" +
          hex32(vector.first_state) + ";";
      const auto first_state = static_cast<std::uint8_t>(vector.first_state);
      bool should_copy = first_state == 0U;
      if (!should_copy) {
        events += "state:call=00000001:value=" +
            hex32(vector.second_state) + ";";
        should_copy = static_cast<std::uint8_t>(vector.second_state) == 4U;
      }
      if (should_copy) {
        object[9] = object[6];
        object[10] = object[7];
        events += "copy:destination=" + hex32(object[9]) + "/" +
            hex32(object[10]) + ":source=" + hex32(object[6]) + "/" +
            hex32(object[7]) + ";";
        object[0x0E] = 3U;
        events += "set-state:value=00000003;";
      }
      result = 1U;
    }
  }

  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events + "after=" + hex_bytes(object.data(), object.size());
}

}  // namespace

int main() {
  using namespace action_neighbor_decision_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_neighbor_decision.tsv");
  if (vectors.size() != 14U) return 14;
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
