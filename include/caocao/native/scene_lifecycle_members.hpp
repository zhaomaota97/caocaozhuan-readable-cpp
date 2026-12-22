#pragma once

#include <cstdint>

namespace caocao::native {

using SceneTrackedFreeEntry = void(__cdecl*)(std::uint32_t block) noexcept;

SceneTrackedFreeEntry& scene_tracked_free_entry() noexcept;
void reset_scene_tracked_free_entry() noexcept;

// Return the old +0x294 value, clear the three
// 0xA0-byte arrays and reset +0x294.
std::uint32_t __fastcall clear_scene_arrays(
    void* object, void* unused_edx) noexcept;

// Remove the first matching pointer from the
// byte-counted tracked array at +0xDFC, free it and compact the final slot.
std::uint32_t __fastcall remove_tracked_scene_pointer(
    void* object, void* unused_edx, std::uint32_t pointer) noexcept;

// Clear scene member storage, release each tracked
// pointer with the native forward loop and reset the tracking count.
void __fastcall destroy_scene_members(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
