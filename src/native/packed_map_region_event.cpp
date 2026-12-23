#include <caocao/native/packed_map_region_event.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_region_center.hpp>
#include <caocao/native/trivial_calls.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapRegionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kCoordinates = 0x004B3D14U;
constexpr std::uintptr_t kForcedFlag = 0x004B3D10U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

void __fastcall default_center_region(
    void*, void*, std::uint32_t force) noexcept {
  center_fixed_map_region(force);
}

PackedMapRegionEventDependencies make_default_dependencies() noexcept {
  return {
      &default_select_value,
      &default_configuration_is_three,
      &default_center_region,
      reinterpret_cast<std::uint8_t*>(kCoordinates),
      reinterpret_cast<std::uint32_t*>(kForcedFlag),
  };
}

PackedMapRegionEventDependencies dependencies = make_default_dependencies();

}  // namespace

PackedMapRegionEventDependencies&
packed_map_region_event_dependencies() noexcept {
  return dependencies;
}

void reset_packed_map_region_event_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

std::uint32_t __cdecl dispatch_packed_map_region_event(
    void* command) noexcept {
  return dispatch_packed_map_region_event_with_hooks(command, dependencies);
}

std::uint32_t __cdecl dispatch_packed_map_region_event_with_hooks(
    void* command, const PackedMapRegionEventDependencies& hooks) noexcept {
  std::uint16_t coordinates[4]{};
  for (auto& coordinate : coordinates) {
    const auto raw = hooks.select_value(command, nullptr, 4U);
    coordinate = static_cast<std::uint16_t>(raw);
    if (coordinate == 0x8000U) return 5U;
  }

  auto force = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 0x26U));
  if (force == 0x8000U) return 5U;
  if (force == 0xFFFFU) force = 0U;

  if (hooks.configuration_is_three() != 0U) {
    for (std::size_t index = 0; index < 4U; ++index) {
      hooks.coordinates[index] = static_cast<std::uint8_t>(coordinates[index]);
    }
    *hooks.forced_flag = force == 0U ? 1U : 0U;
    hooks.center_region(
        reinterpret_cast<void*>(kMapRegionReceiver), nullptr, force);
  }
  return 1U;
}

}  // namespace caocao::native
