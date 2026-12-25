#include <caocao/native/startup_object_destruction.hpp>

#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/session_initialization.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_destroy_scene_members(
    void* object, void* unused_edx) noexcept {
  destroy_scene_members(object, unused_edx);
  return 0;
}

std::uint32_t __fastcall default_release_win_module(
    void* object, void* unused_edx) noexcept {
  destroy_atl_window_module(object, unused_edx);
  return 0;
}

std::uint32_t __fastcall default_clear_registry_members(
    void* object, void* unused_edx, std::uint32_t flag) noexcept {
  reset_scene_lifecycle(object, unused_edx, flag);
  return 0;
}

std::uint32_t __fastcall default_destroy_registry_subobject(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return release_owned_handle(static_cast<std::uint32_t*>(object));
}

constexpr StartupSceneDestructionDependencies kDefaultSceneDependencies = {
    &default_destroy_scene_members, &default_release_win_module};
constexpr StartupRegistryDestructionDependencies kDefaultRegistryDependencies = {
    &default_clear_registry_members, &default_destroy_registry_subobject};

StartupSceneDestructionDependencies scene_dependencies =
    kDefaultSceneDependencies;
StartupRegistryDestructionDependencies registry_dependencies =
    kDefaultRegistryDependencies;

}  // namespace

StartupSceneDestructionDependencies&
startup_scene_destruction_dependencies() noexcept {
  return scene_dependencies;
}

void reset_startup_scene_destruction_dependencies() noexcept {
  scene_dependencies = kDefaultSceneDependencies;
}

StartupRegistryDestructionDependencies&
startup_registry_destruction_dependencies() noexcept {
  return registry_dependencies;
}

void reset_startup_registry_destruction_dependencies() noexcept {
  registry_dependencies = kDefaultRegistryDependencies;
}

std::uint32_t __fastcall destroy_startup_scene_run_slot_2(
    void* object, void*) noexcept {
  auto& hooks = startup_scene_destruction_dependencies();
  (void)hooks.destroy_scene_members(object, nullptr);
  return hooks.release_win_module(nullptr, nullptr);
}

std::uint32_t __fastcall destroy_startup_registry_startup_object_destruction(
    void* object, void*) noexcept {
  auto& hooks = startup_registry_destruction_dependencies();
  (void)hooks.clear_registry_members(object, nullptr, 1U);
  auto* const subobject = static_cast<std::uint8_t*>(object) + 0x08U;
  return hooks.destroy_registry_subobject(subobject, nullptr);
}

}  // namespace caocao::native
