#include <caocao/native/action_tile_walk.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kRangeContainer = 0x004AEB38U;
constexpr std::uintptr_t kBlockContainer = 0x004AAB68U;
constexpr std::uintptr_t kCandidateCursor = 0x004B2C34U;
constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kRangeMapOffset = 0x12C0U;
constexpr std::uint32_t kBlockMapOffset = 0x0C80U;
constexpr std::uint8_t kEmpty = 0xFFU;

constexpr std::array<std::array<std::int8_t, 2>, 4> kDiagonalOffsets = {{
    {+1, -1},
    {+1, +1},
    {-1, +1},
    {-1, -1},
}};

const void* unit_record(std::uint8_t unit) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + static_cast<std::uint32_t>(unit) *
                            kUnitRecordStride));
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_4b422c;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_4b422d;
}

std::uintptr_t default_range_cell(
    std::uint32_t linear_index, std::uint8_t value) noexcept {
  const auto base = container_extent_pointer_47fa40(
      reinterpret_cast<void*>(kRangeContainer), 0, 0, 4);
  auto* const cell = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(base) + kRangeMapOffset + linear_index);
  *cell = value;
  return reinterpret_cast<std::uintptr_t>(cell);
}

std::uintptr_t default_visibility_cell(
    std::uint32_t linear_index, std::uint8_t value) noexcept {
  const auto base = container_extent_pointer_47fa40(
      reinterpret_cast<void*>(kBlockContainer), 0, 0, 4);
  auto* const cell = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(base) + linear_index);
  *cell = value;
  return reinterpret_cast<std::uintptr_t>(cell);
}

std::uintptr_t default_blocked_cell(
    std::uint32_t linear_index, std::uint8_t value) noexcept {
  const auto base = container_extent_pointer_47fa40(
      reinterpret_cast<void*>(kBlockContainer), 0, 0, 4);
  auto* const cell = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(base) + kBlockMapOffset + linear_index);
  *cell = value;
  return reinterpret_cast<std::uintptr_t>(cell);
}

std::uint8_t __cdecl default_tile_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile_435884(coordinates);
}

bool __cdecl default_unit_is_first_group(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __cdecl default_unit_value(const void* record) noexcept {
  return field_u32_472c90(record);
}

std::uintptr_t __cdecl default_append_candidate(
    std::uint8_t candidate) noexcept {
  auto* const cursor = reinterpret_cast<std::uintptr_t*>(kCandidateCursor);
  auto* const output = reinterpret_cast<std::uint8_t*>(*cursor);
  *output = candidate;
  *cursor += 1;
  return *cursor;
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates_4359f5(position, direction);
}

std::uint8_t* __cdecl default_copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

constexpr ActionTileWalkDependencies kDefaultDependencies = {
    &default_map_width,
    &default_map_height,
    &default_range_cell,
    &default_visibility_cell,
    &default_blocked_cell,
    &default_tile_occupant,
    &default_unit_is_first_group,
    &default_unit_value,
    &default_append_candidate,
    &default_neighbor_coordinates,
    &default_copy_pair,
    &action_write_range_tile_437a04,
};

ActionTileWalkDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTileWalkDependencies& action_tile_walk_dependencies() noexcept {
  return dependencies;
}

void reset_action_tile_walk_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl action_write_range_tile_437a04(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint32_t flags, std::uint8_t blocked) noexcept {
  auto& hooks = action_tile_walk_dependencies();
  const auto width = hooks.map_width();
  if (x >= width) return x;
  const auto height = hooks.map_height();
  if (y >= height) return height;

  if ((flags & 0x80U) == 0U) {
    const auto index = static_cast<std::uint32_t>(
        static_cast<std::uint32_t>(x) +
        static_cast<std::uint32_t>(y) * width);
    (void)hooks.write_range_cell(index, marker);
    (void)hooks.write_visibility_cell(index, marker);
  }

  if (blocked != 0U) {
    const auto index = static_cast<std::uint32_t>(
        static_cast<std::uint32_t>(x) +
        static_cast<std::uint32_t>(y) * width);
    return static_cast<std::uint8_t>(
        hooks.write_blocked_cell(index, 1U));
  }

  const std::uint8_t coordinates[2] = {x, y};
  const auto occupant = hooks.tile_occupant(coordinates);
  if (occupant == kEmpty) return occupant;

  const auto marker_group = hooks.unit_is_first_group(unit_record(marker));
  const auto occupant_group =
      hooks.unit_is_first_group(unit_record(occupant));
  if ((flags & 1U) != 0U) {
    if (marker_group == occupant_group &&
        hooks.unit_value(unit_record(occupant)) > 0U) {
      return static_cast<std::uint8_t>(
          hooks.append_candidate(occupant));
    }
    return static_cast<std::uint8_t>(occupant_group);
  }

  if (marker_group != occupant_group &&
      hooks.unit_value(unit_record(occupant)) > 0U) {
    return static_cast<std::uint8_t>(hooks.append_candidate(occupant));
  }
  return static_cast<std::uint8_t>(occupant_group);
}

void __cdecl action_write_direct_neighbors_437bfa(
    const std::uint8_t* position, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept {
  auto& hooks = action_tile_walk_dependencies();
  std::uint8_t coordinates[2] = {kEmpty, kEmpty};
  for (std::uint32_t direction = 0; direction < 4U; ++direction) {
    const auto* const neighbor =
        hooks.neighbor_coordinates(position, direction);
    (void)hooks.copy_pair(coordinates, neighbor);
    if (coordinates[0] != kEmpty) {
      (void)hooks.write_range_tile(
          coordinates[0], coordinates[1], marker, flags, blocked);
    }
  }
}

void __cdecl action_write_diagonal_neighbors_437c7a(
    const std::uint8_t* position, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept {
  auto& hooks = action_tile_walk_dependencies();
  for (std::uint32_t direction = 0; direction < 4U; ++direction) {
    const auto x = static_cast<std::uint8_t>(
        position[0] + kDiagonalOffsets[direction][0]);
    const auto y = static_cast<std::uint8_t>(
        position[1] + kDiagonalOffsets[direction][1]);
    (void)hooks.write_range_tile(x, y, marker, flags, blocked);
  }
}

void __cdecl action_write_entire_map_437ce9(
    std::uint8_t marker, std::uint32_t flags,
    std::uint32_t blocked) noexcept {
  auto& hooks = action_tile_walk_dependencies();
  const auto width = hooks.map_width();
  const auto height = hooks.map_height();
  const auto flag_byte = static_cast<std::uint8_t>(flags);
  const auto blocked_byte = static_cast<std::uint8_t>(blocked);
  for (std::uint8_t y = 0; y < height; ++y) {
    for (std::uint8_t x = 0; x < width; ++x) {
      (void)hooks.write_range_tile(x, y, marker, flag_byte, blocked_byte);
    }
  }
}

}  // namespace caocao::native
