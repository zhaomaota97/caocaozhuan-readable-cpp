#pragma once

#include <caocao/native/title_string_dialog.hpp>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <sstream>
#include <string>
#include <vector>

namespace startup_title_string_dialog_test_support {

struct Vector {
  std::string name;
  std::uint32_t x{0};
  std::uint32_t y{0};
  std::vector<std::uint8_t> strings;
  std::uint32_t capacities{0};
  std::uint32_t flags{0};
  std::vector<std::uint8_t> fixed;
  std::uint32_t minimum_width{0};
  std::uint32_t selected{0};
  std::vector<std::uint32_t> codes;
  std::uint32_t process_result{0};
  std::uint32_t row_state{0};
  std::vector<std::uint32_t> cursor_x;
  std::vector<std::uint32_t> cursor_y;
  std::vector<std::uint32_t> scroll_positions;
  std::uint32_t editor_mode{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& text) {
  return text.empty() ? 0U : static_cast<std::uint32_t>(
                                   std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  if (text == "-" || text.empty()) return {};
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index < text.size(); index += 2) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return result;
}

inline std::vector<std::uint32_t> parse_values(const std::string& text) {
  if (text == "-" || text.empty()) return {};
  std::vector<std::uint32_t> result;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(',', start);
    result.push_back(parse_hex(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start)));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_bytes(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_bytes(field(line, 6)),
        parse_hex(field(line, 7)), parse_hex(field(line, 8)),
        parse_values(field(line, 9)), parse_hex(field(line, 10)),
        parse_hex(field(line, 11)), parse_values(field(line, 12)),
        parse_values(field(line, 13)), parse_values(field(line, 14)),
        parse_hex(field(line, 15))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string text_hex(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  if (text != nullptr) {
    while (*text != 0) {
      stream << std::setw(2)
             << static_cast<unsigned>(static_cast<std::uint8_t>(*text++));
    }
  }
  return stream.str();
}

inline std::string trace;
inline const Vector* current_vector = nullptr;
inline std::size_t code_index = 0;
inline std::size_t cursor_x_index = 0;
inline std::size_t cursor_y_index = 0;
inline std::size_t scroll_index = 0;
inline std::uint8_t selected_output = 0;
inline std::uint32_t scrollbar_fields[5]{};
inline std::uint8_t fake_list[0x134]{};
inline std::uint8_t fake_bitmap[0x100]{};
inline std::uint8_t overlay_bitmap[0x100]{};
inline std::uint32_t fixed_dialog[0x20]{};
inline std::uint32_t fixed_scrollbar[0x8]{};
inline std::uint32_t fixed_tracker[0x10]{};

inline void append(const char* name,
                   std::initializer_list<std::uint32_t> args = {}) {
  trace += name;
  for (const auto value : args) trace += ':' + hex32(value);
  trace += ';';
}

inline std::uint32_t next_value(const std::vector<std::uint32_t>& values,
                                std::size_t& index) {
  if (values.empty()) return 0U;
  const auto result = values[index < values.size() ? index : values.size() - 1];
  if (index < values.size()) ++index;
  return result;
}

inline void __cdecl drain() noexcept { append("drain"); }
inline std::uint32_t __cdecl length(const char* text) noexcept {
  const auto result = static_cast<std::uint32_t>(std::strlen(text));
  append("len", {result});
  trace += "text:" + text_hex(text) + ';';
  return result;
}
inline bool __cdecl editor() noexcept {
  append("editor", {current_vector->editor_mode});
  return current_vector->editor_mode != 0U;
}
inline void __cdecl update_cursor(std::int32_t mode) noexcept {
  append("cursor", {static_cast<std::uint32_t>(mode)});
}
inline void __fastcall draw_window(
    void*, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t style) noexcept {
  append("window", {x, y, width, height, style});
}
inline void __fastcall draw_background(
    void*, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  append("background", {x, y, width, height, style, mode});
}
inline std::uint32_t __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  append("lookup", {offset, first, count});
  return 0x12340000U + offset;
}
inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width, std::int32_t height,
    std::uint8_t* bitmap) noexcept {
  append("capture", {static_cast<std::uint32_t>(x),
                     static_cast<std::uint32_t>(y), width,
                     static_cast<std::uint32_t>(height),
                     bitmap == nullptr ? 0U : 1U});
}
inline void* __fastcall initialize_list(
    void* object, void*, const char* const*, const std::uint8_t*,
    std::uint32_t minimum_width, std::uint32_t maximum_rows) noexcept {
  append("list", {minimum_width, maximum_rows});
  return object;
}
inline void* __cdecl initialize_six(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  append("six", {first, second, third, fourth, fifth});
  scrollbar_fields[0] = first << 3U;
  scrollbar_fields[1] = second;
  scrollbar_fields[2] = third;
  scrollbar_fields[3] = fourth;
  scrollbar_fields[4] = fifth;
  return object;
}
inline void __fastcall thumb(void*, void*, std::int32_t position) noexcept {
  append("thumb", {static_cast<std::uint32_t>(position)});
}
inline void __fastcall object(void*, void*) noexcept { append("object"); }
inline void __fastcall redraw_frame(void*, void*) noexcept {
  append("frame-redraw");
}
inline void __fastcall rows_draw(
    void*, void*, std::int32_t x, std::int32_t y, std::uint32_t step,
    std::uint8_t origin) noexcept {
  append("rows", {static_cast<std::uint32_t>(x),
                  static_cast<std::uint32_t>(y), step, origin});
}
inline std::uint8_t __fastcall rows_process(void*, void*) noexcept {
  const auto result = static_cast<std::uint8_t>(current_vector->process_result);
  append("process", {result});
  return result;
}
inline std::uint32_t __fastcall rows_state(void*, void*) noexcept {
  append("state", {current_vector->row_state});
  return current_vector->row_state;
}
inline void __cdecl wait() noexcept { append("wait"); }
inline void __fastcall pop(void*, void*) noexcept { append("pop"); }
inline void __fastcall destroy_scrollbar(void*, void*) noexcept {
  append("destroy-scrollbar");
}
inline void __fastcall destroy_list(void*, void*) noexcept {
  append("destroy-list");
}
inline void __fastcall show(void*) noexcept { append("show"); }
inline void __cdecl surface_state(std::uint8_t value) noexcept {
  append("surface", {value});
}
inline void __cdecl color(std::uint8_t value) noexcept {
  append("color", {value});
}
inline void __cdecl tail(std::uint8_t value) noexcept {
  append("tail", {value});
}
inline void __cdecl select(std::int32_t value) noexcept {
  append("select", {static_cast<std::uint32_t>(value)});
}
inline void __cdecl configure(std::uint32_t a, std::uint32_t b,
                              std::uint32_t c) noexcept {
  append("configure", {a, b, c});
}
inline void __cdecl move(std::uint32_t x, std::uint32_t y) noexcept {
  append("move", {x, y});
}
inline void __cdecl formatted(void*, std::uint32_t format,
                              const char* text) noexcept {
  append("formatted", {format});
  trace += "text:" + text_hex(text) + ';';
}
inline void __cdecl frame_begin() noexcept { append("frame+"); }
inline void __cdecl frame_end() noexcept { append("frame-"); }
inline std::uint8_t* __fastcall overlay(void*, void*) noexcept {
  append("overlay");
  return overlay_bitmap;
}
inline void __cdecl bitmap(std::int32_t x, std::int32_t y,
                           std::uint32_t width, std::int32_t height,
                           const std::uint8_t* source) noexcept {
  append("bitmap", {static_cast<std::uint32_t>(x),
                    static_cast<std::uint32_t>(y), width,
                    static_cast<std::uint32_t>(height),
                    source == nullptr ? 0U : 1U});
}
inline void __cdecl fill(std::int32_t x, std::int32_t y, std::int32_t width,
                         std::int32_t height, std::int32_t mode,
                         std::uint32_t value) noexcept {
  append("fill", {static_cast<std::uint32_t>(x),
                  static_cast<std::uint32_t>(y),
                  static_cast<std::uint32_t>(width),
                  static_cast<std::uint32_t>(height),
                  static_cast<std::uint32_t>(mode), value});
}
inline void __fastcall poll(void*, void*) noexcept { append("poll"); }
inline std::uint32_t __fastcall code(void*, void*) noexcept {
  const auto result = next_value(current_vector->codes, code_index);
  append("code", {result});
  return result;
}
inline std::uint32_t __cdecl cursor_x(const void*) noexcept {
  const auto result = next_value(current_vector->cursor_x, cursor_x_index);
  append("cursor-x", {result});
  return result;
}
inline std::uint32_t __cdecl cursor_y(const void*) noexcept {
  const auto result = next_value(current_vector->cursor_y, cursor_y_index);
  append("cursor-y", {result});
  return result;
}
inline std::uint32_t __fastcall scrollbar(void*, void*) noexcept {
  const auto result = next_value(current_vector->scroll_positions,
                                 scroll_index);
  append("scrollbar", {result});
  return result;
}
inline void __cdecl pump() noexcept { append("pump"); }

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  current_vector = &vector;
  trace.clear();
  code_index = 0;
  cursor_x_index = 0;
  cursor_y_index = 0;
  scroll_index = 0;
  selected_output = static_cast<std::uint8_t>(vector.selected);
  std::memset(scrollbar_fields, 0, sizeof(scrollbar_fields));

  std::vector<std::string> storage;
  std::vector<const char*> pointers;
  std::size_t start = 0;
  while (start < vector.strings.size()) {
    const auto null = std::find(vector.strings.begin() + start,
                                vector.strings.end(), 0U);
    storage.emplace_back(vector.strings.begin() + start, null);
    if (null == vector.strings.end()) break;
    start = static_cast<std::size_t>(null - vector.strings.begin()) + 1U;
  }
  for (const auto& text : storage) pointers.push_back(text.c_str());
  pointers.push_back(nullptr);

  auto& hooks = title_string_dialog_dependencies();
  hooks = {
      &drain, &length, &editor, &update_cursor, &draw_window,
      &draw_background, &lookup, &capture, &initialize_list,
      &initialize_six, &thumb, &redraw_frame, &rows_draw, &rows_process,
      &rows_state, &wait, &pop, &destroy_scrollbar, &destroy_list, &show,
      &surface_state, &color, &tail, &select, &configure, &move,
      &formatted, &frame_begin, &frame_end, &overlay, &bitmap, &fill,
      &poll, &code, &cursor_x, &cursor_y, &scrollbar, &pump,
  };
  std::uint8_t selected = static_cast<std::uint8_t>(vector.selected);
  const auto result = run_title_string_dialog_42e4b9(
      vector.x, vector.y, pointers.data(), vector.capacities, vector.flags,
      vector.fixed.empty() ? nullptr : vector.fixed.data(),
      vector.minimum_width, &selected);
  reset_title_string_dialog_dependencies();
  current_vector = nullptr;

  std::ostringstream output;
  output << trace << "return:" << hex32(result)
         << ";selected:" << hex32(selected)
         << ";six:" << hex32(scrollbar_fields[0]) << ','
         << hex32(scrollbar_fields[1]) << ','
         << hex32(scrollbar_fields[2]) << ','
         << hex32(scrollbar_fields[3]) << ','
         << hex32(scrollbar_fields[4]) << ';';
  return output.str();
}

}  // namespace startup_title_string_dialog_test_support
