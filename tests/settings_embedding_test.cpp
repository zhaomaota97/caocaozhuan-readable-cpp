#include <settings_embedding_fixture.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace {

using settings_embedding_test_support::hex32;
using settings_embedding_test_support::Vector;

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

void position_embedded(const Vector& vector, std::uint8_t* bytes) {
  if ((vector.first & 0xFFU) == 0xFFU) {
    const std::uint32_t inset = 0x30U;
    std::memcpy(bytes + 8U, &inset, sizeof(inset));
    std::memcpy(bytes + 12U, &inset, sizeof(inset));
    return;
  }
  const auto x = vector.camera_left +
      static_cast<std::uint32_t>(vector.first & 0xFFU) * 0x30U -
      vector.viewport_x;
  const auto y = vector.camera_top +
      static_cast<std::uint32_t>(vector.second & 0xFFU) * 0x30U -
      vector.viewport_y;
  std::memcpy(bytes + 8U, &x, sizeof(x));
  std::memcpy(bytes + 12U, &y, sizeof(y));
}

std::string expected_hash(const Vector& vector) {
  std::vector<std::uint8_t> receiver(
      vector.operation == 0x0045B930U ? 0x14U : 0x44U, 0xa5U);
  if (vector.operation == 0x0045B930U) {
    position_embedded(vector, receiver.data());
  } else {
    const std::uint32_t zero = 0;
    std::memcpy(receiver.data() + 0x34U, &zero, sizeof(zero));
    std::memcpy(receiver.data() + 0x38U, &zero, sizeof(zero));
    std::memcpy(receiver.data() + 0x3cU, &zero, sizeof(zero));
    std::memcpy(receiver.data() + 0x40U, &zero, sizeof(zero));
    std::memcpy(receiver.data() + 0x24U, &zero, sizeof(zero));
    receiver[0x28] = 0xFFU;
    position_embedded(vector, receiver.data() + 0x24U);
  }
  return hex32(fnv1a(receiver.data(), receiver.size()));
}

}  // namespace

int main() {
  using namespace settings_embedding_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_embedding.tsv");
  if (vectors.size() != 8U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_hash(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << "\n"
              << "expected: " << expected << "\n"
              << "actual:   " << actual << '\n';
    return 2;
  }
  return 0;
}
