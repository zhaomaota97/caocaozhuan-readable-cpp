#include <caocao/native/session_dialog_ui.hpp>
#include <caocao/native/session_status_panel.hpp>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string case_name;
  std::string operation;
  std::uint32_t argument{};
  std::uint32_t window{};
  std::uint32_t field_108{};
  std::uint32_t field_10c{};
  std::int32_t point_x{};
  std::int32_t point_y{};
  std::array<std::int32_t, 4> rectangle0{};
  std::array<std::int32_t, 4> rectangle1{};
};

std::array<std::uint8_t, 0x20> rectangles{};
std::array<caocao::native::SessionStatusRectangle, 2> status_rectangles{};
std::string events;
constexpr std::uintptr_t kDialogItem = 0x11110000U;
const std::string kInitializeGraphics = std::string(
    {'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', '-',
     'g', 'r', 'a', 'p', 'h', 'i', 'c', 's'});
void* captured_window = nullptr;
const std::uint8_t* captured_local_bitmap = nullptr;
std::uint32_t status_allocation_index = 0;
std::array<std::uint32_t, 2> status_allocations{};

std::uint32_t parse_u32(const std::string& text) {
  std::size_t used = 0;
  const auto value = std::stoull(text, &used, 0);
  if (used != text.size()) throw std::runtime_error("invalid uint32");
  return static_cast<std::uint32_t>(value);
}

std::int32_t parse_i32(const std::string& text) {
  std::size_t used = 0;
  const auto value = std::stoll(text, &used, 0);
  if (used != text.size()) throw std::runtime_error("invalid int32");
  return static_cast<std::int32_t>(value);
}

std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vectors");
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error("empty vectors");
  std::vector<Vector> rows;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 16) throw std::runtime_error("invalid vector row");
    rows.push_back({
        fields[0], fields[1], parse_u32(fields[2]), parse_u32(fields[3]),
        parse_u32(fields[4]), parse_u32(fields[5]), parse_i32(fields[6]),
        parse_i32(fields[7]), {parse_i32(fields[8]), parse_i32(fields[9]),
                               parse_i32(fields[10]), parse_i32(fields[11])},
        {parse_i32(fields[12]), parse_i32(fields[13]), parse_i32(fields[14]),
         parse_i32(fields[15])}});
  }
  return rows;
}

void append_event(const std::string& event) {
  if (!events.empty()) events.push_back(',');
  events += event;
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

void* __stdcall get_dialog_item(void* window, std::int32_t item) noexcept {
  append_event("g" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window))) +
               ":" + std::to_string(item));
  return reinterpret_cast<void*>(kDialogItem);
}

int __stdcall enable_window(void* window, int enable) noexcept {
  append_event("e" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window))) +
               ":" + std::to_string(enable));
  return 1;
}

std::uintptr_t __stdcall send_message(void* window, std::uint32_t message,
                                      std::uintptr_t wparam,
                                      std::uintptr_t lparam) noexcept {
  append_event("s" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window))) +
               ":" + hex32(message) + ":" + hex32(
                   static_cast<std::uint32_t>(wparam)) + ":" + hex32(
                   static_cast<std::uint32_t>(lparam)));
  return 0;
}

int __stdcall point_in_rectangle(const void* rectangle, std::int32_t x,
                                 std::int32_t y) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(rectangle) -
                      reinterpret_cast<std::uintptr_t>(rectangles.data());
  append_event("p" + hex32(static_cast<std::uint32_t>(offset)) + ":" +
               std::to_string(x) + ":" + std::to_string(y));
  if (offset >= rectangles.size()) return 0;
  std::int32_t left = 0;
  std::int32_t top = 0;
  std::int32_t right = 0;
  std::int32_t bottom = 0;
  std::memcpy(&left, rectangles.data() + offset, sizeof(left));
  std::memcpy(&top, rectangles.data() + offset + 4, sizeof(top));
  std::memcpy(&right, rectangles.data() + offset + 8, sizeof(right));
  std::memcpy(&bottom, rectangles.data() + offset + 12, sizeof(bottom));
  return x >= left && x < right && y >= top && y < bottom;
}

int __cdecl format_status_text(char* buffer, const char* format,
                               std::uint32_t first,
                               std::uint32_t second) noexcept {
  append_event("w" + hex32(first) + ":" + hex32(second));
  return std::snprintf(buffer, 0x18, format, static_cast<int>(first),
                       static_cast<int>(second));
}

std::string bytes_hex(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto* cursor = reinterpret_cast<const unsigned char*>(text);
       *cursor != 0; ++cursor) {
    stream << std::setw(2) << static_cast<unsigned>(*cursor);
  }
  return stream.str();
}

std::uintptr_t __stdcall send_dialog_item_message(
    void* window, std::int32_t item, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  append_event("m" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window))) +
               ":" + hex32(static_cast<std::uint32_t>(item)) + ":" +
               hex32(message) + ":" +
               hex32(static_cast<std::uint32_t>(wparam)) + ":" +
               bytes_hex(reinterpret_cast<const char*>(lparam)));
  return 0;
}

void* __stdcall set_capture(void* window) noexcept {
  append_event("c" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window))));
  return window;
}

void* __stdcall get_capture() noexcept {
  append_event("q");
  return captured_window;
}

void __cdecl notify_hover_owner(void* owner,
                                std::uint32_t argument) noexcept {
  append_event("n" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(owner))) +
               ":" + hex32(argument));
}

void refresh_hover(void*) noexcept {
  append_event("r");
}

void __cdecl activate_unit(std::uint32_t value) noexcept {
  append_event("a" + hex32(value));
}

void* __stdcall set_active_window(void* window) noexcept {
  append_event("w" + hex32(static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window))));
  return window;
}

void __cdecl begin_render() noexcept { append_event("b"); }
void __cdecl end_render() noexcept { append_event("z"); }
void __cdecl select_surface(std::uint32_t surface) noexcept {
  append_event("t" + hex32(surface));
}
void mock_render_session_item(void*, std::uint32_t index) noexcept {
  append_event("i" + hex32(index));
}
void __cdecl select_status_surface(std::int32_t surface) noexcept {
  select_surface(static_cast<std::uint32_t>(surface));
}
void refresh_session_unit(void*, std::uint32_t index) noexcept {
  append_event("u" + hex32(index));
}

void __cdecl configure_surface(std::uint32_t state, std::uint32_t color,
                               std::uint32_t tail_color) noexcept {
  append_event("h" + hex32(state) + ":" + hex32(color) + ":" +
               hex32(tail_color));
}

void __cdecl draw_bitmap(std::int32_t x, std::int32_t y, std::uint32_t width,
                         std::int32_t height,
                         const std::uint8_t* bitmap) noexcept {
  const auto bitmap_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(bitmap));
  const std::string address =
      bitmap == captured_local_bitmap
          ? "L"
          : (bitmap_address == status_allocations[0]
                 ? "S0"
                 : (bitmap_address == status_allocations[1]
                        ? "S1" : hex32(bitmap_address)));
  append_event("d" + std::to_string(x) + ":" + std::to_string(y) + ":" +
               hex32(width) + ":" + std::to_string(height) + ":" + address);
}

void __cdecl capture_bitmap(std::int32_t x, std::int32_t y,
                            std::uint32_t width, std::int32_t height,
                            std::uint8_t* bitmap) noexcept {
  captured_local_bitmap = bitmap;
  append_event("K" + std::to_string(x) + ":" + std::to_string(y) + ":" +
               hex32(width) + ":" + std::to_string(height));
}

void __cdecl shade_palette(
    std::uint32_t width, std::int32_t height, const std::uint8_t* bitmap,
    const std::uint8_t* source, std::uint8_t* mask,
    std::uint8_t value_0b, std::int32_t value_00,
    const std::uint8_t* optional, std::uint8_t value_06) noexcept {
  captured_local_bitmap = mask;
  append_event(
      "P" + hex32(width) + ":" + std::to_string(height) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ":" +
      hex32(value_0b) + ":" + hex32(value_00) + ":" +
      hex32(value_06) + ":" + (source == mask ? "1" : "0") + ":" +
      (optional == nullptr ? "1" : "0"));
}

void __cdecl shade_bitmap(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t blue, std::uint8_t green, std::uint8_t red,
    std::uint8_t transparent, std::int32_t mode) noexcept {
  captured_local_bitmap = pixels;
  append_event(std::string{'B'} + std::to_string(width) + std::string{':'} +
               std::to_string(height) + std::string{':'} +
               std::to_string(blue) + std::string{':'} +
               std::to_string(green) + std::string{':'} +
               std::to_string(red) + std::string{':'} +
               std::to_string(transparent) + std::string{':'} +
               std::to_string(mode));
}

void __cdecl move_text(std::uint32_t x, std::uint32_t y) noexcept {
  append_event("X" + hex32(x) + ":" + hex32(y));
}

void __cdecl set_text_surface_state(std::uint32_t value) noexcept {
  append_event("S" + hex32(value));
}

void __cdecl set_text_shadow_enabled(std::uint32_t value) noexcept {
  append_event("E" + hex32(value));
}

void __cdecl set_text_shadow_index(std::uint32_t value) noexcept {
  append_event("I" + hex32(value));
}

void __cdecl set_text_color(std::uint32_t value) noexcept {
  append_event("C" + hex32(value));
}

void __cdecl set_text_tail_color(std::uint32_t value) noexcept {
  append_event("L" + hex32(value));
}

void __cdecl draw_level(const char* format, std::uint32_t level) noexcept {
  append_event("N" + bytes_hex(format) + ":" + hex32(level));
}

void __cdecl draw_unit_name(const char* name) noexcept {
  append_event("Q" + bytes_hex(name));
}

std::uint32_t __fastcall resolve_status_bitmap(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  append_event("R" + hex32(offset) + ":" + hex32(first) + ":" +
               hex32(count));
  return 0x50000000U;
}

std::uint32_t __cdecl allocate_status_buffer(std::uint32_t size) noexcept {
  const auto index = status_allocation_index++ & 1U;
  const auto address = 0x40000000U + index * 0x800U;
  status_allocations[index] = address;
  append_event("A" + std::to_string(index) + ":" + hex32(size));
  return address;
}

void __cdecl free_status_buffer(std::uint32_t address) noexcept {
  const auto index = address == status_allocations[0] ? 0U : 1U;
  append_event("F" + std::to_string(index));
}

std::uint32_t __cdecl swap_status_heap_retry(std::uint32_t value) noexcept {
  append_event("H" + hex32(value));
  return 0x17U;
}

void __cdecl draw_status_text(const void*, const char* text) noexcept {
  append_event("Q" + bytes_hex(text));
}

void put_u32(std::array<std::uint8_t, 0x120>& object, std::size_t offset,
             std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

void put_pointer(std::array<std::uint8_t, 0x120>& object,
                 std::size_t offset, void* value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

std::uint32_t fnv1a(const std::array<std::uint8_t, 0x120>& object,
                    std::size_t skipped_offset = 0x120,
                    std::size_t skipped_size = 0) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < object.size(); ++index) {
    if (index >= skipped_offset && index < skipped_offset + skipped_size) {
      continue;
    }
    const auto value = object[index];
    hash ^= value;
    hash *= 16777619U;
  }
  return hash;
}

std::array<std::uint8_t, 0x120> make_object(const Vector& vector) {
  std::array<std::uint8_t, 0x120> object{};
  object.fill(0xa5U);
  put_u32(object, 0x88, vector.window);
  put_u32(object, 0x108, vector.field_108);
  put_u32(object, 0x10c, vector.field_10c);
  return object;
}

void put_rectangles(const Vector& vector) {
  rectangles.fill(0U);
  std::memcpy(rectangles.data(), vector.rectangle0.data(), 0x10U);
  std::memcpy(rectangles.data() + 0x10, vector.rectangle1.data(), 0x10U);
}

std::string run_vector(const Vector& vector) {
  using namespace caocao::native;
  events.clear();
  captured_local_bitmap = nullptr;
  put_rectangles(vector);
  status_rectangles[0] = {vector.rectangle0[0], vector.rectangle0[1]};
  status_rectangles[1] = {vector.rectangle1[0], vector.rectangle1[1]};
  auto object = make_object(vector);
  std::array<std::uint8_t, 8> unit_record{};
  std::array<void*, 8> unit_records{};
  if (vector.operation.starts_with("hover-")) {
    put_u32(object, 0x104, vector.field_108);
  }
  if (vector.operation == "finalize-selection") {
    unit_record[0] = static_cast<std::uint8_t>(vector.field_108);
    unit_record[1] = static_cast<std::uint8_t>(vector.field_108 >> 8U);
    unit_records.fill(unit_record.data());
    put_pointer(object, 0x00, unit_records.data());
    object[0x08] = static_cast<std::uint8_t>(vector.argument);
  }
  if (vector.operation == "render-items") {
    put_u32(object, 0x04, vector.argument);
  }
  std::array<std::uint8_t, 0x60> session_record{};
  std::array<void*, 8> session_records{};
  const bool renders_session_item =
      vector.operation == "render-session-item";
  if (renders_session_item) {
    std::memcpy(session_record.data() + 0x08, "Lu Bu 123", 10);
    session_record[0x2c] = 7U;
    session_records.fill(session_record.data());
    put_pointer(object, 0x00, session_records.data());
    put_u32(object, 0x04, 1U);
    object[0x0a] = static_cast<std::uint8_t>(vector.argument);
    put_u32(object, 0x58, 0x20000000U);
    object[0x5c] = 4U;
    put_u32(object, 0x44, 0x30000000U);
    object[0x48] = 4U;
    put_u32(object, 0x110, vector.field_10c);
    if (vector.argument < 0x25U) {
      put_u32(object, vector.argument * 4U + 0x8cU, vector.field_108);
    }
  }
  if (vector.operation.starts_with("draw-unit")) {
    put_u32(object, 0x6c, 0x20000000U);
    put_u32(object, 0x70, 1U);
    put_u32(object, 0x44, 0x30000000U);
    put_u32(object, 0x48, 1U);
    if (vector.argument + 0x28U < object.size()) {
      object[vector.argument + 0x28U] =
          static_cast<std::uint8_t>(vector.field_108);
    }
  }
  if (vector.operation == kInitializeGraphics) {
    put_u32(object, 0x04, vector.argument);
    for (std::uint32_t index = 0; index < vector.argument; ++index) {
      object[0x0aU + index] = static_cast<std::uint8_t>(
          vector.field_108 + index);
    }
    put_u32(object, 0x50, 0x100000U);
    put_u32(object, 0x58, 0x20000000U);
    object[0x5c] = 1U;
    put_u32(object, 0x64, 0x100000U);
    put_u32(object, 0x6c, 0x30000000U);
    object[0x70] = 1U;
    put_u32(object, 0x78, 0x100000U);
    put_u32(object, 0x80, 0x40000000U);
    object[0x84] = 1U;
  }
  if (vector.operation == "paint-status-panel") {
    object[0x104] = static_cast<std::uint8_t>(vector.field_108);
    put_u32(object, 0x74, 0x60000000U);
    status_allocation_index = 0;
  }
  captured_window = reinterpret_cast<void*>(vector.field_10c);
  session_dialog_ui_dependencies().hover_window =
      reinterpret_cast<void*>(vector.window);
  session_dialog_ui_dependencies().active_window =
      reinterpret_cast<void*>(vector.window);
  std::array<std::int32_t, 2> point{{vector.point_x, vector.point_y}};
  std::uint32_t result = 0;
  if (vector.operation == "selection") {
    set_session_selection(object.data(),
                                 static_cast<std::uint8_t>(vector.argument));
  } else if (vector.operation == "attach") {
    attach_session_dialog_window(
        object.data(), reinterpret_cast<void*>(vector.argument));
  } else if (vector.operation == "previous") {
    send_session_previous_command(object.data());
  } else if (vector.operation == "next") {
    send_session_next_command(object.data());
  } else if (vector.operation == "hover") {
    result = session_hover_region(point.data());
  } else if (vector.operation == "status-text") {
    update_session_status_text(object.data());
  } else if (vector.operation == "hover-enter") {
    result = enter_session_hover(object.data(), point.data());
  } else if (vector.operation == "hover-track") {
    result = track_session_hover(object.data(), point.data());
  } else if (vector.operation == "finalize-selection") {
    finalize_session_selection(object.data());
  } else if (vector.operation == kInitializeGraphics) {
    initialize_session_dialog_graphics(object.data());
  } else if (vector.operation == "render-items") {
    render_session_items(object.data());
  } else if (vector.operation == "refresh-units") {
    refresh_session_units(object.data());
  } else if (vector.operation == "draw-unit") {
    draw_session_unit(object.data(), vector.argument);
  } else if (vector.operation == "draw-unit-overlay") {
    draw_session_unit_with_overlay(object.data(), vector.argument);
  } else if (vector.operation == "render-session-item") {
    render_session_item(object.data(), vector.argument);
  } else if (vector.operation == "paint-status-panel") {
    paint_session_status_panel(object.data());
  } else {
    throw std::runtime_error("unknown operation");
  }

  std::ostringstream output;
  const auto skipped_size =
      vector.operation == "finalize-selection" || renders_session_item
          ? sizeof(void*)
          : 0U;
  output << vector.case_name << '|' << vector.operation << '|'
         << hex32(result & 0xffU)
         << '|' << hex32(fnv1a(object, 0U, skipped_size)) << '|' << events;
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  auto& dependencies = caocao::native::session_dialog_ui_dependencies();
  dependencies.get_dialog_item = &get_dialog_item;
  dependencies.enable_window = &enable_window;
  dependencies.send_message = &send_message;
  dependencies.point_in_rectangle = &point_in_rectangle;
  dependencies.format_status_text = &format_status_text;
  dependencies.send_dialog_item_message = &send_dialog_item_message;
  dependencies.set_capture = &set_capture;
  dependencies.get_capture = &get_capture;
  dependencies.notify_hover_owner = &notify_hover_owner;
  dependencies.refresh_hover = &refresh_hover;
  dependencies.activate_unit = &activate_unit;
  dependencies.set_active_window = &set_active_window;
  dependencies.begin_render = &begin_render;
  dependencies.end_render = &end_render;
  dependencies.select_surface = &select_surface;
  dependencies.render_session_item = &mock_render_session_item;
  dependencies.refresh_session_unit = &refresh_session_unit;
  dependencies.configure_surface = &configure_surface;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.capture_bitmap = &capture_bitmap;
  dependencies.shade_palette = &shade_palette;
  dependencies.shade_bitmap = &shade_bitmap;
  dependencies.move_text = &move_text;
  dependencies.set_text_surface_state = &set_text_surface_state;
  dependencies.set_text_shadow_enabled = &set_text_shadow_enabled;
  dependencies.set_text_shadow_index = &set_text_shadow_index;
  dependencies.set_text_color = &set_text_color;
  dependencies.set_text_tail_color = &set_text_tail_color;
  dependencies.draw_level = &draw_level;
  dependencies.draw_unit_name = &draw_unit_name;
  dependencies.point_rectangles = rectangles.data();

  auto& status = caocao::native::session_status_panel_dependencies();
  caocao::native::reset_session_status_panel_dependencies();
  status.select_surface = &select_status_surface;
  status.begin_render = &begin_render;
  status.end_render = &end_render;
  status.resolve_bitmap = &resolve_status_bitmap;
  status.draw_bitmap = &draw_bitmap;
  status.capture_bitmap = &capture_bitmap;
  status.swap_heap_retry = &swap_status_heap_retry;
  status.allocate = &allocate_status_buffer;
  status.free = &free_status_buffer;
  status.configure_primary_surface = &configure_surface;
  status.set_text_surface_state = &set_text_surface_state;
  status.set_text_shadow_enabled = &set_text_shadow_enabled;
  status.set_text_color = &set_text_color;
  status.set_text_tail_color = &set_text_tail_color;
  status.move_text = &move_text;
  status.draw_text = &draw_status_text;
  status.rectangles = status_rectangles.data();

  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << run_vector(vector) << '\n';
  }
  caocao::native::reset_session_dialog_ui_dependencies();
  return 0;
}
