#pragma once

#include <cstdint>

namespace caocao::native {

using SceneHeaderRestoreEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using SceneTableDestroyEntry = void*(__fastcall*)(
    void* table, void* unused_edx, std::uint32_t delete_flag) noexcept;
using SceneHeapFlagSwapEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using SceneHeapAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using SceneResourcePopulateEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct SceneLoadDependencies {
  SceneHeaderRestoreEntry restore_header;
  SceneTableDestroyEntry destroy_table;
  SceneHeapFlagSwapEntry swap_heap_flag;
  SceneHeapAllocateEntry allocate_heap;
  SceneResourcePopulateEntry populate_resources;
};

SceneLoadDependencies& scene_load_dependencies() noexcept;
void reset_scene_load_dependencies() noexcept;

// Native function 0x004026BA. Restore the scene header, initialize the
// cumulative row counter and replace the 0x140-byte scene object table with a
// freshly initialized allocation. The restored heap-retry flag and table are
// retained only when resource population succeeds.
std::uint32_t __fastcall begin_scene_load_4026ba(
    void* object, void* unused_edx) noexcept;

using SceneBeginLoadEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using SceneStateStoreEntry = void(__fastcall*)(
    void* object, std::uint32_t value) noexcept;
using SceneResetEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t wait_for_thread) noexcept;
using SceneThreadExitEntry = void(__stdcall*)(std::uint32_t exit_code) noexcept;

struct SceneWorkerDependencies {
  SceneBeginLoadEntry begin_load;
  SceneStateStoreEntry store_state;
  SceneResetEntry reset_scene;
  SceneThreadExitEntry exit_thread;
};

SceneWorkerDependencies& scene_worker_dependencies() noexcept;
void reset_scene_worker_dependencies() noexcept;

// Native function 0x00402574. The fixed CreateThread entry point: on success
// it stores scene state 2, otherwise it resets the scene without waiting, then
// exits the worker with the scene's first dword as its exit code.
std::uint32_t __stdcall scene_worker_entry_402574(void* object) noexcept;

}  // namespace caocao::native
