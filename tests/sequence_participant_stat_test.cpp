#include "support/small_forwarder_variants_fixture.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace {

using small_forwarder_variants_test_support::hex32;

std::uint32_t expected_result(
    const small_forwarder_variants_test_support::Vector& vector) {
  const std::array<std::uint32_t, 4> packed = {
      vector.receiver, vector.argument1,
      vector.argument2, vector.memory_value};
  const auto count = static_cast<std::uint8_t>(vector.argument0);
  std::array<std::uint8_t, 16> records{};
  std::array<std::uint8_t, 16> statistics{};
  for (std::uint8_t index = 0; index < count; ++index) {
    const auto id = static_cast<std::uint8_t>(
        packed[index / 4U] >> ((index % 4U) * 8U));
    records[id] = static_cast<std::uint8_t>(
        vector.callee_result + index * 0x31U);
  }
  for (std::uint8_t index = 0; index < count; ++index) {
    const auto id = static_cast<std::uint8_t>(
        packed[index / 4U] >> ((index % 4U) * 8U));
    statistics[index] = records[id];
  }
  for (std::uint8_t outer = 0; outer < count; ++outer) {
    std::uint8_t inner = 0;
    while (inner < static_cast<std::uint8_t>(count - 1U)) {
      if (statistics[inner] < statistics[inner + 1U]) {
        const auto temporary = statistics[inner];
        statistics[inner] = statistics[inner + 1U];
        statistics[inner + 1U] = temporary;
      }
      ++inner;
    }
  }
  const auto trim = static_cast<std::uint8_t>(count / 4U);
  const auto sum_end = static_cast<std::uint8_t>(count - trim);
  std::uint32_t sum = 0;
  for (std::uint8_t index = trim; index < sum_end; ++index) {
    sum += statistics[index];
  }
  return sum / static_cast<std::uint8_t>(count - trim * 2U);
}

}  // namespace

int main() {
  using namespace small_forwarder_variants_test_support;
  for (const auto index : caocao::native::sequence_candidate_indices()) {
    if (index != 0xFFFFU) return 9;
  }
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/sequence_participant_stat.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = "name=" + vector.name + " result=" +
        hex32(expected_result(vector)) + " events=";
    if (run(vector) != expected) return 12;
  }
  return 0;
}
