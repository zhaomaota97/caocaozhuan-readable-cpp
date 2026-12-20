#include <caocao/native/action_panel_redraw.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::array<std::int32_t, 3> kControls = {0x560, 0x564, 0x565};

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

std::int32_t __stdcall default_redraw_window(
    void* window, const void* update_rectangle, void* update_region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(static_cast<HWND>(window),
                        static_cast<const RECT*>(update_rectangle),
                        static_cast<HRGN>(update_region), flags);
}

constexpr ActionPanelRedrawDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_redraw_window,
};

ActionPanelRedrawDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionPanelRedrawDependencies& action_panel_redraw_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_redraw_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl redraw_action_panel_controls_47963c(void* dialog) noexcept {
  auto& hooks = action_panel_redraw_dependencies();
  for (const auto control : kControls) {
    (void)hooks.redraw_window(
        hooks.get_dlg_item(dialog, control), nullptr, nullptr, 1U);
  }
}

}  // namespace caocao::native
