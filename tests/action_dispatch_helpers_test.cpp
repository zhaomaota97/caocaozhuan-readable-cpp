#include "support/action_dispatch_helpers_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {
void expect(bool condition, int line) {
  if (condition) return;
  std::cerr << line << '\n';
  std::exit(1);
}

std::string expected_for(
    const action_dispatch_helpers_test_support::Vector& vector) {
  using namespace action_dispatch_helpers_test_support;
  const auto action = vector.action & 0xFFU;
  const auto record = record_address(vector.unit_index);
  std::string events;
  std::uint32_t result = 0;
  if (vector.function == 0x0042097AU) {
    if (action <= 19U) {
      const auto group = action / 5U;
      const std::uint32_t values[] = {
          vector.first_result,
          vector.editable_result,
          vector.second_result,
          vector.selection_result,
      };
      const auto predicate_result = values[group];
      events = "tile:" + hex32(record + 6U) + ':' + hex32(vector.tile_code) +
               ";predicate:" + std::to_string(group + 1U) + ':' +
               hex32(vector.tile_code & 0xFFU) + ':' +
               hex32(predicate_result) + ';';
      result = predicate_result != 0U;
    } else {
      result = 1U;
    }
  } else if (vector.function == 0x00420E25U) {
    std::uint32_t mask = 0;
    const char* operation = nullptr;
    switch (action) {
      case 0x1F:
      case 0x20:
        mask = 8U;
        operation = "set";
        break;
      case 0x21:
      case 0x22:
        mask = 0x10U;
        operation = "set";
        break;
      case 0x23:
      case 0x24:
        mask = 2U;
        operation = "set";
        break;
      case 0x25:
        mask = 4U;
        operation = "set";
        break;
      case 0x2E:
      case 0x2F:
      case 0x43:
        mask = 0x1EU;
        operation = "clear";
        break;
      default:
        break;
    }
    if (operation != nullptr) {
      events += operation;
      events += ':' + hex32(record) + ':' + hex32(mask) + ';';
    }
    events += "value:" + hex32(record) + ':' + hex32(vector.action_index) +
              ";refresh:" + hex32(vector.action_index) + ';';
  }
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}
}  // namespace

int main() {
  using namespace action_dispatch_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dispatch_helpers.tsv");
  expect(vectors.size() == 30U, __LINE__);
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    const auto expected = expected_for(vector);
    if (actual != expected) {
      std::cerr << "expected=" << expected << "\nactual=" << actual << '\n';
      expect(false, __LINE__);
    }
  }
  return 0;
}
