#pragma once

#include <cstdint>

namespace caocao::native {

using MapCameraInitializationDimensionEntry =
    std::uint8_t(__cdecl*)() noexcept;

struct MapCameraStateInitializationDependencies {
  MapCameraInitializationDimensionEntry map_width;
  MapCameraInitializationDimensionEntry map_height;
};

MapCameraStateInitializationDependencies&
map_camera_state_initialization_dependencies() noexcept;
void reset_map_camera_state_initialization_dependencies() noexcept;

// Native function 0x00451AB5. Initialize the fixed 0x1B86-byte map-camera
// object, derive pixel extents from the byte map dimensions, and preserve the
// native signed minima for the visible origin fields.
void __fastcall initialize_map_camera_451ab5(
    void* object, void* unused_edx, std::uint32_t field_3c,
    std::uint32_t field_40, std::uint32_t extent_14,
    std::uint32_t extent_18) noexcept;

void __fastcall initialize_map_camera_451ab5_with_dependencies(
    void* object, void* unused_edx, std::uint32_t field_3c,
    std::uint32_t field_40, std::uint32_t extent_14,
    std::uint32_t extent_18,
    MapCameraStateInitializationDependencies& dependencies) noexcept;

}  // namespace caocao::native
