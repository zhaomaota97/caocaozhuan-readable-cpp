#pragma once

#include <cstdint>

namespace caocao::native {

using SceneFrameEntry = void(__cdecl*)() noexcept;
using SceneResourceUnloadEntry =
    void(__fastcall*)(void* resource, void* unused_edx) noexcept;
using SceneResourceLoadEntry = void(__fastcall*)(
    void* resource, void* unused_edx, const void* source,
    std::uint16_t index) noexcept;
using SceneMenuSelectionEntry = void(__cdecl*)(std::int32_t selected) noexcept;
using SceneStatusQueryEntry = std::uint32_t(__cdecl*)() noexcept;

struct SceneResourceRefreshDependencies {
  SceneFrameEntry retain_frame;
  SceneResourceUnloadEntry unload_resource;
  SceneResourceLoadEntry load_resource;
  SceneStatusQueryEntry query_status;
  SceneMenuSelectionEntry select_menu;
  SceneFrameEntry release_frame;
  volatile std::uint16_t* resource_word;
  const void* volatile* source_pointer;
  volatile std::uint16_t* compared_resource_word;
  void* resource;
};

SceneResourceRefreshDependencies& scene_resource_refresh_dependencies() noexcept;
void reset_scene_resource_refresh_dependencies() noexcept;
void set_scene_resource_source_pointer(const void* source) noexcept;

void __fastcall load_native_scene_resource_popup(
    void* object, void* unused_edx, const void* text,
    std::uint16_t record_index) noexcept;
std::uint32_t __cdecl query_native_scene_resource_status() noexcept;

// Refresh the fixed scene resource from the cursor word. The missing word
// unloads and selects menu mode zero immediately. Otherwise retain the frame,
// load the source into the resource with the current word masked to fifteen
// bits or unload when no source exists, then re-read the current word before
// querying status and selecting the final menu mode. Release in both ordinary
// exits after a successful retain.
void __cdecl refresh_scene_resource() noexcept;

}  // namespace caocao::native
