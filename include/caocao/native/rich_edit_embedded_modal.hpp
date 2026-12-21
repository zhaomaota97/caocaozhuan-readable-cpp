#pragma once

#include <cstdint>

namespace caocao::native {

struct EmbeddedModalPoint {
  std::int32_t x;
  std::int32_t y;
};

struct EmbeddedModalRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using EmbeddedModalGetDlgItemEntry = void* (__stdcall*)(
    void* window, std::int32_t identifier) noexcept;
using EmbeddedModalResizeEntry = std::int32_t (__fastcall*)(
    void* object, void* unused_edx, std::int32_t rows) noexcept;
using EmbeddedModalGetWindowRectEntry = std::int32_t (__stdcall*)(
    void* window, void* rectangle) noexcept;
using EmbeddedModalScreenToClientEntry = std::int32_t (__stdcall*)(
    void* window, void* point) noexcept;
using EmbeddedModalSetWindowPosEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using EmbeddedModalCenterEntry = void (__cdecl*)(
    void* window, void* anchor) noexcept;

struct EmbeddedModalDependencies {
  EmbeddedModalGetDlgItemEntry get_dlg_item;
  EmbeddedModalResizeEntry resize_panel;
  EmbeddedModalGetWindowRectEntry get_window_rect;
  EmbeddedModalScreenToClientEntry screen_to_client;
  EmbeddedModalSetWindowPosEntry set_window_pos;
  EmbeddedModalCenterEntry center_window;
};

EmbeddedModalDependencies& embedded_modal_dependencies() noexcept;
void reset_embedded_modal_dependencies() noexcept;

// Native function 0x0046EEE5. Initialize embedded editor control 0x5CF,
// resize its action panel to ten rows, move control 2 down by the returned
// delta, extend the outer window by the same delta, and center it over the
// fixed game-window handle at 0x004B6A68.
void __fastcall initialize_embedded_rich_edit_modal_46eee5(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
