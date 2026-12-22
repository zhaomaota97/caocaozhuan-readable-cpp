#include <caocao/native/action_window_exit.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

void __cdecl default_initialize_action_window_exit() noexcept {
  initialize_layout_global();
}

void __cdecl default_register_exit() noexcept {
  (void)register_fixed_exit_callback_slot_39();
}

void __fastcall default_destroy_windows(void* object) noexcept {
  destroy_windows_object(object);
}

constexpr ActionWindowLifecycleDependencies kDefaultDependencies = {
    &default_initialize_action_window_exit,
    &default_register_exit,
    &default_destroy_windows,
};

ActionWindowLifecycleDependencies dependencies = kDefaultDependencies;

void* fixed_action_window_object() noexcept {
  std::size_t byte_count = 0;
  return differential_global_object_default_refresh_fixed_object(byte_count);
}

}  // namespace

ActionWindowLifecycleDependencies&
action_window_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_action_window_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl initialize_action_window() noexcept {
  auto& hooks = action_window_lifecycle_dependencies();
  hooks.initialize_action_window_lifecycle_dependencies();
  hooks.register_exit_action_window_lifecycle_dependencies();
}

void __cdecl destroy_action_window_main() noexcept {
  action_window_lifecycle_dependencies().destroy_windows(
      fixed_action_window_object());
}

}  // namespace caocao::native
