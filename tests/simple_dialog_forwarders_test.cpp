#include "support/simple_dialog_forwarders_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using simple_dialog_forwarders_test_support::hex32;

std::string expected_output(
    const simple_dialog_forwarders_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  const auto first = hex32(vector.argument0);
  const auto second = hex32(vector.argument1);
  std::string events;
  switch (vector.operation) {
    case 0x0044049EU:
      events = "reset:object=" + receiver +
          ":first=00000000:second=000000ff:third=000000ff;";
      break;
    case 0x0045BAB4U:
      events = "update:object=" + receiver + ":value=" +
          hex32(vector.argument0 & 0xFFU) + ";end-dialog:window=" +
          hex32(vector.window) + ":result=00000000;";
      break;
    case 0x004350C0U:
      events = "dispatch:object=" + receiver +
          ":first=" + hex32(vector.byte0) +
          ":second=" + hex32((vector.argument1 & 0xFFFFFF00U) |
                             (vector.byte1 & 0xFFU)) +
          ":third=" + first + ":fourth=" + second + ";";
      break;
    case 0x00425BE0U:
      events = "window-pair:object=" + receiver +
          ":window=" + hex32(vector.global_window) +
          ":first=" + first + ":second=" + second + ";";
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=00000000 events=" + events;
}

}  // namespace

int main() {
  using namespace simple_dialog_forwarders_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/simple_dialog_forwarders.tsv");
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
