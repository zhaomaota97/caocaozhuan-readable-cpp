#pragma once

#include <cstdint>

namespace caocao::native {

using MapConfigurationSelectorEntry = std::uint32_t(__fastcall*)(
    void* stream, void* unused_edx, std::uint32_t selector) noexcept;
using MapConfigurationModeEntry = bool(__cdecl*)() noexcept;
using MapConfigurationCreateEntry = std::uint32_t(__cdecl*)(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t template_index) noexcept;
using MapConfigurationPlaceEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::uint32_t y) noexcept;

struct MapConfigurationCommandDependencies {
  MapConfigurationSelectorEntry read_selector;
  MapConfigurationModeEntry configuration_byte_is_three;
  MapConfigurationCreateEntry create_record;
  MapConfigurationPlaceEntry place_identity;
};

MapConfigurationCommandDependencies&
map_configuration_command_dependencies() noexcept;
void reset_map_configuration_command_dependencies() noexcept;

// Read selectors 2, 4, 4, 0x2B and 0x0D in order, stopping with five at the
// native word/dword sentinels. In configuration mode three, place the selected
// identity using the low bytes of both selector-four values. Otherwise create
// a typed record from the low words, with zero at field 0x08. Successful paths
// return one.
std::uint32_t __cdecl configure_map_from_selector_stream(
    void* stream) noexcept;

}  // namespace caocao::native
