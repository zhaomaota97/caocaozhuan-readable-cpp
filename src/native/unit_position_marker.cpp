#include <caocao/native/unit_position_marker.hpp>

#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/unit_occupancy_marker.hpp>

namespace caocao::native {
namespace {

void __cdecl default_write_occupancy(
    const std::uint8_t* coordinate, std::uint8_t unit_index) noexcept {
  write_unit_occupancy_marker(coordinate, unit_index);
}

void __fastcall default_refresh_action_map(
    void* record, void* unused_edx) noexcept {
  refresh_action_map(record, unused_edx);
}

constexpr UnitPositionMarkerDependencies kDefaultDependencies = {
    &default_write_occupancy,
    &default_refresh_action_map,
};

UnitPositionMarkerDependencies dependencies = kDefaultDependencies;

}  // namespace

UnitPositionMarkerDependencies&
unit_position_marker_dependencies() noexcept {
  return dependencies;
}

void reset_unit_position_marker_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_unit_position_marker(
    void* record, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(record);
  hooks.write_occupancy(bytes + 6, bytes[4]);
  hooks.refresh_action_map(record, nullptr);
}

void __fastcall clear_unit_position_marker(
    void* record, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(record);
  unit_position_marker_dependencies().write_occupancy(bytes + 6, 0xffU);
}

}  // namespace caocao::native
