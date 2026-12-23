#include <caocao/native/scene_state_dispatch.hpp>

namespace caocao::native {
namespace {

std::uint32_t scene_flags_storage = 0U;
std::uint32_t window_storage = 0U;

std::uint32_t __cdecl default_query_mode() noexcept {
  return 0U;
}

void __cdecl default_prepare_scene() noexcept {}

std::uint32_t __cdecl default_update_scene() noexcept {
  return 0U;
}

std::uint32_t __stdcall default_show_window(
    std::uint32_t, std::int32_t) noexcept {
  return 0U;
}

const SceneStateDispatchDependencies kDefaultDependencies = {
    &default_query_mode,
    &default_prepare_scene,
    &default_update_scene,
    &default_show_window,
    &scene_flags_storage,
    &window_storage,
};

SceneStateDispatchDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneStateDispatchDependencies& scene_state_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_scene_state_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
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
