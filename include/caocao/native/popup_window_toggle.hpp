#pragma once

#include <cstdint>

namespace caocao::native {

using PopupToggleModeEntry = std::uint32_t (__cdecl*)();
using PopupToggleWindowEntry = void* (__cdecl*)();
using PopupToggleVisibleEntry = std::int32_t (__stdcall*)(void* window);
using PopupToggleRenderEntry = void (__fastcall*)(void* object, void*);
using PopupToggleShowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command);
using PopupToggleBringEntry = std::int32_t (__stdcall*)(void* window);

struct PopupWindowToggleDependencies {
  PopupToggleModeEntry query_mode_40b922;
  PopupToggleWindowEntry read_window_4b5fd8;
  PopupToggleVisibleEntry is_visible;
  PopupToggleRenderEntry render_map_44a88a;
  PopupToggleShowEntry show_window;
  PopupToggleBringEntry bring_to_top;
};

PopupWindowToggleDependencies& popup_window_toggle_dependencies() noexcept;
void reset_popup_window_toggle_dependencies() noexcept;

// Native function 0x00449D96. In mode three, reveal and render the fixed popup
// twice around ShowWindow(...,5) when hidden, or bring the freshly reread popup
// handle to the top when already visible.
void __cdecl toggle_popup_window_449d96() noexcept;

}  // namespace caocao::native
