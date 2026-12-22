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
  MapResourceSelectorEntry read_selector;
  MapResourceHolderEntry construct_holder;
  MapResourceOpenEntry open_resource;
  MapResourceProbeEntry probe_container;
  MapResourceDecodeEntry decode_resource_initialize_status_record_slot;
  MapResourceCloseEntry close_holder;
  MapResourceContainerEntry query_container;
  MapResourceNoArgEntry refresh_display;
  MapResourceNoArgEntry initialize_grid;
  MapResourceCloseEntry destroy_holder;
  std::uint16_t* container_base;
  const std::uint8_t* selector_table;
  const char* resource_name;
};

MapResourceLoadDependencies& map_resource_load_dependencies() noexcept;
void reset_map_resource_load_dependencies() noexcept;

// Read the fixed 0x48B8D0 selector table over the full 256-byte native range.
const std::array<std::uint8_t, 0x100>&
map_resource_selector_table() noexcept;

// Native function 0x00428857. Map the startup selector through 0x48B8D0,
// substitute 0x28 for 0xFF, load PMAP.E5 into the 0x4AEB38 container, publish
// the selected low word at the container base, refresh the display and
// initialize the 80x50 grid.
void __cdecl load_map_resource() noexcept;

}  // namespace caocao::native
