#pragma once

#include <cstdint>

namespace caocao::native {

using SceneTrackedFreeEntry = void(__cdecl*)(std::uint32_t block) noexcept;

SceneTrackedFreeEntry& scene_tracked_free_entry() noexcept;
void reset_scene_tracked_free_entry() noexcept;

// Native function 0x004011F2. Return the old +0x294 value, clear the three
// 0xA0-byte arrays and reset +0x294.
std::uint32_t __fastcall clear_scene_arrays_4011f2(
    void* object, void* unused_edx) noexcept;

// Native function 0x00401425. Remove the first matching pointer from the
// byte-counted tracked array at +0xDFC, free it and compact the final slot.
std::uint32_t __fastcall remove_tracked_scene_pointer_401425(
    void* object, void* unused_edx, std::uint32_t pointer) noexcept;

// Native function 0x004016AB. Clear scene member storage, release each tracked
// pointer with the native forward loop and reset the tracking count.
void __fastcall destroy_scene_members_4016ab(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
