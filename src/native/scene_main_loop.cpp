#include <caocao/native/scene_main_loop.hpp>

namespace caocao::native {
namespace {

std::uint32_t scene_mode_storage = 0U;
std::uint32_t transition_storage = 0U;

void __cdecl default_entry() noexcept {}

std::uint8_t __fastcall default_read_input(void*, void*) noexcept {
  return 0U;
}

void __fastcall default_submit_input(void*, void*, std::uint32_t) noexcept {}

void __fastcall default_prepare_scene(void*, void*) noexcept {}

std::uint32_t __cdecl default_query_mode() noexcept {
  return 0U;
}

std::uint32_t __cdecl default_update_scene() noexcept {
  return 0U;
}

void __cdecl default_set_window_state(std::uint32_t,
                                      std::uint32_t) noexcept {}

const SceneMainLoopDependencies kDefaultDependencies = {
    &default_entry,
    &default_read_input,
    &default_submit_input,
    &default_prepare_scene,
    &default_query_mode,
    &default_entry,
    &default_entry,
    &default_update_scene,
    &default_entry,
    &default_entry,
    &default_entry,
    &default_entry,
    &default_entry,
    &default_set_window_state,
    &default_entry,
    &scene_mode_storage,
    &transition_storage,
};

SceneMainLoopDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneMainLoopDependencies& scene_main_loop_dependencies() noexcept {
  return dependencies;
}

void reset_scene_main_loop_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl run_scene_main_loop() noexcept {
  auto& hooks = scene_main_loop_dependencies();
  hooks.initialize();
  for (;;) {
    const auto input = hooks.read_input(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b0770U)),
        nullptr);
    hooks.submit_input(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b1b18U)),
        nullptr, static_cast<std::uint32_t>(input));

    *hooks.transition_state = 0U;
    hooks.prepare_scene(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00497fb0U)),
        nullptr);
    *hooks.scene_mode = hooks.query_mode();
    hooks.maintain_status_records();
    hooks.refresh_resource();
    const auto update_result = hooks.update_scene();
    if ((*hooks.transition_state & 0x6eU) != 0U) {
      return (update_result & 0xffff0000U) |
             (*hooks.transition_state & 0xffffU);
    }

    hooks.update_status();
    hooks.render_front();
    hooks.retain_frame();
    hooks.render_back();
    hooks.release_frame();
    hooks.set_window_state(0U, 0xffU);
    hooks.update_environment();
    if ((*hooks.transition_state & 0x6eU) != 0U) {
      return *hooks.transition_state & 0xffffU;
    }
  }
}

}  // namespace caocao::native
