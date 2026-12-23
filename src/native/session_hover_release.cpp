#include <caocao/native/session_hover_release.hpp>

#include <caocao/native/dialog_session.hpp>
#include <caocao/native/session_dialog_ui.hpp>
#include <caocao/native/session_status_panel.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kHoverWindow = 0x004B5FE8U;
constexpr std::uintptr_t kOrderModes = 0x0048E3B0U;
constexpr std::uintptr_t kActiveOrderMode = 0x0048E3A8U;
constexpr std::uintptr_t kBuildOrderMode = 0x0048E3B4U;

void* __stdcall default_get_capture() noexcept {
  return ::GetCapture();
}

std::int32_t __stdcall default_release_capture() noexcept {
  return ::ReleaseCapture();
}

void __fastcall default_refresh_order(void* object) noexcept {
  refresh_session_order(object);
}

void __fastcall default_render_items(void* object) noexcept {
  render_session_items(object);
}

void __fastcall default_paint_status(void* object) noexcept {
  paint_session_status_panel(object);
}

SessionHoverReleaseDependencies make_default_dependencies() noexcept {
  return {
      &default_get_capture,
      &default_release_capture,
      &session_hover_region,
      &default_refresh_order,
      &default_render_items,
      &default_paint_status,
      reinterpret_cast<std::uint32_t*>(kActiveOrderMode),
      reinterpret_cast<std::uint32_t*>(kBuildOrderMode),
      reinterpret_cast<std::uint32_t*>(kOrderModes),
      reinterpret_cast<void**>(kHoverWindow),
  };
}

SessionHoverReleaseDependencies dependencies = make_default_dependencies();

}  // namespace

SessionHoverReleaseDependencies& session_hover_release_dependencies() noexcept {
  return dependencies;
}

void reset_session_hover_release_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

std::uint8_t __fastcall release_session_hover_selection(
    void* object, void* unused_edx, const void* point) noexcept {
  return release_session_hover_selection_with_hooks(
      object, unused_edx, point, dependencies);
}

std::uint8_t __fastcall release_session_hover_selection_with_hooks(
    void* object, void*, const void* point,
    const SessionHoverReleaseDependencies& hooks) noexcept {
  std::uint8_t region = 0xFFU;
  if (hooks.get_capture() == *hooks.hover_window) {
    region = hooks.resolve_region(point);
    (void)hooks.release_capture();
  }

  auto* const hover_region = static_cast<std::uint8_t*>(object) + 0x104U;
  if (region < 2U) {
    *hover_region = 0xFFU;
    if (region == 1U && *hooks.active_order_mode > 1U &&
        *hooks.active_order_mode < 6U) {
      *hooks.active_order_mode += 1U;
      if (*hooks.active_order_mode > 5U) *hooks.active_order_mode = 2U;
      *hooks.build_order_mode = *hooks.active_order_mode;
    }
    *hooks.active_order_mode = hooks.order_modes[region];
    hooks.refresh_order(object);
    hooks.render_items(object);
    hooks.paint_status(object);
  } else if (*hover_region < 2U) {
    *hover_region = 0xFFU;
    hooks.paint_status(object);
  }
  return region;
}

}  // namespace caocao::native
