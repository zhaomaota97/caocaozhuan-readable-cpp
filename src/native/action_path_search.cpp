#include <caocao/native/action_path_search.hpp>

#include <caocao/native/action_area_fill.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_cost.hpp>
#include <caocao/native/action_neighbor_relation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uint32_t kRangeBufferOffset = 0x12C0U;
constexpr std::uint32_t kPathBufferOffset = 0x1900U;
constexpr std::uint8_t kEmpty = 0xFFU;

std::uint32_t __fastcall default_mask_is_set(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(object, mask);
}

bool __cdecl default_group_is_first(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint8_t* __cdecl default_path_buffer() noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kMapContainer), 0, 0, 4)) +
      kPathBufferOffset);
}

std::uint8_t __cdecl default_tile_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile(coordinates);
}

std::uint8_t* __cdecl default_copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

std::uint32_t __cdecl default_coordinates_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return equal_first_two_bytes(left, right);
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

std::uint32_t __fastcall default_has_adjacent_opponent(
    const void* object, void*, const std::uint8_t* coordinates) noexcept {
  return action_has_adjacent_opponent(
      object, nullptr, coordinates);
}

std::uint8_t __cdecl default_tile_value(
    const std::uint8_t* coordinates) noexcept {
  const auto width = global_state_snapshot().value_default_map_width;
  const auto height = global_state_snapshot().value_default_map_height;
  if (coordinates[0] >= width || coordinates[1] >= height) {
    return kEmpty;
  }
  const auto base = container_extent_pointer(
      reinterpret_cast<void*>(kMapContainer), 0, 0, 4);
  const auto index =
      static_cast<std::uint32_t>(coordinates[0]) +
      static_cast<std::uint32_t>(coordinates[1]) * width;
  return *reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(base) + kRangeBufferOffset + index);
}

std::uint8_t __cdecl default_action_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile(coordinates);
}

std::uint8_t __fastcall default_action_cost(
    const void* object, void*, std::uint8_t action) noexcept {
  return action_movement_cost(object, nullptr, action);
}

void __cdecl default_finalize_area(
    const std::uint8_t* coordinates, std::uint32_t amount,
    std::uint8_t unit) noexcept {
  action_fill_block_area(
      coordinates, static_cast<std::int32_t>(amount), unit);
}

constexpr ActionPathSearchDependencies kDefaultDependencies = {
    &default_mask_is_set,
    &default_group_is_first,
    &default_path_buffer,
    &default_tile_occupant,
    &default_copy_pair,
    &default_coordinates_equal,
    &default_neighbor_coordinates,
    &default_has_adjacent_opponent,
    &default_tile_value,
    &default_action_code,
    &default_action_cost,
    &default_finalize_area,
};

ActionPathSearchDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionPathSearchDependencies&
action_path_search_dependencies() noexcept {
  return dependencies;
}

void reset_action_path_search_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* __fastcall action_search_path(
    const void* object, void*, const std::uint8_t* target,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize_mode) noexcept {
  auto& hooks = action_path_search_dependencies();
  std::uint8_t next_current[2] = {kEmpty, kEmpty};
  std::uint8_t neighbor[2] = {kEmpty, kEmpty};
  std::int32_t keep_searching = 1;

  const auto can_leave_zone = hooks.mask_is_set(object, nullptr, 0x80U);
  (void)hooks.group_is_first(object);
  auto* const path = hooks.path_buffer();
  (void)hooks.tile_occupant(target);
  (void)hooks.copy_pair(next_current, start);
  auto remaining = budget;
  std::int32_t steps = 0;

  while (hooks.coordinates_equal(next_current, target) == 0U &&
         keep_searching != 0) {
    auto best_cost = hooks.tile_value(next_current);
    auto best_direction = kEmpty;
    std::uint8_t best_action_cost = 0;

    for (std::uint32_t direction = 0; direction < 4U; ++direction) {
      const auto* const adjacent =
          hooks.neighbor_coordinates(next_current, direction);
      (void)hooks.copy_pair(neighbor, adjacent);
      if (neighbor[0] == kEmpty) continue;

      if (hooks.has_adjacent_opponent(object, nullptr, neighbor) != 0U &&
          hooks.coordinates_equal(neighbor, target) == 0U &&
          can_leave_zone == 0U) {
        continue;
      }

      const auto neighbor_cost = hooks.tile_value(neighbor);
      if (best_cost <= neighbor_cost) continue;

      const auto action = hooks.action_code(neighbor);
      const auto action_cost = hooks.action_cost(object, nullptr, action);
      if (remaining < action_cost) continue;

      best_cost = neighbor_cost;
      best_direction = static_cast<std::uint8_t>(direction);
      best_action_cost = action_cost;
    }

    if (best_direction == kEmpty) {
      keep_searching = 0;
    } else {
      const auto* const adjacent =
          hooks.neighbor_coordinates(next_current, best_direction);
      (void)hooks.copy_pair(next_current, adjacent);
      remaining = static_cast<std::uint8_t>(remaining - best_action_cost);
      path[steps] = best_direction;
    }
    ++steps;
  }

  if (keep_searching == 0 && finalize_mode == 1U) {
    const auto occupant = hooks.tile_occupant(next_current);
    const auto unit = static_cast<const std::uint8_t*>(object)[4];
    if (occupant == kEmpty) {
      hooks.finalize_area(next_current, 10U, unit);
    } else {
      hooks.finalize_area(next_current, 20U, unit);
    }
  }

  --steps;
  if (steps < 0) {
    path[0] = kEmpty;
  } else {
    for (std::uint32_t index = 0;
         steps >= 0 && index <= static_cast<std::uint32_t>(steps);
         ++index, --steps) {
      const auto first = path[index];
      path[index] = static_cast<std::uint8_t>((path[steps] + 2U) & 3U);
      path[steps] = static_cast<std::uint8_t>((first + 2U) & 3U);
    }
  }
  return path;
}

}  // namespace caocao::native
