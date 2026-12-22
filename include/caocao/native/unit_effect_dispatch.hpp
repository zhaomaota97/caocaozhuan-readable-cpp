#pragma once

#include <cstdint>

namespace caocao::native {

using UnitEffectRecordEntry = const std::uint8_t*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using UnitEffectRecordOffsetEntry = const std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitEffectConfigureCameraEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using UnitEffectTileOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates) noexcept;
using UnitEffectAttributeEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitEffectLookupEntry = std::uintptr_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using UnitEffectResourceLoadEntry = std::uint32_t(__cdecl*)(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept;
using UnitEffectAddRecordEntry = std::uint8_t(__cdecl*)(
    void* scene, std::uint32_t unit_index) noexcept;
using UnitEffectPresentEntry = void(__cdecl*)(
    void* scene, std::uint32_t render_context,
    std::uint32_t finalize_presentation) noexcept;
using UnitEffectDestroySceneEntry = void(__cdecl*)(void* scene) noexcept;
using UnitEffectActionIndexEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitEffectToggleEntry = void(__cdecl*)(std::uint32_t action) noexcept;

struct UnitEffectDependencies {
  UnitEffectRecordEntry record_for_unit;
  UnitEffectRecordOffsetEntry record_coordinates;
  UnitEffectConfigureCameraEntry configure_camera;
  UnitEffectTileOriginEntry tile_origin;
  UnitEffectAttributeEntry attack_unit_effect_dependencies;
  UnitEffectAttributeEntry defense;
  UnitEffectAttributeEntry spirit;
  UnitEffectAttributeEntry burst;
  UnitEffectAttributeEntry morale;
  UnitEffectAttributeEntry movement_unit_effect_dependencies;
  UnitEffectLookupEntry lookup_container;
  UnitEffectResourceLoadEntry load_resource;
  UnitEffectAddRecordEntry add_record;
  UnitEffectPresentEntry present_scene;
  UnitEffectDestroySceneEntry destroy_scene;
  UnitEffectActionIndexEntry action_index;
  UnitEffectToggleEntry toggle_action;
};

UnitEffectDependencies& unit_effect_dependencies() noexcept;
void reset_unit_effect_dependencies() noexcept;

// Native function 0x0043E69F. Configure the fixed camera from the selected
// unit tile, select an effect code by comparing attribute modes zero through
// five or state bits in mode six, load the low-byte code from MEFF.E5, append
// the unit once, present and destroy that temporary scene, then toggle the
// unit's action identity.
void __cdecl dispatch_unit_effect(
    std::uint32_t unit_index, std::uint32_t comparison_mode,
    std::uint32_t comparison_value) noexcept;

}  // namespace caocao::native
