#pragma once

#include <cstdint>

namespace caocao::native {

using PackedSceneEffectSelectEntry = std::uint32_t (__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using PackedSceneEffectOriginEntry = void (__fastcall*)(
    void* camera, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using PackedSceneEffectTileOriginEntry = std::uint64_t (__cdecl*)(
    std::uint16_t packed_coordinates) noexcept;
using PackedSceneEffectExtentEntry = std::uint32_t (__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using PackedSceneEffectPresentEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using PackedSceneEffectLoadEventEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t request) noexcept;
using PackedSceneEffectLookupEntry = std::uint32_t (__cdecl*)() noexcept;
using PackedSceneEffectLoadResourceEntry = std::uint32_t (__cdecl*)(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept;
using PackedSceneEffectAppendEntry = std::uint8_t (__cdecl*)(
    void* scene, std::int32_t x, std::int32_t y) noexcept;
using PackedSceneEffectSceneEntry = void (__cdecl*)(void* scene) noexcept;

struct PackedSceneEffectDependencies {
  PackedSceneEffectSelectEntry select_value;
  PackedSceneEffectOriginEntry set_origin;
  PackedSceneEffectTileOriginEntry tile_origin;
  PackedSceneEffectExtentEntry map_width;
  PackedSceneEffectExtentEntry map_height;
  PackedSceneEffectPresentEntry present_event;
  PackedSceneEffectLoadEventEntry load_event;
  PackedSceneEffectLookupEntry lookup_output;
  PackedSceneEffectLoadResourceEntry load_resource;
  PackedSceneEffectAppendEntry append_position;
  PackedSceneEffectSceneEntry render_resource_scene;
  PackedSceneEffectSceneEntry reset_resource_scene;
};

PackedSceneEffectDependencies& packed_scene_effect_dependencies() noexcept;
void reset_packed_scene_effect_dependencies() noexcept;

// Read four packed selectors, reject low-word sentinel 0x8000 in order, and
// reject effect selector 0xFFFF. Center the map when requested, convert the
// byte coordinate through the 48-pixel tile origin, apply the native 0x18
// offsets and signed viewport bounds, then present an event scene, decode one
// MEFF.E5 position, or load the MCALL event selected by the effect word.
std::uint32_t __cdecl dispatch_packed_scene_effect(void* command) noexcept;
std::uint32_t __cdecl dispatch_packed_scene_effect_with_hooks(
    void* command, const PackedSceneEffectDependencies& hooks) noexcept;

}  // namespace caocao::native
