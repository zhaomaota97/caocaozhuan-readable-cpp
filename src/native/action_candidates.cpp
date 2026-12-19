#include <caocao/native/action_candidates.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

const std::uint8_t* default_unit_coordinates(std::uint32_t unit) noexcept {
  const auto* const record = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          kUnitRecordBase +
          (unit & 0xFFU) * kUnitRecordStride));
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_403360(record));
}

std::uint8_t* __fastcall default_expand_from_position(
    const void* object, void*, std::uint16_t position,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return action_expand_candidates_435d06(
      object, nullptr, position, flag, output, mode,
      first_limit, second_limit);
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  return reinterpret_cast<ActionCandidateNeighborCoordinatesEntry>(
      static_cast<std::uintptr_t>(0x004359F5U))(position, direction);
}

std::uint8_t __cdecl default_tile_occupant(
    const std::uint8_t* position) noexcept {
  return reinterpret_cast<ActionCandidateTileOccupantEntry>(
      static_cast<std::uintptr_t>(0x00435884U))(position);
}

bool __cdecl default_record_is_first_group(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint8_t* __fastcall default_add_direction_candidate(
    const void* object, void*, std::uint8_t first, std::uint8_t second,
    std::uint8_t* output, std::uint8_t filter) noexcept {
  return reinterpret_cast<ActionCandidateDirectionEntry>(
      static_cast<std::uintptr_t>(0x00435BF2U))(
          object, nullptr, first, second, output, filter);
}

std::uint8_t* __fastcall default_expand_neighbors(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return action_expand_candidates_43652e(
      object, nullptr, unit, flag, output, mode,
      first_limit, second_limit);
}

constexpr ActionCandidateDependencies kDefaultDependencies = {
    &default_expand_neighbors,
    &default_expand_from_position,
    &default_unit_coordinates,
    &default_neighbor_coordinates,
    &default_tile_occupant,
    &default_record_is_first_group,
    &default_add_direction_candidate,
};

ActionCandidateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCandidateDependencies& action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* __fastcall action_expand_candidates_435d06(
    const void* object, void*, std::uint16_t position,
    std::uint8_t shape, std::uint8_t* output, std::uint8_t filter,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  auto* cursor = output;
  std::uint8_t coordinates[2] = {
      static_cast<std::uint8_t>(position),
      static_cast<std::uint8_t>(position >> 8U)};

  const auto should_emit = [&](std::uint8_t unit) noexcept {
    if (unit == 0xFFU) return false;
    const auto* const target = reinterpret_cast<const void*>(
        static_cast<std::uintptr_t>(
            kUnitRecordBase +
            static_cast<std::uint32_t>(unit) * kUnitRecordStride));
    if (filter == 0U) {
      const auto target_group = hooks.record_is_first_group(target);
      const auto object_group = hooks.record_is_first_group(object);
      return target_group != object_group;
    }
    if (filter == 1U) {
      const auto target_group = hooks.record_is_first_group(target);
      const auto object_group = hooks.record_is_first_group(object);
      return target_group == object_group;
    }
    return filter == 2U;
  };

  const auto scan_neighbors = [&](std::uint32_t count) noexcept {
    for (std::uint32_t direction = 0; direction < count; ++direction) {
      std::uint8_t neighbor[2];
      copy_record_prefix(
          neighbor,
          hooks.neighbor_coordinates(coordinates, direction));
      const auto occupant = hooks.tile_occupant(neighbor);
      if (!should_emit(occupant)) continue;
      *cursor++ = occupant;
    }
  };

  if (shape == 0U) {
    *cursor++ = 0xFFU;
    return output;
  }

  if (shape == 1U) {
    scan_neighbors(4U);
    *cursor++ = 0xFFU;
    return output;
  }

  if (shape == 2U) {
    scan_neighbors(8U);
    *cursor++ = 0xFFU;
    return output;
  }

  if (shape == 3U) {
    scan_neighbors(8U);
    const auto first = static_cast<std::uint8_t>(coordinates[0] + 2U);
    const auto second = static_cast<std::uint8_t>(coordinates[1] + 2U);
    cursor = hooks.add_direction_candidate(
        object, nullptr, first, coordinates[1], cursor, filter);
    cursor = hooks.add_direction_candidate(
        object, nullptr, static_cast<std::uint8_t>(coordinates[0] - 2U),
        coordinates[1], cursor, filter);
    cursor = hooks.add_direction_candidate(
        object, nullptr, coordinates[0], second, cursor, filter);
    cursor = hooks.add_direction_candidate(
        object, nullptr, coordinates[0],
        static_cast<std::uint8_t>(coordinates[1] - 2U), cursor, filter);
    *cursor++ = 0xFFU;
    return output;
  }

  if (shape == 4U || shape == 5U) {
    const auto* const object_bytes =
        static_cast<const std::uint8_t*>(object);
    if (first_limit == 0xFFU) first_limit = object_bytes[6];
    if (second_limit == 0xFFU) second_limit = object_bytes[7];
    const auto first_step = first_limit == coordinates[0]
        ? 0 : (first_limit < coordinates[0] ? 1 : -1);
    const auto second_step = second_limit == coordinates[1]
        ? 0 : (second_limit < coordinates[1] ? 1 : -1);
    const auto count = shape == 4U ? 1U : 5U;
    for (std::uint32_t index = 0; index < count; ++index) {
      coordinates[0] = static_cast<std::uint8_t>(
          coordinates[0] + first_step);
      coordinates[1] = static_cast<std::uint8_t>(
          coordinates[1] + second_step);
      cursor = hooks.add_direction_candidate(
          object, nullptr, coordinates[0], coordinates[1],
          cursor, filter);
    }
    *cursor++ = 0xFFU;
    return output;
  }

  if (shape == 6U) {
    scan_neighbors(8U);
    for (std::uint32_t index = 0; index < 3U; ++index) {
      cursor = hooks.add_direction_candidate(
          object, nullptr,
          static_cast<std::uint8_t>(coordinates[0] - 1U + index),
          static_cast<std::uint8_t>(coordinates[1] - 2U), cursor, filter);
      cursor = hooks.add_direction_candidate(
          object, nullptr,
          static_cast<std::uint8_t>(coordinates[0] - 1U + index),
          static_cast<std::uint8_t>(coordinates[1] + 2U), cursor, filter);
    }
    for (std::uint32_t index = 0; index < 3U; ++index) {
      cursor = hooks.add_direction_candidate(
          object, nullptr,
          static_cast<std::uint8_t>(coordinates[0] - 2U),
          static_cast<std::uint8_t>(coordinates[1] - 1U + index),
          cursor, filter);
      cursor = hooks.add_direction_candidate(
          object, nullptr,
          static_cast<std::uint8_t>(coordinates[0] + 2U),
          static_cast<std::uint8_t>(coordinates[1] - 1U + index),
          cursor, filter);
    }
    cursor = hooks.add_direction_candidate(
        object, nullptr, static_cast<std::uint8_t>(coordinates[0] + 3U),
        coordinates[1], cursor, filter);
    cursor = hooks.add_direction_candidate(
        object, nullptr, static_cast<std::uint8_t>(coordinates[0] - 3U),
        coordinates[1], cursor, filter);
    cursor = hooks.add_direction_candidate(
        object, nullptr, coordinates[0],
        static_cast<std::uint8_t>(coordinates[1] + 3U), cursor, filter);
    cursor = hooks.add_direction_candidate(
        object, nullptr, coordinates[0],
        static_cast<std::uint8_t>(coordinates[1] - 3U), cursor, filter);
    *cursor++ = 0xFFU;
  }
  return output;
}

std::uint8_t* __fastcall action_expand_candidates_43652e(
    const void* object, void*, std::uint32_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  std::uint8_t coordinates[2];
  (void)pointer_self_45f710(coordinates);
  copy_record_prefix(coordinates, hooks.unit_coordinates(unit));
  const auto position = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(coordinates[0]) |
      (static_cast<std::uint16_t>(coordinates[1]) << 8U));
  return hooks.expand_from_position(
      object, nullptr, position, flag, output, mode,
      first_limit, second_limit);
}

std::uint8_t* __fastcall action_seed_candidates_435aad(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  if (branch == 0U) {
    output[0] = unit;
    output[1] = 0xFFU;
    return output;
  }
  if (branch == 1U) {
    return hooks.expand_neighbors(
        object, nullptr, unit, flag, output, 0,
        first_limit, second_limit);
  }
  return hooks.expand_neighbors(
      object, nullptr, unit, flag, output, 1, 0xFFU, 0xFFU);
}

}  // namespace caocao::native
