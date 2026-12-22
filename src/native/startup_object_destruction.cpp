#include <caocao/native/startup_object_destruction.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_flag_method(
    void*, void*, std::uint32_t) noexcept {
  return 0;
}

constexpr StartupSceneDestructionDependencies kDefaultSceneDependencies = {
    &unavailable_method, &unavailable_method};
constexpr StartupRegistryDestructionDependencies kDefaultRegistryDependencies = {
    &unavailable_flag_method, &unavailable_method};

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
