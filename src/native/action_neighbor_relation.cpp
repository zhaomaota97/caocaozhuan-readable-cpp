#include <caocao/native/action_neighbor_relation.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/tile_lookup.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint8_t kEmpty = 0xFFU;

std::uint32_t __fastcall default_action_index(
    const void* object, void*) noexcept {
  return field_u32_45f670(object);
}

const void* __cdecl default_action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + index * kActionRecordStride));
}

std::uint32_t __fastcall default_has_marker(
    void* record, void* unused_edx, std::int32_t marker) noexcept {
  return record_has_marker_407a09(record, unused_edx, marker);
}

std::uint8_t* __cdecl default_copy_pair_437d59(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

bool __cdecl default_is_first_group(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

constexpr ActionNeighborRelationDependencies kDefaultDependencies = {
    &default_action_index,
    &default_action_record,
    &default_has_marker,
    &action_neighbor_coordinates_4359f5,
    &default_copy_pair_437d59,
    &action_occupant_at_tile_435884,
    &default_is_first_group,
};

ActionNeighborRelationDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionNeighborRelationDependencies&
action_neighbor_relation_dependencies() noexcept {
  return dependencies;
}

void reset_action_neighbor_relation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_has_adjacent_opponent_437d59(
    const void* object, void*, const std::uint8_t* position) noexcept {
  auto& hooks = action_neighbor_relation_dependencies();
  const auto action_index = hooks.action_index(object, nullptr);
  auto* const action_record = const_cast<void*>(hooks.action_record(action_index));
  if (hooks.has_marker(action_record, nullptr, 0x21) != 0U) return 0U;

  std::uint8_t coordinates[2] = {kEmpty, kEmpty};
  for (std::uint32_t direction = 0; direction < 4U; ++direction) {
    const auto* const neighbor =
        hooks.neighbor_coordinates(position, direction);
    (void)hooks.copy_pair(coordinates, neighbor);
    if (coordinates[0] == kEmpty) continue;
    const auto occupant = hooks.tile_occupant(coordinates);
    if (occupant == kEmpty) continue;

    const auto* const occupant_record =
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
            0x004B2C50U + static_cast<std::uint32_t>(occupant) * 0x24U));
    if (hooks.is_first_group(occupant_record) != hooks.is_first_group(object)) {
      return 1U;
    }
  }
  return 0U;
}

}  // namespace caocao::native
