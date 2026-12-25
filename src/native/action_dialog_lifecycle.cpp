#include <caocao/native/action_dialog_lifecycle.hpp>

#include <caocao/native/window_hide_sequence.hpp>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_list.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/settings_dialog.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdio>

namespace caocao::native {
namespace {

void __cdecl default_prepare_dialog() noexcept;
void __cdecl default_close_session() noexcept;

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

void __cdecl default_reset_game_status() noexcept {
  reset_game_status();
}

constexpr ActionDialogLifecycleDependencies kDefaultDependencies = {
    &default_is_window,
    &default_create_dialog,
    &default_show_window,
    &default_prepare_dialog,
    &default_close_session,
    &default_reset_game_status,
};

ActionDialogLifecycleDependencies dependencies = kDefaultDependencies;

void __cdecl default_prepare_dialog() noexcept {
  hide_fixed_window_sequence();
}

void __cdecl default_close_session() noexcept {
  reset_title_window();
}

void* secondary_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      auxiliary_window_snapshot().secondary_window));
}

}  // namespace

ActionDialogLifecycleDependencies&
action_dialog_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl open_action_dialog() noexcept {
  if (readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-dialog open: begin\n");
  }
  set_selected_action_list_index(0U);
  auto& hooks = action_dialog_lifecycle_dependencies();
  auto* window = secondary_window();
  if (hooks.is_window(window) == 0) {
    window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.create_dialog(
            reinterpret_cast<void*>(program_instance_handle()),
            reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0xA6U)),
            reinterpret_cast<void*>(game_window_handle()),
            reinterpret_cast<void*>(&dispatch_settings_dialog),
            0)));
    set_secondary_window_handle(
        reinterpret_cast<std::uintptr_t>(window));
    if (window == nullptr) {
      if (readable_native_diagnostic_enabled()) {
        std::fprintf(stderr,
                     "action-dialog open: create failed error=%lu\n",
                     static_cast<unsigned long>(::GetLastError()));
      }
      return 0U;
    }
    if (readable_native_diagnostic_enabled()) {
      std::fprintf(stderr, "action-dialog open: created window=%p\n", window);
    }
  }
  const auto shown = hooks.show_window(window, 0);
  if (readable_native_diagnostic_enabled()) {
    std::fprintf(stderr,
                 "action-dialog open: show window=%p result=%d error=%lu\n",
                 window, shown,
                 static_cast<unsigned long>(::GetLastError()));
  }
  return 1U;
}

bool __cdecl initialize_action_dialog_main() noexcept {
  if (open_action_dialog() == 0U) return false;
  if (readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-dialog initialize: prepare begin\n");
  }
  action_dialog_lifecycle_dependencies().prepare_dialog();
  if (readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-dialog initialize: prepare complete\n");
  }
  return true;
}

void __cdecl close_action_dialog() noexcept {
  auto& hooks = action_dialog_lifecycle_dependencies();
  (void)hooks.show_window(secondary_window(), 0);
  hooks.close_session();
}

void __cdecl hide_action_dialog() noexcept {
  auto& hooks = action_dialog_lifecycle_dependencies();
  const auto windows = auxiliary_window_snapshot();
  (void)hooks.show_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(windows.popup_window_auxiliary_window_snapshot)), 0);
  (void)hooks.show_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(windows.auxiliary_window)), 0);
  (void)hooks.show_window(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(windows.secondary_window)), 0);
  set_menu_reset_values(0xFFFFU, 0xFFFFU, 0xFFFFU);
  hooks.reset_game_status();
}

}  // namespace caocao::native
