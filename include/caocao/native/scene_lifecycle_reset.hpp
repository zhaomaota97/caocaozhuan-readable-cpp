#pragma once

#include <cstdint>

namespace caocao::native {

using SceneMessagePumpEntry = void(__cdecl*)() noexcept;
using SceneSleepEntry = void(__stdcall*)(std::uint32_t milliseconds) noexcept;
using SceneThreadExitCodeEntry = int(__stdcall*)(
    void* thread, std::uint32_t* exit_code) noexcept;

struct SceneLifecycleResetDependencies {
  SceneMessagePumpEntry pump_messages;
  SceneSleepEntry sleep;
  SceneThreadExitCodeEntry get_thread_exit_code;
};

SceneLifecycleResetDependencies&
scene_lifecycle_reset_dependencies() noexcept;
void reset_scene_lifecycle_reset_dependencies() noexcept;

// Native function 0x0040284F. Poll an owned thread while its exit code is
// STILL_ACTIVE (0x103), pumping messages and sleeping 50 ms per iteration,
// then clear the owned handle and return the final exit code.
std::uint32_t __fastcall wait_for_scene_thread_40284f(
    void* object, void* unused_edx) noexcept;

// Native function 0x00402805. Read the 0x14-byte scene header through
// 0x00419184 and divide the wrapped duration field at +0x20 by 50 when the
// exact header byte count is returned.
std::uint32_t __fastcall restore_scene_header_402805(
    void* object, void* unused_edx) noexcept;

// Native function 0x00402F21. Compute the wrapped scene file size from the
// four header bytes at +0x1C and the width-times-height product at +0x24/+0x28.
std::uint32_t __fastcall scene_file_size_402f21(
    const void* object, void* unused_edx) noexcept;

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
