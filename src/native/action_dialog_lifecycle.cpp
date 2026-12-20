#include <caocao/native/action_dialog_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_list.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/window_state.hpp>

namespace caocao::native {
namespace {

void __cdecl default_prepare_dialog_4607ff() noexcept;
void __cdecl default_close_session_47645e() noexcept;

std::int32_t __stdcall default_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::intptr_t __stdcall default_create_dialog(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept {
  return create_dialog_param_a_entry()(
      instance, template_name, parent, dialog_procedure, parameter);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

void __cdecl default_reset_game_status_426c32() noexcept {
  reset_game_status_426c32();
}

constexpr ActionDialogLifecycleDependencies kDefaultDependencies = {
    &default_is_window,
    &default_create_dialog,
    &default_show_window,
    &default_prepare_dialog_4607ff,
    &default_close_session_47645e,
    &default_reset_game_status_426c32,
};

ActionDialogLifecycleDependencies dependencies = kDefaultDependencies;

void __cdecl default_prepare_dialog_4607ff() noexcept {
  using PrepareEntry = void (__cdecl*)() noexcept;
  reinterpret_cast<PrepareEntry>(
      static_cast<std::uintptr_t>(0x004607FFU))();
}

void __cdecl default_close_session_47645e() noexcept {
  using CloseEntry = void (__cdecl*)() noexcept;
  reinterpret_cast<CloseEntry>(
      static_cast<std::uintptr_t>(0x0047645EU))();
}

void* secondary_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      auxiliary_window_snapshot().secondary_window_4b7508));
}

}  // namespace

ActionDialogLifecycleDependencies&
action_dialog_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl open_action_dialog_479b59() noexcept {
  set_selected_action_list_index_4b7504(0U);
  auto& hooks = action_dialog_lifecycle_dependencies();
  auto* window = secondary_window();
  if (hooks.is_window(window) == 0) {
    window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.create_dialog(
            reinterpret_cast<void*>(program_instance_handle_4b6a60()),
            reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0xA6U)),
            reinterpret_cast<void*>(game_window_handle_4b6a68()),
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00479164U)),
            0)));
    set_secondary_window_handle_4b7508(
        reinterpret_cast<std::uintptr_t>(window));
    if (window == nullptr) return 0U;
  }
  (void)hooks.show_window(window, 0);
  return 1U;
}

bool __cdecl initialize_action_dialog_479bbd() noexcept {
  if (open_action_dialog_479b59() == 0U) return false;
  action_dialog_lifecycle_dependencies().prepare_dialog_4607ff();
  return true;
}

void __cdecl close_action_dialog_479bd9() noexcept {
  auto& hooks = action_dialog_lifecycle_dependencies();
  (void)hooks.show_window(secondary_window(), 0);
  hooks.close_session_47645e();
}

void __cdecl hide_action_dialog_479bf1() noexcept {
  auto& hooks = action_dialog_lifecycle_dependencies();
  const auto windows = auxiliary_window_snapshot();
  (void)hooks.show_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(windows.popup_window_4b5fd8)), 0);
  (void)hooks.show_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(windows.auxiliary_window_4b5fdc)), 0);
  (void)hooks.show_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(windows.secondary_window_4b7508)), 0);
  set_menu_reset_values_48bae0(0xFFFFU, 0xFFFFU, 0xFFFFU);
  hooks.reset_game_status_426c32();
}

}  // namespace caocao::native
