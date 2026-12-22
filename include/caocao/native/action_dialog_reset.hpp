#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogResetShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionDialogResetSurfaceEntry = void(__cdecl*)(
    std::int32_t surface_index) noexcept;
using ActionDialogResetRefreshEntry = void(__cdecl*)() noexcept;
using ActionDialogResetConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t first_color,
    std::uint32_t second_color) noexcept;
using ActionDialogResetParentEntry = void*(__stdcall*)(
    void* child, void* parent) noexcept;
using ActionDialogResetGlobalEntry = std::uintptr_t(__cdecl*)() noexcept;

struct ActionDialogResetDependencies {
  ActionDialogResetGlobalEntry load_overlay_window;
  ActionDialogResetGlobalEntry load_game_window;
  ActionDialogResetShowEntry show_window;
  ActionDialogResetSurfaceEntry select_surface;
  ActionDialogResetRefreshEntry refresh_surface_action_dialog_reset_dependencies;
  ActionDialogResetConfigureEntry configure_surface_render_title_list_row;
  ActionDialogResetParentEntry set_parent;
};

ActionDialogResetDependencies& action_dialog_reset_dependencies() noexcept;
void reset_action_dialog_reset_dependencies() noexcept;

// Native function 0x00469E77. Hide fixed window 0x004B600C, select surface 0x10
// and refresh it, restore surface state/colors (0,0x1F,0), reselect surface zero
// and reparent the fixed window under 0x004B6A68.
void __cdecl reset_action_dialog_overlay() noexcept;

}  // namespace caocao::native
