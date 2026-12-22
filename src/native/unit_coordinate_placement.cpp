#include <caocao/native/unit_coordinate_placement.hpp>

#include <caocao/native/action_target_availability.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_target_availability(
    const void* receiver, void* unused_edx,
    const std::uint8_t* coordinates) noexcept {
  return target_action_is_available_4401a8(
      receiver, unused_edx, coordinates);
}

UnitCoordinatePlacementDependencies dependencies = {
    &default_target_availability,
};

}  // namespace

UnitCoordinatePlacementDependencies&
unit_coordinate_placement_dependencies() noexcept {
  return dependencies;
}

void reset_unit_coordinate_placement_dependencies() noexcept {
  dependencies = {&default_target_availability};
}

void __fastcall place_unit_coordinate_if_available(
    void* receiver, void*, std::uint8_t x, std::uint8_t y) noexcept {
  std::uint8_t coordinates[2];
  (void)set_configuration_pair(coordinates, x, y);
  const bool available =
      unit_coordinate_placement_dependencies().target_availability(
          receiver, nullptr, coordinates) != 0U;
  if (available || coordinate_within_global_limits_435cd1(coordinates) != 0U) {
    auto* bytes = static_cast<std::uint8_t*>(receiver);
    bytes[9] = x;
    bytes[10] = y;
    bytes[8] = 0xFFU;
  }
}

}  // namespace caocao::native
