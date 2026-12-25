#include <caocao/native/action_candidates.hpp>

#include <caocao/native/action_dispatch_helpers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstring>

namespace caocao::native {
namespace {

std::uint8_t neighbor_init = 0;
std::uint8_t neighbor_scratch[2] = {};
constexpr std::uintptr_t kNativeNeighborInit = 0x004B2C48U;
constexpr std::uintptr_t kNativeNeighborScratch = 0x004B2C3CU;

std::uint8_t& neighbor_init_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeNeighborInit);
  }
  return neighbor_init;
}

std::uint8_t* neighbor_scratch_state() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeNeighborScratch);
  }
  return neighbor_scratch;
}

constexpr std::uint8_t kDirectionOffsetBytes[256][2] = {
    0x00, 0xFF,
    0x01, 0x00,
    0x00, 0x01,
    0xFF, 0x00,
    0x01, 0xFF,
    0x01, 0x01,
    0xFF, 0x01,
    0xFF, 0xFF,
    0xD2, 0xD3,
    0xCB, 0xB6,
    0xCB, 0xB2,
    0xD2, 0xA1,
    0xB2, 0xD2,
    0xB7, 0xA1,
    0xD5, 0xB5,
    0xB2, 0xA1,
    0xD5, 0xD3,
    0xB2, 0xA1,
    0xD5, 0xD3,
    0xC2, 0xCC,
    0x00, 0xD2,
    0xD0, 0xCD,
    0xA1, 0xD5,
    0xD3, 0xD6,
    0xCC, 0x00,
    0x44, 0x67,
    0x55, 0x43,
    0x72, 0x74,
    0x72, 0x25,
    0x25, 0x25,
    0x20, 0x32,
    0x45, 0x4D,
    0x25, 0xD3,
    0x00, 0xB5,
    0x00, 0x25,
    0x25, 0x25,
    0xCB, 0x00,
    0x25, 0xC3,
    0x00, 0x25,
    0x25, 0xCB,
    0x00, 0x25,
    0xC3, 0x00,
    0x25, 0x25,
    0x25, 0xD0,
    0x00, 0x25,
    0x25, 0x25,
    0x25, 0xCE,
    0x00, 0xD3,
    0x00, 0x56,
    0x56, 0xCA,
    0xBA, 0x00,
    0x00, 0x02,
    0x00, 0x00,
    0x03, 0x01,
    0x00, 0x04,
    0xBD, 0xCB,
    0xB2, 0xB5,
    0xC1, 0xA3,
    0xCA, 0xCC,
    0x00, 0xCF,
    0xCE, 0xCF,
    0x00, 0xCE,
    0xBD, 0x00,
    0xB5, 0xBD,
    0x00, 0xD7,
    0xBB, 0x00,
    0xB5, 0x75,
    0xCF, 0xD5,
    0xC6, 0xC8,
    0xD7, 0xBD,
    0x00, 0xD7,
    0xBD, 0x00,
    0xB9, 0xC4,
    0xCF, 0xD2,
    0xD2, 0xB3,
    0x20, 0x35,
    0xBF, 0xD7,
    0x00, 0xCA,
    0xCC, 0x00,
    0xCF, 0xBB,
    0xCA, 0x75,
    0x48, 0x2E,
    0xC3, 0xBF,
    0xD0, 0xB5,
    0xB6, 0x00,
    0xB1, 0xBD,
    0xC2, 0x00,
    0xD2, 0xD5,
    0xCA, 0xB9,
    0xA3, 0xCD,
    0x00, 0x00,
    0x80, 0x40,
    0x40, 0x00,
    0x01, 0xFF,
    0x01, 0x01,
    0xFF, 0x01,
    0xFF, 0xFF,
    0x25, 0x25,
    0x4C, 0x75,
    0x25, 0x4D,
    0x25, 0x4D,
    0x25, 0x4D,
    0x25, 0x4D,
    0x25, 0x25,
    0x4C, 0x75,
    0x25, 0x25,
    0x2F, 0x00,
    0x25, 0x2F,
    0x00, 0x25,
    0x2F, 0x00,
    0x25, 0x2F,
    0x00, 0x20,
    0x4D, 0x20,
    0x25, 0x2F,
    0x00, 0xB7,
    0xC4, 0xD3,
    0xBE, 0xB6,
    0x00, 0xB7,
    0xC4, 0xD3,
    0xBE, 0xB6,
    0x00, 0xD5,
    0xB5, 0xB2,
    0xA1, 0xB2,
    0xB9, 0xCE,
    0xB2, 0xA1,
    0xB2, 0xB7,
    0xD6, 0xA1,
    0x25, 0xBF,
    0xBB, 0x00,
    0xCE, 0xD2,
    0x00, 0x00,
    0x03, 0x01,
    0x02, 0x00,
    0x00, 0x04,
    0x04, 0xB5,
    0xC1, 0xA3,
    0x01, 0x00,
    0x01, 0x02,
    0x53, 0x63,
    0x73, 0x43,
    0x73, 0x61,
    0x20, 0x6F,
    0x65, 0x79,
    0x53, 0x63,
    0x73, 0x43,
    0x73, 0x61,
    0x20, 0x6F,
    0x65, 0x79,
    0x53, 0x63,
    0x73, 0x43,
    0x73, 0x61,
    0x20, 0x6F,
    0x65, 0x79,
    0x53, 0x63,
    0x73, 0x43,
    0x73, 0x61,
    0x20, 0x6F,
    0x65, 0x79,
    0x4C, 0x25,
    0xB3, 0xCE,
    0x20, 0x25,
    0x25, 0x25,
    0x00, 0x3C,
    0x73, 0x25,
    0xD1, 0xCE,
    0xB4, 0x00,
    0xD1, 0xCE,
    0xB5, 0xB1,
    0xD7, 0xCE,
    0xB3, 0x00,
    0x45, 0x45,
    0x45, 0x45,
    0x2C, 0x38,
    0x44, 0x50,
    0x58, 0x60,
    0x6C, 0x78,
    0x84, 0x8C,
    0x98, 0xA4,
    0xB4, 0xC0,
    0xCC, 0xD8,
    0xE4, 0xEC,
    0xF8, 0x04,
    0x10, 0x00,
    0xD5, 0xCB,
    0xCD, 0x53,
    0x69, 0x61,
    0x53, 0x69,
    0x68, 0x53,
    0x6C, 0x00,
    0x57, 0x68,
    0x45, 0x63,
    0x49, 0x75,
    0x65, 0x42,
    0x69, 0x74,
    0x47, 0x74,
    0x6C, 0x4E,
    0x50, 0x50,
    0x74, 0x00,
    0x4D, 0x66,
    0x74, 0x4D,
    0x6E, 0x65,
    0x00, 0x50,
    0x4D, 0x6F,
    0x54, 0x67,
    0x66, 0x54,
    0x67, 0x66,
    0x53, 0x69,
    0x61, 0x45,
    0x63, 0x48,
    0x61, 0x6D,
    0x48, 0x75,
    0x61, 0x48,
    0x75, 0x61,
    0x48, 0x75,
    0x61, 0x39,
    0x39, 0x00,
    0x25, 0x25,
    0x00, 0x25,
    0x25, 0x00,
    0x25, 0x25,
    0x25, 0x00,
    0x25, 0x00,
    0xCB, 0x00,
    0x25, 0x25,
    0x25, 0x73,
    0x25, 0x25,
    0x25, 0x25,
    0x25, 0x25,
    0x2D, 0x2B,
    0x2D, 0x2B,
    0x25, 0x2D,
    0x25, 0x41,
    0x2B, 0x2D,
    0x25, 0x53,
    0x49, 0x53,
    0x49, 0x25,
    0x25, 0x25,
    0x2D, 0x25,
    0x2D, 0x25,
    0x25, 0x2D,
    0x25, 0x25,
    0x25, 0x25,
    0x25, 0x25,
    0xA1, 0xA1,
    0x91, 0x82,
    0x82, 0x82,
    0x82, 0x00,
    0x91, 0x82,
    0x82, 0x82,
    0x82, 0x00,
    0x2B, 0x25,
    0x25, 0x25,
    0x4D, 0x74,
    0x6C, 0x25,
    0xCB, 0x00,
    0x2D, 0xA1};

std::int32_t default_register_cleanup(std::uint32_t callback) noexcept {
  return append_heap_vector_boolean(callback);
}

std::uint32_t default_within_bounds(
    const std::uint8_t* position) noexcept {
  return coordinate_within_global_limits(position);
}

std::uint8_t default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

const std::uint8_t* default_unit_coordinates(std::uint32_t unit) noexcept {
  const auto* const record = differential_unit_record(unit & 0xFFU);
  if (record == nullptr) return nullptr;
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

std::uint8_t* __fastcall default_expand_from_position(
    const void* object, void*, std::uint16_t position,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return action_expand_candidates_default_expand_from_position(
      object, nullptr, position, flag, output, mode,
      first_limit, second_limit);
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(position, direction);
}

std::uint8_t __cdecl default_tile_occupant(
    const std::uint8_t* position) noexcept {
  return action_occupant_at_tile(position);
}

bool __cdecl default_record_is_first_group(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint8_t* __fastcall default_add_direction_candidate(
    const void* object, void*, std::uint8_t first, std::uint8_t second,
    std::uint8_t* output, std::uint8_t filter) noexcept {
  return action_add_direction_candidate(
      object, nullptr, first, second, output, filter);
}

std::uint8_t* __fastcall default_expand_neighbors(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return action_expand_candidates_default_expand_neighbors(
      object, nullptr, unit, flag, output, mode,
      first_limit, second_limit);
}

std::uint32_t __cdecl default_condition_matches(
    std::uint32_t action, std::uint32_t unit) noexcept {
  return action_condition_matches(action, unit);
}

constexpr ActionCandidateDependencies kDefaultDependencies = {
    &default_expand_neighbors,
    &default_expand_from_position,
    &default_unit_coordinates,
    &default_neighbor_coordinates,
    &default_tile_occupant,
    &default_record_is_first_group,
    &default_add_direction_candidate,
    &default_map_width,
    &default_map_height,
    &default_within_bounds,
    &default_register_cleanup,
    &default_condition_matches,
};

ActionCandidateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCandidateDependencies& action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void reset_neighbor_coordinate_scratch() noexcept {
  neighbor_init_state() = 0;
  auto* const scratch = neighbor_scratch_state();
  scratch[0] = 0;
  scratch[1] = 0;
}

const std::uint8_t* neighbor_coordinate_scratch() noexcept {
  return neighbor_scratch_state();
}

std::uint8_t* __cdecl action_neighbor_coordinates(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  auto& initialized = neighbor_init_state();
  auto* const scratch = neighbor_scratch_state();
  if ((initialized & 1U) == 0U) {
    initialized |= 1U;
    (void)pointer_self(scratch);
    (void)action_candidate_dependencies().register_cleanup(0x00435AA8U);
  }
  copy_record_prefix(scratch, position);
  const auto offset = direction & 0xFFU;
  scratch[0] = static_cast<std::uint8_t>(
      scratch[0] + kDirectionOffsetBytes[offset][0]);
  scratch[1] = static_cast<std::uint8_t>(
      scratch[1] + kDirectionOffsetBytes[offset][1]);
  auto& hooks = action_candidate_dependencies();
  if (scratch[0] >= hooks.map_width() ||
      scratch[1] >= hooks.map_height()) {
    scratch[0] = 0xFFU;
  }
  return scratch;
}

std::uint8_t* __fastcall action_add_direction_candidate(
    const void* object, void*, std::uint8_t first, std::uint8_t second,
    std::uint8_t* output, std::uint8_t filter) noexcept {
  std::uint8_t coordinates[2];
  (void)set_configuration_pair(coordinates, first, second);
  auto& hooks = action_candidate_dependencies();
  if (!hooks.within_bounds(coordinates)) return output;

  const auto occupant = hooks.tile_occupant(coordinates);
  if (occupant == 0xFFU) return output;

  const auto* const target = differential_unit_record(occupant);
  if (target == nullptr) return output;
  const auto normalized_filter = filter & 0xFFU;
  if (normalized_filter == 0U) {
    const auto same_group =
        hooks.record_is_first_group(target) ==
        hooks.record_is_first_group(object);
    if (same_group) return output;
  } else if (normalized_filter == 1U) {
    const auto same_group =
        hooks.record_is_first_group(target) ==
        hooks.record_is_first_group(object);
    if (!same_group) return output;
  } else if (normalized_filter != 2U) {
    return output;
  }

  *output = occupant;
  return output + 1;
}

std::uint8_t* __fastcall action_expand_candidates_default_expand_from_position(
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
    const auto* const target = differential_unit_record(unit);
    if (target == nullptr) return false;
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

std::uint8_t* __fastcall action_expand_candidates_default_expand_neighbors(
    const void* object, void*, std::uint32_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  std::uint8_t coordinates[2];
  (void)pointer_self(coordinates);
  copy_record_prefix(coordinates, hooks.unit_coordinates(unit));
  const auto position = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(coordinates[0]) |
      (static_cast<std::uint16_t>(coordinates[1]) << 8U));
  return hooks.expand_from_position(
      object, nullptr, position, flag, output, mode,
      first_limit, second_limit);
}

std::uint8_t* __fastcall action_candidate_dispatch(
    const void* object, void*, std::uint16_t position, std::uint32_t mode,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t first_limit,
    std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  auto* cursor = output;
  const auto mode_byte = static_cast<std::uint8_t>(mode);
  if (mode_byte == 0U) {
    const std::uint8_t coordinates[2] = {
        static_cast<std::uint8_t>(position),
        static_cast<std::uint8_t>(position >> 8U)};
    if (hooks.tile_occupant(coordinates) == 0xFFU) {
      *cursor++ = static_cast<const std::uint8_t*>(object)[4];
    }
    *cursor = 0xFFU;
    return output;
  }
  if (mode_byte == 1U) {
    return hooks.expand_from_position(
        object, nullptr, position, flag, output, 0,
        first_limit, second_limit);
  }
  return hooks.expand_from_position(
      object, nullptr, position, flag, output, 1, 0xFFU, 0xFFU);
}

std::uint8_t* __fastcall action_seed_candidates(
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

void __fastcall filter_action_candidates(
    void* object, void*, std::uint8_t mode) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto& hooks = action_candidate_dependencies();

  bytes[0x0D] = bytes[0x0C];
  void* receiver = nullptr;
  std::memcpy(&receiver, bytes + 8, sizeof(receiver));
  (void)hooks.expand_neighbors(
      receiver, nullptr, bytes[0x0C], bytes[0x2CA], bytes + 0x0E, mode,
      0xFFU, 0xFFU);

  std::uint8_t write = 0;
  std::uint8_t read = 0;
  while (bytes[read + 0x0D] != 0xFFU) {
    if (hooks.condition_matches(bytes[0], bytes[read + 0x0D]) != 0U) {
      bytes[write + 0x0D] = bytes[read + 0x0D];
      ++write;
    }
    ++read;
  }

  while (bytes[write + 0x0D] != 0xFFU) {
    bytes[write + 0x0D] = 0xFFU;
    ++write;
  }
}

}  // namespace caocao::native
