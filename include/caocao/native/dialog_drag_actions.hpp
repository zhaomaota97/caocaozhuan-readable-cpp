#pragma once

#include <cstdint>

namespace caocao::native {

struct DialogScreenPoint {
  std::int32_t x;
  std::int32_t y;
};

struct DialogDragState {
  void* saved_cursor;
  std::uint32_t origin_x;
  std::uint32_t origin_y;
};

using DialogGetCaptureEntry = void* (__stdcall*)() noexcept;
using DialogClientToScreenEntry = int (__stdcall*)(
    void* window, DialogScreenPoint* point) noexcept;
using DialogSetWindowPosEntry = int (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using DialogSendMessageEntry = int (__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using DialogSetCaptureEntry = void* (__stdcall*)(void* window) noexcept;
using DialogLoadCursorEntry = void* (__stdcall*)(
    void* instance, std::uint32_t resource) noexcept;
using DialogSetCursorEntry = void* (__stdcall*)(void* cursor) noexcept;
using DialogReleaseCaptureEntry = int (__stdcall*)() noexcept;

struct DialogDragDependencies {
  DialogGetCaptureEntry get_capture;
  DialogClientToScreenEntry client_to_screen;
  DialogSetWindowPosEntry set_window_pos;
  DialogSendMessageEntry send_message;
  DialogSetCaptureEntry set_capture;
  DialogLoadCursorEntry load_cursor;
  DialogSetCursorEntry set_cursor;
  DialogReleaseCaptureEntry release_capture;
};

DialogDragDependencies& dialog_drag_dependencies() noexcept;
DialogDragState& dialog_drag_state() noexcept;
void*& dialog_drag_saved_cursor() noexcept;
std::uint32_t& dialog_drag_origin_x() noexcept;
std::uint32_t& dialog_drag_origin_y() noexcept;
void reset_dialog_drag_dependencies() noexcept;

// Handle captured mouse movement, the secondary
// system-command notification, drag-start capture/cursor setup and drag-end
// cursor restoration. Every path returns zero.
std::uint32_t __fastcall handle_dialog_drag_message(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
