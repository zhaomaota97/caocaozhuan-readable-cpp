#include "support/small_forwarder_variants_fixture.hpp"

#include <cstdio>
#include <cstdint>
#include <string>

namespace {

using small_forwarder_variants_test_support::hex32;

std::string expected_output(
    const small_forwarder_variants_test_support::Vector& vector) {
  std::string extra;
  std::string events;
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x00418A30U: {
      result = 1U;
      const auto pattern = vector.memory_value & 0xFFU;
      const auto mixed = ((pattern * 0x0101U) << 16U) | 0xFFFFU;
      extra = " vtable=00486610 fields=ffffffff/ffffffff/00000000/" +
          hex32(mixed) + "/ffffffff/00000000/00000000/"
          "00000000/00000000/00000000/00000000";
      break;
    }
    case 0x00418B40U: {
      const auto count = static_cast<std::int32_t>(vector.argument0);
      if (count > 0) {
        events += "free-heap:value=" + hex32(vector.argument1) + ";";
      }
      if (count > 1) {
        events += "free-heap:value=" + hex32(vector.argument2) + ";";
      }
      events += "free-heap:value=array;free-heap:value=field20;"
          "tail-42b510:offset=00000004;";
      extra = " vtable=00486628";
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
  using namespace small_forwarder_variants_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/sequence_object_lifecycle.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    const auto actual = run(vector);
    if (actual != expected) {
      std::fprintf(stderr, "expected: %s\nactual:   %s\n",
                   expected.c_str(), actual.c_str());
      return 12;
    }
  }
  return 0;
}
