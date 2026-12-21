#include "support/list_control_runtime_fixture.hpp"

#include <cstddef>
#include <iostream>
#include <string>

namespace {

using list_control_runtime_test_support::hex32;

std::string expected_output(
    const list_control_runtime_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  std::uint32_t result = vector.callee_result;
  std::string extra;
  std::string events;
  switch (vector.operation) {
    case 0x0046EACCU:
      events = "draw=0040e340:object=" + receiver +
          ":dc=" + hex32(vector.argument0) +
          ":window=" + hex32(vector.argument1) +
          ";paint=004663f9:object=" + hex32(vector.receiver + 0x24U) +
          ":dc=" + hex32(vector.argument0) +
          ":window=" + hex32(vector.argument1) + ";";
      break;
    case 0x0046CD5EU:
      result = vector.callee_result & 0xFFU;
      events = "table:object=" + hex32(0x004AE4E0U +
          (vector.argument0 & 0xFFU) * 0x3CU) +
          ":index=" + hex32(vector.argument1 & 0xFFU) + ";";
      break;
    case 0x0046D1D5U:
      result = vector.memory_value == 0U || vector.argument1 == 0U
          ? 0U : vector.callee_result;
      if (vector.memory_value != 0U) {
        events = "lookup:object=" + hex32(vector.memory_value) +
            ":key=" + hex32(vector.argument0) + ";";
      }
      break;
    case 0x0046D96FU:
      result = 0U;
      events = "show-window:window=" + hex32(vector.memory_value) +
          ":command=00000000;set-parent:window=" +
          hex32(vector.memory_value) + ":parent=" +
          hex32(vector.argument2) + ";destroy-chain:object=" + receiver + ";";
      break;
    case 0x0046D3F9U:
      result = 0U;
      extra = " field28=00000000";
      events = "get-parent:window=" + hex32(vector.argument0) +
          ";set-active-window:window=" + hex32(vector.argument1) +
          ";destroy-window:window=" + hex32(vector.argument0) + ";";
      break;
    case 0x0046CBC9U: {
      result = 0U;
      auto count = static_cast<std::int32_t>(vector.argument0);
      if (count > 0) {
        --count;
        if (count == 0) {
          events = "destroy-image-list:image-list=" +
              hex32(vector.memory_value) + ";";
        }
      }
      extra = " count=" + hex32(static_cast<std::uint32_t>(count));
      events += "reset-action-panel:object=" + receiver + ";";
      break;
    }
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) + extra +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace list_control_runtime_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/list_control_runtime.tsv");
  if (vectors.size() != 18U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    if (expected.empty()) return 11;
    const auto actual = run(vectors[index]);
    if (actual != expected) {
      std::cerr << "mismatch at row " << index + 2U << '\n'
                << "expected: " << expected << '\n'
                << "actual:   " << actual << '\n';
      return 12;
    }
  }
  return 0;
}
