#include <action_unit_region_commit_fixture.hpp>

#include <algorithm>
#include <iostream>
#include <string>

namespace {

using action_unit_region_commit_test_support::hex32;

bool matches(std::uint32_t selector, std::uint32_t state) {
  switch (selector) {
    case 0:
    case 1:
    case 2:
    case 3:
      return selector == state;
    case 4:
      return state == 0U || state == 1U;
    case 5:
      return state == 2U || state == 3U;
    case 6:
      return true;
    default:
      return false;
  }
}

std::string expected(const action_unit_region_commit_test_support::Vector& v) {
  using namespace action_unit_region_commit_test_support;
  std::string result = "init;";
  const auto final_x = static_cast<std::uint8_t>(std::min<std::uint32_t>(
      static_cast<std::uint8_t>(v.x_end),
      static_cast<std::uint8_t>(v.map_width) - 1U));
  const auto final_y = static_cast<std::uint8_t>(std::min<std::uint32_t>(
      static_cast<std::uint8_t>(v.y_end),
      static_cast<std::uint8_t>(v.map_height) - 1U));
  for (std::uint32_t y = static_cast<std::uint8_t>(v.y_start);
       y <= final_y; ++y) {
    for (std::uint32_t x = static_cast<std::uint8_t>(v.x_start);
         x <= final_x; ++x) {
      const auto value = (v.occupancy_mask >> (y * 9U + x * 3U)) & 7U;
      const auto occupant_value = value == 0U ? 0xFFU : value - 1U;
      result += "occupant=" + hex32(x) + ':' + hex32(y) + ':' +
          hex32(occupant_value) + ';';
      if (occupant_value == 0xFFU) continue;
      const auto record = kUnitRecordBase + occupant_value * kUnitRecordStride;
      result += "config=" + hex32(record) + ';';
      if (((v.configured_mask >> occupant_value) & 1U) == 0U) continue;
      const auto state = (v.state_bits >> (occupant_value * 2U)) & 3U;
      result += "state=" + hex32(record) + ';';
      if (!matches(v.state_selector & 0xFFU, state)) continue;
      result += "identity=" + hex32(record) + ';';
      result += "commit=" + hex32(kReceiver) + ':' +
          hex32(v.identity_base + occupant_value) + ':' +
          hex32(v.commit_selector & 0xFFU) + ':' +
          hex32(v.configuration_identity) + ':' + hex32(v.x & 0xFFU) + ':' +
          hex32(v.y & 0xFFU) + ';';
    }
  }
  return result;
}

}  // namespace

int main() {
  using namespace action_unit_region_commit_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_region_commit.tsv");
  if (vectors.size() != 9U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    const auto want = expected(vectors[index]);
    if (actual == want) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n'
              << "expected: " << want << '\n'
              << "actual:   " << actual << '\n';
    return 2;
  }
  return 0;
}
