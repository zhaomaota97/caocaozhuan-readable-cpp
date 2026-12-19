#include <caocao/native/mouse_input.hpp>

#include <caocao/native/cursor_lifecycle.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t read_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void write_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t __stdcall system_show_cursor(std::int32_t show) noexcept {
  return ::ShowCursor(show);
}

std::int32_t __stdcall system_set_cursor_position(
    std::int32_t x, std::int32_t y) noexcept {
  return ::SetCursorPos(x, y);
}

void* __stdcall system_set_cursor(void* cursor) noexcept {
  return ::SetCursor(static_cast<HCURSOR>(cursor));
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

MouseInputDependencies dependencies = {
    &system_show_cursor,
    &system_set_cursor_position,
    &system_set_cursor,
    &system_get_client_rectangle,
    &pump_window_message_47eac4,
};

}  // namespace

MouseInputDependencies& mouse_input_dependencies() noexcept {
  return dependencies;
}

void reset_mouse_input_dependencies() noexcept {
  dependencies = {&system_show_cursor, &system_set_cursor_position,
                  &system_set_cursor, &system_get_client_rectangle,
                  &pump_window_message_47eac4};
}

void __fastcall show_tracker_cursor_426066(void* object) noexcept {
  if (read_u32(object, 0x08) == 0) {
    (void)mouse_input_dependencies().show_cursor(1);
    write_u32(object, 0x08, 1);
  }
}

void __fastcall hide_tracker_cursor_42608c(void* object) noexcept {
  if (read_u32(object, 0x08) != 0) {
    (void)mouse_input_dependencies().show_cursor(0);
    write_u32(object, 0x08, 0);
  }
}

void __fastcall update_mouse_button_state_4260b2(
    void* object, std::uint32_t identifier, std::int32_t message,
    std::uint32_t coordinates) noexcept {
  write_u32(object, 0x04, identifier);
  (void)get_get_cursor_position_entry()(
      static_cast<std::uint8_t*>(object) + 0x10);
  write_u32(object, 0x18, coordinates & 0xffffU);
  write_u32(object, 0x1c, (coordinates >> 16U) & 0xffffU);

  switch (message) {
    case 0x201:
      write_u32(object, 0x2c, read_u32(object, 0x28));
      write_u32(object, 0x28, 1);
      break;
    case 0x204:
      // The shipped function performs this self-copy as part of the native
      // right-button transition sequence.
      write_u32(object, 0x34, read_u32(object, 0x34));
      write_u32(object, 0x30, 2);
      break;
    case 0x203:
      write_u32(object, 0x2c, read_u32(object, 0x28));
      write_u32(object, 0x28, 5);
      break;
    case 0x206:
      write_u32(object, 0x34, read_u32(object, 0x30));
      write_u32(object, 0x30, 6);
      break;
    case 0x202:
      write_u32(object, 0x2c, read_u32(object, 0x28));
      write_u32(object, 0x28, 3);
      break;
    case 0x205:
      write_u32(object, 0x34, read_u32(object, 0x30));
      write_u32(object, 0x30, 4);
      break;
    default:
      write_u32(object, 0x34, read_u32(object, 0x30));
      write_u32(object, 0x30, 0);
      break;
  }
}

void __fastcall position_cursor_from_client_point_426241(
    void* object, void* window,
    const NativeWindowPoint* client_point) noexcept {
  write_u32(object, 0x18, static_cast<std::uint32_t>(client_point->x));
  write_u32(object, 0x1c, static_cast<std::uint32_t>(client_point->y));
  write_u32(object, 0x10, read_u32(object, 0x18));
  write_u32(object, 0x14, read_u32(object, 0x1c));

  auto* screen_point = reinterpret_cast<NativeWindowPoint*>(
      static_cast<std::uint8_t*>(object) + 0x10);
  (void)get_client_to_screen_entry()(window, screen_point);
  (void)mouse_input_dependencies().set_cursor_position(
      screen_point->x, screen_point->y);
}

void __fastcall apply_active_window_cursor_4262e3(void* object) noexcept {
  if (get_get_active_window_entry()() !=
      reinterpret_cast<void*>(read_u32(object, 0))) {
    return;
  }
  const auto index = read_u32(object, 0x0c);
  const auto cursor = cursor_lifecycle_dependencies().cursor_table[index];
  (void)mouse_input_dependencies().set_cursor(cursor);
}

namespace {

bool cursor_is_inside_client_window(
    const void* object, const NativeWindowRectangle& rectangle) noexcept {
  const auto x = static_cast<std::int32_t>(read_u32(object, 0x18));
  const auto y = static_cast<std::int32_t>(read_u32(object, 0x1c));
  return rectangle.left <= x && x <= rectangle.right &&
         rectangle.top <= y && y <= rectangle.bottom;
}

}  // namespace

std::uint32_t __fastcall cursor_window_state_4263c5(
    void* object, void* window) noexcept {
  mouse_input_dependencies().pump_window_message();
  const auto active_window = get_get_active_window_entry()();
  if (window != active_window ||
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_u32(object, 0x04))) != active_window) {
    return 0;
  }

  (void)cursor_position_4261dd(object, window);
  NativeWindowRectangle rectangle{};
  (void)mouse_input_dependencies().get_client_rectangle(window, &rectangle);
  if (!cursor_is_inside_client_window(object, rectangle)) return 0;

  if (field_u32_equals_1_426317(object) != 0) return 1;
  if (field_u32_equals_2_426351(object) != 0) return 2;
  if (field_u32_equals_5_42638b(object) != 0) return 5;
  if (field_u32_equals_6_4263a8(object) != 0) return 6;
  if (field_u32_equals_3_426334(object) != 0) return 3;
  if (field_u32_equals_4_42636e(object) != 0) return 4;
  return 0;
}

void* __fastcall cursor_position_inside_window_4264c1(
    void* object, void* window) noexcept {
  auto* saved_position = static_cast<std::uint8_t*>(object) + 0x20;
  mouse_input_dependencies().pump_window_message();
  const auto active_window = get_get_active_window_entry()();
  if (window != active_window ||
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_u32(object, 0x04))) != active_window) {
    return saved_position;
  }

  (void)cursor_position_4261dd(object, window);
  NativeWindowRectangle rectangle{};
  (void)mouse_input_dependencies().get_client_rectangle(window, &rectangle);
  if (!cursor_is_inside_client_window(object, rectangle)) return saved_position;

  mouse_input_dependencies().pump_window_message();
  const auto primary_state = field_u32_equals_1_426317(object) |
                             field_u32_equals_2_426351(object);
  if (primary_state != 0) {
    return cursor_position_4261dd(object, window);
  }
  const auto secondary_state = field_u32_equals_5_42638b(object) |
                               field_u32_equals_6_4263a8(object);
  if (secondary_state != 0) {
    return cursor_position_4261dd(object, window);
  }
  return saved_position;
}

}  // namespace caocao::native
