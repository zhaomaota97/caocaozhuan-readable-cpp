#pragma once

#include <cstdint>

namespace caocao::native {

using WindowRuntimeIsWindowEntry = std::int32_t(__stdcall*)(void*) noexcept;
using WindowRuntimeLockEntry = std::int32_t(__stdcall*)(void*) noexcept;
using WindowRuntimeShowEntry = std::int32_t(__stdcall*)(void*, std::int32_t) noexcept;
using WindowRuntimeDestroyEntry = std::int32_t(__stdcall*)(void*) noexcept;
using WindowRuntimeSendMessageEntry = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
using WindowRuntimeMethodIntEntry = void(__fastcall*)(void*, void*, std::int32_t) noexcept;
using WindowRuntimeConstructorEntry = void*(__fastcall*)(void*, void*, void*) noexcept;
using WindowRuntimeMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using WindowRuntimeMenuEntry = void(__cdecl*)(std::uint32_t) noexcept;

struct WindowRuntimeDependencies {
  WindowRuntimeIsWindowEntry is_window;
  WindowRuntimeLockEntry lock_window_update;
  WindowRuntimeMethodIntEntry render_window_image;
  WindowRuntimeMethodIntEntry activate_window_content;
  WindowRuntimeConstructorEntry construct_title_window_window_runtime_dependencies;
  WindowRuntimeConstructorEntry construct_session_window_window_runtime_dependencies;
  WindowRuntimeShowEntry show_window;
  WindowRuntimeDestroyEntry destroy_window;
  WindowRuntimeSendMessageEntry send_message;
  WindowRuntimeMethodEntry destroy_action_window_window_runtime_dependencies;
  WindowRuntimeMenuEntry enable_game_menu;
};

WindowRuntimeDependencies& window_runtime_dependencies() noexcept;
void reset_window_runtime_dependencies() noexcept;

// Native function 0x00476029. Render action module +0xB4 for selector zero and
// +0xE0 for every nonzero selector using the supplied render mode.
void __fastcall render_action_window(
    void* object, void*, std::int32_t selector, std::int32_t mode) noexcept;

// Native function 0x00476176. When the object's toolbar window is valid, lock
// updates while activating its three content modules in order, then unlock.
void __fastcall update_title_window_content(
    void* object, void*, std::int32_t selector) noexcept;

// Native functions 0x004761D9 and 0x00476203. Construct the fixed title or
// session window, publish its handle to 0x004B6A8C and return whether creation
// produced a non-null window.
bool __cdecl construct_title_window_reset_title_window(void* parent) noexcept;
bool __cdecl construct_session_window_default_construct_session(void* parent) noexcept;

// Native functions 0x0047645E and 0x004764B8. Hide the active fixed window,
// destroy or reset the previous fixed object, reconstruct the title or session
// window, send it command message five, show it with SW_SHOW, and reset menu 0.
void __cdecl reset_title_window() noexcept;
void __cdecl reset_session_window() noexcept;

}  // namespace caocao::native
