#pragma once

#include <cstdint>

namespace caocao::native {

using EventSceneFormatEntry = std::int32_t (__cdecl*)(
    char* output, std::uint32_t index) noexcept;
using EventScenePaletteEntry = std::uint32_t (__cdecl*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using EventSceneLoadEntry = std::uint32_t (__fastcall*)(
    void* scene, void* unused_edx, const char* path,
    std::uint32_t palette, std::uint32_t limit) noexcept;
using EventSceneLoadDependency = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t request) noexcept;
using EventScenePresentDependency = void (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y) noexcept;

struct EventSceneHelperDependencies {
  EventSceneFormatEntry format_mcall_name;
  EventScenePaletteEntry lookup_palette;
  EventSceneLoadEntry load_scene_event_scene_helper_dependencies;
  EventSceneLoadDependency load_event_scene;
  EventScenePresentDependency present_event_scene;
};

EventSceneHelperDependencies& event_scene_helper_dependencies() noexcept;
void reset_event_scene_helper_dependencies() noexcept;

// Native function 0x004217FF. Copy the fixed eleven-byte MCALL00.E5 template,
// format the request's low byte modulo 100 through MCALL%02u.E5, resolve the
// fixed four-entry palette, and load fixed event scene 0x00492788 with the
// pre-pushed 0x44C00 limit. Return the complete EAX result from 0x00402F7F.
std::uint32_t __fastcall load_event_scene(
    void* receiver, void* unused_edx, std::uint32_t request) noexcept;

// Native function 0x004218A9. Pass the third argument's effective byte to the
// event-scene loader and, only when its complete EAX result is nonzero, present
// the scene with the first two arguments as signed centre coordinates.
void __fastcall conditional_event_scene(
    void* receiver, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y, std::uint32_t mode) noexcept;

}  // namespace caocao::native
