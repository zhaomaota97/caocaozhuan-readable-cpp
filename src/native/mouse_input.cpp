#include <caocao/native/mouse_input.hpp>

#include <caocao/native/cursor_lifecycle.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdio>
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

std::uint8_t* __cdecl system_cursor_tile(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(container_extent_pointer(
          container, offset, first_index, count)));
}

std::uint8_t* __cdecl system_cursor_overlay_backup() noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(0x004ac748U));
}

bool __cdecl system_wait_for_timing_ready() noexcept {
  auto deadline = timing_deadline();
  return wait_timing_ready(&deadline, nullptr);
}

MouseInputDependencies dependencies = {
    &system_show_cursor,
    &system_set_cursor_position,
    &system_set_cursor,
    &system_get_client_rectangle,
    &pump_window_message,
    &process_renderer_input,
    &cursor_window_state,
    &wait_for_timing,
    &system_wait_for_timing_ready,
    &run_cursor_hold_iterations,
    &system_cursor_tile,
    &fill_u32,
    &system_cursor_overlay_backup,
    &copy_bytes,
};

}  // namespace

MouseInputDependencies& mouse_input_dependencies() noexcept {
  return dependencies;
}

void reset_mouse_input_dependencies() noexcept {
  dependencies = {&system_show_cursor, &system_set_cursor_position,
                  &system_set_cursor, &system_get_client_rectangle,
                  &pump_window_message,
                  &process_renderer_input,
                  &cursor_window_state, &wait_for_timing,
                  &system_wait_for_timing_ready,
                  &run_cursor_hold_iterations, &system_cursor_tile,
                  &fill_u32, &system_cursor_overlay_backup,
                  &copy_bytes};
}

void __fastcall show_tracker_cursor(void* object) noexcept {
  if (read_u32(object, 0x08) == 0) {
    (void)mouse_input_dependencies().show_cursor(1);
    write_u32(object, 0x08, 1);
  }
}

void __fastcall hide_tracker_cursor(void* object) noexcept {
  if (read_u32(object, 0x08) != 0) {
    (void)mouse_input_dependencies().show_cursor(0);
    write_u32(object, 0x08, 0);
  }
}

void __fastcall update_mouse_button_state(
    void* object, std::uint32_t identifier, std::int32_t message,
    std::uint32_t coordinates) noexcept {
  if (readable_runtime_trace_enabled()) {
    static unsigned long trace_count = 0UL;
    // A long battle legitimately produces far more than 4096 mouse
    // transitions. Capping this record sequence early makes later input
    // acceptance waits observe an apparently idle queue and also hides
    // whether a synthetic release or press reached the native window.
    if (trace_count++ < 65536UL) {
      std::fprintf(stderr,
                   "mouse-button identifier=%08lx message=%04lx "
                   "coordinates=%08lx x=%lu y=%lu\n",
                   static_cast<unsigned long>(identifier),
                   static_cast<unsigned long>(message),
                   static_cast<unsigned long>(coordinates),
                   static_cast<unsigned long>(coordinates & 0xffffU),
                   static_cast<unsigned long>((coordinates >> 16U) & 0xffffU));
      std::fflush(stderr);
    }
  }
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

void __fastcall position_cursor_from_client_point(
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

void __fastcall apply_active_window_cursor(void* object) noexcept {
  if (get_get_active_window_entry()() !=
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_u32(object, 0)))) {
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

std::uint32_t __fastcall cursor_window_state(
    void* object, void* window) noexcept {
  static unsigned long trace_budget = 0UL;
  static std::uint32_t traced_left = 0U;
  static std::uint32_t traced_right = 0U;
  const auto trace_state = [object, window](const char* reason,
                                             std::uint32_t result,
                                             const NativeWindowRectangle* rect,
                                             std::int32_t x,
                                             std::int32_t y) {
    if (!readable_runtime_trace_enabled() || trace_budget >= 8192UL) return;
    const auto left = read_u32(object, 0x28);
    const auto right = read_u32(object, 0x30);
    if (left == traced_left && right == traced_right) return;
    traced_left = left;
    traced_right = right;
    if (left == 0U && right == 0U && result == 0U) return;
    ++trace_budget;
    std::fprintf(
        stderr,
        "cursor-state reason=%s result=%lu game=%08lx active=%08lx "
        "tracked=%08lx left=%08lx right=%08lx client=%ld,%ld "
        "rect=%ld,%ld,%ld,%ld\n",
        reason, static_cast<unsigned long>(result),
        static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(window)),
        static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(
            get_get_active_window_entry()())),
        static_cast<unsigned long>(read_u32(object, 0x04)),
        static_cast<unsigned long>(left),
        static_cast<unsigned long>(right),
        static_cast<long>(x), static_cast<long>(y),
        static_cast<long>(rect == nullptr ? 0 : rect->left),
        static_cast<long>(rect == nullptr ? 0 : rect->top),
        static_cast<long>(rect == nullptr ? 0 : rect->right),
        static_cast<long>(rect == nullptr ? 0 : rect->bottom));
    std::fflush(stderr);
  };
  mouse_input_dependencies().pump_window_message();
  const auto active_window = get_get_active_window_entry()();
  if (window != active_window ||
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_u32(object, 0x04))) != active_window) {
    trace_state("inactive", 0U, nullptr, 0, 0);
    return 0;
  }

  (void)cursor_position(object, window);
  NativeWindowRectangle rectangle{};
  (void)mouse_input_dependencies().get_client_rectangle(window, &rectangle);
  const auto x = static_cast<std::int32_t>(read_u32(object, 0x18));
  const auto y = static_cast<std::int32_t>(read_u32(object, 0x1c));
  if (!cursor_is_inside_client_window(object, rectangle)) {
    trace_state("outside", 0U, &rectangle, x, y);
    return 0;
  }

  if (field_u32_equals_1(object) != 0) {
    trace_state("left-down", 1U, &rectangle, x, y);
    return 1;
  }
  if (field_u32_equals_2(object) != 0) {
    trace_state("right-down", 2U, &rectangle, x, y);
    return 2;
  }
  if (field_u32_equals_5(object) != 0) {
    trace_state("left-down-alt", 5U, &rectangle, x, y);
    return 5;
  }
  if (field_u32_equals_6(object) != 0) {
    trace_state("right-down-alt", 6U, &rectangle, x, y);
    return 6;
  }
  if (field_u32_equals_3(object) != 0) {
    trace_state("left-up", 3U, &rectangle, x, y);
    return 3;
  }
  if (field_u32_equals_4(object) != 0) {
    trace_state("right-up", 4U, &rectangle, x, y);
    return 4;
  }
  trace_state("released", 0U, &rectangle, x, y);
  return 0;
}

void* __fastcall cursor_position_inside_window(
    void* object, void* window) noexcept {
  auto* saved_position = static_cast<std::uint8_t*>(object) + 0x20;
  mouse_input_dependencies().pump_window_message();
  const auto active_window = get_get_active_window_entry()();
  if (window != active_window ||
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_u32(object, 0x04))) != active_window) {
    return saved_position;
  }

  (void)cursor_position(object, window);
  NativeWindowRectangle rectangle{};
  (void)mouse_input_dependencies().get_client_rectangle(window, &rectangle);
  if (!cursor_is_inside_client_window(object, rectangle)) return saved_position;

  mouse_input_dependencies().pump_window_message();
  const auto primary_state = field_u32_equals_1(object) |
                             field_u32_equals_2(object);
  if (primary_state != 0) {
    return cursor_position(object, window);
  }
  const auto secondary_state = field_u32_equals_5(object) |
                               field_u32_equals_6(object);
  if (secondary_state != 0) {
    return cursor_position(object, window);
  }
  return saved_position;
}

std::uint8_t __fastcall cursor_tile_value(void* object) noexcept {
  const auto game_window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      game_window_handle()));
  const auto* first_position = cursor_position(object, game_window);
  const auto column = (static_cast<std::uint32_t>(first_position->x) -
                       read_u32(object, 0x38)) >> 3U;

  const auto* second_position = cursor_position(object, game_window);
  const auto row = (static_cast<std::uint32_t>(second_position->y) -
                    read_u32(object, 0x3c)) >> 4U;
  if (row < 2U || column >= 0x50U || row > 0x1bU) return 0xffU;

  const auto offset = row * 0x50U + 0x30d40U + column;
  const auto* tile = mouse_input_dependencies().cursor_tile(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
      offset, 0, 4);
  return *tile;
}

void __fastcall fill_cursor_overlay(
    void* object, std::uint8_t value) noexcept {
  (void)object;
  auto* overlay = mouse_input_dependencies().cursor_tile(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
      0x30d40U, 0, 4);
  mouse_input_dependencies().fill_bytes(overlay, 0x960U, value);
}

void __fastcall fill_cursor_overlay_rectangle(
    void* object, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint8_t value) noexcept {
  (void)object;
  const auto offset = y * 0x50U + x + 0x30d40U;
  auto* output = mouse_input_dependencies().cursor_tile(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
      offset, 0, 4);
  for (std::uint32_t row = 0; row < height; ++row) {
    for (std::uint32_t column = 0; column < width; ++column) {
      *output++ = value;
    }
    output += 0x50U - width;
  }
}

void __fastcall save_and_clear_cursor_overlay(void* object) noexcept {
  auto* overlay = mouse_input_dependencies().cursor_tile(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
      0x30d40U, 0, 4);
  auto* backup = mouse_input_dependencies().cursor_overlay_backup();
  mouse_input_dependencies().copy_bytes(overlay, backup, 0x960U);
  fill_cursor_overlay(object, 0);
}

void __fastcall restore_cursor_overlay(void* object) noexcept {
  (void)object;
  auto* overlay = mouse_input_dependencies().cursor_tile(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
      0x30d40U, 0, 4);
  auto* backup = mouse_input_dependencies().cursor_overlay_backup();
  mouse_input_dependencies().copy_bytes(backup, overlay, 0x960U);
}

void __cdecl update_game_window_cursor(
    std::int32_t cursor_index) noexcept {
  mouse_input_dependencies().pump_window_message();
  const auto active_window = get_get_active_window_entry()();
  auto tracker = cursor_tracker_snapshot();
  const auto x = static_cast<std::int32_t>(read_u32(tracker.bytes.data(),
                                                    0x18));
  const auto y = static_cast<std::int32_t>(read_u32(tracker.bytes.data(),
                                                    0x1c));
  NativeWindowRectangle rectangle{};
  (void)mouse_input_dependencies().get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle()), &rectangle);

  if (active_window != reinterpret_cast<void*>(game_window_handle())) {
    return;
  }

  const auto set_cursor = [](std::int32_t index) {
    auto current = cursor_tracker_snapshot();
    configure_update_game_window_cursor(current.bytes.data(),
                     static_cast<std::uint32_t>(game_window_handle()),
                     static_cast<std::uint32_t>(index));
    set_cursor_tracker_state(current);
    apply_active_window_cursor(current.bytes.data());
  };

  if (cursor_inside_game_windows() != 0) {
    set_cursor(0x0c);
    return;
  }

  if (!(rectangle.left < x && x < rectangle.right &&
        rectangle.top < y && y < rectangle.bottom)) {
    return;
  }

  const auto reserved_height =
      configuration_byte_is_three() ? 0x38 : 0x28;
  if (y < reserved_height && x < rectangle.right) {
    set_cursor(0x0c);
  } else if (y >= reserved_height && x < rectangle.right &&
             y < rectangle.bottom) {
    set_cursor(cursor_index);
  }
}

void __cdecl drain_renderer_messages_before_delay() noexcept {
  mouse_input_dependencies().process_renderer_input(2);
  mouse_input_dependencies().pump_window_message();
}

void __cdecl drain_renderer_messages_after_delay() noexcept {
  mouse_input_dependencies().process_renderer_input(1);
  mouse_input_dependencies().pump_window_message();
}

void __cdecl start_global_timing_delay(
    std::int32_t amount) noexcept {
  const auto scaled = static_cast<std::uint32_t>(amount) << 1U;
  set_timing_deadline_start_global_timing_delay(get_timing_tick_entry()() + scaled);
}

std::uint32_t __cdecl cursor_interaction_code() noexcept {
  mouse_input_dependencies().pump_window_message();
  auto tracker = cursor_tracker_snapshot();
  const auto state = mouse_input_dependencies().cursor_window_state(
      tracker.bytes.data(),
      reinterpret_cast<void*>(game_window_handle()));
  set_cursor_tracker_state(tracker);
  if (state == 1U || state == 5U) return 1U;
  if (state == 2U || state == 6U) return 2U;
  return 0U;
}

void __cdecl wait_for_cursor_interaction_end() noexcept {
  while (cursor_interaction_code() != 0U) {
    mouse_input_dependencies().pump_window_message();
  }
}

namespace {

void set_global_cursor(std::int32_t index) noexcept {
  auto tracker = cursor_tracker_snapshot();
  configure_update_game_window_cursor(tracker.bytes.data(),
                   static_cast<std::uint32_t>(game_window_handle()),
                   static_cast<std::uint32_t>(index));
  set_cursor_tracker_state(tracker);
  apply_active_window_cursor(tracker.bytes.data());
}

std::int32_t reserved_cursor_height() noexcept {
  return configuration_byte_is_three() ? 0x38 : 0x28;
}

bool read_client_cursor(NativeWindowPoint& point,
                        NativeWindowRectangle& rectangle) noexcept {
  const auto tracker = cursor_tracker_snapshot();
  point.x = static_cast<std::int32_t>(read_u32(
      tracker.bytes.data(), 0x18));
  point.y = static_cast<std::int32_t>(read_u32(
      tracker.bytes.data(), 0x1c));
  (void)mouse_input_dependencies().get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle()), &rectangle);
  return rectangle.left < point.x && point.x < rectangle.right &&
         rectangle.top < point.y && point.y < rectangle.bottom;
}

}  // namespace

void __cdecl run_cursor_hold_iterations(
    std::int32_t iterations) noexcept {
  drain_renderer_messages_before_delay();
  drain_renderer_messages_after_delay();
  while (iterations != 0) {
    start_global_timing_delay(1);
    if (cursor_interaction_code() != 0U) return;

    mouse_input_dependencies().pump_window_message();
    NativeWindowPoint point{};
    NativeWindowRectangle rectangle{};
    if (read_client_cursor(point, rectangle)) {
      if (point.y <= reserved_cursor_height() &&
          point.x < rectangle.right) {
        set_global_cursor(0x0c);
      } else {
        set_global_cursor(0);
      }
    }
    mouse_input_dependencies().wait_for_timing();
    --iterations;
  }
}

void __cdecl begin_hover_toggle_wait() noexcept {
  static unsigned long trace_budget = 0UL;
  const auto trace_hover_state = [](const char* phase,
                                    unsigned long iteration) {
    if (!readable_runtime_trace_enabled() || trace_budget >= 4096UL) return;
    ++trace_budget;
    const auto tracker = cursor_tracker_snapshot();
    std::fprintf(
        stderr,
        "hover-wait phase=%s iteration=%lu game=%08lx active=%08lx "
        "tracked=%08lx left=%08lx right=%08lx\n",
        phase, iteration,
        static_cast<unsigned long>(game_window_handle()),
        static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(
            get_get_active_window_entry()())),
        static_cast<unsigned long>(
            *reinterpret_cast<const std::uint32_t*>(tracker.bytes.data() + 4)),
        static_cast<unsigned long>(
            *reinterpret_cast<const std::uint32_t*>(
                tracker.bytes.data() + 0x28)),
        static_cast<unsigned long>(
            *reinterpret_cast<const std::uint32_t*>(
                tracker.bytes.data() + 0x30)));
    std::fflush(stderr);
  };
  trace_hover_state("begin", 0);
  std::uint8_t cursor_index = 10;
  (void)get_send_message_entry()(
      reinterpret_cast<void*>(game_window_handle()), 0x202U, 0U, 0);
  update_game_window_cursor(cursor_index);
  wait_for_cursor_interaction_end();
  start_global_timing_delay(3);

  unsigned long iteration = 0;
  while (cursor_interaction_code() == 0U) {
    if (iteration++ == 0UL) {
      trace_hover_state("loop", iteration);
    }
    mouse_input_dependencies().pump_window_message();
    NativeWindowPoint point{};
    NativeWindowRectangle rectangle{};
    if (!read_client_cursor(point, rectangle)) continue;

    if (point.y <= reserved_cursor_height() &&
        point.x < rectangle.right) {
      set_global_cursor(0x0c);
      continue;
    }

    auto deadline = timing_deadline();
    if (wait_timing_ready(&deadline, nullptr)) {
      cursor_index = static_cast<std::uint8_t>(cursor_index ^ 1U);
      update_game_window_cursor(cursor_index);
      start_global_timing_delay(3);
    }
  }

  wait_for_cursor_interaction_end();
  trace_hover_state("complete", iteration);
  update_game_window_cursor(0);
}

void __cdecl wait_for_delay_or_cursor_state() noexcept {
  for (;;) {
    if (mouse_input_dependencies().wait_for_timing_ready()) return;
    auto tracker = cursor_tracker_snapshot();
    const auto state = mouse_input_dependencies().cursor_window_state(
        tracker.bytes.data(),
        reinterpret_cast<void*>(game_window_handle()));
    set_cursor_tracker_state(tracker);
    if (state != 0U) return;
    mouse_input_dependencies().pump_window_message();
  }
}

void __cdecl wait_for_optional_delay(
    std::int32_t amount) noexcept {
  if (amount == 0) return;
  start_global_timing_delay(amount);
  mouse_input_dependencies().wait_for_timing();
}

void __cdecl run_cursor_hold_scaled_by_thirty(
    std::int32_t amount) noexcept {
  const auto scaled = static_cast<std::uint32_t>(amount) * 0x1eU;
  mouse_input_dependencies().run_cursor_hold(
      static_cast<std::int32_t>(scaled));
}

std::int32_t __cdecl poll_cursor_with_one_tick_retries(
    std::int32_t retries) noexcept {
  while (retries != 0) {
    const auto state = static_cast<std::int32_t>(
        cursor_interaction_code());
    if (state != 0) return state;
    wait_for_optional_delay(1);
    --retries;
  }
  return 0;
}

std::int32_t __cdecl wait_for_cursor_press() noexcept {
  wait_for_cursor_interaction_end();
  std::uint32_t state = 0;
  for (;;) {
    state = cursor_interaction_code();
    if (state != 0U) break;
    mouse_input_dependencies().pump_window_message();
  }
  wait_for_cursor_interaction_end();
  return static_cast<std::int32_t>(state);
}

}  // namespace caocao::native
