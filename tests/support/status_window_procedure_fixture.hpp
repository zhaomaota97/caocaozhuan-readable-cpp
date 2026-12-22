#pragma once

#include <caocao/native/status_window_setup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_window_procedure_test_support {

struct Vector {
  std::string name;
  std::uint32_t procedure{0};
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam{0};
  std::array<std::uint32_t, 4> handles{};
  std::uint32_t class_style{0};
  std::uint32_t bitmap{0};
  std::uint32_t flag_clear{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint32_t, 4> handles{};
  std::string trace;
  std::uint32_t get_item_count{0};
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

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void event(const std::string& value) {
  if (!context().trace.empty()) context().trace.push_back('/');
  context().trace += value;
}

inline std::vector<std::uint32_t> parse_list(const std::string& text) {
  std::vector<std::uint32_t> values;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(',', start);
    values.push_back(parse_hex(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start)));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return values;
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
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (start <= line.size()) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(
          start, separator == std::string::npos ? std::string::npos
                                                : separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() != 9U) return {};
    const auto handles = parse_list(fields[5]);
    if (handles.size() != 4U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]),
        {handles[0], handles[1], handles[2], handles[3]},
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8])});
  }
  return result;
}

inline void* __stdcall get_item(void*, int identifier) noexcept {
  const auto index = context().get_item_count++ & 1U;
  const auto value = 0x5001U + index;
  event("get:" + fixed(static_cast<std::uint32_t>(identifier)) + ':' +
        fixed(value));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  event("delete:" + fixed(pointer_value(object)) + ":00000001");
  return 1;
}

inline std::int32_t __stdcall set_class_long(
    void* window, int index, std::int32_t value) noexcept {
  event("class:" + fixed(pointer_value(window)) + ':' +
        fixed(static_cast<std::uint32_t>(index)) + ':' +
        fixed(static_cast<std::uint32_t>(value)) + ":00000001");
  return 1;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  event("send:" + fixed(pointer_value(window)) + ':' + fixed(message) + ':' +
        fixed(static_cast<std::uint32_t>(wparam)) + ':' +
        fixed(static_cast<std::uint32_t>(lparam)) + ":00000077");
  return 0x77;
}

inline std::uint32_t __cdecl get_handle(std::uint32_t slot) noexcept {
  return context().handles[slot & 3U];
}

inline void __cdecl store_handle(
    std::uint32_t slot, std::uint32_t value) noexcept {
  context().handles[slot & 3U] = value;
}

inline std::uint32_t __cdecl class_style() noexcept {
  return context().vector->class_style;
}

inline std::uint32_t __fastcall flag_is_clear(
    void* status, void*, std::uint32_t slot) noexcept {
  event("flag:" + fixed(pointer_value(status)) + ':' + fixed(slot) + ':' +
        fixed(context().vector->flag_clear));
  return context().vector->flag_clear;
}

inline void __cdecl draw_owner(
    void* device_context, void* window, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  event("owner:" + fixed(pointer_value(device_context)) + ':' +
        fixed(pointer_value(window)) + ':' +
        fixed(static_cast<std::uint32_t>(mode)) + ':' +
        fixed(pointer_value(parameters)) + ':' +
        fixed(pointer_value(rectangle)));
}

inline void __fastcall draw_content(
    void* content, void*, std::uint32_t slot, void* bitmap,
    std::uint32_t command) noexcept {
  event("content:" + fixed(pointer_value(content)) + ':' + fixed(slot) + ':' +
        fixed(pointer_value(bitmap)) + ':' + fixed(command));
}

inline std::uint32_t __cdecl load_bitmap(std::uint32_t resource) noexcept {
  const auto value = context().vector->bitmap;
  event("bitmap:" + fixed(resource) + ':' + fixed(value));
  return value;
}

inline std::string handles_text() {
  std::string result;
  for (std::size_t index = 0; index < context().handles.size(); ++index) {
    if (index != 0) result.push_back(',');
    result += fixed(context().handles[index]);
  }
  return result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& ctx = context();
  ctx = {};
  ctx.vector = &vector;
  ctx.handles = vector.handles;
  reset_status_window_dependencies();
  auto& hooks = status_window_dependencies();
  hooks.get_item = &get_item;
  hooks.delete_object = &delete_object;
  hooks.set_class_long = &set_class_long;
  hooks.send_message = &send_message;
  hooks.get_handle = &get_handle;
  hooks.store_handle = &store_handle;
  hooks.class_style = &class_style;
  hooks.status_window_flag_is_clear = &flag_is_clear;
  hooks.status_window_owner_draw_default = &draw_owner;
  hooks.status_window_draw_content = &draw_content;
  hooks.status_window_load_bitmap = &load_bitmap;

  const auto window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x40000000U));
  std::uintptr_t result = 0;
  switch (vector.procedure) {
    case 0x004195AFU:
      result = status_window_proc_156(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    case 0x004199CBU:
      result = status_window_proc_157(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    case 0x00419AE8U:
      result = status_window_proc_158(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    case 0x00419C05U:
      result = status_window_proc_155(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    default:
      result = 0xFFFFFFFFU;
      break;
  }

  const auto handles = handles_text();
  const auto trace = ctx.trace;
  reset_status_window_dependencies();
  ctx.vector = nullptr;
  return "case=" + vector.name + " handles=" + handles + " trace=" + trace +
         " result=" + fixed(static_cast<std::uint32_t>(result));
}

}  // namespace status_window_procedure_test_support
