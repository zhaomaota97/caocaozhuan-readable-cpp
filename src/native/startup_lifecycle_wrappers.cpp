#include <caocao/native/startup_lifecycle_wrappers.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/startup_object_destruction.hpp>
#include <caocao/native/startup_object_initialization.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSceneObjectAddress = 0x004917b0U;
constexpr std::uintptr_t kRegistryObjectAddress = 0x00492788U;

std::uint32_t __fastcall initialize_scene_adapter(
    void* object, void*) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_large_scene(object)));
}

std::uint32_t __fastcall initialize_registry_adapter(
    void* object, void*) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_registry_state(object)));
}

constexpr StartupLifecycleWrapperDependencies kDefaultDependencies = {
    &initialize_scene_adapter,
    &destroy_startup_scene_run_slot_2,
    &initialize_registry_adapter,
    &destroy_startup_registry_startup_object_destruction,
};

StartupLifecycleWrapperDependencies dependencies = kDefaultDependencies;

void* fixed_receiver(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

}  // namespace

StartupLifecycleWrapperDependencies&
startup_lifecycle_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_startup_lifecycle_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl initialize_startup_scene_cdeclinitialize_startup_scene_and_register_exit() noexcept {
  return startup_lifecycle_wrapper_dependencies().initialize_scene(
      fixed_receiver(kSceneObjectAddress), nullptr);
}

std::uint32_t __cdecl
initialize_startup_scene_and_register_exit() noexcept {
  (void)initialize_startup_scene_cdeclinitialize_startup_scene_and_register_exit();
  return static_cast<std::uint32_t>(register_fixed_exit_callback_slot_01());
}

std::uint32_t __cdecl destroy_startup_scene_run_slot_1() noexcept {
  return startup_lifecycle_wrapper_dependencies().destroy_scene(
      fixed_receiver(kSceneObjectAddress), nullptr);
}

std::uint32_t __cdecl initialize_startup_registry() noexcept {
  return startup_lifecycle_wrapper_dependencies().initialize_registry(
      fixed_receiver(kRegistryObjectAddress), nullptr);
}

std::uint32_t __cdecl
initialize_startup_registry_and_register_exit() noexcept {
  (void)initialize_startup_registry();
  return static_cast<std::uint32_t>(register_fixed_exit_callback_slot_02());
}

std::uint32_t __cdecl destroy_startup_registry_run() noexcept {
  return startup_lifecycle_wrapper_dependencies().destroy_registry(
      fixed_receiver(kRegistryObjectAddress), nullptr);
}

}  // namespace caocao::native
