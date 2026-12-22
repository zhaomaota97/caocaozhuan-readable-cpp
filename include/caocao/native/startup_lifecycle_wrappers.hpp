#pragma once

#include <cstdint>

namespace caocao::native {

using StartupLifecycleMethodEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct StartupLifecycleWrapperDependencies {
  StartupLifecycleMethodEntry initialize_scene;
  StartupLifecycleMethodEntry destroy_scene;
  StartupLifecycleMethodEntry initialize_registry;
  StartupLifecycleMethodEntry destroy_registry;
};

StartupLifecycleWrapperDependencies&
startup_lifecycle_wrapper_dependencies() noexcept;
void reset_startup_lifecycle_wrapper_dependencies() noexcept;

// Native function 0x00403179. Run the scene initializer with the fixed
// 0x004917B0 receiver and preserve its return value.
std::uint32_t __cdecl initialize_startup_scene_cdeclinitialize_startup_scene_and_register_exit() noexcept;

// Native function 0x0040316A. Initialize the scene, register its verified
// exit callback and return the registration result.
std::uint32_t __cdecl initialize_startup_scene_and_register_exit() noexcept;

// Native function 0x0040319A. Run the scene destructor with the fixed
// 0x004917B0 receiver and preserve its return value.
std::uint32_t __cdecl destroy_startup_scene_run_slot_1() noexcept;

// Native function 0x004031B8. Run the registry initializer with the fixed
// 0x00492788 receiver and preserve its return value.
std::uint32_t __cdecl initialize_startup_registry() noexcept;

// Native function 0x004031A9. Initialize the registry, register its verified
// exit callback and return the registration result.
std::uint32_t __cdecl initialize_startup_registry_and_register_exit() noexcept;

// Native function 0x004031D9. Run the registry destructor with the fixed
// 0x00492788 receiver and preserve its return value.
std::uint32_t __cdecl destroy_startup_registry_run() noexcept;

}  // namespace caocao::native
