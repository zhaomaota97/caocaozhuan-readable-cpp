#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using SessionSurfaceShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using SessionSurfaceSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using SessionSurfaceSelectEntry = void (__cdecl*)(std::int32_t surface) noexcept;
using SessionSurfaceRefreshEntry = void (__cdecl*)() noexcept;
using SessionSurfaceConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using SessionSurfaceClipEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept;
using SessionSurfaceFieldEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct SessionDialogSurfaceDependencies {
  SessionSurfaceShowWindowEntry show_window;
  SessionSurfaceSetParentEntry set_parent;
  SessionSurfaceSelectEntry select_surface;
  SessionSurfaceRefreshEntry refresh_surface_rectangle;
  SessionSurfaceConfigureEntry configure_primary_surface;
  SessionSurfaceClipEntry calculate_surface_clip;
  SessionSurfaceFieldEntry read_width;
  SessionSurfaceFieldEntry read_height;
  const std::uintptr_t* windows;
  const std::int32_t* surfaces;
  void* game_window;
  const void* map_object;
};

SessionDialogSurfaceDependencies&
session_dialog_surface_dependencies() noexcept;
void reset_session_dialog_surface_dependencies() noexcept;

// Hide the three session child windows, clear and restore surfaces 7, 8 and
// 16, reparent each child to the game window, and restore the map clip using
// the native 48-pixel grid rounding.
void __cdecl restore_session_dialog_surfaces() noexcept;

}  // namespace caocao::native
