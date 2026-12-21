#include "support/bounded_parameters_fixture.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using bounded_parameters_test_support::hex32;
using bounded_parameters_test_support::hex_bytes;

std::string expected_output(const bounded_parameters_test_support::Vector& vector) {
  auto object = bounded_parameters_test_support::initial_object();
  switch (vector.selector & 0xFFU) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      object[0x15U + (vector.selector & 0xFFU)] =
          static_cast<std::uint8_t>(vector.value < 0xFFU
                                        ? vector.value : 0xFFU);
      break;
    case 5: {
      const auto bounded = vector.value < 500U ? vector.value : 500U;
      std::memcpy(object.data() + 0x1C, &bounded, sizeof(bounded));
      break;
    }
    case 6:
      object[0x20] = static_cast<std::uint8_t>(
          vector.value < 250U ? vector.value : 250U);
      break;
    default:
      break;
  }
  return "name=" + vector.name + " selector=" + hex32(vector.selector) +
      " value=" + hex32(vector.value) + " after=" +
      hex_bytes(object.data(), object.size());
}

}  // namespace

int main() {
  using namespace bounded_parameters_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/bounded_parameters.tsv");
  if (vectors.size() != 21U) return 21;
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
