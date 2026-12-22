#pragma once

#include <cstdint>

namespace caocao::native {

using StartupDestructionMethodEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using StartupDestructionFlagMethodEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t flag) noexcept;

struct StartupSceneDestructionDependencies {
  StartupDestructionMethodEntry destroy_scene_members;
  StartupDestructionMethodEntry release_win_module;
};

struct StartupRegistryDestructionDependencies {
  StartupDestructionFlagMethodEntry clear_registry_members;
  StartupDestructionMethodEntry destroy_registry_subobject;
};

StartupSceneDestructionDependencies&
startup_scene_destruction_dependencies() noexcept;
void reset_startup_scene_destruction_dependencies() noexcept;

StartupRegistryDestructionDependencies&
startup_registry_destruction_dependencies() noexcept;
void reset_startup_registry_destruction_dependencies() noexcept;

// Native function 0x0040133E. Run the scene member destructor at 0x004016AB,
// then the verified no-op Win module release at 0x0042B510 and preserve its EAX.
std::uint32_t __fastcall destroy_startup_scene_run_slot_2(
    void* object, void* unused_edx) noexcept;

// Native function 0x00403650. Clear the registry with flag one, destroy the
// subobject at +8 and preserve the final nested call result.
std::uint32_t __fastcall destroy_startup_registry_startup_object_destruction(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
