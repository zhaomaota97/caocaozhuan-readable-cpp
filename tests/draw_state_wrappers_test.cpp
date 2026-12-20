#include "support/draw_state_wrappers_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using draw_state_wrappers_test_support::hex32;
using draw_state_wrappers_test_support::Vector;

std::string expected_output(const Vector& vector) {
  std::string events;
  switch (vector.operation) {
    case 0x0040E310U:
    case 0x0040E340U:
    case 0x0040E370U:
      events = "draw:first=" + hex32(vector.argument0) +
          ":second=" + hex32(vector.argument1) +
          ":third=00000001";
      if (vector.operation == 0x0040E370U) {
        events += ":fourth=00000000:fifth=00000000;";
      } else {
        events += ":fourth=00000000;";
      }
      break;
    case 0x0040D910U:
      events = "triplet:object=" + hex32(vector.receiver) +
          ":first=" + hex32(vector.argument0 & 0xFFU) +
          ":second=" + hex32((vector.argument0 >> 8U) & 0xFFU) +
          ":third=" + hex32((vector.argument0 >> 16U) & 0xFFU) + ";";
      break;
    case 0x0040E460U:
      events = "cleanup:object=" +
          hex32(vector.receiver + 0x0CU) + ";";
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" +
      hex32(vector.callee_result) + " events=" + events;
}

}  // namespace

int main() {
  using namespace draw_state_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/draw_state_wrappers.tsv");
  if (vectors.size() != 19U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
