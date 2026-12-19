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
constexpr std::uintptr_t kSecondaryCandidates = 0x004AC748U;
constexpr std::uintptr_t kSelectedCandidate = 0x004B2C28U;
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

void __cdecl default_reset_candidates(bool reset) noexcept {
  if (reset) {
    *reinterpret_cast<std::uintptr_t*>(kCandidateCursor) = kSecondaryCandidates;
  }
}

const std::uint8_t* __cdecl default_secondary_candidates() noexcept {
  return reinterpret_cast<const std::uint8_t*>(kSecondaryCandidates);
}

std::uint8_t __cdecl default_selected_candidate() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kSelectedCandidate);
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
    &action_write_direct_neighbors_437bfa,
    &action_write_diagonal_neighbors_437c7a,
    &action_write_entire_map_437ce9,
    &default_reset_candidates,
    &default_secondary_candidates,
    &default_selected_candidate,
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

std::uint8_t __fastcall action_expand_range_shape_436586(
    const void* object, void*, const std::uint8_t* position,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  const auto mode_byte = static_cast<std::uint8_t>(mode);
  if (mode_byte == kEmpty) return kEmpty;

  auto& hooks = action_tile_walk_dependencies();
  if (blocked == 0U) hooks.reset_candidates(true);

  const auto* const object_bytes =
      static_cast<const std::uint8_t*>(object);
  const auto marker = object_bytes[4];
  const auto x = position[0];
  const auto y = position[1];
  const auto write = [&](int delta_x, int delta_y) {
    (void)hooks.write_range_tile(
        static_cast<std::uint8_t>(x + delta_x),
        static_cast<std::uint8_t>(y + delta_y),
        marker, flags, blocked);
  };

  if ((flags & 1U) != 0U) write(0, 0);

  switch (mode_byte & 0x7fU) {
    case 0:
      hooks.write_direct_neighbors(position, flags, blocked, marker);
      break;
    case 1:
      hooks.write_direct_neighbors(position, flags, blocked, marker);
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      break;
    case 2:
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      write(-2, 0); write(+2, 0); write(0, -2); write(0, +2);
      break;
    case 3:
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      for (int index = 0; index < 3; ++index) {
        write(-1 + index, -2);
        write(-1 + index, +2);
      }
      for (int index = 0; index < 3; ++index) {
        write(+2, -1 + index);
        write(-2, -1 + index);
      }
      write(-3, 0); write(+3, 0); write(0, -3); write(0, +3);
      break;
    case 4:
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      for (int index = 0; index < 3; ++index) {
        write(-1 + index, -2);
        write(-1 + index, +2);
      }
      for (int index = 0; index < 3; ++index) {
        write(+2, -1 + index);
        write(-2, -1 + index);
      }
      for (int index = 0; index < 3; ++index) {
        write(-1 + index, -3);
        write(-1 + index, +3);
      }
      for (int index = 0; index < 3; ++index) {
        write(+3, -1 + index);
        write(-3, -1 + index);
      }
      write(-2, -2); write(+2, +2); write(+2, -2); write(-2, +2);
      write(-4, 0); write(+4, 0); write(0, -4); write(0, +4);
      break;
    case 5:
      hooks.write_direct_neighbors(position, flags, blocked, marker);
      write(-2, 0); write(+2, 0); write(0, -2); write(0, +2);
      break;
    case 6:
      hooks.write_direct_neighbors(position, flags, blocked, marker);
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      write(-2, 0); write(+2, 0); write(0, -2); write(0, +2);
      break;
    case 7:
      for (int delta_y = -4; delta_y < 5; ++delta_y) {
        for (int delta_x = -4; delta_x < 5; ++delta_x) {
          if ((delta_y < 0 ? -delta_y : delta_y) +
                  (delta_x < 0 ? -delta_x : delta_x) == 4) {
            write(delta_x, delta_y);
          }
        }
      }
      break;
    case 8:
      for (int delta_y = -4; delta_y < 5; ++delta_y) {
        for (int delta_x = -4; delta_x < 5; ++delta_x) {
          if ((delta_y < 0 ? -delta_y : delta_y) +
                  (delta_x < 0 ? -delta_x : delta_x) == 4) {
            write(delta_x, delta_y);
          }
        }
      }
      for (int delta_y = -5; delta_y < 6; ++delta_y) {
        for (int delta_x = -5; delta_x < 6; ++delta_x) {
          if ((delta_y < 0 ? -delta_y : delta_y) +
                  (delta_x < 0 ? -delta_x : delta_x) == 5) {
            write(delta_x, delta_y);
          }
        }
      }
      break;
    case 9:
      write(-2, 0); write(+2, 0); write(0, -2); write(0, +2);
      break;
    case 10:
      hooks.write_entire_map(marker, flags, blocked);
      break;
    case 11:
      break;
    case 12:
      hooks.write_direct_neighbors(position, flags, blocked, marker);
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      for (int index = 0; index < 3; ++index) {
        write(-1 + index, -2);
        write(-1 + index, +2);
      }
      for (int index = 0; index < 3; ++index) {
        write(+2, -1 + index);
        write(-2, -1 + index);
      }
      write(-3, 0); write(+3, 0); write(0, -3); write(0, +3);
      break;
    case 13:
      hooks.write_direct_neighbors(position, flags, blocked, marker);
      hooks.write_diagonal_neighbors(position, flags, blocked, marker);
      for (int index = 0; index < 3; ++index) {
        write(-1 + index, -2);
        write(-1 + index, +2);
      }
      for (int index = 0; index < 3; ++index) {
        write(+2, -1 + index);
        write(-2, -1 + index);
      }
      for (int index = 0; index < 3; ++index) {
        write(-1 + index, -3);
        write(-1 + index, +3);
      }
      for (int index = 0; index < 3; ++index) {
        write(+3, -1 + index);
        write(-3, -1 + index);
      }
      write(-2, -2); write(+2, +2); write(+2, -2); write(-2, +2);
      write(-4, 0); write(+4, 0); write(0, -4); write(0, +4);
      break;
    case 14:
      for (int index = 0; index < 3; ++index) {
        write(-3, -1 + index);
        write(+3, -1 + index);
        write(-1 + index, -3);
        write(-1 + index, +3);
      }
      break;
    case 15:
      for (int index = 0; index < 5; ++index) {
        write(-2 + index, -3);
        write(-2 + index, +3);
        write(-3, -2 + index);
        write(+3, -2 + index);
      }
      break;
    default:
      break;
  }

  if (blocked != 0U) return kEmpty;
  (void)hooks.append_candidate(kEmpty);
  auto result = kEmpty;
  for (const std::uint8_t* candidate = hooks.secondary_candidates();;
       ++candidate) {
    const auto value = *candidate;
    if (value == kEmpty) return result;
    result = value;
    if (value == hooks.selected_candidate()) return result;
  }
}

}  // namespace caocao::native
