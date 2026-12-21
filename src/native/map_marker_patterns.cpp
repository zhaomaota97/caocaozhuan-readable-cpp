#include <caocao/native/map_marker_patterns.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/grid_tables.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::array<std::array<std::int32_t, 2>, 4> kDiagonalOffsets{{
    {1, -1},
    {1, 1},
    {-1, 1},
    {-1, -1},
}};

}  // namespace

void __cdecl mark_adjacent_cells_45389f(
    std::uint16_t position) noexcept {
  const std::uint8_t origin[2] = {
      static_cast<std::uint8_t>(position & 0xFFU),
      static_cast<std::uint8_t>((position >> 8U) & 0xFFU),
  };
  std::uint8_t neighbor[2];
  (void)set_configuration_pair(neighbor, 0xFFU, 0xFFU);
  for (std::uint32_t direction = 0; direction < 4U; ++direction) {
    const auto* const candidate =
        action_neighbor_coordinates_4359f5(origin, direction);
    (void)copy_record_prefix(neighbor, candidate);
    if (neighbor[0] != 0xFFU) {
      mark_map_cell_453840(neighbor[0], neighbor[1]);
    }
  }
}

void __cdecl mark_diagonal_cells_453913(
    std::uint16_t position) noexcept {
  const auto x = static_cast<std::int32_t>(position & 0xFFU);
  const auto y = static_cast<std::int32_t>((position >> 8U) & 0xFFU);
  for (const auto& offset : kDiagonalOffsets) {
    mark_map_cell_453840(
        static_cast<std::uint8_t>(x + offset[0]),
        static_cast<std::uint8_t>(y + offset[1]));
  }
}

void __cdecl mark_entire_map_453978() noexcept {
  auto& hooks = grid_cell_dependencies();
  for (std::uint8_t y = 0; y < hooks.height(); ++y) {
    for (std::uint8_t x = 0; x < hooks.width(); ++x) {
      mark_map_cell_453840(x, y);
    }
  }
}

}  // namespace caocao::native
