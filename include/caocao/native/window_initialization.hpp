#pragma once

#include <cstdint>

namespace caocao::native {

using WindowInitializationCommonControlsEntry = void (__stdcall*)() noexcept;
using WindowInitializationGetDlgItemEntry = void* (__stdcall*)(
    void*, std::uint32_t) noexcept;
using WindowInitializationSendMessageEntry = std::intptr_t (__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
using WindowInitializationSessionEntry = bool (__cdecl*)(void*) noexcept;
using WindowInitializationMenuEntry = void (__cdecl*)(std::uint32_t) noexcept;
using WindowInitializationImageEntry = void* (__fastcall*)(void*, void*) noexcept;
using WindowInitializationDestroyEntry = void (__fastcall*)(void*, void*) noexcept;

struct WindowInitializationDependencies {
  WindowInitializationCommonControlsEntry init_common_controls;
  WindowInitializationGetDlgItemEntry get_dlg_item;
  WindowInitializationSendMessageEntry send_message;
  WindowInitializationSessionEntry construct_session;
  WindowInitializationMenuEntry enable_game_menu;
  WindowInitializationImageEntry initialize_window_image;
  WindowInitializationDestroyEntry destroy_object;
};

WindowInitializationDependencies&
window_initialization_dependencies() noexcept;
void reset_window_initialization_dependencies() noexcept;

void* fixed_action_color_storage_initialize_fixed_window_images_slot_1() noexcept;
void* fixed_action_color_storage_initialize_fixed_window_images_slot_2() noexcept;
void* fixed_action_color_storage_initialize_fixed_window_images_slot_3() noexcept;

// Native function 0x00476894. Initialize common controls, construct the fixed
// session window, enable menu state zero on success, and return -1 on failure.
std::int32_t __cdecl initialize_session_window(void* parent) noexcept;

// Native function 0x00476930. Resolve a dialog item with the low 16 bits of id,
// set its scroll range through message 0x401 and current position through 0x402.
void __cdecl configure_window_control(
    void* parent, std::uint32_t id, std::uint32_t value,
    std::int32_t extra) noexcept;

// Native functions 0x00476E53 and 0x00476E88. Initialize three fixed
// window-image color objects in forward order and destroy them in reverse order.
void __cdecl initialize_fixed_window_images() noexcept;
void __cdecl destroy_fixed_window_images() noexcept;

}  // namespace caocao::native
