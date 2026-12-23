#pragma once

#include <cstdint>

namespace caocao::native {

using SessionHoverGetCaptureEntry = void* (__stdcall*)() noexcept;
using SessionHoverReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;
using SessionHoverRegionEntry = std::uint8_t (__cdecl*)(const void*) noexcept;
using SessionHoverObjectEntry = void (__fastcall*)(void*) noexcept;

struct SessionHoverReleaseDependencies {
  SessionHoverGetCaptureEntry get_capture;
  SessionHoverReleaseCaptureEntry release_capture;
  SessionHoverRegionEntry resolve_region;
  SessionHoverObjectEntry refresh_order;
  SessionHoverObjectEntry render_items;
  SessionHoverObjectEntry paint_status;
  std::uint32_t* active_order_mode;
  std::uint32_t* build_order_mode;
  std::uint32_t* order_modes;
  void** hover_window;
};

SessionHoverReleaseDependencies& session_hover_release_dependencies() noexcept;
void reset_session_hover_release_dependencies() noexcept;

// Resolve the captured hover region, release native capture, update the
// active ordering mode and redraw the session object in the recovered order.
std::uint8_t __fastcall release_session_hover_selection(
    void* object, void*, const void* point) noexcept;

std::uint8_t __fastcall release_session_hover_selection_with_hooks(
    void* object, void*, const void* point,
    const SessionHoverReleaseDependencies& hooks) noexcept;

}  // namespace caocao::native
