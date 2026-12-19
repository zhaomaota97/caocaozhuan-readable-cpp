#include <caocao/native/cursor_lifecycle.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t variant;
};

std::string events;
std::array<void*, 24> cursor_table{};
std::array<std::uint8_t, 0x960> cursor_tile_bytes{};
std::array<std::uint8_t, 0x960> cursor_overlay_backup_bytes{};
std::uint32_t cursor_window_state_calls = 0;
std::uint32_t timing_tick_calls = 0;
std::uint32_t timing_ready_calls = 0;

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::uint32_t read_u32(const std::uint8_t* object,
                       std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

void write_u32(std::uint8_t* object, std::size_t offset,
               std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

void append_event(const std::string& event) {
  if (!events.empty()) events.push_back('/');
  events += event;
}

std::int32_t __stdcall probe_show_cursor(std::int32_t show) noexcept {
  append_event("show:" + hex32(static_cast<std::uint32_t>(show)));
  return show + 7;
}

Vector current_vector{};

std::int32_t __stdcall probe_get_cursor_position_for_current(
    void* point) noexcept {
  const auto x = current_vector.variant == 9
      ? 0x2000U : 0x1200U + current_vector.variant * 7U;
  const auto y = 0x2300U + current_vector.variant * 11U;
  auto* values = static_cast<std::uint8_t*>(point);
  write_u32(values, 0, x);
  write_u32(values, 4, y);
  append_event("cursor:" + hex32(x) + ":" + hex32(y));
  return 1;
}

std::int32_t __stdcall probe_client_to_screen(
    void* window, void* point) noexcept {
  auto* values = static_cast<std::uint8_t*>(point);
  const auto x = static_cast<std::int32_t>(read_u32(values, 0));
  const auto y = static_cast<std::int32_t>(read_u32(values, 4));
  append_event("client:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" +
      hex32(static_cast<std::uint32_t>(x)) + ":" +
      hex32(static_cast<std::uint32_t>(y)));
  write_u32(values, 0, static_cast<std::uint32_t>(
      x + 0x20 + static_cast<std::int32_t>(current_vector.variant)));
  write_u32(values, 4, static_cast<std::uint32_t>(
      y - 0x10 - static_cast<std::int32_t>(current_vector.variant)));
  return 1;
}

std::int32_t __stdcall probe_set_cursor_position(
    std::int32_t x, std::int32_t y) noexcept {
  append_event("setpos:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
               hex32(static_cast<std::uint32_t>(y)));
  return 1;
}

std::int32_t __stdcall probe_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  append_event("rect:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  auto* values = static_cast<std::uint8_t*>(rectangle);
  write_u32(values, 0, 0);
  write_u32(values, 4, 0);
  const auto extent = current_vector.function == 0x0042B81BU
      ? 0x4000U : 0x100U;
  write_u32(values, 8, extent);
  write_u32(values, 12, extent);
  return 1;
}

std::int32_t __stdcall probe_get_window_rectangle(
    void* window, void* rectangle) noexcept {
  const auto handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  auto* values = static_cast<std::uint8_t*>(rectangle);
  write_u32(values, 0, 0);
  write_u32(values, 4, 0);
  write_u32(values, 8, 0x4000);
  write_u32(values, 12, 0x4000);
  append_event("windowrect:" + hex32(handle));
  return 1;
}

std::int32_t __stdcall probe_is_window_visible(void* window) noexcept {
  const auto handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  const auto visible = current_vector.function == 0x0042B81BU &&
                       current_vector.variant == 9 &&
                       handle == 0x61000000U;
  append_event("visible:" + hex32(handle) + ":" +
               hex32(visible ? 1U : 0U));
  return visible ? 1 : 0;
}

std::intptr_t __stdcall probe_send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  append_event("send:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" + hex32(message) +
      ":" + hex32(static_cast<std::uint32_t>(w_param)) + ":" +
      hex32(static_cast<std::uint32_t>(l_param)));
  return 0;
}

std::int32_t __stdcall probe_screen_to_client(
    void* window, void* point) noexcept {
  auto* values = static_cast<std::uint8_t*>(point);
  const auto x = static_cast<std::int32_t>(read_u32(values, 0));
  const auto y = static_cast<std::int32_t>(read_u32(values, 4));
  append_event("screen:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" + hex32(
      static_cast<std::uint32_t>(x)) + ":" +
      hex32(static_cast<std::uint32_t>(y)));
  write_u32(values, 0, static_cast<std::uint32_t>(
      x + 0x20 + static_cast<std::int32_t>(current_vector.variant)));
  write_u32(values, 4, static_cast<std::uint32_t>(
      y - 0x10 - static_cast<std::int32_t>(current_vector.variant)));
  return 1;
}

void __cdecl probe_pump_window_message() noexcept {
  append_event("pump");
}

void __cdecl probe_process_renderer_input(std::int32_t operation) noexcept {
  append_event("process:" + hex32(static_cast<std::uint32_t>(operation)));
}

std::uint32_t __cdecl probe_timing_tick() noexcept {
  std::uint32_t value = 0x1000U + current_vector.variant * 7U;
  if (current_vector.function == 0x0042C733U) {
    static constexpr std::uint32_t ticks[] = {
        0x100U, 0x100U, 0x106U, 0x200U, 0x206U, 0x300U};
    value = ticks[timing_tick_calls < 5U ? timing_tick_calls : 5U];
  }
  ++timing_tick_calls;
  append_event("tick:" + hex32(value));
  return value;
}

void __cdecl probe_wait_for_timing() noexcept {
  append_event("wait");
}

bool __cdecl probe_wait_for_timing_ready() noexcept {
  bool ready = false;
  if (current_vector.function == 0x0042C4FAU) {
    ready = current_vector.variant == 0 ||
            (current_vector.variant == 2 && timing_ready_calls != 0);
  }
  ++timing_ready_calls;
  append_event(std::string("ready:") + (ready ? "1" : "0"));
  return ready;
}

void __cdecl probe_run_cursor_hold(std::int32_t iterations) noexcept {
  append_event("hold:" + hex32(static_cast<std::uint32_t>(iterations)));
}

std::uint32_t __fastcall probe_cursor_window_state(
    void* object, void* window) noexcept {
  (void)object;
  (void)window;
  static constexpr std::uint32_t zero[] = {0, 0, 0, 0};
  static constexpr std::uint32_t one[] = {1, 0, 0, 0};
  static constexpr std::uint32_t two[] = {2, 0, 0, 0};
  static constexpr std::uint32_t five[] = {5, 0, 0, 0};
  static constexpr std::uint32_t six[] = {6, 0, 0, 0};
  static constexpr std::uint32_t mixed[] = {3, 1, 0, 0};
  static constexpr std::uint32_t complete[] = {4, 2, 6, 0};
  const std::uint32_t* sequence = zero;
  if (current_vector.variant == 1) sequence = one;
  if (current_vector.variant == 2) sequence = two;
  if (current_vector.variant == 3) sequence = five;
  if (current_vector.variant == 4) sequence = six;
  if (current_vector.variant == 5) sequence = mixed;
  if (current_vector.variant == 6) sequence = complete;
  if (current_vector.function == 0x0042C646U) {
    static constexpr std::uint32_t immediate[] = {1, 0, 0, 0};
    static constexpr std::uint32_t body_once[] = {0, 1, 0, 0};
    static constexpr std::uint32_t body_twice[] = {0, 0, 1, 0};
    if (current_vector.variant == 1) sequence = immediate;
    if (current_vector.variant >= 2 && current_vector.variant <= 4) {
      sequence = body_once;
    }
    if (current_vector.variant == 5) sequence = body_twice;
    if (current_vector.variant == 6) sequence = body_once;
  }
  if (current_vector.function == 0x0042C733U) {
    static constexpr std::uint32_t hover[] = {0, 0, 1, 0};
    sequence = hover;
  }
  if (current_vector.function == 0x0042C4FAU) {
    static constexpr std::uint32_t state_one[] = {1, 0, 0, 0};
    static constexpr std::uint32_t state_zero[] = {0, 0, 0, 0};
    sequence = current_vector.variant == 1 ? state_one : state_zero;
  }
  if (current_vector.function == 0x0042C5C6U) {
    static constexpr std::uint32_t active[] = {1, 0, 0, 0};
    static constexpr std::uint32_t inactive[] = {0, 0, 0, 0};
    sequence = current_vector.variant == 1 || current_vector.variant == 3
        ? active : inactive;
  }
  if (current_vector.function == 0x0042C615U) {
    static constexpr std::uint32_t press_left[] = {0, 1, 0, 0};
    static constexpr std::uint32_t press_right[] = {0, 0, 2, 0};
    sequence = current_vector.variant == 1 ? press_right : press_left;
  }
  const auto index = cursor_window_state_calls < 3U
      ? cursor_window_state_calls : 3U;
  ++cursor_window_state_calls;
  append_event("state:" + hex32(sequence[index]));
  return sequence[index];
}

std::uint8_t* __cdecl probe_cursor_tile(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  append_event("tile:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(container))) + ":" +
      hex32(offset) + ":" + hex32(first_index) + ":" + hex32(count));
  for (std::size_t index = 0; index < cursor_tile_bytes.size(); ++index) {
    cursor_tile_bytes[index] = static_cast<std::uint8_t>(
        index * 13U + 5U + current_vector.variant * 17U);
  }
  cursor_tile_bytes[0] = static_cast<std::uint8_t>(
      (offset ^ 0xa5U) + current_vector.variant);
  return cursor_tile_bytes.data();
}

void __cdecl probe_fill_bytes(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept {
  for (std::uint32_t index = 0; index < count; ++index) {
    output[index] = static_cast<std::uint8_t>(value);
  }
  append_event("fill:" + hex32(count) + ":" + hex32(value) + ":" +
               hex32(fnv1a(output, count)));
}

std::uint8_t* __cdecl probe_cursor_overlay_backup() noexcept {
  return cursor_overlay_backup_bytes.data();
}

void __cdecl probe_copy_bytes(
    const void* source, void* destination, std::uint32_t count) noexcept {
  auto* source_bytes = static_cast<const std::uint8_t*>(source);
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  const auto source_name = source_bytes == cursor_tile_bytes.data()
      ? "overlay" : source_bytes == cursor_overlay_backup_bytes.data()
      ? "backup" : "other";
  const auto destination_name = destination_bytes == cursor_tile_bytes.data()
      ? "overlay" : destination_bytes == cursor_overlay_backup_bytes.data()
      ? "backup" : "other";
  std::memmove(destination, source, count);
  append_event("copy:" + std::string(source_name) + ":" +
               destination_name + ":" + hex32(count) + ":" +
               hex32(fnv1a(destination_bytes, count)));
}

void* __stdcall probe_set_cursor(void* cursor) noexcept {
  append_event("setcursor:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(cursor))));
  return cursor;
}

void* __stdcall probe_active_window() noexcept {
  const auto handle = 0x60001000U + current_vector.variant * 4U;
  append_event("active:" + hex32(handle));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(handle));
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 3> fields;
  std::size_t start = 0;
  for (std::size_t index = 0; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]), parse_hex(fields[2])};
}

std::string run_vector(const Vector& vector) {
  current_vector = vector;
  events.clear();
  cursor_window_state_calls = 0;
  timing_tick_calls = 0;
  timing_ready_calls = 0;
  for (std::size_t index = 0; index < cursor_table.size(); ++index) {
    cursor_table[index] = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        0x70000000U + index * 0x100U + vector.variant));
  }
  cursor_lifecycle_dependencies().cursor_table = cursor_table.data();
  mouse_input_dependencies() = {
      &probe_show_cursor,
      &probe_set_cursor_position,
      &probe_set_cursor,
      &probe_get_client_rectangle,
      &probe_pump_window_message,
      &probe_process_renderer_input,
      &probe_cursor_window_state,
      &probe_wait_for_timing,
      &probe_wait_for_timing_ready,
      &probe_run_cursor_hold,
      &probe_cursor_tile,
      &probe_fill_bytes,
      &probe_cursor_overlay_backup,
      &probe_copy_bytes,
  };
  set_get_cursor_position_entry(&probe_get_cursor_position_for_current);
  set_screen_to_client_entry(&probe_screen_to_client);
  set_client_to_screen_entry(&probe_client_to_screen);
  set_get_active_window_entry(&probe_active_window);
  set_timing_tick_entry(&probe_timing_tick);
  set_get_window_rectangle_entry(&probe_get_window_rectangle);
  set_is_window_visible_entry(&probe_is_window_visible);
  set_send_message_entry(&probe_send_message);
  set_popup_window_handle_4b5fd8(0x61000000U);
  set_secondary_window_handle_4b7508(0x62000000U);

  std::array<std::uint8_t, 0x40> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(
        index * 19U + 5U + vector.variant * 31U);
  }
  for (std::size_t index = 0; index < cursor_overlay_backup_bytes.size();
       ++index) {
    cursor_overlay_backup_bytes[index] = static_cast<std::uint8_t>(
        index * 23U + 0x31U + vector.variant * 29U);
  }

  if (vector.function == 0x00426066U || vector.function == 0x0042608CU) {
    write_u32(object.data(), 0x08,
              vector.variant == 0 ? 0U : 0x12345678U);
  } else if (vector.function == 0x004260B2U) {
    write_u32(object.data(), 0x28, 0x11110000U + vector.variant);
    write_u32(object.data(), 0x2c, 0x22220000U + vector.variant);
    write_u32(object.data(), 0x30, 0x33330000U + vector.variant);
    write_u32(object.data(), 0x34, 0x44440000U + vector.variant);
  } else if (vector.function == 0x004262E3U) {
    const auto active = 0x60001000U + vector.variant * 4U;
    write_u32(object.data(), 0x00,
              vector.variant == 2 ? active + 4U : active);
    write_u32(object.data(), 0x0c, vector.variant == 1 ? 17U : 0U);
  } else if (vector.function == 0x004263C5U ||
             vector.function == 0x004264C1U) {
    const auto active = 0x60001000U + vector.variant * 4U;
    write_u32(object.data(), 0x04,
              vector.variant == 8 ? active + 4U : active);
    switch (vector.variant) {
      case 0: write_u32(object.data(), 0x28, 1); break;
      case 1: write_u32(object.data(), 0x30, 2); break;
      case 2: write_u32(object.data(), 0x28, 5); break;
      case 3: write_u32(object.data(), 0x30, 6); break;
      case 4: write_u32(object.data(), 0x28, 3); break;
      case 5: write_u32(object.data(), 0x30, 4); break;
      case 6: break;
      default: write_u32(object.data(), 0x28, 1); break;
    }
  } else if (vector.function == 0x0042666AU) {
    const auto base_x = 0x1220U + vector.variant * 8U;
    const auto base_y = 0x22f0U + vector.variant * 10U;
    std::uint32_t row = 2;
    std::uint32_t column = 0;
    if (vector.variant == 1) column = 79, row = 27;
    if (vector.variant == 2) column = 10, row = 1;
    if (vector.variant == 3) column = 10, row = 28;
    if (vector.variant == 4) column = 80, row = 2;
    if (vector.variant == 6) column = 0xffffffffU, row = 0;
    write_u32(object.data(), 0x38, base_x - column * 8U);
    write_u32(object.data(), 0x3c, base_y - row * 16U);
    set_game_window_handle_4b6a68(0x60001000U);
  } else if (vector.function == 0x0042B81BU) {
    const auto active = 0x60001000U + vector.variant * 4U;
    set_game_window_handle_4b6a68(
        vector.variant == 8 ? 0x60002000U : active);
    write_global_byte_4ac63c_40b900(
        vector.variant == 3 || vector.variant == 4 ? 3 : 0);

    auto tracker = cursor_tracker_snapshot();
    for (std::size_t index = 0; index < tracker.bytes_497fb0.size();
         ++index) {
      tracker.bytes_497fb0[index] = static_cast<std::uint8_t>(
          index * 7U + 0x21U + vector.variant * 13U);
    }
    std::uint32_t x = 0x100U;
    std::uint32_t y = 0x100U;
    if (vector.variant == 1 || vector.variant == 14) y = 0x27U;
    if (vector.variant == 2) y = 0x28U;
    if (vector.variant == 3) y = 0x37U;
    if (vector.variant == 4) y = 0x38U;
    if (vector.variant == 5 || vector.variant == 15) x = 0x4000U;
    if (vector.variant == 6 || vector.variant == 11) x = 0;
    if (vector.variant == 7) y = 0x4000U;
    if (vector.variant == 12 || vector.variant == 15) y = 0x3fffU;
    if (vector.variant == 13) x = 0x3fffU, y = 0x3fffU;
    if (vector.variant == 11) y = 0x27U;
    write_u32(tracker.bytes_497fb0.data(), 0x18, x);
    write_u32(tracker.bytes_497fb0.data(), 0x1c, y);
    set_cursor_tracker_state(tracker);
  } else if (vector.function == 0x0042C4CBU ||
             vector.function == 0x0042C56BU ||
             vector.function == 0x0042C600U ||
             vector.function == 0x0042C646U ||
             vector.function == 0x0042C733U ||
             vector.function == 0x0042C4FAU ||
             vector.function == 0x0042C522U ||
             vector.function == 0x0042C540U ||
             vector.function == 0x0042C5C6U ||
             vector.function == 0x0042C615U) {
    set_timing_deadline_4b1b18(0xabcdef01U);
    const auto active = 0x60001000U + vector.variant * 4U;
    set_game_window_handle_4b6a68(active);
    set_popup_window_handle_4b5fd8(0x61000000U);
    set_secondary_window_handle_4b7508(0x62000000U);
    write_global_byte_4ac63c_40b900(
        vector.function == 0x0042C646U && vector.variant == 4 ? 3 : 0);
    auto tracker = cursor_tracker_snapshot();
    std::uint32_t x = 0x40U;
    std::uint32_t y = 0x20U;
    if (vector.function == 0x0042C646U && vector.variant == 2) y = 0x40U;
    if (vector.function == 0x0042C646U && vector.variant == 4) y = 0x30U;
    if (vector.function == 0x0042C646U && vector.variant == 6) x = 0x100U;
    if (vector.function == 0x0042C733U && vector.variant == 1) y = 0x40U;
    if (vector.function == 0x0042C733U && vector.variant == 2) x = 0x100U;
    write_u32(tracker.bytes_497fb0.data(), 0x18, x);
    write_u32(tracker.bytes_497fb0.data(), 0x1c, y);
    set_cursor_tracker_state(tracker);
  }

  std::uint32_t result = 0;
  if (vector.function == 0x00426066U) {
    show_tracker_cursor_426066(object.data());
  } else if (vector.function == 0x0042608CU) {
    hide_tracker_cursor_42608c(object.data());
  } else if (vector.function == 0x004260B2U) {
    update_mouse_button_state_4260b2(
        object.data(), 0x11223344U + vector.variant * 3U,
        0x200 + static_cast<std::int32_t>(vector.variant),
        0x55667788U + vector.variant * 5U);
  } else if (vector.function == 0x00426241U) {
    const NativeWindowPoint point{
        static_cast<std::int32_t>(0x0456U + vector.variant * 13U),
        static_cast<std::int32_t>(0x0789U + vector.variant * 17U)};
    position_cursor_from_client_point_426241(
        object.data(), reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            0x50002000U + vector.variant * 4U)), &point);
  } else if (vector.function == 0x004262E3U) {
    apply_active_window_cursor_4262e3(object.data());
  } else if (vector.function == 0x004263C5U ||
             vector.function == 0x004264C1U) {
    const auto active = 0x60001000U + vector.variant * 4U;
    auto* window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        vector.variant == 7 ? active + 4U : active));
    if (vector.function == 0x004263C5U) {
      result = cursor_window_state_4263c5(object.data(), window);
    } else {
      void* position = cursor_position_inside_window_4264c1(
          object.data(), window);
      result = static_cast<std::uint32_t>(
          static_cast<std::uint8_t*>(position) - object.data());
    }
  } else if (vector.function == 0x0042666AU) {
    result = cursor_tile_value_42666a(object.data());
  } else if (vector.function == 0x004265AEU) {
    fill_cursor_overlay_4265ae(
        object.data(), vector.variant == 0 ? 0 : 0xa5);
  } else if (vector.function == 0x004265E0U) {
    std::uint32_t x = 0;
    std::uint32_t y = 0;
    std::uint32_t width = 1;
    std::uint32_t height = 1;
    if (vector.variant == 1) x = 10, y = 3, width = 17, height = 5;
    if (vector.variant == 2) width = 0;
    if (vector.variant == 3) height = 0;
    fill_cursor_overlay_rectangle_4265e0(
        object.data(), x, y, width, height,
        static_cast<std::uint8_t>(0x80U + vector.variant * 9U));
  } else if (vector.function == 0x004266EDU) {
    save_and_clear_cursor_overlay_4266ed(object.data());
  } else if (vector.function == 0x00426728U) {
    restore_cursor_overlay_426728(object.data());
  } else if (vector.function == 0x0042B81BU) {
    if (vector.variant == 0) update_game_window_cursor_42b81b(0);
    if (vector.variant == 2) update_game_window_cursor_42b81b(2);
    if (vector.variant == 4) update_game_window_cursor_42b81b(4);
    if (vector.variant == 10) update_game_window_cursor_42b81b(24);
    if (vector.variant == 12) update_game_window_cursor_42b81b(12);
    if (vector.variant == 13) update_game_window_cursor_42b81b(13);
    if (vector.variant == 14) update_game_window_cursor_42b81b(-1);
    if (vector.variant == 1 || vector.variant == 3 ||
        vector.variant == 5 || vector.variant == 6 ||
        vector.variant == 7 || vector.variant == 8 ||
        vector.variant == 9 || vector.variant == 11 ||
        vector.variant == 15) {
      update_game_window_cursor_42b81b(3);
    }
  } else if (vector.function == 0x0042C557U) {
    drain_renderer_messages_before_delay_42c557();
  } else if (vector.function == 0x0042C89CU) {
    drain_renderer_messages_after_delay_42c89c();
  } else if (vector.function == 0x0042C4CBU) {
    static constexpr std::int32_t amounts[] = {
        0, 1, 17, -1, static_cast<std::int32_t>(0x40000001U)};
    start_global_timing_delay_42c4cb(amounts[vector.variant]);
  } else if (vector.function == 0x0042C56BU) {
    result = cursor_interaction_code_42c56b();
  } else if (vector.function == 0x0042C600U) {
    wait_for_cursor_interaction_end_42c600();
  } else if (vector.function == 0x0042C646U) {
    static constexpr std::int32_t iterations[] = {0, 1, 1, 1, 1, 2, 1};
    run_cursor_hold_iterations_42c646(iterations[vector.variant]);
  } else if (vector.function == 0x0042C733U) {
    begin_hover_toggle_wait_42c733();
  } else if (vector.function == 0x0042C4FAU) {
    wait_for_delay_or_cursor_state_42c4fa();
  } else if (vector.function == 0x0042C522U) {
    static constexpr std::int32_t amounts[] = {0, 1, -1, 17};
    wait_for_optional_delay_42c522(amounts[vector.variant]);
  } else if (vector.function == 0x0042C540U) {
    static constexpr std::int32_t amounts[] = {0, 1, 2, -1};
    run_cursor_hold_scaled_by_thirty_42c540(amounts[vector.variant]);
  } else if (vector.function == 0x0042C5C6U) {
    static constexpr std::int32_t retries[] = {0, 1, 1, 2};
    result = static_cast<std::uint32_t>(
        poll_cursor_with_one_tick_retries_42c5c6(retries[vector.variant]));
  } else if (vector.function == 0x0042C615U) {
    result = static_cast<std::uint32_t>(wait_for_cursor_press_42c615());
  }

  if (vector.function == 0x004265AEU ||
      vector.function == 0x004265E0U) {
    append_event("buffer:" + hex32(fnv1a(
        cursor_tile_bytes.data(), cursor_tile_bytes.size())));
  } else if (vector.function == 0x004266EDU ||
             vector.function == 0x00426728U) {
    append_event("overlay:" + hex32(fnv1a(
        cursor_tile_bytes.data(), cursor_tile_bytes.size())) +
        ":backup:" + hex32(fnv1a(
            cursor_overlay_backup_bytes.data(),
            cursor_overlay_backup_bytes.size())));
  } else if (vector.function == 0x0042B81BU) {
    const auto tracker = cursor_tracker_snapshot();
    append_event("tracker:" + hex32(fnv1a(
        tracker.bytes_497fb0.data(), tracker.bytes_497fb0.size())));
  } else if (vector.function == 0x0042C4CBU) {
    append_event("deadline:" + hex32(timing_deadline_4b1b18()));
  } else if (vector.function == 0x0042C646U ||
             vector.function == 0x0042C733U ||
             vector.function == 0x0042C522U ||
             vector.function == 0x0042C5C6U) {
    const auto tracker = cursor_tracker_snapshot();
    append_event("tracker:" + hex32(fnv1a(
        tracker.bytes_497fb0.data(), tracker.bytes_497fb0.size())) +
        ":deadline:" + hex32(timing_deadline_4b1b18()));
  }

  return std::string("case=") + vector.name +
         " result=" + hex32(result) +
         " hash=" + hex32(fnv1a(object.data(), object.size())) +
         " events=" + events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) std::cout << run_vector(parse_vector(line)) << '\n';
  }
  return 0;
}
