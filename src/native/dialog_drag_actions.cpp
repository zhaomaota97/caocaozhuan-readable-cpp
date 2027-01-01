#include <caocao/native/dialog_drag_actions.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::uint32_t kWmSysCommand = 0x0020U;
constexpr std::uint32_t kWmMouseMove = 0x0200U;
constexpr std::uint32_t kWmLButtonDown = 0x0201U;
constexpr std::uint32_t kWmLButtonUp = 0x0202U;
constexpr std::uint32_t kSecondarySystemCommand = 0x0205U;
constexpr std::uint32_t kWmCommand = 0x0111U;
constexpr std::uint32_t kPrimaryControl = 2U;
constexpr std::uint32_t kMoveCursorResource = 0x7f86U;
constexpr std::uint32_t kSetWindowPosFlags = 5U;
constexpr std::uintptr_t kNativeSavedCursor = 0x004B68C0U;
constexpr std::uintptr_t kNativeOriginX = 0x004B68F0U;
constexpr std::uintptr_t kNativeOriginY = 0x004B68F4U;

void* __stdcall system_get_capture() noexcept {
  return static_cast<void*>(::GetCapture());
}

int __stdcall system_client_to_screen(
    void* window, DialogScreenPoint* point) noexcept {
  return ::ClientToScreen(
      static_cast<HWND>(window), reinterpret_cast<POINT*>(point));
}

int __stdcall system_set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after), x, y, width,
      height, static_cast<UINT>(flags));
}

int __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<int>(::SendMessageA(
      static_cast<HWND>(window), static_cast<UINT>(message),
      static_cast<WPARAM>(wparam), static_cast<LPARAM>(lparam)));
}

void* __stdcall system_set_capture(void* window) noexcept {
  return static_cast<void*>(::SetCapture(static_cast<HWND>(window)));
}

void* __stdcall system_load_cursor(
    void* instance, std::uint32_t resource) noexcept {
  return static_cast<void*>(::LoadCursorA(
      static_cast<HINSTANCE>(instance),
      reinterpret_cast<LPCSTR>(static_cast<std::uintptr_t>(resource))));
}

void* __stdcall system_set_cursor(void* cursor) noexcept {
  return static_cast<void*>(::SetCursor(static_cast<HCURSOR>(cursor)));
}

int __stdcall system_release_capture() noexcept {
  return ::ReleaseCapture();
}

constexpr DialogDragDependencies kDefaultDependencies = {
    &system_get_capture,
    &system_client_to_screen,
    &system_set_window_pos,
    &system_send_message,
    &system_set_capture,
    &system_load_cursor,
    &system_set_cursor,
    &system_release_capture,
};

DialogDragDependencies dependencies = kDefaultDependencies;
DialogDragState drag_state{};

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

DialogDragDependencies& dialog_drag_dependencies() noexcept {
  return dependencies;
}

DialogDragState& dialog_drag_state() noexcept {
  return drag_state;
}

void*& dialog_drag_saved_cursor() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeSavedCursor);
  }
  return drag_state.saved_cursor;
}

std::uint32_t& dialog_drag_origin_x() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeOriginX);
  }
  return drag_state.origin_x;
}

std::uint32_t& dialog_drag_origin_y() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeOriginY);
  }
  return drag_state.origin_y;
}

void reset_dialog_drag_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  drag_state = {};
}

std::uint32_t __fastcall handle_dialog_drag_message(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  (void)wparam;
  auto& hooks = dependencies;
  const auto window = reinterpret_cast<void*>(
      load_pointer(receiver, kWindowOffset));

  if (message == kWmMouseMove) {
    if (hooks.get_capture() == window) {
      DialogScreenPoint point{
          static_cast<std::int16_t>(lparam & 0xffffU),
          static_cast<std::int16_t>((lparam >> 16U) & 0xffffU)};
      (void)hooks.client_to_screen(window, &point);
      (void)hooks.set_window_pos(
          window, nullptr,
          point.x - static_cast<std::int32_t>(dialog_drag_origin_x()),
          point.y - static_cast<std::int32_t>(dialog_drag_origin_y()), 0, 0,
          kSetWindowPosFlags);
    }
  } else if (message == kWmSysCommand) {
    if (((lparam >> 16U) & 0xffffU) == kSecondarySystemCommand) {
      (void)hooks.send_message(
          window, kWmCommand, kPrimaryControl, 0U);
    }
  } else if (message == kWmLButtonDown) {
    (void)hooks.set_capture(window);
    auto* const cursor = hooks.load_cursor(nullptr, kMoveCursorResource);
    dialog_drag_saved_cursor() = hooks.set_cursor(cursor);
    dialog_drag_origin_x() = lparam & 0xffffU;
    dialog_drag_origin_y() = (lparam >> 16U) & 0xffffU;
  } else if (message == kWmLButtonUp) {
    if (hooks.get_capture() == window) {
      (void)hooks.set_cursor(dialog_drag_saved_cursor());
      (void)hooks.release_capture();
    }
  }
  return 0U;
}

}  // namespace caocao::native
