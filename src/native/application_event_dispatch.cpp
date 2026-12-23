#include <caocao/native/application_event_dispatch.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_window_constructors.hpp>
#include <caocao/native/configuration_dialog_sequence.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/editor_condition_refresh.hpp>
#include <caocao/native/load_state_sequence.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/popup_window_toggle.hpp>
#include <caocao/native/save_dialog.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_region_dialog.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kApplicationInstance = 0x004b6a60U;
constexpr std::uintptr_t kApplicationWindow = 0x004b6a68U;

void* load_global_pointer(std::uintptr_t address) noexcept {
  return *reinterpret_cast<void* const*>(address);
}

void __cdecl default_save_state() noexcept {
  (void)save_state_dialog();
}

void __cdecl default_finish_load_state() noexcept {
  (void)finish_load_state();
}

void __cdecl default_post_application_close() noexcept {
  (void)::PostMessageA(
      static_cast<HWND>(load_global_pointer(kApplicationWindow)), 0x10U,
      0, 0);
}

void __cdecl default_open_action_panel(void* window) noexcept {
  open_action_panel_dialog(load_global_pointer(kApplicationInstance), window);
}

void __cdecl default_show_status_region() noexcept {
  show_status_region_dialog();
}

void __cdecl default_open_settings() noexcept {
  (void)open_kankyou_dialog();
}

void __cdecl default_toggle_popup() noexcept {
  toggle_popup_window();
}

void __cdecl default_refresh_editor_condition() noexcept {
  refresh_editor_condition();
}

void __cdecl default_select_mode_seven() noexcept {
  conditionally_store_seven();
}

void __cdecl default_run_configuration_dialog(void* window) noexcept {
  run_configuration_dialog(load_global_pointer(kApplicationInstance), window);
}

void __fastcall default_initialize_small_dialog_object(
    void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
}

void __fastcall default_open_small_dialog_object(
    void* object, void*, void* window) noexcept {
  (void)open_dynamic_dialog(object, nullptr, 0x015cU, window);
}

void __fastcall default_construct_text_layout_object(
    void* object, void*) noexcept {
  (void)construct_text_layout_pair(object, nullptr);
}

void __fastcall default_open_text_layout_object(
    void* object, void*) noexcept {
  (void)open_dialog_main_slot_1(object, nullptr);
}

void __fastcall default_destroy_text_layout_object(
    void* object, void*) noexcept {
  destroy_text_composite_object(object);
}

void __fastcall default_construct_nested_window_object(
    void* object, void*) noexcept {
  (void)construct_nested_window_module_table(object, nullptr);
}

void __fastcall default_open_nested_window_object(
    void* object, void*) noexcept {
  (void)open_dialog_main_slot_3(object, nullptr);
}

void __fastcall default_destroy_nested_window_object(
    void* object, void*) noexcept {
  destroy_layout_object_invoke(object);
}

constexpr ApplicationEventDispatchDependencies kDefaultDependencies = {
    &default_save_state,
    &default_finish_load_state,
    &default_post_application_close,
    &default_open_action_panel,
    &default_show_status_region,
    &default_open_settings,
    &default_toggle_popup,
    &default_refresh_editor_condition,
    &default_select_mode_seven,
    &default_run_configuration_dialog,
    &default_initialize_small_dialog_object,
    &default_open_small_dialog_object,
    &default_construct_text_layout_object,
    &default_open_text_layout_object,
    &default_destroy_text_layout_object,
    &default_construct_nested_window_object,
    &default_open_nested_window_object,
    &default_destroy_nested_window_object,
};

ApplicationEventDispatchDependencies dependencies = kDefaultDependencies;

}  // namespace

ApplicationEventDispatchDependencies&
application_event_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_application_event_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_application_event(
    void* window, std::uint32_t, std::uint32_t message) noexcept {
  auto& hooks = dependencies;
  switch (message) {
    case 0x0065U:
      hooks.save_state();
      break;
    case 0x0066U:
      hooks.finish_load_state();
      break;
    case 0x0068U:
      hooks.post_application_close();
      break;
    case 0x0069U:
      hooks.open_action_panel(window);
      break;
    case 0x006aU:
      hooks.show_status_region();
      break;
    case 0x006bU:
      hooks.open_settings();
      break;
    case 0x006cU:
      hooks.toggle_popup();
      break;
    case 0x006dU:
      hooks.refresh_editor_condition();
      break;
    case 0x006eU:
      hooks.select_mode_seven();
      break;
    case 0x9c89U: {
      alignas(4) std::array<std::uint8_t, 0x0c> object{};
      hooks.initialize_small_dialog_object(object.data(), nullptr);
      hooks.open_small_dialog_object(object.data(), nullptr, window);
      break;
    }
    case 0x9cd3U:
      hooks.run_configuration_dialog(window);
      break;
    case 0x9cd6U: {
      alignas(4) std::array<std::uint8_t, 0xb8> object{};
      hooks.construct_text_layout_object(object.data(), nullptr);
      hooks.open_text_layout_object(object.data(), nullptr);
      hooks.destroy_text_layout_object(object.data(), nullptr);
      break;
    }
    case 0x9cd7U: {
      alignas(4) std::array<std::uint8_t, 0xa50> object{};
      hooks.construct_nested_window_object(object.data(), nullptr);
      hooks.open_nested_window_object(object.data(), nullptr);
      hooks.destroy_nested_window_object(object.data(), nullptr);
      break;
    }
    default:
      break;
  }
  return 0U;
}

}  // namespace caocao::native
