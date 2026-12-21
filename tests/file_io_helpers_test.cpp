#include "support/small_forwarder_variants_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using small_forwarder_variants_test_support::hex32;

std::string expected_output(
    const small_forwarder_variants_test_support::Vector& vector) {
  std::uint32_t result = 0;
  std::string event;
  switch (vector.operation) {
    case 0x00419102U:
      result = vector.memory_value == 0U || vector.argument0 >= 7U
          ? 0U
          : vector.argument2;
      if (vector.memory_value != 0U) {
        const auto last_attempt = vector.argument0 > 6U
            ? 6U
            : vector.argument0;
        for (std::uint32_t attempt = 0; attempt <= last_attempt; ++attempt) {
          event += "read-file:handle=" + hex32(vector.memory_value) +
              ":bytes=" + hex32(vector.argument1) +
              ":attempt=" + hex32(attempt) + ";";
        }
      }
      break;
    case 0x004191AFU:
      if (vector.memory_value != 0U) {
        event = "set-file-pointer:handle=" + hex32(vector.memory_value) +
            ":distance=" + hex32(vector.argument0) + ":method=" +
            hex32(vector.argument1 <= 2U ? vector.argument1 : 0U) + ";";
      }
      break;
    case 0x0041923CU:
      result = vector.memory_value == 0U || vector.callee_result == 0U
          ? 0U
          : vector.argument1;
      if (vector.memory_value != 0U) {
        event = "write-file:handle=" + hex32(vector.memory_value) +
            ":bytes=" + hex32(vector.argument0) +
            ":written=" + hex32(vector.argument1) + ";";
      }
      break;
    case 0x0041929AU:
      result = vector.callee_result == 0U ? 0U : vector.argument1;
      event = "set-file-pointer:handle=" + hex32(vector.memory_value) +
          ":distance=" + hex32(vector.argument0) + ":method=00000000;"
          "write-file:handle=" + hex32(vector.memory_value) +
          ":bytes=" + hex32(vector.argument1) +
          ":written=" + hex32(vector.argument1) + ";";
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + event;
}

}  // namespace

int main() {
  using namespace small_forwarder_variants_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/file_io_helpers.tsv");
  if (vectors.size() != 14U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
