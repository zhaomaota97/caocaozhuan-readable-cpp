#pragma once

#include <cstdint>

namespace caocao::native {

using PackedMapRegionSelectEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using PackedMapRegionConfigurationEntry = std::uint32_t (__cdecl*)() noexcept;
using PackedMapRegionDispatchEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;

struct PackedMapRegionEventDependencies {
  PackedMapRegionSelectEntry select_value;
  PackedMapRegionConfigurationEntry configuration_is_three;
  PackedMapRegionDispatchEntry center_region;
  std::uint8_t* coordinates;
  std::uint32_t* forced_flag;
};

PackedMapRegionEventDependencies&
packed_map_region_event_dependencies() noexcept;
void reset_packed_map_region_event_dependencies() noexcept;

std::uint32_t __cdecl dispatch_packed_map_region_event(void* command) noexcept;
std::uint32_t __cdecl dispatch_packed_map_region_event_with_hooks(
    void* command, const PackedMapRegionEventDependencies& hooks) noexcept;

}  // namespace caocao::native
