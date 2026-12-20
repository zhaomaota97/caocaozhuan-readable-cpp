#include <caocao/native/action_window_exit.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

void __cdecl default_initialize_4785e5() noexcept {
  initialize_layout_global_4785e5();
}

void __cdecl default_register_exit_4785f4() noexcept {
  (void)register_exit_callback_004785F4();
}

void __fastcall default_destroy_windows_475790(void* object) noexcept {
  destroy_windows_object_475790(object);
}

constexpr ActionWindowLifecycleDependencies kDefaultDependencies = {
    &default_initialize_4785e5,
    &default_register_exit_4785f4,
    &default_destroy_windows_475790,
};

ActionWindowLifecycleDependencies dependencies = kDefaultDependencies;

void* fixed_action_window_object() noexcept {
  std::size_t byte_count = 0;
  return differential_global_object_4b6c78(byte_count);
}

}  // namespace

ActionWindowLifecycleDependencies&
action_window_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_action_window_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl initialize_action_window_4785d6() noexcept {
  auto& hooks = action_window_lifecycle_dependencies();
  hooks.initialize_4785e5();
  hooks.register_exit_4785f4();
}

void __cdecl destroy_action_window_478606() noexcept {
  action_window_lifecycle_dependencies().destroy_windows_475790(
      fixed_action_window_object());
}

}  // namespace caocao::native
