#include <caocao/native/window_initialization.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <CommCtrl.h>

#include <caocao/native/menu_state.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

alignas(4) std::uint8_t action_color_4b6cd8[0x14]{};
alignas(4) std::uint8_t action_color_4b6a78[0x14]{};
alignas(4) std::uint8_t action_color_4b74f0[0x14]{};

void __stdcall default_init_common_controls() noexcept {
  ::InitCommonControls();
}

void* __stdcall default_get_dlg_item(
    void* parent, std::uint32_t id) noexcept {
  return static_cast<void*>(
      ::GetDlgItem(static_cast<HWND>(parent), static_cast<int>(id)));
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return get_send_message_entry()(window, message, w_param, l_param);
}

bool __cdecl default_construct_session(void* parent) noexcept {
  return construct_session_window_476203(parent);
}

void __cdecl default_enable_game_menu(std::uint32_t value) noexcept {
  enable_game_menu_4759bc(value);
}

void* __fastcall default_initialize_window_image(
    void* object, void*) noexcept {
  return initialize_window_image_object_463322(object);
}

void __fastcall default_destroy_object(void* object, void*) noexcept {
  destroy_subobject_40e1f0(object);
}

constexpr WindowInitializationDependencies kDefaultDependencies = {
    &default_init_common_controls,
    &default_get_dlg_item,
    &default_send_message,
    &default_construct_session,
    &default_enable_game_menu,
    &default_initialize_window_image,
    &default_destroy_object,
};

WindowInitializationDependencies dependencies = kDefaultDependencies;

}  // namespace

WindowInitializationDependencies&
window_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_window_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* fixed_action_color_storage_4b6cd8() noexcept {
  return action_color_4b6cd8;
}

void* fixed_action_color_storage_4b6a78() noexcept {
  return action_color_4b6a78;
}

void* fixed_action_color_storage_4b74f0() noexcept {
  return action_color_4b74f0;
}

std::int32_t __cdecl initialize_session_window_476894(
    void* parent) noexcept {
  auto& hooks = window_initialization_dependencies();
  hooks.init_common_controls();
  if (!hooks.construct_session(parent)) return -1;
  hooks.enable_game_menu(0U);
  return 0;
}

void __cdecl configure_window_control_476930(
    void* parent, std::uint32_t id, std::uint32_t value,
    std::int32_t extra) noexcept {
  auto& hooks = window_initialization_dependencies();
  void* const item = hooks.get_dlg_item(parent, id & 0xFFFFU);
  (void)hooks.send_message(
      item, 0x401U, 0U,
      static_cast<std::intptr_t>(
          static_cast<std::uint32_t>(extra) << 16U));
  (void)hooks.send_message(
      item, 0x402U, value & 0xFFFFU, 0);
}

void __cdecl initialize_fixed_window_images_476e53() noexcept {
  auto& hooks = window_initialization_dependencies();
  (void)hooks.initialize_window_image(
      fixed_action_color_storage_4b6cd8(), nullptr);
  (void)hooks.initialize_window_image(
      fixed_action_color_storage_4b6a78(), nullptr);
  (void)hooks.initialize_window_image(
      fixed_action_color_storage_4b74f0(), nullptr);
}

void __cdecl destroy_fixed_window_images_476e88() noexcept {
  auto& hooks = window_initialization_dependencies();
  hooks.destroy_object(fixed_action_color_storage_4b74f0(), nullptr);
  hooks.destroy_object(fixed_action_color_storage_4b6a78(), nullptr);
  hooks.destroy_object(fixed_action_color_storage_4b6cd8(), nullptr);
}

}  // namespace caocao::native
