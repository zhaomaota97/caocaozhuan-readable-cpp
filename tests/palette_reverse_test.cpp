#include "support/palette_reverse_fixture.hpp"

#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <exception>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

}  // namespace

int main() {
  using namespace caocao::native;

  if (byte_saturating_subtract_47fad0(0x40U, 0x10U) != 0x30U) return 10;
  if (byte_saturating_subtract_47fad0(0x10U, 0x40U) != 0) return 11;
  if (byte_saturating_subtract_47fad0(0xffU, 0xffU) != 0) return 12;

  std::array<std::uint8_t, 0x300> palette{};
  palette[10U * 3U] = 1;
  palette[10U * 3U + 1U] = 2;
  palette[10U * 3U + 2U] = 3;
  palette[11U * 3U] = 4;
  palette[11U * 3U + 1U] = 5;
  palette[11U * 3U + 2U] = 6;
  const std::array<std::uint8_t, 3> exact_first{1, 2, 3};
  const std::array<std::uint8_t, 3> exact_second{4, 5, 6};
  if (nearest_palette_index_42fb10(
          exact_first.data(), palette.data()) != 10U) return 13;
  if (nearest_palette_index_42fb10(
          exact_second.data(), palette.data()) != 11U) return 14;
  palette[11U * 3U] = 1;
  palette[11U * 3U + 1U] = 2;
  palette[11U * 3U + 2U] = 3;
  if (nearest_palette_index_42fb10(
          exact_first.data(), palette.data()) != 11U) return 15;

  palette.fill(0);
  palette[0xf5U * 3U] = 15;
  palette[0xf4U * 3U + 1U] = 15;
  auto& state = palette_blend_state();
  reset_palette_blend_state();
  rebuild_reverse_palette_42fcc6(palette.data());
  if (state.lookup_4b1b28[0xf00U] != 0xf5U) return 16;
  if (state.lookup_4b1b28[0x0f0U] != 0xf4U) return 17;

  try {
    const auto vectors = palette_reverse_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/palette_reverse.tsv");
    if (vectors.size() != 14U) return 18;
    for (const auto& vector : vectors) {
      const auto output = palette_reverse_test_support::run(vector);
      if (!contains(output, "name=" + vector.name) ||
          !contains(output, "return=") || !contains(output, "lookup=")) {
        return 19;
      }
    }
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
