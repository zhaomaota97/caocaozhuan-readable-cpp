#pragma once

#include <cstdint>

namespace caocao::native {

using SceneResourceStatusQuery = std::uint32_t(__cdecl*)() noexcept;
using SceneResourceMenuUpdate =
    std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using SceneResourceRecordLookup = void*(__cdecl*)(std::uint32_t) noexcept;
using SceneResourceRecordField = std::uint32_t(__fastcall*)(void*) noexcept;
using SceneResourceFieldMask =
    std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using SceneResourceSelectionAction =
    std::uint32_t(__cdecl*)(std::uint32_t) noexcept;

struct SceneResourceSelectionDependencies {
  SceneResourceStatusQuery query_status;
  SceneResourceMenuUpdate update_menu;
  SceneResourceRecordLookup look_up_record;
  SceneResourceRecordField read_record_field;
  SceneResourceFieldMask mask_record_field;
  SceneResourceSelectionAction perform_selection;
  volatile std::uint32_t* scene_mode;
  volatile std::uint16_t* resource_word;
  volatile std::uint16_t* selected_word;
  volatile std::uint16_t* selection_flag;
};

SceneResourceSelectionDependencies&
scene_resource_selection_dependencies() noexcept;
void reset_scene_resource_selection_dependencies() noexcept;

void* __cdecl look_up_native_scene_resource_record(
    std::uint32_t index) noexcept;
std::uint32_t __fastcall read_native_scene_resource_record_field(
    void* object) noexcept;
std::uint32_t __cdecl update_native_scene_resource_menu(
    std::uint32_t selected) noexcept;
std::uint32_t __cdecl select_native_scene_resource_action(
    std::uint32_t action_index) noexcept;

// Update the scene's resource selection from the fixed cursor state. Mode one
// publishes a changed, non-sentinel resource through the zero-argument menu
// update and returns low-word two. Mode two resolves a non-sentinel resource
// below 0x80 to the corresponding 0x40-byte status record, masks field 0x3A
// through the native field filter, and forwards values below 0xFF to the
// selection action. A query result is treated as absent only when its complete
// dword is zero. Every normal tail clears only AX, so the caller observes the
// native high-word preservation on the mode-zero, mode-one reset and mode-three
// paths exactly as the x86 return sequence does.
std::uint32_t __cdecl update_scene_resource_selection() noexcept;

}  // namespace caocao::native
