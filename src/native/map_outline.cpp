#include <caocao/native/map_outline.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/map_marker_patterns.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004AF4A8U;

void default_clear_marker_buffer() noexcept {
  auto* const buffer = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(container_initial_probe_40e090(
          reinterpret_cast<void*>(kMapContainer))));
  fill_u32_47fd13(buffer, 0x640U, 0U);
}

constexpr MapMarkerEntryDependencies kDefaultMarkerEntryDependencies = {
    &default_clear_marker_buffer,
    &mark_map_outline_452898,
};

MapMarkerEntryDependencies marker_entry_dependencies =
    kDefaultMarkerEntryDependencies;

void mark(const MapOutlineState& state, int dx, int dy) noexcept {
  mark_map_cell_453840(
      static_cast<std::uint8_t>(static_cast<int>(state.x) + dx),
      static_cast<std::uint8_t>(static_cast<int>(state.y) + dy));
}

int absolute(int value) noexcept {
  return value < 0 ? -value : value;
}

void mark_diamond(int radius, const MapOutlineState& state) noexcept {
  for (int dy = -radius; dy <= radius; ++dy) {
    for (int dx = -radius; dx <= radius; ++dx) {
      if (absolute(dx) + absolute(dy) == radius) mark(state, dx, dy);
    }
  }
}

void mark_band_radius3(const MapOutlineState& state) noexcept {
  for (int index = 0; index < 3; ++index) {
    mark(state, -1 + index, -2);
    mark(state, -1 + index, 2);
  }
  for (int index = 0; index < 3; ++index) {
    mark(state, 2, -1 + index);
    mark(state, -2, -1 + index);
  }
}

void mark_band_radius4(const MapOutlineState& state) noexcept {
  for (int index = 0; index < 3; ++index) {
    mark(state, -1 + index, -3);
    mark(state, -1 + index, 3);
  }
  for (int index = 0; index < 3; ++index) {
    mark(state, 3, -1 + index);
    mark(state, -3, -1 + index);
  }
}

void mark_cardinal(int radius, const MapOutlineState& state) noexcept {
  mark(state, -radius, 0);
  mark(state, radius, 0);
  mark(state, 0, -radius);
  mark(state, 0, radius);
}

void mark_case_4(const MapOutlineState& state) noexcept {
  mark_band_radius3(state);
  mark_band_radius4(state);
  mark(state, -2, -2);
  mark(state, 2, 2);
  mark(state, 2, -2);
  mark(state, -2, 2);
  mark_cardinal(4, state);
}

}  // namespace

MapMarkerEntryDependencies& map_marker_entry_dependencies() noexcept {
  return marker_entry_dependencies;
}

void reset_map_marker_entry_dependencies() noexcept {
  marker_entry_dependencies = kDefaultMarkerEntryDependencies;
}

void __fastcall mark_map_outline_452898(
    const MapOutlineState* state, void* unused_edx,
    std::uint32_t include_center) noexcept {
  (void)unused_edx;
  if (include_center != 0U) mark(*state, 0, 0);

  switch (state->pattern) {
    case 0:
      mark_adjacent_cells_45389f(
          static_cast<std::uint16_t>(state->x | (state->y << 8U)));
      break;
    case 1: {
      const auto position =
          static_cast<std::uint16_t>(state->x | (state->y << 8U));
      mark_adjacent_cells_45389f(position);
      mark_diagonal_cells_453913(position);
      break;
    }
    case 2:
      mark_diagonal_cells_453913(
          static_cast<std::uint16_t>(state->x | (state->y << 8U)));
      mark_cardinal(2, *state);
      break;
    case 3:
      mark_diagonal_cells_453913(
          static_cast<std::uint16_t>(state->x | (state->y << 8U)));
      mark_band_radius3(*state);
      mark_cardinal(3, *state);
      break;
    case 4:
      mark_diagonal_cells_453913(
          static_cast<std::uint16_t>(state->x | (state->y << 8U)));
      mark_case_4(*state);
      break;
    case 5:
      mark_adjacent_cells_45389f(
          static_cast<std::uint16_t>(state->x | (state->y << 8U)));
      mark_cardinal(2, *state);
      break;
    case 6: {
      const auto position =
          static_cast<std::uint16_t>(state->x | (state->y << 8U));
      mark_adjacent_cells_45389f(position);
      mark_diagonal_cells_453913(position);
      mark_cardinal(2, *state);
      break;
    }
    case 7:
      mark_diamond(4, *state);
      break;
    case 8:
      mark_diamond(4, *state);
      mark_diamond(5, *state);
      break;
    case 9:
      mark_cardinal(2, *state);
      break;
    case 10:
      mark_entire_map_453978();
      break;
    case 12: {
      const auto position =
          static_cast<std::uint16_t>(state->x | (state->y << 8U));
      mark_adjacent_cells_45389f(position);
      mark_diagonal_cells_453913(position);
      mark_band_radius3(*state);
      mark_cardinal(3, *state);
      break;
    }
    case 13: {
      const auto position =
          static_cast<std::uint16_t>(state->x | (state->y << 8U));
      mark_adjacent_cells_45389f(position);
      mark_diagonal_cells_453913(position);
      mark_case_4(*state);
      break;
    }
    case 14:
      for (int index = 0; index < 3; ++index) {
        mark(*state, -3, -1 + index);
        mark(*state, 3, -1 + index);
        mark(*state, -1 + index, -3);
        mark(*state, -1 + index, 3);
      }
      break;
    case 15:
      for (int index = 0; index < 5; ++index) {
        mark(*state, -2 + index, -3);
        mark(*state, -2 + index, 3);
        mark(*state, -3, -2 + index);
        mark(*state, 3, -2 + index);
      }
      break;
    default:
      break;
  }
}

void __fastcall set_map_outline_4539dc(
    MapOutlineState* state, void* unused_edx, std::uint32_t packed_position,
    std::uint32_t pattern, std::uint32_t include_center) noexcept {
  state->pattern = static_cast<std::uint8_t>(pattern);
  state->x = static_cast<std::uint8_t>(packed_position);
  state->y = static_cast<std::uint8_t>(packed_position >> 8U);
  auto& hooks = map_marker_entry_dependencies();
  hooks.clear_marker_buffer();
  if (state->pattern != 0xFFU) {
    hooks.apply_outline_452898(state, unused_edx, include_center);
  }
}

void __fastcall mark_unit_outline_453a40(
    MapOutlineState* state, void* unused_edx, std::uint32_t unit) noexcept {
  (void)unused_edx;
  auto& marker_hooks = map_marker_entry_dependencies();
  marker_hooks.clear_marker_buffer();
  const auto unit_index = unit & 0xFFU;
  if (unit_index == 0xFFU) {
    state->pattern = 0xFFU;
    return;
  }

  state->pattern = 0U;
  std::array<std::uint8_t, 2> coordinates{};
  (void)copy_record_prefix(
      coordinates.data(),
      action_candidate_dependencies().unit_coordinates(unit_index));
  mark_map_cell_453840(coordinates[0], coordinates[1]);
}

}  // namespace caocao::native
