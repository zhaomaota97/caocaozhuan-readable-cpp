#include "support/action_class_predicates_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using action_class_predicates_test_support::hex32;

bool class_in_default_set(std::uint8_t value) {
  switch (value) {
    case 0:
    case 1:
    case 7:
    case 9:
    case 10:
    case 14:
    case 15:
    case 18:
      return true;
    default:
      return false;
  }
}

bool class_in_physical_set(std::uint8_t value) {
  switch (value) {
    case 0:
    case 3:
    case 4:
    case 11:
    case 13:
    case 17:
    case 20:
      return true;
    default:
      return false;
  }
}

std::string expected_output(
    const action_class_predicates_test_support::Vector& vector) {
  const auto object = hex32(vector.receiver);
  std::string events;
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x004400A2U: {
      const auto value = static_cast<std::uint8_t>(vector.class_value);
      events = "class:object=" + object + ":value=" +
          hex32(vector.class_value) + ";";
      result = value == 2U || value == 4U ? 1U : 0U;
      break;
    }
    case 0x0043FF6EU: {
      const auto value = static_cast<std::uint8_t>(vector.class_value);
      events = "class:object=" + object + ":value=" +
          hex32(vector.class_value) + ";";
      result = class_in_physical_set(value) ? 1U : 0U;
      break;
    }
    case 0x004400E1U: {
      const auto value = static_cast<std::uint8_t>(vector.class_value);
      events = "class:object=" + object + ":value=" +
          hex32(vector.class_value) + ";";
      result = class_in_default_set(value) ? 1U : 0U;
      break;
    }
    case 0x0044015AU: {
      const auto record = 0x004A1B68U + vector.action_index * 0x48U;
      events = "score:record=" + hex32(record) + ":value=" +
          hex32(vector.score_value) + ";";
      const auto fifth = vector.score_value / 5U;
      if (vector.field10 < fifth) {
        result = 1U;
      } else {
        events += "mask:object=" + object + ":mask=00000020:value=" +
            hex32(vector.mask_value) + ";";
        result = vector.mask_value == 0U ? 0U : 1U;
      }
      break;
    }
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace action_class_predicates_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_class_predicates.tsv");
  if (vectors.size() != 53U) return 53;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    auto vector = vectors[index];
    vector.receiver = 0x00600000U + static_cast<std::uint32_t>(index);
    const auto expected = expected_output(vector);
    const auto actual = run(vector);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
