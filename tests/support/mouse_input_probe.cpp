#include <caocao/native/cursor_lifecycle.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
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
  write_u32(values, 8, 0x100);
  write_u32(values, 12, 0x100);
  return 1;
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
      &probe_cursor_tile,
      &probe_fill_bytes,
      &probe_cursor_overlay_backup,
      &probe_copy_bytes,
  };
  set_get_cursor_position_entry(&probe_get_cursor_position_for_current);
  set_screen_to_client_entry(&probe_screen_to_client);
  set_client_to_screen_entry(&probe_client_to_screen);
  set_get_active_window_entry(&probe_active_window);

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
