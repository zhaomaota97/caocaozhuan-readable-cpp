#include <caocao/native/window_runtime.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

std::int32_t __stdcall default_is_window(void* window) noexcept {
  return window_transition_dependencies().is_window(window);
}

std::int32_t __stdcall default_lock_window_update(void* window) noexcept {
  return window_transition_dependencies().lock_window_update(window);
}

void __fastcall default_render_window_image(
    void* object, void*, std::int32_t mode) noexcept {
  render_window_image(object, mode);
}

void __fastcall default_activate_window_content(
    void* object, void*, std::int32_t selector) noexcept {
  activate_window_content(object, nullptr, selector);
}

void* __fastcall default_construct_title_window(
    void* object, void*, void* parent) noexcept {
  return construct_title_window_window_runtime_dependencies(object, nullptr, parent);
}

void* __fastcall default_construct_session_window(
    void* object, void*, void* parent) noexcept {
  return construct_session_window_window_runtime_dependencies(object, nullptr, parent);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

std::int32_t __stdcall default_destroy_window(void* window) noexcept {
  return ::DestroyWindow(static_cast<HWND>(window));
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return get_send_message_entry()(window, message, w_param, l_param);
}

void __fastcall default_destroy_action_window(void* object, void*) noexcept {
  destroy_action_window_window_runtime_dependencies(object, nullptr);
}

WindowRuntimeDependencies dependencies{
    &default_is_window,
    &default_lock_window_update,
    &default_render_window_image,
    &default_activate_window_content,
    &default_construct_title_window,
    &default_construct_session_window,
    &default_show_window,
    &default_destroy_window,
    &default_send_message,
    &default_destroy_action_window,
    &enable_game_menu,
};

void* title_object() noexcept {
  return fixed_medium_surface_storage();
}

void* session_object() noexcept {
  return transition_window_object();
}

void* child_at(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void* object_window(void* object) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      *reinterpret_cast<const std::uint32_t*>(child_at(object, 0x08U))));
}

void* active_window() noexcept {
  return reinterpret_cast<void*>(active_window_handle());
}

void publish_constructed_window(void* window) noexcept {
  set_active_window_handle(
      reinterpret_cast<std::uintptr_t>(window));
}

}  // namespace

WindowRuntimeDependencies& window_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_window_runtime_dependencies() noexcept {
  dependencies = {
      &default_is_window,
      &default_lock_window_update,
      &default_render_window_image,
      &default_activate_window_content,
      &default_construct_title_window,
      &default_construct_session_window,
      &default_show_window,
      &default_destroy_window,
      &default_send_message,
      &default_destroy_action_window,
      &enable_game_menu,
  };
}

void __fastcall render_action_window(
    void* object, void*, std::int32_t selector, std::int32_t mode) noexcept {
  auto& hooks = window_runtime_dependencies();
  hooks.render_window_image(
      child_at(object, selector == 0 ? 0xB4U : 0xE0U), nullptr, mode);
}

void __fastcall update_title_window_content(
    void* object, void*, std::int32_t selector) noexcept {
  auto& hooks = window_runtime_dependencies();
  void* const window = object_window(object);
  if (hooks.is_window(window) == 0) return;

  (void)hooks.lock_window_update(window);
  hooks.activate_window_content(
      child_at(object, 0x18U), nullptr, selector);
  hooks.activate_window_content(
      child_at(object, 0x4CU), nullptr, selector);
  hooks.activate_window_content(
      child_at(object, 0x80U), nullptr, selector);
  (void)hooks.lock_window_update(nullptr);
}

bool __cdecl construct_title_window_reset_title_window(void* parent) noexcept {
  auto& hooks = window_runtime_dependencies();
  void* const window = hooks.construct_title_window_window_runtime_dependencies(
      title_object(), nullptr, parent);
  publish_constructed_window(window);
  return window != nullptr;
}

bool __cdecl construct_session_window_default_construct_session(void* parent) noexcept {
  auto& hooks = window_runtime_dependencies();
  void* const window = hooks.construct_session_window_window_runtime_dependencies(
      session_object(), nullptr, parent);
  publish_constructed_window(window);
  return window != nullptr;
}

void __cdecl reset_title_window() noexcept {
  auto& hooks = window_runtime_dependencies();
  (void)hooks.show_window(active_window(), 0);
  (void)hooks.destroy_window(active_window());
  (void)construct_title_window_reset_title_window(
      reinterpret_cast<void*>(game_window_handle()));
  (void)hooks.send_message(active_window(), 5U, 0U, 0);
  (void)hooks.show_window(active_window(), 5);
  hooks.enable_game_menu(0U);
}

void __cdecl reset_session_window() noexcept {
  auto& hooks = window_runtime_dependencies();
  (void)hooks.show_window(active_window(), 0);
  hooks.destroy_action_window_window_runtime_dependencies(title_object(), nullptr);
  (void)construct_session_window_default_construct_session(
      reinterpret_cast<void*>(game_window_handle()));
  (void)hooks.send_message(active_window(), 5U, 0U, 0);
  (void)hooks.show_window(active_window(), 5);
  hooks.enable_game_menu(0U);
}

}  // namespace caocao::native
