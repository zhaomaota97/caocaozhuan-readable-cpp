#include "support/resource_record_loaders_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using resource_record_loaders_test_support::hex32;
using resource_record_loaders_test_support::hex8;
using resource_record_loaders_test_support::Vector;

std::string expected_output(const Vector& vector) {
  bool copies = false;
  std::uint32_t index = vector.record_index;
  switch (vector.operation) {
    case 0x0040BF56U:
      copies = true;
      break;
    case 0x0040BF82U:
      copies = vector.record_index < 0x44U;
      if (copies) index += 0x96U;
      break;
    case 0x0040BFA4U:
      copies = vector.record_index <= 0x3AU;
      if (copies) index += 0xFAU;
      break;
    case 0x0040BFC6U:
      copies = vector.record_index < 0x35U;
      if (copies) index += 0x15EU;
      break;
    case 0x0040BFE8U:
      copies = vector.record_index < 0xAEU;
      if (copies) index += 0x1C2U;
      break;
    case 0x0040C00DU:
      copies = vector.record_index < 0x1AU;
      if (copies) index += 0x28AU;
      break;
    default:
      return {};
  }

  std::string events;
  if (copies) {
    events = "copy:object=004ae4bc:offset=" + hex32(index * 200U) +
        ":buffer=" + hex32(vector.destination) +
        ":bytes=000000c8;";
  }
  const auto tail = copies ? std::uint8_t{0} : vector.initial_tail;
  return "name=" + vector.name + " tail=" + hex8(tail) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace resource_record_loaders_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/resource_record_loaders.tsv");
  if (vectors.size() != 25U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    if (run(vector) != expected) return 12;
  }
  return 0;
}
