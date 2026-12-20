#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelRedrawGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionPanelRedrawWindowEntry = std::int32_t (__stdcall*)(
    void* window, const void* update_rectangle, void* update_region,
    std::uint32_t flags) noexcept;

struct ActionPanelRedrawDependencies {
  ActionPanelRedrawGetDlgItemEntry get_dlg_item;
  ActionPanelRedrawWindowEntry redraw_window;
};

ActionPanelRedrawDependencies& action_panel_redraw_dependencies() noexcept;
void reset_action_panel_redraw_dependencies() noexcept;

// Native function 0x0047963C. Invalidate controls 0x560, 0x564 and 0x565 in
// the native order with a null update rectangle, null region and RDW_INVALIDATE.
void __cdecl redraw_action_panel_controls_47963c(void* dialog) noexcept;

}  // namespace caocao::native
