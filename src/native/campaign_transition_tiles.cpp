#include <caocao/native/campaign_transition_tiles.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTileContainer = 0x004AEB38U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kNativeMapWidth = 0x004B422CU;
constexpr std::size_t kMarkerBaseOffset = 0x1F40U;

std::uint8_t map_width_storage = 0U;

std::uint8_t* resolved_map_width(
    const CampaignTransitionTileDependencies& hooks) noexcept {
  if (hooks.map_width != &map_width_storage) return hooks.map_width;
  return native_image_is_mapped()
             ? reinterpret_cast<std::uint8_t*>(kNativeMapWidth)
             : &map_width_storage;
}

std::uint16_t* __cdecl default_relative_coordinates(
    std::uint16_t* output, std::uint32_t packed_coordinates) noexcept {
  return camera_relative_tile(output, packed_coordinates);
}

std::uintptr_t __cdecl default_container(
    std::uintptr_t object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      reinterpret_cast<void*>(object), offset, first_index, count);
}

void __fastcall default_refresh(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  refresh_map_subregion(
      object, unused_edx, x, y, width, height);
}

constexpr CampaignTransitionTileDependencies kDefaultDependencies = {
    &default_relative_coordinates,
    &default_container,
    &default_refresh,
    &map_width_storage,
};

CampaignTransitionTileDependencies dependencies = kDefaultDependencies;

void write_marker(std::uint32_t packed_coordinates,
                  std::uint8_t marker) noexcept {
  auto& hooks = campaign_transition_tile_dependencies();
  std::uint16_t relative = 0U;
  (void)hooks.relative_coordinates(
      &relative, static_cast<std::uint16_t>(packed_coordinates));
  const auto container = hooks.container(
      kTileContainer, 0U, 0U, 4U);
  const auto x = static_cast<std::uint8_t>(packed_coordinates);
  const auto y = static_cast<std::uint8_t>(packed_coordinates >> 8U);
  auto* const tile = reinterpret_cast<std::uint8_t*>(
      container + kMarkerBaseOffset + x +
      static_cast<std::uint32_t>(y) *
          static_cast<std::uint32_t>(*resolved_map_width(hooks)));
  *tile = marker;
  hooks.refresh_campaign_transition_tile_dependencies(
      reinterpret_cast<void*>(kMapReceiver), nullptr,
      static_cast<std::uint8_t>(relative),
      static_cast<std::uint8_t>(relative >> 8U), 1U, 1U);
}

}  // namespace

CampaignTransitionTileDependencies&
campaign_transition_tile_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_tile_dependencies() noexcept {
  map_width_storage = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl mark_campaign_transition_tile(
    std::uint32_t packed_coordinates) noexcept {
  write_marker(packed_coordinates, 3U);
}

void __cdecl clear_campaign_transition_tile(
    std::uint32_t packed_coordinates) noexcept {
  write_marker(packed_coordinates, 0xFFU);
}

}  // namespace caocao::native
