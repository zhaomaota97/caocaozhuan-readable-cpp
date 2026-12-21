#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using MapResourceSelectorEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using MapResourceHolderEntry = void*(__fastcall*)(
    void* holder, void* unused_edx) noexcept;
using MapResourceOpenEntry = bool(__fastcall*)(
    void* holder, void* unused_edx, const char* path) noexcept;
using MapResourceProbeEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx) noexcept;
using MapResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t index,
    void* output) noexcept;
using MapResourceCloseEntry = std::uint32_t(__fastcall*)(
    std::uint32_t* holder) noexcept;
using MapResourceContainerEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using MapResourceNoArgEntry = void(__cdecl*)() noexcept;

struct MapResourceLoadDependencies {
  MapResourceSelectorEntry read_selector_44f9a0;
  MapResourceHolderEntry construct_holder_4032b0;
  MapResourceOpenEntry open_resource_41fb35;
  MapResourceProbeEntry probe_container_40e090;
  MapResourceDecodeEntry decode_resource_41fc89;
  MapResourceCloseEntry close_holder_4192c5;
  MapResourceContainerEntry query_container_47fa40;
  MapResourceNoArgEntry refresh_display_40bc37;
  MapResourceNoArgEntry initialize_grid_4276f3;
  MapResourceCloseEntry destroy_holder_4032d0;
  std::uint16_t* container_base_4aeb38;
  const std::uint8_t* selector_table_48b8d0;
  const char* resource_name;
};

MapResourceLoadDependencies& map_resource_load_dependencies() noexcept;
void reset_map_resource_load_dependencies() noexcept;

// Read the fixed 0x48B8D0 selector table over the full 256-byte native range.
const std::array<std::uint8_t, 0x100>&
map_resource_selector_table_48b8d0() noexcept;

// Native function 0x00428857. Map the startup selector through 0x48B8D0,
// substitute 0x28 for 0xFF, load PMAP.E5 into the 0x4AEB38 container, publish
// the selected low word at the container base, refresh the display and
// initialize the 80x50 grid.
void __cdecl load_map_resource_428857() noexcept;

}  // namespace caocao::native
