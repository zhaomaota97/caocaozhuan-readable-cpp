#include <caocao/native/scene_state_dispatch.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/runtime_world_reset.hpp>
#include <caocao/native/scene_main_loop.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

namespace caocao::native {
namespace {

auto* const kNativeSceneFlags = reinterpret_cast<std::uint32_t*>(
    static_cast<std::uintptr_t>(0x004abf9cu));
auto* const kNativeMainWindow = reinterpret_cast<std::uint32_t*>(
    static_cast<std::uintptr_t>(0x004b7508u));

const SceneStateDispatchDependencies kDefaultDependencies = {
    &query_native_scene_state_mode,
    &reset_runtime_world,
    &run_scene_main_loop,
    &show_native_scene_state_window,
    kNativeSceneFlags,
    kNativeMainWindow,
};

SceneStateDispatchDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneStateDispatchDependencies& scene_state_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_scene_state_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl query_native_scene_state_mode() noexcept {
  return first_byte(reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(0x004ac63cu)));
}

std::uint32_t __stdcall show_native_scene_state_window(
    std::uint32_t window, std::int32_t command) noexcept {
  return static_cast<std::uint32_t>(get_show_window_entry()(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
      command));
}

std::uint32_t __cdecl dispatch_scene_state() noexcept {
  auto& hooks = scene_state_dispatch_dependencies();
  const std::uint32_t queried = hooks.query_mode();
  if (static_cast<std::uint8_t>(queried) != 2U) {
    return (queried & 0xFFFF0000U) | (*hooks.scene_flags & 0xFFFFU);
  }

  hooks.prepare_scene();
  const std::uint32_t low_word = hooks.update_scene() & 0xFFFFU;
  if ((low_word & 8U) == 0U) return low_word;
  const std::uint32_t shown = hooks.show_window(*hooks.window, 0);
  return (shown & 0xFFFF0000U) | low_word;
}

}  // namespace caocao::native
