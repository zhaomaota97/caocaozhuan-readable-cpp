#include <caocao/native/action_dialog_reset.hpp>

#include <caocao/native/game_globals.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedOverlayWindow = 0x004B600CU;
constexpr std::uintptr_t kGameWindow = 0x004B6A68U;

std::uintptr_t load_overlay_window() noexcept {
  return kFixedOverlayWindow;
}

std::uintptr_t load_game_window() noexcept {
  return kGameWindow;
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __cdecl select_surface(std::int32_t surface_index) noexcept {
  select_surface_draw_base_47cae3(surface_index);
}

void __cdecl refresh_surface() noexcept {
  refresh_surface_rectangle_47d340();
}

void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t first_color,
    std::uint32_t second_color) noexcept {
  configure_selected_primary_surface_47d1f1(
      state, first_color, second_color);
}

void* __stdcall system_set_parent(void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

constexpr ActionDialogResetDependencies kDefaultDependencies = {
    &load_overlay_window,
    &load_game_window,
    &system_show_window,
    &select_surface,
    &refresh_surface,
    &configure_surface,
    &system_set_parent,
};

ActionDialogResetDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogResetDependencies& action_dialog_reset_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_reset_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl reset_action_dialog_overlay_469e77() noexcept {
  auto& hooks = dependencies;
  void* const overlay = reinterpret_cast<void*>(
      hooks.load_overlay_window());
  void* const game_window = reinterpret_cast<void*>(
      hooks.load_game_window());
  (void)hooks.show_window(overlay, 0);
  hooks.select_surface_47cae3(0x10);
  hooks.refresh_surface_47d340();
  hooks.configure_surface_47d1f1(0, 0x1f, 0);
  hooks.select_surface_47cae3(0);
  (void)hooks.set_parent(overlay, game_window);
}

}  // namespace caocao::native
