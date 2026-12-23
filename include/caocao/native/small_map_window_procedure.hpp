#pragma once

#include <cstdint>

namespace caocao::native {

using SmallMapObjectFieldEntry = std::uint32_t (__fastcall*)(void*, void*) noexcept;
using SmallMapDragEntry = void (__fastcall*)(
    void*, void*, void*, std::uint32_t) noexcept;
using SmallMapFinishEntry = void (__fastcall*)(void*, void*) noexcept;
using SmallMapRepaintEntry = void (__cdecl*)(void*, std::uintptr_t) noexcept;
using SmallMapShowEntry = std::int32_t (__stdcall*)(void*, std::int32_t) noexcept;
using SmallMapDefaultEntry = std::uintptr_t (__cdecl*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;

struct SmallMapWindowProcedureDependencies {
  SmallMapObjectFieldEntry read_object_marker;
  SmallMapObjectFieldEntry read_drag_active;
  SmallMapDragEntry drag_object;
  SmallMapDragEntry capture_object;
  SmallMapFinishEntry finish_drag;
  SmallMapRepaintEntry repaint_window;
  SmallMapShowEntry show_window;
  SmallMapDefaultEntry default_window_proc;
};

SmallMapWindowProcedureDependencies&
small_map_window_procedure_dependencies() noexcept;
void reset_small_map_window_procedure_dependencies() noexcept;

// Route the SmallMap window message subset. Close/destroy hide the window and
// return zero. WM_COMMAND hides only for command 0x9CBD and then forwards to
// the default procedure. Mouse movement drives minimap dragging when the fixed
// SmallMap object marker is nonzero, button-down captures only when both the
// global map-drag flag and that object marker are nonzero, button-up finishes
// the drag, and WM_TIMER repaints the supplied window. Every nonterminal path
// ends in one default-window-procedure call whose complete result is returned.
std::uintptr_t __stdcall route_small_map_window_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
std::uintptr_t __stdcall route_small_map_window_message_with_hooks(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const SmallMapWindowProcedureDependencies& hooks) noexcept;

}  // namespace caocao::native
