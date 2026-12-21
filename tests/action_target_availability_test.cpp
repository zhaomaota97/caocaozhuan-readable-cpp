#include "support/action_target_availability_fixture.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

namespace {

using action_target_availability_test_support::hex32;

std::string expected_output(
    const action_target_availability_test_support::Vector& vector) {
  const auto offset = static_cast<std::uint32_t>(vector.x) +
      static_cast<std::uint32_t>(vector.y) * vector.width + 0xC80U;
  const auto map_code = static_cast<std::uint8_t>(vector.map_code);
  std::string events = "map:object=004aeb38:offset=" + hex32(offset) +
      ":first=00000000:count=00000004;";
  std::uint32_t result = 0;
  if (map_code != 0xFFU) {
    const auto class_record = 0x004B2C50U +
        static_cast<std::uint32_t>(map_code) * 0x24U;
    events += "class:record=" + hex32(class_record) + ":value=" +
        hex32(vector.class_value) + ";";
    if (static_cast<std::uint8_t>(vector.class_value) != 1U) {
      return "name=" + vector.name + " result=" + hex32(result) +
          " events=" + events;
    }
  }
  events += "action:coordinates=" + hex32(vector.x) + "/" +
      hex32(vector.y) + ":value=" + hex32(vector.action_code) + ";";
  events += "cost:object=" + hex32(vector.receiver) + ":action=" +
      hex32(vector.action_code) + ":value=" +
      hex32(vector.cost_value) + ";";
  result = static_cast<std::uint8_t>(vector.cost_value) == 0xFFU
               ? 0U : 1U;
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace action_target_availability_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_target_availability.tsv");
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
