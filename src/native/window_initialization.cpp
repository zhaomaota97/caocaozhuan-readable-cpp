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

alignas(4) std::uint8_t action_color_fixed_action_color_storage_slot_1[0x14]{};
alignas(4) std::uint8_t action_color_fixed_action_color_storage_slot_2[0x14]{};
alignas(4) std::uint8_t action_color_fixed_action_color_storage_slot_3[0x14]{};
constexpr std::uintptr_t kNativeActionColorStorageSlot1 = 0x004B6CD8U;
constexpr std::uintptr_t kNativeActionColorStorageSlot2 = 0x004B6A78U;
constexpr std::uintptr_t kNativeActionColorStorageSlot3 = 0x004B74F0U;

void* action_color_storage(std::uint8_t* test_storage,
                           std::uintptr_t native_storage) noexcept {
  return native_image_is_mapped()
             ? reinterpret_cast<void*>(native_storage)
             : static_cast<void*>(test_storage);
}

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
  return construct_session_window_default_construct_session(parent);
}

void __cdecl default_enable_game_menu(std::uint32_t value) noexcept {
  enable_game_menu(value);
}

void* __fastcall default_initialize_window_image(
    void* object, void*) noexcept {
  return initialize_window_image_object(object);
}

void __fastcall default_destroy_object(void* object, void*) noexcept {
  destroy_subobject(object);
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

void* fixed_action_color_storage_initialize_fixed_window_images_slot_1() noexcept {
  return action_color_storage(action_color_fixed_action_color_storage_slot_1,
                              kNativeActionColorStorageSlot1);
}

void* fixed_action_color_storage_initialize_fixed_window_images_slot_2() noexcept {
  return action_color_storage(action_color_fixed_action_color_storage_slot_2,
                              kNativeActionColorStorageSlot2);
}

void* fixed_action_color_storage_initialize_fixed_window_images_slot_3() noexcept {
  return action_color_storage(action_color_fixed_action_color_storage_slot_3,
                              kNativeActionColorStorageSlot3);
}

std::int32_t __cdecl initialize_session_window(
    void* parent) noexcept {
  auto& hooks = window_initialization_dependencies();
  hooks.init_common_controls();
  if (!hooks.construct_session(parent)) return -1;
  hooks.enable_game_menu(0U);
  return 0;
}

void __cdecl configure_window_control(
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

void __cdecl initialize_fixed_window_images() noexcept {
  auto& hooks = window_initialization_dependencies();
  (void)hooks.initialize_window_image(
      fixed_action_color_storage_initialize_fixed_window_images_slot_1(), nullptr);
  (void)hooks.initialize_window_image(
      fixed_action_color_storage_initialize_fixed_window_images_slot_2(), nullptr);
  (void)hooks.initialize_window_image(
      fixed_action_color_storage_initialize_fixed_window_images_slot_3(), nullptr);
}

void __cdecl destroy_fixed_window_images() noexcept {
  auto& hooks = window_initialization_dependencies();
  hooks.destroy_object(fixed_action_color_storage_initialize_fixed_window_images_slot_3(), nullptr);
  hooks.destroy_object(fixed_action_color_storage_initialize_fixed_window_images_slot_2(), nullptr);
  hooks.destroy_object(fixed_action_color_storage_initialize_fixed_window_images_slot_1(), nullptr);
}

}  // namespace caocao::native
