#pragma once

#include <cstdint>

namespace caocao::native {

using SceneThreadWaitEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct SceneLifecycleResetDependencies {
  SceneThreadWaitEntry wait_for_thread;
};

SceneLifecycleResetDependencies&
scene_lifecycle_reset_dependencies() noexcept;
void reset_scene_lifecycle_reset_dependencies() noexcept;

// Native function 0x004025AE. Optionally wait for the owned thread, clear the
// two five-dword ranges and state fields, release the nested object table,
// close the owned handle and reset both cached positions to -1000.
void __fastcall reset_scene_lifecycle_4025ae(
    void* object, void* unused_edx, std::uint32_t wait_for_thread) noexcept;

// Native function 0x0040269B. Store state 3, then run the full reset path with
// thread waiting enabled.
void __fastcall terminate_scene_lifecycle_40269b(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
