#pragma once

#include <caocao/native/action_resource_grid.hpp>

#include <array>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_resource_grid_test_support {

struct Vector {
  std::string name;
  std::uint32_t count{0};
  std::int32_t row_index{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::vector<std::int32_t> statuses;
  std::vector<std::int32_t> widths;
  std::vector<std::int32_t> kinds;
  std::int32_t level{0};
  std::string text;
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string hex_text(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto* cursor = text; *cursor != '\0'; ++cursor)
    stream << std::setw(2) << static_cast<unsigned>(
        static_cast<unsigned char>(*cursor));
  return stream.str();
}

inline std::vector<std::string> split(const std::string& text, char separator) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    fields.push_back(text.substr(
        start, position == std::string::npos ? std::string::npos
                                              : position - start));
    if (position == std::string::npos) return fields;
    start = position + 1;
  }
}

inline std::vector<std::int32_t> parse_list(const std::string& text) {
  std::vector<std::int32_t> result;
  if (text == "-") return result;
  for (const auto& value : split(text, ','))
    result.push_back(static_cast<std::int32_t>(parse_hex(value)));
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 12U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]),
        static_cast<std::int32_t>(parse_hex(fields[2])),
        static_cast<std::int32_t>(parse_hex(fields[3])),
        static_cast<std::int32_t>(parse_hex(fields[4])),
        static_cast<std::int32_t>(parse_hex(fields[5])),
        static_cast<std::int32_t>(parse_hex(fields[6])),
        parse_list(fields[7]), parse_list(fields[8]), parse_list(fields[9]),
        static_cast<std::int32_t>(parse_hex(fields[10])), fields[11],
    });
  }
  return result;
}

inline void __fastcall prepare(void*, void*, void* row) noexcept {
  auto& ctx = context();
  (void)row;
  ctx.events += "prepare:row=77000000;";
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& ctx = context();
  const auto index = static_cast<std::uint32_t>(wparam);
  if (message == 0x1019U) {
    auto* const status = reinterpret_cast<std::int32_t*>(lparam);
    ctx.events += "status:window=" + fixed(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
        ":index=" + fixed(index) + ';';
    status[1] = ctx.vector->statuses[index];
    return 0;
  }
  const auto width = ctx.vector->widths[index];
  ctx.events += "width:window=" + fixed(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ":index=" + fixed(index) + ":value=" + fixed(
          static_cast<std::uint32_t>(width)) + ';';
  return width;
}

inline int __cdecl format_output(
    char* output, const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto result = std::vsprintf(output, format, arguments);
  va_end(arguments);
  return result;
}

inline void __fastcall draw(
    void*, void*, void* row, char* text, caocao::native::NativeTextRectangle* rect,
    std::uint32_t flags) noexcept {
  auto& ctx = context();
  (void)row;
  ctx.events += "draw:row=77000000:text=" + hex_text(text) +
      ":flags=" + fixed(flags) +
      ":rect=" + fixed(static_cast<std::uint32_t>(rect->left)) + ',' +
      fixed(static_cast<std::uint32_t>(rect->top)) + ',' +
      fixed(static_cast<std::uint32_t>(rect->right)) + ',' +
      fixed(static_cast<std::uint32_t>(rect->bottom)) + ';';
}

inline std::string run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.events.clear();
  using namespace caocao::native;
  action_resource_grid_dependencies() = {
      &prepare, &send_message, &format_output, &draw,
  };
  std::array<std::uint8_t, 0x200> object{};
  std::array<std::uint8_t, 0x40> row{};
  std::vector<std::int32_t> kinds = vector.kinds;
  *reinterpret_cast<void**>(object.data() + 0x10U) =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x55000000U));
  object[0x14U] = static_cast<std::uint8_t>(vector.count);
  *reinterpret_cast<std::int32_t**>(object.data() + 0x18U) = kinds.data();
  *reinterpret_cast<std::int32_t*>(object.data() + 0x50U +
                                   static_cast<std::ptrdiff_t>(vector.row_index) * 4) =
      vector.level;
  const auto text_offset = 0x78U +
      static_cast<std::ptrdiff_t>(vector.row_index) * 0x32;
  if (!vector.text.empty())
    std::memcpy(object.data() + text_offset, vector.text.c_str(),
                vector.text.size() + 1U);
  *reinterpret_cast<std::int32_t*>(row.data() + 0x08U) = vector.row_index;
  *reinterpret_cast<std::int32_t*>(row.data() + 0x1CU) = vector.left;
  *reinterpret_cast<std::int32_t*>(row.data() + 0x20U) = vector.top;
  *reinterpret_cast<std::int32_t*>(row.data() + 0x24U) = vector.right;
  *reinterpret_cast<std::int32_t*>(row.data() + 0x28U) = vector.bottom;
  render_action_resource_grid_41aa4d(object.data(), nullptr, row.data());
  reset_action_resource_grid_dependencies();
  return ctx.events;
}

}  // namespace action_resource_grid_test_support
