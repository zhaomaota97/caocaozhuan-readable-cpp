#pragma once

#include <cstdint>

namespace caocao::native {

using SceneLayerSeekEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx,
    std::uint32_t offset, std::uint32_t method) noexcept;
using SceneLayerReadEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx,
    std::uint32_t destination, std::uint32_t size) noexcept;
using SceneLayerAdvanceEntry = std::uint32_t(__fastcall*)(
    void* object, std::uint32_t amount) noexcept;

struct SceneLayerLoadDependencies {
  SceneLayerSeekEntry seek;
  SceneLayerReadEntry read;
  SceneLayerAdvanceEntry advance;
};

SceneLayerLoadDependencies& scene_layer_load_dependencies() noexcept;
void reset_scene_layer_load_dependencies() noexcept;

// Native function 0x00402A2E. Select one row block modulo the row count, read
// its 0x14-byte header, then load the primary, optional second-layer and
// optional 0x300-byte terrain payload from either the resident table or a newly
// advanced scene allocation, storing the selected row byte at +0x58.
std::uint32_t __fastcall load_scene_layer_402a2e(
    void* object, void* unused_edx, std::uint32_t row) noexcept;

}  // namespace caocao::native
