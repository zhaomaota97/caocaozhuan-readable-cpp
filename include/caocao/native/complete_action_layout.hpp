#pragma once

#include <cstdint>

namespace caocao::native {

struct CompleteActionLayoutRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using CompleteActionGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using CompleteActionWindowValueEntry = std::uint32_t (__cdecl*)(
    std::uint32_t native_address) noexcept;
using CompleteActionSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using CompleteActionClientRectEntry = std::int32_t (__cdecl*)(
    void* window, CompleteActionLayoutRectangle* rectangle) noexcept;
using CompleteActionSetWindowPosEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using CompleteActionMoveWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;
using CompleteActionShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;

struct CompleteActionLayoutDependencies {
  CompleteActionGetDlgItemEntry get_dlg_item;
  CompleteActionWindowValueEntry window_value;
  CompleteActionSetParentEntry set_parent;
  CompleteActionClientRectEntry client_rect;
  CompleteActionSetWindowPosEntry set_window_pos;
  CompleteActionMoveWindowEntry move_window;
  CompleteActionShowWindowEntry show_window;
};

CompleteActionLayoutDependencies&
complete_action_layout_dependencies() noexcept;
void reset_complete_action_layout_dependencies() noexcept;

// Native function 0x00460863. Attach the fixed 0x004B5FD0 source surface to
// action-dialog control 0x434, center it from the control rectangle and the
// fixed 0x004867F8/0x004867FC dimensions, move it to the origin and show it.
void __cdecl complete_action_layout_460863() noexcept;

}  // namespace caocao::native
