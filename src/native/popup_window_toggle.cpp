#include <caocao/native/popup_window_toggle.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/window_state.hpp>

#include <windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStatusObject4b3d08 = 0x004B3D08U;

void* __cdecl default_read_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      auxiliary_window_snapshot().popup_window_4b5fd8));
}

void __fastcall default_render_map(void* object, void*) noexcept {
  initialize_map_render_44a88a(object, nullptr);
}

std::int32_t __stdcall default_is_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

std::int32_t __stdcall default_bring_to_top(void* window) noexcept {
  return ::BringWindowToTop(static_cast<HWND>(window));
}

std::uint32_t __cdecl default_query_mode() noexcept {
  return global_byte_4ac63c_equals_3_40b922() ? 1U : 0U;
}

constexpr PopupWindowToggleDependencies kDefaultDependencies = {
    &default_query_mode,
    &default_read_window,
    &default_is_visible,
    &default_render_map,
    &default_show_window,
    &default_bring_to_top,
};

PopupWindowToggleDependencies dependencies = kDefaultDependencies;

}  // namespace

PopupWindowToggleDependencies& popup_window_toggle_dependencies() noexcept {
  return dependencies;
}

void reset_popup_window_toggle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl toggle_popup_window_449d96() noexcept {
  auto& access = popup_window_toggle_dependencies();
  if (access.query_mode_40b922() == 0U) return;

  if (access.is_visible(access.read_window_4b5fd8()) != 0) {
    access.bring_to_top(access.read_window_4b5fd8());
    return;
  }

  auto* const object = reinterpret_cast<void*>(kStatusObject4b3d08);
  access.render_map_44a88a(object, nullptr);
  access.show_window(access.read_window_4b5fd8(), 5);
  access.render_map_44a88a(object, nullptr);
}

}  // namespace caocao::native
