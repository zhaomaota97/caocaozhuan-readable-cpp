#include <caocao/native/unit_occupancy_marker.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kOccupancyLayer = 0x004AEB38U;
constexpr std::uint32_t kOccupancyBase = 0xC80U;

std::uint8_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      container, offset, first_index, count));
}

constexpr UnitOccupancyMarkerDependencies kDefaultDependencies = {
    &default_record_state,
    &default_lookup_container,
};

UnitOccupancyMarkerDependencies dependencies = kDefaultDependencies;

}  // namespace

UnitOccupancyMarkerDependencies&
unit_occupancy_marker_dependencies() noexcept {
  return dependencies;
}

void reset_unit_occupancy_marker_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl write_unit_occupancy_marker(
    const std::uint8_t* coordinate, std::uint8_t unit_index) noexcept {
  auto& hooks = dependencies;
  auto marker = unit_index;
  if (marker > 0x72U) {
    marker = 0xFFU;
  }
  if (marker < 0x73U && marker != 0xFFU) {
    const auto* const record = reinterpret_cast<const void*>(
        kUnitRecords + static_cast<std::uint32_t>(marker) *
                           kUnitRecordStride);
    if (hooks.record_state(record, nullptr) == 3U) {
      marker = 0xFFU;
    }
  }

  auto* const layer = reinterpret_cast<std::uint8_t*>(
      hooks.lookup_container(reinterpret_cast<void*>(kOccupancyLayer),
                             nullptr, 0U, 0U, 4U));
  const auto cell = static_cast<std::uint32_t>(coordinate[0]) +
      static_cast<std::uint32_t>(coordinate[1]) *
          static_cast<std::uint32_t>(global_state_snapshot().value_default_map_width);
  layer[kOccupancyBase + cell] = marker;
}

}  // namespace caocao::native
