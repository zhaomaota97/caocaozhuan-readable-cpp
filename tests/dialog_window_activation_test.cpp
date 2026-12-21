#include "support/dialog_window_activation_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using dialog_window_activation_test_support::hex32;

std::string expected_output(
    const dialog_window_activation_test_support::Vector& vector) {
  const auto window = hex32(vector.window);
  std::string events;
  std::uint32_t result = 0;
  std::uint32_t field14 = 0;
  switch (vector.operation) {
    case 0x0046E70CU:
      events = "is-enabled:window=" + window + ";";
      if (vector.enabled == 0U) {
        events += "enable-window:window=" + window + ":enable=00000001;";
        field14 = 1U;
      }
      events += "attach-window:object=" + hex32(vector.receiver) +
          ":window=" + window + ";";
      break;
    case 0x0046E9F9U:
      events = "is-window:window=" + window + ";";
      if (vector.is_window != 0U) {
        events += "lookup:key=" + window + ";";
        if (vector.lookup_result != 0U) {
          events += "dispatch:object=" + hex32(vector.lookup_result) +
              ":method=00000024;";
          result = vector.virtual_return == 1U ? 1U : 0U;
        }
      }
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " field14=" + hex32(field14) + " events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_window_activation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_window_activation.tsv");
  if (vectors.size() != 8U) return 10;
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
