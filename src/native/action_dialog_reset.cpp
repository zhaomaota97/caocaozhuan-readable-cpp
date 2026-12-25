#include <caocao/native/action_dialog_reset.hpp>

#include <caocao/native/game_globals.hpp>

#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedOverlayWindow = 0x004B600CU;
constexpr std::uintptr_t kGameWindow = 0x004B6A68U;

std::uintptr_t load_window_handle(std::uintptr_t address) noexcept {
  std::uintptr_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

std::uintptr_t load_overlay_window() noexcept {
  return load_window_handle(kFixedOverlayWindow);
}

std::uintptr_t load_game_window() noexcept {
  return load_window_handle(kGameWindow);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __cdecl select_surface(std::int32_t surface_index) noexcept {
  select_surface_draw_base(surface_index);
}

void __cdecl refresh_surface() noexcept {
  refresh_surface_rectangle();
}

void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t first_color,
    std::uint32_t second_color) noexcept {
  configure_selected_primary_surface(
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

void __cdecl reset_action_dialog_overlay() noexcept {
  auto& hooks = dependencies;
  void* const overlay = reinterpret_cast<void*>(
      hooks.load_overlay_window());
  void* const game_window = reinterpret_cast<void*>(
      hooks.load_game_window());
  (void)hooks.show_window(overlay, 0);
  hooks.select_surface(0x10);
  hooks.refresh_surface_action_dialog_reset_dependencies();
  hooks.configure_surface_render_title_list_row(0, 0x1f, 0);
  hooks.select_surface(0);
  (void)hooks.set_parent(overlay, game_window);
}

}  // namespace caocao::native
