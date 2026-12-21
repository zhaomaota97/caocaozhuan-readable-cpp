#include "support/small_forwarder_variants_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using small_forwarder_variants_test_support::hex32;

std::string expected_output(
    const small_forwarder_variants_test_support::Vector& vector) {
  std::string events;
  std::uint32_t final_state = vector.memory_value & 0xFFFFU;
  switch (vector.operation) {
    case 0x00418194U:
      final_state &= 0xFFDFU;
      events = "method=00410077:object=" + hex32(vector.receiver) +
          ":mode=00000001:arguments=0000ffff/00000000/00000000:"
          "bytes=00000004;";
      break;
    case 0x004181DDU:
      events = "method=00410077:object=" + hex32(vector.receiver) +
          ":mode=00000001:arguments=" + hex32(vector.argument0) +
          "/00000000/00000000:bytes=00000004;"
          "call=004180c1:object=00492f90:argument=0000ffff;";
      break;
    case 0x00418238U:
      events = "call=004180c1:object=00492f90:argument=0000ffff;";
      final_state = (final_state | vector.argument1) & ~vector.argument1;
      final_state &= 0xFFFFU;
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=00000000 state=" +
      hex32(final_state) + " events=" + events;
}

}  // namespace

int main() {
  using namespace small_forwarder_variants_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/status_flag_helpers.tsv");
  if (vectors.size() != 11U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
