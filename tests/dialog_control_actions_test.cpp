#include "support/dialog_control_actions_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using dialog_control_actions_test_support::hex32;

std::string expected_output(
    const dialog_control_actions_test_support::Vector& vector) {
  std::string events;
  if (vector.operation == 0x0046DB13U) {
    if (vector.message == 0x111U && (vector.wparam & 0xffffU) == 1U) {
      events += "dispatch:object=" + hex32(vector.receiver) +
          ":method=00000028;";
    }
    events += "finalize:object=" + hex32(vector.receiver) +
        ":message=" + hex32(vector.message) + ":wparam=" +
        hex32(vector.wparam) + ":lparam=" + hex32(vector.lparam) + ";";
  } else if (vector.operation == 0x0046DD05U) {
    events = "deadline:amount=00000002;wait;sound:value=" +
        std::string(vector.mode == 0U ? "0000000a" : "00000009") +
        ":restart=00000001;end-dialog:window=" + hex32(vector.window) +
        ":result=00000001;";
  } else if (vector.operation == 0x0046E32EU) {
    if (vector.mode == 0U) {
      events = "deadline:amount=00000002;wait;sound:value=0000000a:"
          "restart=00000001;";
    }
    events += "end-dialog:window=" + hex32(vector.window) + ":result=" +
        hex32(vector.quantity & 0xffU) + ";";
  } else {
    return {};
  }
  return "name=" + vector.name + " result=00000000 events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_control_actions_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_control_actions.tsv");
  if (vectors.size() != 12U) return 10;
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
