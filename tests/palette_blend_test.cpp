#include "support/palette_blend_fixture.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

}  // namespace

int main() {
  using namespace caocao::native;
  using namespace palette_blend_test_support;

  std::array<std::uint8_t, 0x300> low_palette{};
  std::array<std::uint8_t, 0x1000> lookup{};
  lookup[0x345U] = 0x91U;
  low_palette[3U] = 3U;
  low_palette[4U] = 4U;
  low_palette[5U] = 5U;

  auto& state = palette_blend_state();
  reset_palette_blend_state();
  state.lookup_blend_indexed_bitmap = lookup;
  const std::array<std::uint8_t, 3> mask{1U, 0U, 1U};
  const std::array<std::uint8_t, 3> source{0x20U, 0x30U, 0x40U};
  std::array<std::uint8_t, 3> destination{0xa1U, 0xa2U, 0xa3U};
  blend_indexed_bitmap(
      3, 1, mask.data(), source.data(), destination.data(), 0, 0,
      low_palette.data(), 0);
  if (destination != std::array<std::uint8_t, 3>{0x91U, 0x30U, 0x91U}) {
    return 10;
  }

  const std::array<std::uint8_t, 4> full_mask{1U, 2U, 3U, 4U};
  const std::array<std::uint8_t, 4> full_source{0x11U, 0x22U, 0x33U, 0x44U};
  std::array<std::uint8_t, 4> full_destination{};
  blend_indexed_bitmap(
      2, 2, full_mask.data(), full_source.data(), full_destination.data(), 0x10,
      0, nullptr, 0);
  if (full_destination != full_source) return 11;

  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/palette_blend.tsv");
    if (vectors.size() < 8U) return 12;
    for (const auto& vector : vectors) {
      const auto output = run(vector);
      if (!contains(output, "name=" + vector.name) ||
          !contains(output, "palette=") || !contains(output, "lookup=")) {
        return 13;
      }
    }
  } catch (const std::exception&) {
    return 14;
  }
  return 0;
}
