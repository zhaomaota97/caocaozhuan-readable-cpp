#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using IsWindowVisibleEntry = std::int32_t(__stdcall*)(void*) noexcept;
using ShowWindowEntry = std::int32_t(__stdcall*)(void*, std::int32_t) noexcept;
using IsIconicEntry = std::int32_t(__stdcall*)(void*) noexcept;
using IsZoomedEntry = std::int32_t(__stdcall*)(void*) noexcept;
using SendMessageEntry = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
using GetWindowLongEntry = std::int32_t(__stdcall*)(void*, std::int32_t) noexcept;
using SetWindowLongEntry = std::int32_t(__stdcall*)(
    void*, std::int32_t, std::int32_t) noexcept;
using AdjustWindowRectEntry = std::int32_t(__stdcall*)(
    void*, std::uint32_t, std::int32_t) noexcept;
using SetWindowTextEntry = std::int32_t(__stdcall*)(
    void*, const char*) noexcept;
using RepaintWindowEntry = std::int32_t(__stdcall*)(void*) noexcept;
using GetActiveWindowEntry = void*(__stdcall*)() noexcept;
using GetCursorPositionEntry = std::int32_t(__stdcall*)(
    void* point) noexcept;
using ScreenToClientEntry = std::int32_t(__stdcall*)(
    void* window, void* point) noexcept;
using ClientToScreenEntry = std::int32_t(__stdcall*)(
    void* window, void* point) noexcept;
using GetWindowRectangleEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using InvalidateRectEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase) noexcept;
using ReparentSetParentEntry = void*(__stdcall*)(
    void* child, void* parent) noexcept;
using ReparentSurfaceEntry = void(__cdecl*)(std::int32_t value) noexcept;
using ReparentSurfaceModeEntry = void(__cdecl*)(std::uint32_t value) noexcept;
using ReparentPixelEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;

struct NativeWindowPoint {
  std::int32_t x;
  std::int32_t y;
};

struct NativeWindowRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using CursorPositionEntry = NativeWindowPoint*(__cdecl*)(
    void* tracker, void* active_window) noexcept;

struct AuxiliaryWindowSnapshot {
  std::uintptr_t auxiliary_window_4b5fdc;
  std::uintptr_t popup_window_4b5fd8;
  std::uintptr_t secondary_window_4b7508;
};

struct CursorTrackerSnapshot {
  std::array<std::uint8_t, 0x28> bytes_497fb0;
};

struct WindowReparentDependencies {
  ReparentSetParentEntry set_parent;
  ReparentSurfaceEntry select_surface;
  ReparentSurfaceModeEntry set_surface_mode;
  ReparentPixelEntry plot_pixel;
};

void set_is_window_visible_entry(IsWindowVisibleEntry entry) noexcept;
IsWindowVisibleEntry get_is_window_visible_entry() noexcept;
void set_show_window_entry(ShowWindowEntry entry) noexcept;
ShowWindowEntry get_show_window_entry() noexcept;
void set_is_iconic_entry(IsIconicEntry entry) noexcept;
IsIconicEntry get_is_iconic_entry() noexcept;
void set_is_zoomed_entry(IsZoomedEntry entry) noexcept;
IsZoomedEntry get_is_zoomed_entry() noexcept;
void set_send_message_entry(SendMessageEntry entry) noexcept;
SendMessageEntry get_send_message_entry() noexcept;
void set_get_window_long_entry(GetWindowLongEntry entry) noexcept;
GetWindowLongEntry get_get_window_long_entry() noexcept;
void set_set_window_long_entry(SetWindowLongEntry entry) noexcept;
SetWindowLongEntry get_set_window_long_entry() noexcept;
void set_adjust_window_rect_entry(AdjustWindowRectEntry entry) noexcept;
AdjustWindowRectEntry get_adjust_window_rect_entry() noexcept;
void set_set_window_text_entry(SetWindowTextEntry entry) noexcept;
SetWindowTextEntry get_set_window_text_entry() noexcept;
void set_repaint_window_entry(RepaintWindowEntry entry) noexcept;
RepaintWindowEntry get_repaint_window_entry() noexcept;
void set_window_state_invalidate_rect_entry(InvalidateRectEntry entry) noexcept;
InvalidateRectEntry get_window_state_invalidate_rect_entry() noexcept;
void set_get_active_window_entry(GetActiveWindowEntry entry) noexcept;
GetActiveWindowEntry get_get_active_window_entry() noexcept;
void set_get_cursor_position_entry(GetCursorPositionEntry entry) noexcept;
GetCursorPositionEntry get_get_cursor_position_entry() noexcept;
void set_screen_to_client_entry(ScreenToClientEntry entry) noexcept;
ScreenToClientEntry get_screen_to_client_entry() noexcept;
void set_client_to_screen_entry(ClientToScreenEntry entry) noexcept;
ClientToScreenEntry get_client_to_screen_entry() noexcept;
void set_get_window_rectangle_entry(GetWindowRectangleEntry entry) noexcept;
GetWindowRectangleEntry get_get_window_rectangle_entry() noexcept;
void set_cursor_position_entry_4261dd(CursorPositionEntry entry) noexcept;
CursorPositionEntry get_cursor_position_entry_4261dd() noexcept;
WindowReparentDependencies& window_reparent_dependencies() noexcept;
void reset_window_reparent_dependencies() noexcept;

void set_auxiliary_window_handle_4b5fdc(std::uintptr_t handle) noexcept;
void set_popup_window_handle_4b5fd8(std::uintptr_t handle) noexcept;
void set_secondary_window_handle_4b7508(std::uintptr_t handle) noexcept;
void set_repaint_window_handle_4b6014(std::uintptr_t handle) noexcept;
std::uintptr_t repaint_window_handle_4b6014() noexcept;
void set_repaint_window_handle_4b6018(std::uintptr_t handle) noexcept;
std::uintptr_t repaint_window_handle_4b6018() noexcept;
void set_game_window_handle_4b6a68(std::uintptr_t handle) noexcept;
std::uintptr_t game_window_handle_4b6a68() noexcept;
void set_program_exit_state_4b6a6c(std::uint32_t value) noexcept;
std::uint32_t program_exit_state_4b6a6c() noexcept;
void set_program_instance_handle_4b6a60(std::uintptr_t handle) noexcept;
std::uintptr_t program_instance_handle_4b6a60() noexcept;
void set_child_window_handle_4b6020(std::uintptr_t handle) noexcept;
std::uintptr_t child_window_handle_4b6020() noexcept;
AuxiliaryWindowSnapshot auxiliary_window_snapshot() noexcept;
CursorTrackerSnapshot cursor_tracker_snapshot() noexcept;
void set_cursor_tracker_state(const CursorTrackerSnapshot& state) noexcept;

// Native function 0x0047252B. Reparent the fixed child window 0x004B6020 to
// the caller window, select surface 0x15 and mode 7, plot pixel (0,0), restore
// the child to the game window and select surface zero.
void __cdecl reparent_child_window_47252b(void* parent) noexcept;

// Native function 0x0047257E. Invalidate and update the supplied window. When
// it is the game window, also invalidate and update fixed windows 0x004B6014,
// 0x004B6018 and 0x004B5FDC in that exact order, including null handles.
void repaint_window_47257e(void* window) noexcept;

void hide_auxiliary_windows_47c0e9() noexcept;
NativeWindowPoint* cursor_position_4261dd(
    void* tracker, void* active_window) noexcept;
std::int32_t cursor_inside_game_windows_47c156() noexcept;

}  // namespace caocao::native
