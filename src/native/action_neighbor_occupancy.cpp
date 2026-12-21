#include <caocao/native/action_neighbor_occupancy.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassRecordBase = 0x004B2C50U;
constexpr std::uint32_t kClassRecordStride = 0x24U;
constexpr std::uint8_t kEmpty = 0xFFU;

std::uint8_t* __fastcall default_class_position(
    const void* class_record, void*) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      pointer_offset_403360(class_record));
}

std::uint8_t* __cdecl default_copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

std::uint32_t __cdecl default_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile_435884(coordinates);
}

constexpr ActionNeighborOccupancyDependencies kDefaultDependencies = {
    &default_class_position,
    &action_neighbor_coordinates_4359f5,
    &default_copy_pair,
    &default_occupant,
};

ActionNeighborOccupancyDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionNeighborOccupancyDependencies&
action_neighbor_occupancy_dependencies() noexcept {
  return dependencies;
}

void reset_action_neighbor_occupancy_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl target_in_neighbor_occupancy_4402fc(
    std::uint32_t unit_index, std::uint32_t target_occupant) noexcept {
  auto& hooks = action_neighbor_occupancy_dependencies();
  const auto class_record = reinterpret_cast<const void*>(
      kClassRecordBase +
      (unit_index & 0xFFU) * kClassRecordStride);
  const auto* const class_position =
      hooks.class_position(class_record, nullptr);

  std::uint8_t position[2] = {kEmpty, kEmpty};
  std::memcpy(position, class_position, sizeof(position));
  std::uint8_t neighbor[2] = {kEmpty, kEmpty};
  const auto target = static_cast<std::uint8_t>(target_occupant);
  if (target == kEmpty) return 0U;

  for (std::uint32_t direction = 0; direction < 4U; ++direction) {
    const auto* const coordinates =
        hooks.neighbor_coordinates(position, direction);
    (void)hooks.copy_pair(neighbor, coordinates);
    if (neighbor[0] == kEmpty) continue;
    if ((hooks.occupant(neighbor) & 0xFFU) == target) return 1U;
  }
  return 0U;
}

}  // namespace caocao::native
