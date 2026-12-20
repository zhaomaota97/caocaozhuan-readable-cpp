#include <caocao/native/action_detail_hover.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::array<std::int32_t, 3> kDetailControls = {
    0x56F, 0x572, 0x575};
constexpr std::array<std::int32_t, 3> kDescriptionControls = {
    0x579, 0x578, 0x57A};
constexpr std::uint32_t kRedrawFlags = 5U;

std::int32_t __stdcall default_get_cursor_pos(
    std::int32_t* point) noexcept {
  return ::GetCursorPos(reinterpret_cast<POINT*>(point));
}

void* __stdcall default_window_from_point(
    std::int32_t x, std::int32_t y) noexcept {
  POINT point{x, y};
  return static_cast<void*>(::WindowFromPoint(point));
}

void* __stdcall default_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

void* __stdcall default_get_dlg_item(
    void* parent, std::int32_t id) noexcept {
  return static_cast<void*>(
      ::GetDlgItem(static_cast<HWND>(parent), id));
}

std::int32_t __stdcall default_get_window_rect(
    void* window, std::int32_t* rectangle) noexcept {
  return ::GetWindowRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_point_in_rectangle(
    const std::int32_t* rectangle, std::int32_t x,
    std::int32_t y) noexcept {
  const POINT point{x, y};
  return ::PtInRect(reinterpret_cast<const RECT*>(rectangle), point);
}

void* __stdcall default_set_capture(void* window) noexcept {
  return static_cast<void*>(::SetCapture(static_cast<HWND>(window)));
}

std::int32_t __stdcall default_redraw_window(
    void* window, const void* update_rectangle, void* update_region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(
      static_cast<HWND>(window),
      static_cast<const RECT*>(update_rectangle),
      static_cast<HRGN>(update_region), flags);
}

void* __stdcall default_get_capture() noexcept {
  return static_cast<void*>(::GetCapture());
}

std::int32_t __stdcall default_release_capture() noexcept {
  return ::ReleaseCapture();
}

constexpr ActionDetailHoverDependencies kDefaultDependencies = {
    &default_get_cursor_pos,
    &default_window_from_point,
    &default_get_parent,
    &default_get_dlg_item,
    &default_get_window_rect,
    &default_point_in_rectangle,
    &default_set_capture,
    &default_redraw_window,
    &default_get_capture,
    &default_release_capture,
};

ActionDetailHoverDependencies dependencies = kDefaultDependencies;

void redraw_detail_control(
    ActionDetailHoverDependencies& hooks, void* parent,
    std::uint8_t row) noexcept {
  void* const control = hooks.get_dlg_item(parent, kDetailControls[row]);
  (void)hooks.redraw_window(control, nullptr, nullptr, kRedrawFlags);
}

}  // namespace

ActionDetailHoverDependencies& action_detail_hover_dependencies() noexcept {
  return dependencies;
}

void reset_action_detail_hover_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl action_detail_hover_index_47733c(void* parent) noexcept {
  auto& hooks = action_detail_hover_dependencies();
  std::int32_t cursor[2]{};
  (void)hooks.get_cursor_pos(cursor);

  void* const window = hooks.window_from_point(cursor[0], cursor[1]);
  if (window != parent && hooks.get_parent(window) != parent) return 0xFFU;

  for (std::uint8_t row = 0; row < 3U; ++row) {
    std::int32_t control_rectangle[4]{};
    (void)hooks.get_window_rect(
        hooks.get_dlg_item(parent, kDetailControls[row]),
        control_rectangle);

    std::int32_t description_rectangle[4]{};
    (void)hooks.get_window_rect(
        hooks.get_dlg_item(parent, kDescriptionControls[row]),
        description_rectangle);

    const std::int32_t row_rectangle[4] = {
        control_rectangle[0], control_rectangle[1],
        description_rectangle[2], description_rectangle[3]};
    if (hooks.point_in_rectangle(
            row_rectangle, cursor[0], cursor[1]) != 0) {
      return row;
    }
  }
  return 0xFFU;
}

std::int32_t __cdecl begin_action_detail_hover_477442(
    void* parent, std::uint32_t selector) noexcept {
  if ((selector & 0xFFFFU) == 0xFFFFFFFFU) return 0;
  if (action_detail_hover_index_47733c(parent) >= 3U) return 0;
  (void)action_detail_hover_dependencies().set_capture(parent);
  return 1;
}

void __cdecl update_action_detail_hover_47748b(
    void* parent, std::uint8_t* state) noexcept {
  auto& hooks = action_detail_hover_dependencies();
  const std::uint8_t hovered = action_detail_hover_index_47733c(parent);
  if (hovered == *state) return;

  if (*state < 3U) redraw_detail_control(hooks, parent, *state);
  if (hovered < 3U) {
    redraw_detail_control(hooks, parent, hovered);
  } else if (hooks.get_capture() == parent) {
    (void)hooks.release_capture();
  }
  *state = hovered;
}

}  // namespace caocao::native
