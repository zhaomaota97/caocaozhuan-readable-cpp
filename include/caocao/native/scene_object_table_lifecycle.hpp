#pragma once

#include <cstdint>

namespace caocao::native {

using SceneObjectReleaseEntry = void(__cdecl*)(void* object) noexcept;

struct SceneObjectTableLifecycleDependencies {
  SceneObjectReleaseEntry release_scene_object;
};

SceneObjectTableLifecycleDependencies&
scene_object_table_lifecycle_dependencies() noexcept;
void reset_scene_object_table_lifecycle_dependencies() noexcept;

// Native function 0x00403470. Clear the two 0x28-entry pointer tables that
// occupy the complete 0x140-byte scene-object table.
void* __fastcall initialize_scene_object_table_403470(
    void* object, void* unused_edx) noexcept;

// Native function 0x004034B0. Release every first-table entry followed by its
// corresponding second-table entry, including null slots.
void __fastcall release_scene_object_table_4034b0(
    void* object, void* unused_edx) noexcept;

// Native function 0x004032F0. Release the object tables, release the object
// itself when bit zero of the delete flag is set, then return the receiver.
void* __fastcall destroy_scene_object_table_4032f0(
    void* object, void* unused_edx, std::uint32_t delete_flag) noexcept;

}  // namespace caocao::native
