#include "support/object_storage_initialization_fixture.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using object_storage_initialization_test_support::hex32;
using object_storage_initialization_test_support::hex_bytes;

std::string expected_output(
    const object_storage_initialization_test_support::Vector& vector) {
  auto object = object_storage_initialization_test_support::initial_object(vector);
  const std::uint32_t zero = 0;
  std::memcpy(object.data() + 0x14, &zero, sizeof(zero));
  std::memcpy(object.data() + 0x520, &zero, sizeof(zero));
  const std::string events =
      "repeat:offset=00000019:stride=00000005:count=000000fa:"
      "callback=identity;identity:offset=00000508;";
  return "name=" + vector.name + " result=00000000 events=" + events +
      "after=" + hex_bytes(object.data(), object.size());
}

}  // namespace

int main() {
  using namespace object_storage_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/object_storage_initialization.tsv");
  if (vectors.size() != 5U) return 5;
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
