#pragma once

#include <cstdint>

namespace caocao::native {

using StartupResourceAllocatorEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t size,
    std::uint32_t mode) noexcept;
using StartupResourceFatalEntry = void(__cdecl*)(
    const char* message) noexcept;
using StartupResourceLoadEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const char* name) noexcept;
using StartupMessageLoadEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const char* name,
    std::uint32_t mode) noexcept;
using StartupStatusWordEntry = std::uint16_t(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using StartupAudioControlEntry = void(__cdecl*)(std::uint32_t value) noexcept;
using StartupMciConfigureEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept;
using StartupSceneEntry = std::uint32_t(__cdecl*)() noexcept;
using StartupActionEntry = void(__cdecl*)() noexcept;
using StartupShutdownEntry = void(__cdecl*)(std::uint32_t mode) noexcept;

struct StartupResourceDependencies {
  StartupResourceAllocatorEntry allocate_47f975;
  StartupResourceFatalEntry fatal_42b540;
  StartupResourceLoadEntry load_logo_41fb35;
  StartupMessageLoadEntry load_message_418f5c;
  StartupStatusWordEntry status_word_42a910;
  StartupAudioControlEntry control_audio_4759bc;
  StartupMciConfigureEntry configure_mci_41f862;
  StartupSceneEntry startup_scene_42b95e;
  StartupActionEntry startup_attract_42bf8a;
  StartupShutdownEntry shutdown_42b5f0;
};

StartupResourceDependencies& startup_resource_dependencies() noexcept;
void reset_startup_resource_dependencies() noexcept;

// Native functions 0x0042BAC8 and 0x0042BBC0. Allocate the ten fixed startup
// buffers in their original order. A zero allocator result enters the fixed
// fatal-message path but does not change the remaining allocation order.
void __cdecl initialize_primary_startup_buffers_42bac8() noexcept;
void __cdecl initialize_secondary_startup_buffers_42bbc0() noexcept;

// Native function 0x0042BC2B. Bind the fixed MMAP, FACE and IMSG resources.
void __cdecl bind_startup_resources_42bc2b() noexcept;

// Native functions 0x0042BF1E and 0x0042BF54. Configure the two startup audio
// branches unless status bit 0x0200 at object 0x004B0770 is set.
void __cdecl configure_startup_audio_42bf1e() noexcept;
void __cdecl configure_attract_audio_42bf54() noexcept;

// Native function 0x0042B941. Run the startup scene, conditionally enter its
// attract loop, then tear down the runtime with mode one.
void __cdecl dispatch_startup_scene_42b941() noexcept;

}  // namespace caocao::native
