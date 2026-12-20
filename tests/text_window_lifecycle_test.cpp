#include "support/text_window_lifecycle_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using text_window_lifecycle_test_support::hex32;
using text_window_lifecycle_test_support::Vector;

std::string expected_output(const Vector& vector) {
  std::uint32_t result = 0;
  std::uint32_t vtable = vector.initial_vtable;
  std::string events;
  if (vector.operation == 0x0040DEC0U) {
    result = vector.receiver;
    vtable = 0x00486458U;
    events = "base:object=" + hex32(vector.receiver) +
        ";member:object=" + hex32(vector.receiver + 0x2CU) + ";";
  } else if (vector.operation == 0x0040DF20U) {
    result = vector.destroy_result;
    events = "member:object=" + hex32(vector.receiver + 0x2CU) +
        ";base:object=" + hex32(vector.receiver) + ";";
  } else {
    return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " vtable=" + hex32(vtable) + " events=" + events;
}

}  // namespace

int main() {
  using namespace text_window_lifecycle_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_window_lifecycle.tsv");
  if (vectors.size() != 4U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
