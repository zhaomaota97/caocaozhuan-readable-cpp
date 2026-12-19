#include <caocao/native/action_area_fill.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_chance.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/tile_lookup.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kBlockContainer = 0x004AAB68U;
constexpr std::uint32_t kBlockHeaderOffset = 0x0640U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint8_t kEmpty = 0xFFU;

const void* default_unit_record(std::uint8_t unit) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + static_cast<std::uint32_t>(unit) *
                            kUnitRecordStride));
}

std::uint8_t __cdecl default_action_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile_435991(coordinates);
}

std::uint8_t* __cdecl default_block_buffer() noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer_47fa40(
          reinterpret_cast<void*>(kBlockContainer),
          kBlockHeaderOffset, 0, 4)));
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_4b422c;
}

std::uint32_t __fastcall default_unit_stat(
    const void* record, void*) noexcept {
  return unit_chance_stat_43f84d(record, nullptr);
}

std::uint8_t __cdecl default_tile_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile_435884(coordinates);
}

std::uintptr_t __fastcall default_unit_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_403360(record);
}

std::uint32_t __cdecl default_coordinates_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return equal_first_two_bytes_43b420(left, right);
}

std::uint8_t __fastcall default_action_class(
    const void* record, void*) noexcept {
  return action_record_class_41df70(record, nullptr);
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates_4359f5(coordinates, direction);
}

void __cdecl default_recurse(
    const std::uint8_t* coordinates, std::int32_t amount,
    std::uint8_t unit) noexcept {
  action_fill_block_area_438178(coordinates, amount, unit);
}

constexpr ActionAreaFillDependencies kDefaultDependencies = {
    &default_action_code,
    &default_block_buffer,
    &default_map_width,
    &default_unit_record,
    &default_unit_stat,
    &default_tile_occupant,
    &default_unit_coordinates,
    &default_coordinates_equal,
    &default_action_class,
    &default_neighbor_coordinates,
    &default_recurse,
};

ActionAreaFillDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionAreaFillDependencies& action_area_fill_dependencies() noexcept {
  return dependencies;
}

void reset_action_area_fill_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl action_fill_block_area_438178(
    const std::uint8_t* coordinates, std::int32_t amount,
    std::uint8_t unit) noexcept {
  if (amount < 9) return;

  auto& hooks = action_area_fill_dependencies();
  (void)hooks.action_code(coordinates);
  auto* const cell = hooks.block_buffer() + coordinates[0] +
      static_cast<std::uint32_t>(coordinates[1]) * hooks.map_width();
  const auto* const record = hooks.unit_record(unit);
  if ((hooks.unit_stat(record, nullptr) & 0xFFU) != kEmpty && *cell == 0U) {
    if (hooks.tile_occupant(coordinates) == kEmpty ||
        hooks.coordinates_equal(
            coordinates,
            reinterpret_cast<const std::uint8_t*>(
                hooks.unit_coordinates(record, nullptr))) != 0U) {
      *cell = static_cast<std::uint8_t>(*cell + amount);
    }
  }

  const auto action_class = hooks.action_class(record, nullptr);
  if (action_class >= 0x0FU &&
      hooks.action_class(record, nullptr) <= 0x10U) {
    return;
  }

  for (std::uint32_t direction = 0; direction < 4U; ++direction) {
    const auto* const adjacent =
        hooks.neighbor_coordinates(coordinates, direction);
    const std::uint8_t neighbor[2] = {adjacent[0], adjacent[1]};
    if (neighbor[0] == kEmpty) continue;
    if (amount > 10) {
      hooks.recurse(neighbor, amount - 10, unit);
    } else {
      hooks.recurse(neighbor, amount - 1, unit);
    }
  }
}

}  // namespace caocao::native
