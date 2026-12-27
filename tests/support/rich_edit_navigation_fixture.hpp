#pragma once

#include <caocao/native/rich_edit_navigation.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace rich_edit_navigation_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t message = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::int32_t point_first = 0;
  std::int32_t point_second = 0;
  std::int32_t line_count = 0;
  std::vector<std::int32_t> line_heights;
  std::uint32_t flags = 0;
  std::int32_t special_result = 0;
  std::int32_t base_result = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::int32_t> parse_heights(const std::string& text) {
  std::vector<std::int32_t> values;
  std::size_t start = 0;
  while (start < text.size()) {
    const auto end = text.find(';', start);
    const auto token = text.substr(start, end == std::string::npos
                                              ? std::string::npos
                                              : end - start);
    if (!token.empty()) {
      values.push_back(std::bit_cast<std::int32_t>(parse_hex(token)));
    }
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return values;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (start <= line.size()) {
      const auto end = line.find('\t', start);
      fields.push_back(line.substr(start, end == std::string::npos
                                         ? std::string::npos
                                         : end - start));
      if (end == std::string::npos) break;
      start = end + 1;
    }
    if (fields.size() != 12U) {
      throw std::runtime_error("wrong vector column count: " + line);
    }

    Vector vector;
    vector.name = fields[0];
    vector.function = parse_hex(fields[1]);
    vector.message = parse_hex(fields[2]);
    vector.wparam = parse_hex(fields[3]);
    vector.lparam = parse_hex(fields[4]);
    vector.point_first = std::bit_cast<std::int32_t>(parse_hex(fields[5]));
    vector.point_second = std::bit_cast<std::int32_t>(parse_hex(fields[6]));
    vector.line_count = std::bit_cast<std::int32_t>(parse_hex(fields[7]));
    vector.line_heights = parse_heights(fields[8]);
    vector.flags = parse_hex(fields[9]);
    vector.special_result =
        std::bit_cast<std::int32_t>(parse_hex(fields[10]));
    vector.base_result =
        std::bit_cast<std::int32_t>(parse_hex(fields[11]));
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

constexpr std::size_t kSpecialCallCount = 0x10U;
constexpr std::size_t kSpecialArgument = 0x14U;
constexpr std::size_t kSpecialReturn = 0x18U;
constexpr std::size_t kBaseCallCount = 0x1cU;
constexpr std::size_t kBaseMessage = 0x20U;
constexpr std::size_t kBaseWparam = 0x24U;
constexpr std::size_t kBaseLparam = 0x28U;
constexpr std::size_t kBaseReturn = 0x2cU;

const Vector* active_vector = nullptr;
std::string events;
std::size_t next_line = 0;

inline std::uint32_t pointer_word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

template <typename T>
inline void write_field(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

template <typename T>
inline T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::intptr_t __stdcall send(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  events += "send:" + hex8(pointer_word(window)) + ':' + hex8(message) + ':';
  if (message == 0x1206U) {
    auto* const point = reinterpret_cast<RichEditLinePoint*>(lparam);
    events += hex8(static_cast<std::uint32_t>(point->first)) + ':' +
              hex8(static_cast<std::uint32_t>(point->second)) + '/';
    point->flags = active_vector->flags;
    return 0;
  }
  if (message == 0x1200U) {
    events += hex8(static_cast<std::uint32_t>(active_vector->line_count)) +
              '/';
    return active_vector->line_count;
  }
  if (message == 0x1203U) {
    auto* const line_data = reinterpret_cast<std::uint32_t*>(lparam);
    const auto height = next_line < active_vector->line_heights.size()
                            ? active_vector->line_heights[next_line]
                            : 0;
    auto* text = static_cast<char*>(nullptr);
    if (line_data[0] == 6U) {
      text = reinterpret_cast<char*>(
          static_cast<std::uintptr_t>(line_data[2]));
      constexpr char kLineText[] = "native rich edit line";
      std::memcpy(text, kLineText, sizeof(kLineText));
    }
    line_data[5] = active_vector->flags;
    events += hex8(static_cast<std::uint32_t>(wparam)) + ':' +
              hex8(line_data[0]) + ':' + hex8(line_data[5]);
    if (text) {
      events += ':' + hex8(line_data[4]) + ':' + text;
    }
    events += '/';
    line_data[1] = std::bit_cast<std::uint32_t>(height);
    ++next_line;
    return 0;
  }
  if (message == 0x1204U) {
    auto* const line_data = reinterpret_cast<const std::uint32_t*>(lparam);
    const auto* const text = line_data[0] == 6U
        ? reinterpret_cast<const char*>(
              static_cast<std::uintptr_t>(line_data[2]))
        : nullptr;
    events += hex8(static_cast<std::uint32_t>(wparam)) + ':' +
              hex8(line_data[0]) + ':' + hex8(line_data[5]);
    if (text) {
      events += ':' + hex8(line_data[4]) + ':' + text;
    }
    events += '/';
    return 0;
  }
  events += "unexpected/";
  return 0;
}

inline void __fastcall play_sound(void*, void*, std::int32_t sound) noexcept {
  events += "sound:" + hex8(static_cast<std::uint32_t>(sound)) + '/';
}

inline void __cdecl draw_frame(
    void* device_context, void* window, void* rectangle,
    std::uint32_t flags, void* clip) noexcept {
  const auto* const rect = static_cast<const RichEditRectangle*>(rectangle);
  events += "frame:" + hex8(pointer_word(device_context)) + ':' +
            hex8(pointer_word(window)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->left)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->top)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->right)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->bottom)) + ':' +
            hex8(flags) + ':' + hex8(pointer_word(clip)) + '/';
}

inline std::uint32_t __cdecl alternate_mode() noexcept {
  const auto result = active_vector->special_result == 1 ? 1U : 0U;
  events += "mode:" + hex8(result) + '/';
  return result;
}

inline std::uint32_t __stdcall get_system_color(std::int32_t index) noexcept {
  events += "color:" + hex8(static_cast<std::uint32_t>(index)) + ':' +
            hex8(active_vector->lparam) + '/';
  return active_vector->lparam;
}

inline std::uint32_t __cdecl draw_text(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t flags, std::uint32_t color, void* rectangle,
    void* parameters, std::int32_t shadow) noexcept {
  const auto* const rect = static_cast<const RichEditRectangle*>(rectangle);
  const auto* const params =
      static_cast<const RichEditDrawTextParameters*>(parameters);
  events += "text:" + hex8(pointer_word(device_context)) + ':' +
            text + ':' + hex8(static_cast<std::uint32_t>(count)) + ':' + hex8(flags) +
            ':' + hex8(color) + ':' +
            hex8(static_cast<std::uint32_t>(rect->left)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->top)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->right)) + ':' +
            hex8(static_cast<std::uint32_t>(rect->bottom)) + ':' +
            hex8(params->size) + ':' +
            hex8(static_cast<std::uint32_t>(params->tab_length)) + ':' +
            hex8(static_cast<std::uint32_t>(params->left_margin)) + ':' +
            hex8(static_cast<std::uint32_t>(params->right_margin)) + ':' +
            hex8(static_cast<std::uint32_t>(shadow)) + '/';
  return active_vector->base_result;
}

#if defined(_M_IX86)
__declspec(naked) std::int32_t special_vtable() {
  __asm {
    inc dword ptr [ecx + 0x10]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x14], eax
    mov eax, dword ptr [ecx + 0x18]
    ret 4
  }
}

__declspec(naked) std::int32_t base_vtable() {
  __asm {
    inc dword ptr [ecx + 0x1c]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x20], eax
    mov eax, dword ptr [esp + 8]
    mov dword ptr [ecx + 0x24], eax
    mov eax, dword ptr [esp + 12]
    mov dword ptr [ecx + 0x28], eax
    mov eax, dword ptr [ecx + 0x2c]
    ret 12
  }
}
#else
inline std::int32_t special_vtable(void* object,
                                   std::uint32_t argument) noexcept {
  write_field(object, kSpecialCallCount,
              read_field<std::uint32_t>(object, kSpecialCallCount) + 1U);
  write_field(object, kSpecialArgument, argument);
  return read_field<std::int32_t>(object, kSpecialReturn);
}

inline std::int32_t base_vtable(void* object, std::uint32_t message,
                                std::uint32_t wparam,
                                std::uint32_t lparam) noexcept {
  write_field(object, kBaseCallCount,
              read_field<std::uint32_t>(object, kBaseCallCount) + 1U);
  write_field(object, kBaseMessage, message);
  write_field(object, kBaseWparam, wparam);
  write_field(object, kBaseLparam, lparam);
  return read_field<std::int32_t>(object, kBaseReturn);
}
#endif

inline void install_callbacks() noexcept {
  auto& hooks = rich_edit_navigation_dependencies();
  hooks.send_message = &send;
  hooks.play_forced_sound = &play_sound;
  hooks.draw_frame = &draw_frame;
  hooks.alternate_mode = &alternate_mode;
  hooks.get_system_color = &get_system_color;
  hooks.draw_text = &draw_text;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace detail;
  active_vector = &vector;
  events.clear();
  next_line = 0;
  install_callbacks();

  alignas(4) std::array<std::uint8_t, 0x40> vtable{};
  alignas(4) std::array<std::uint8_t, 0x60> object{};
  const auto special_method = reinterpret_cast<std::uintptr_t>(&special_vtable);
  const auto base_method = reinterpret_cast<std::uintptr_t>(&base_vtable);
  std::memcpy(vtable.data() + 0x08U, &special_method, sizeof(special_method));
  std::memcpy(vtable.data() + 0x04U, &base_method, sizeof(base_method));
  const auto table = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &table, sizeof(table));
  constexpr std::uintptr_t window = 0x44444444U;
  std::memcpy(object.data() + 0x08U, &window, sizeof(window));
  write_field(object.data(), kSpecialReturn, vector.special_result);
  write_field(object.data(), kBaseReturn, vector.base_result);

  RichEditLinePoint point{vector.point_first, vector.point_second, 0U};
  const auto initial_first = point.first;
  const auto initial_second = point.second;
  std::int32_t result = 0;
  if (vector.function == 0x004638f9U) {
    result = select_rich_edit_line(object.data(), nullptr, &point);
  } else if (vector.function == 0x004639d7U) {
    format_rich_edit_lines(object.data());
  } else if (vector.function == 0x00463a66U) {
    alignas(4) std::array<std::uint8_t, 0x40> draw_item{};
    write_field(draw_item.data(), 0x00U, vector.message);
    write_field(draw_item.data(), 0x08U, 3U);
    write_field(draw_item.data(), 0x18U, vector.wparam);
    write_field(draw_item.data(), 0x1cU,
                std::bit_cast<std::uint32_t>(vector.point_first));
    write_field(draw_item.data(), 0x20U,
                std::bit_cast<std::uint32_t>(vector.point_second));
    write_field(draw_item.data(), 0x24U,
                std::bit_cast<std::uint32_t>(vector.line_count));
    const auto bottom = vector.line_heights.empty()
                            ? 0 : vector.line_heights.front();
    write_field(draw_item.data(), 0x28U,
                std::bit_cast<std::uint32_t>(bottom));
    result = draw_rich_edit_control_line(
        object.data(), nullptr, draw_item.data());
  } else if (vector.function == 0x00463811U) {
    point.first = std::bit_cast<std::int32_t>(vector.lparam & 0xffffU);
    point.second = std::bit_cast<std::int32_t>(
        (vector.lparam >> 16U) & 0xffffU);
    result = dispatch_rich_edit_mouse_message(
        object.data(), nullptr, vector.message, vector.wparam, vector.lparam);
  } else {
    throw std::runtime_error("unknown rich-edit navigation function");
  }

  const auto special_count = read_field<std::uint32_t>(
      object.data(), kSpecialCallCount);
  const auto special_argument = read_field<std::uint32_t>(
      object.data(), kSpecialArgument);
  const auto base_count = read_field<std::uint32_t>(
      object.data(), kBaseCallCount);
  const auto base_message = read_field<std::uint32_t>(
      object.data(), kBaseMessage);
  const auto base_wparam = read_field<std::uint32_t>(
      object.data(), kBaseWparam);
  const auto base_lparam = read_field<std::uint32_t>(
      object.data(), kBaseLparam);
  const auto displayed_first =
      vector.function == 0x004638f9U ? point.first : initial_first;
  const auto displayed_second =
      vector.function == 0x004638f9U ? point.second : initial_second;

  std::ostringstream output;
  output << "name=" << vector.name << " function=" << hex8(vector.function)
         << " result=" << hex8(static_cast<std::uint32_t>(result))
         << " first=" << hex8(static_cast<std::uint32_t>(displayed_first))
         << " second=" << hex8(static_cast<std::uint32_t>(displayed_second))
         << " calls=" << special_count << ','
         << hex8(special_argument) << ',' << base_count << ','
         << hex8(base_message) << ',' << hex8(base_wparam) << ','
         << hex8(base_lparam) << " events=" << events;
  return output.str();
}

}  // namespace rich_edit_navigation_test_support
