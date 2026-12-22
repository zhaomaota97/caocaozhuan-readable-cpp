#include <caocao/native/action_search.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kActionRangeList = 0x004AC748U;
using RawExpandActionRanges = std::uint32_t(__fastcall*)(
    const void*, void*, const std::uint8_t*, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t load_u32(const void* object) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

const void* unit_record(std::uint8_t index) noexcept {
  return address_pointer(
      kUnitRecordBase + static_cast<std::uint32_t>(index) * kUnitRecordStride);
}

std::uint8_t __cdecl default_global_enabled() noexcept {
  return global_byte_4ac63c_equals_3() ? 1U : 0U;
}

std::uint8_t __cdecl default_find_unit_by_action(
    std::uint32_t action_index) noexcept {
  if (!global_byte_4ac63c_equals_3()) return 0xFFU;
  const auto wanted = static_cast<std::uint16_t>(
      load_u32(address_pointer(
          kActionRecordBase + action_index * kActionRecordStride)) & 0x0FFFU);
  for (std::uint8_t unit = 0; unit < 0x73U; ++unit) {
    const auto* const record = static_cast<const std::uint8_t*>(
        address_pointer(kUnitRecordBase +
                        static_cast<std::uint32_t>(unit) * kUnitRecordStride));
    if (record[0x0C] != 0U && field_u32_add_available_actions(record) == wanted) {
      return unit;
    }
  }
  return 0xFFU;
}

std::uint8_t __fastcall default_unit_configuration(
    const void* unit_record, void*) noexcept {
  return static_cast<const std::uint8_t*>(unit_record)[0x0C];
}

std::uint32_t __fastcall default_unit_value(
    const void* unit_record, void*) noexcept {
  return field_u32_default_attack_value(unit_record);
}

std::uint32_t __fastcall default_unit_identity(
    const void* unit_record, void*) noexcept {
  return field_u32_add_available_actions(unit_record);
}

std::uint8_t __fastcall default_unit_class_below_23(
    const void* unit_record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(unit_record)) ? 1U : 0U;
}

const std::uint8_t* __fastcall default_unit_position(
    const void* unit_record, void*) noexcept {
  return static_cast<const std::uint8_t*>(unit_record) + 6;
}

std::uint8_t __fastcall default_unit_record_variant(
    const std::uint32_t* unit_record, void*) noexcept {
  return action_record_variant(unit_record, nullptr);
}

std::uint32_t __fastcall default_unit_action_class(
    const void* unit_record, void*) noexcept {
  return action_class_default_action_class(unit_record, nullptr);
}

void __cdecl default_map_dimensions(std::uint8_t* output) noexcept {
  const auto dimensions = global_state_snapshot();
  output[0] = dimensions.value_default_map_width;
  output[1] = dimensions.value_default_map_height;
}

const std::uint8_t* __cdecl default_neighbor(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(position, direction);
}

std::uint8_t __cdecl default_occupant(
    const std::uint8_t* position) noexcept {
  return action_occupant_at_tile(position);
}

std::uint32_t __fastcall default_expand_reachable_ranges(
    const void* unit_record, void*, const std::uint8_t* position,
    std::uint32_t marker, std::uint32_t first_flag,
    std::uint32_t second_flag) noexcept {
  return reinterpret_cast<RawExpandActionRanges>(
      static_cast<std::uintptr_t>(0x00436586U))(
          unit_record, nullptr, position, marker, first_flag, second_flag);
}

const std::uint8_t* __cdecl default_candidate_list() noexcept {
  return static_cast<const std::uint8_t*>(
      address_pointer(kActionRangeList));
}

std::uint8_t __cdecl default_reachable(
    std::uint8_t source_unit, std::uint8_t target_unit) noexcept {
  return candidate_list_contains_reachable_unit(source_unit, target_unit);
}

std::uint8_t __cdecl default_target_match(
    std::uint32_t selector, std::uint8_t x, std::uint8_t y) noexcept {
  return map_tile_matches_action_target(selector, x, y);
}

constexpr ActionSearchDependencies kDefaultDependencies = {
    &default_global_enabled,
    &default_find_unit_by_action,
    &default_unit_configuration,
    &default_unit_value,
    &default_unit_identity,
    &default_unit_class_below_23,
    &default_unit_position,
    &default_unit_record_variant,
    &default_unit_action_class,
    &default_map_dimensions,
    &default_neighbor,
    &default_occupant,
    &default_expand_reachable_ranges,
    &default_candidate_list,
    &default_reachable,
    &default_target_match,
};

ActionSearchDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSearchDependencies& action_search_dependencies() noexcept {
  return dependencies;
}

void reset_action_search_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall find_unit_index_by_action_identity(
    const std::uint16_t* identifier, void*) noexcept {
  if (!global_byte_4ac63c_equals_3()) return 0xFFU;
  const auto wanted = record_word_mask_0fff(
      reinterpret_cast<const std::uint8_t*>(identifier));
  for (std::uint8_t unit = 0; unit < 0x73U; ++unit) {
    const auto* const record = differential_unit_record(unit);
    if (record != nullptr && record[0x0C] != 0U &&
        field_u32_add_available_actions(record) == static_cast<std::uint32_t>(wanted)) {
      return unit;
    }
  }
  return 0xFFU;
}

std::uint8_t* __cdecl find_configured_unit_by_identity(
    std::uint32_t identity) noexcept {
  for (std::uint8_t unit = 0; unit < 0x73U; ++unit) {
    auto* const record = differential_unit_record(unit);
    if (record != nullptr && field_u32_add_available_actions(record) == identity &&
        record[0x0C] != 0U) {
      return record;
    }
  }
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(~0U));
}

std::uint32_t __fastcall validate_unit_identity_in_first_field(
    const void* identity_holder, void*) noexcept {
  const auto identity = load_u32(identity_holder);
  auto* const record = find_configured_unit_by_identity(identity);
  if (record == reinterpret_cast<std::uint8_t*>(
                    static_cast<std::uintptr_t>(~0U))) {
    return 0xFFFFU;
  }
  if (configuration_byte_0c(record) != 2U || field_u32_default_attack_value(record) == 0U) {
    return 0xFFFFU;
  }
  return identity;
}

std::uint32_t __fastcall validate_unit_identity_in_second_field(
    const void* identity_holder, void*) noexcept {
  const auto identity = load_u32(
      static_cast<const std::uint8_t*>(identity_holder) + 4U);
  auto* const record = find_configured_unit_by_identity(identity);
  if (record == reinterpret_cast<std::uint8_t*>(
                    static_cast<std::uintptr_t>(~0U))) {
    return 0xFFFFU;
  }
  if (configuration_byte_0c(record) != 2U || field_u32_default_attack_value(record) == 0U) {
    return 0xFFFFU;
  }
  return identity;
}

std::uint8_t candidate_list_contains_reachable_unit(
    std::uint8_t source_unit, std::uint8_t candidate_unit) noexcept {
  auto& hooks = action_search_dependencies();
  const auto* const record = unit_record(source_unit);
  const auto* const position = hooks.unit_position(record, nullptr);
  auto marker = hooks.unit_record_variant(
      static_cast<const std::uint32_t*>(record), nullptr);

  const auto action_class = hooks.unit_action_class(record, nullptr);
  if (action_class == 2U || action_class == 4U || action_class == 5U) {
    marker = 1U;
  }

  (void)hooks.expand_reachable_ranges(
      record, nullptr, position, marker, 0U, 0U);
  for (const auto* cursor = hooks.candidate_list(); ; ++cursor) {
    if (*cursor == 0xFFU) return 0U;
    if (*cursor == candidate_unit) return 1U;
  }
}

std::uint8_t map_tile_matches_action_target(
    std::uint32_t selector, std::uint8_t x, std::uint8_t y) noexcept {
  auto& hooks = action_search_dependencies();
  if (hooks.global_enabled() == 0U || selector == 0xFFFFU) return 0U;

  std::uint8_t dimensions[2] = {};
  hooks.map_dimensions(dimensions);
  if (x >= dimensions[0] || y >= dimensions[1]) {
    return 0U;
  }

  const std::uint8_t coordinates[2] = {x, y};
  const auto occupant = hooks.occupant(coordinates);
  if (occupant == 0xFFU) return 0U;

  const auto* const record = unit_record(occupant);
  if (hooks.unit_configuration(record, nullptr) != 2U ||
      hooks.unit_value(record, nullptr) == 0U) {
    return 0U;
  }
  if (selector == 0x400U) return 1U;
  if (selector == 0x401U) {
    return hooks.unit_class_below_23(record, nullptr);
  }
  if (selector == 0x402U) {
    return hooks.unit_class_below_23(record, nullptr) == 0U ? 1U : 0U;
  }
  return hooks.unit_identity(record, nullptr) == selector ? 1U : 0U;
}

std::uint32_t __fastcall rectangle_contains_action_target(
    void*, void*, std::uint32_t selector, std::uint8_t x_begin,
    std::uint8_t y_begin, std::uint8_t x_end,
    std::uint8_t y_end) noexcept {
  auto& hooks = action_search_dependencies();
  if (hooks.global_enabled() == 0U || selector == 0xFFFFU) return 0U;

  for (std::uint8_t y = y_begin; y <= y_end; ++y) {
    for (std::uint8_t x = x_begin; x <= x_end; ++x) {
      const std::uint8_t coordinates[2] = {x, y};
      const auto occupant = hooks.occupant(coordinates);
      if (occupant == 0xFFU) continue;

      const auto* const record = unit_record(occupant);
      if (hooks.unit_configuration(record, nullptr) != 2U ||
          hooks.unit_value(record, nullptr) == 0U) {
        continue;
      }
      if (selector == 0x400U) return 1U;
      if (selector == 0x401U &&
          hooks.unit_class_below_23(record, nullptr) != 0U) {
        return 1U;
      }
      if (selector == 0x402U &&
          hooks.unit_class_below_23(record, nullptr) == 0U) {
        return 1U;
      }
      if (selector != 0x401U && selector != 0x402U &&
          hooks.unit_identity(record, nullptr) == selector) {
        return 1U;
      }
    }
  }
  return 0U;
}

std::uint32_t find_action_target_relation(
    std::uint32_t first_action_index, std::uint32_t second_action_index,
    std::int32_t direct_match) noexcept {
  auto& hooks = action_search_dependencies();
  if (hooks.global_enabled() == 0U) return 0U;

  std::array<std::uint8_t, 2> origin{};
  std::array<std::uint8_t, 2> candidate{};
  const auto first_unit = hooks.find_unit_by_action(first_action_index);

  if (second_action_index < 0x200U) {
    const auto second_unit = hooks.find_unit_by_action(second_action_index);
    if (first_unit == 0xFFU || second_unit == 0xFFU) return 0U;
    const auto* const first_record = unit_record(first_unit);
    const auto* const second_record = unit_record(second_unit);
    if (hooks.unit_configuration(first_record, nullptr) != 2U ||
        hooks.unit_configuration(second_record, nullptr) != 2U) {
      return 0U;
    }
    if (hooks.unit_value(first_record, nullptr) == 0U ||
        hooks.unit_value(second_record, nullptr) == 0U) {
      return 0U;
    }
    copy_record_prefix(
        origin.data(), hooks.unit_position(first_record, nullptr));
    for (std::uint8_t direction = 0; direction < 8U; ++direction) {
      copy_record_prefix(
          candidate.data(), hooks.neighbor(origin.data(), direction));
      if (candidate[0] != 0xFFU &&
          hooks.occupant(candidate.data()) == second_unit) {
        if (direct_match != 0) return 1U;
        if (hooks.reachable(first_unit, second_unit) != 0U &&
            hooks.reachable(second_unit, first_unit) != 0U) {
          return 1U;
        }
      }
    }
  } else {
    if (first_unit == 0xFFU) return 0U;
    const auto* const first_record = unit_record(first_unit);
    if (hooks.unit_configuration(first_record, nullptr) != 2U ||
        hooks.unit_value(first_record, nullptr) == 0U) {
      return 0U;
    }
    copy_record_prefix(
        origin.data(), hooks.unit_position(first_record, nullptr));
    for (std::uint8_t direction = 0; direction < 8U; ++direction) {
      copy_record_prefix(
          candidate.data(), hooks.neighbor(origin.data(), direction));
      if (candidate[0] != 0xFFU &&
          hooks.target_match(
              second_action_index, candidate[0], candidate[1]) != 0U) {
        return 1U;
      }
    }
  }
  return 0U;
}

}  // namespace caocao::native
