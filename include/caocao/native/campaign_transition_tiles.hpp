#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignTileConvertEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinates) noexcept;
using CampaignTileContainerEntry = std::uintptr_t(__cdecl*)(
    std::uintptr_t object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using CampaignTileRefreshEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept;

struct CampaignTransitionTileDependencies {
  CampaignTileConvertEntry relative_coordinates_44fa1f;
  CampaignTileContainerEntry container_47fa40;
  CampaignTileRefreshEntry refresh_453b48;
  std::uint8_t* map_width_4b422c;
};

CampaignTransitionTileDependencies&
campaign_transition_tile_dependencies() noexcept;
void reset_campaign_transition_tile_dependencies() noexcept;

// Native function 0x00433726. Convert the low word through the camera helper,
// resolve the fixed 0x004AEB38 container, write marker three at the original
// packed coordinate in the 0x1F40-offset grid and refresh that one cell.
void __cdecl mark_campaign_transition_tile_433726(
    std::uint32_t packed_coordinates) noexcept;

// Native function 0x0043378D. Apply the same conversion and addressing path as
// 0x00433726, but write marker 0xFF and refresh that one cell.
void __cdecl clear_campaign_transition_tile_43378d(
    std::uint32_t packed_coordinates) noexcept;

}  // namespace caocao::native
