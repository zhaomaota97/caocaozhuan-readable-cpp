#pragma once

#include <caocao/native/positioned_sequence_text.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace positioned_sequence_text_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t transition_pending{};
  std::uint32_t x{};
  std::uint32_t y{};
  std::uint32_t first{};
  std::uint32_t second{};
  std::uint32_t third{};
  std::uint16_t unit_word{};
  std::uint8_t action_mode{};
  std::vector<std::uint8_t> text;
  std::vector<std::uint8_t> render_sizes;
};

struct Context {
  const Vector* vector{nullptr};
  std::uintptr_t lookup_base{0x10000000U};
  std::uintptr_t text_base{};
  std::size_t render_index{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_hex(const std::string& value) {
  if (value == "-" || value.empty()) return {};
  if ((value.size() & 1U) != 0U) {
    throw std::runtime_error("odd hex field: " + value);
  }
  std::vector<std::uint8_t> output;
  output.reserve(value.size() / 2U);
  for (std::size_t index = 0; index < value.size(); index += 2U) {
    output.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2U), nullptr, 16)));
  }
  return output;
}

inline std::vector<std::uint8_t> parse_sizes(const std::string& value) {
  std::vector<std::uint8_t> output;
  if (value == "-" || value.empty()) return output;
  std::size_t begin = 0;
  while (begin < value.size()) {
    const auto end = value.find(',', begin);
    const auto field = value.substr(
        begin, end == std::string::npos ? std::string::npos : end - begin);
    output.push_back(static_cast<std::uint8_t>(
        std::stoul(field, nullptr, 10)));
    if (end == std::string::npos) break;
    begin = end + 1U;
  }
  return output;
}

inline std::vector<std::string> split_fields(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t begin = 0;
  while (true) {
    const auto end = line.find('\t', begin);
    fields.push_back(line.substr(
        begin, end == std::string::npos ? std::string::npos : end - begin));
    if (end == std::string::npos) break;
    begin = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_fields(line);
    if (fields.size() != 11U) {
      throw std::runtime_error("invalid vector row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.transition_pending = parse_u32(fields[1]);
    vector.x = parse_u32(fields[2]);
    vector.y = parse_u32(fields[3]);
    vector.first = parse_u32(fields[4]);
    vector.second = parse_u32(fields[5]);
    vector.third = parse_u32(fields[6]);
    vector.unit_word = static_cast<std::uint16_t>(parse_u32(fields[7]));
    vector.action_mode = static_cast<std::uint8_t>(parse_u32(fields[8]));
    vector.text = parse_hex(fields[9]);
    vector.text.push_back(0U);
    vector.render_sizes = parse_sizes(fields[10]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::string offset_hex(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  return hex32(static_cast<std::uint32_t>(value - context().lookup_base));
}

inline void trace(std::string value) {
  context().trace += std::move(value);
}

inline void configure(std::uint32_t state, std::uint32_t color,
                      std::uint32_t tail) noexcept {
  trace("configure=" + hex32(state) + ':' + hex32(color) + ':' +
        hex32(tail) + ';');
}

inline std::uint32_t __fastcall lookup(void*, void*, std::uint32_t offset,
                                       std::uint32_t first,
                                       std::uint32_t count) noexcept {
  trace("lookup=" + hex32(offset) + ':' + hex32(first) + ':' +
        hex32(count) + ':' + hex32(offset) + ';');
  return static_cast<std::uint32_t>(
      context().lookup_base + static_cast<std::uintptr_t>(offset));
}

inline void draw(std::int32_t x, std::int32_t y, std::uint32_t width,
                 std::int32_t height, const std::uint8_t* bitmap) noexcept {
  trace("draw=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
        hex32(static_cast<std::uint32_t>(height)) + ':' +
        offset_hex(bitmap) + ';');
}

inline void capture(std::int32_t x, std::int32_t y, std::uint32_t width,
                    std::int32_t height, std::uint8_t* bitmap) noexcept {
  trace("capture=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
        hex32(static_cast<std::uint32_t>(height)) + ':' +
        offset_hex(bitmap) + ';');
}

inline void copy(const void* source, void* destination,
                 std::uint32_t size) noexcept {
  trace("copy=dest:" + offset_hex(destination) + ":source:" +
        offset_hex(source) + ':' + hex32(size) + ';');
}

inline void tint(std::uint8_t* pixels, int width, int height,
                 std::uint8_t shade) noexcept {
  trace("tint=" + offset_hex(pixels) + ':' +
        hex32(static_cast<std::uint32_t>(width)) + ':' +
        hex32(static_cast<std::uint32_t>(height)) + ':' +
        hex32(shade) + ';');
}

inline void __fastcall deadline(void*, void*, std::uint32_t amount) noexcept {
  trace("deadline=" + hex32(amount) + ';');
}

inline void wait() noexcept { trace("wait;"); }

inline void __fastcall cursor(void*, void*) noexcept { trace("cursor;"); }

inline void __fastcall text_state(void*, void*, std::uint32_t value) noexcept {
  trace("text-state=" + hex32(value) + ';');
}
inline void __fastcall text_shadow(void*, void*, std::uint32_t value) noexcept {
  trace("text-shadow=" + hex32(value) + ';');
}
inline void __fastcall text_color(void*, void*, std::uint32_t value) noexcept {
  trace("text-color=" + hex32(value) + ';');
}
inline void __fastcall text_tail(void*, void*, std::uint32_t value) noexcept {
  trace("text-tail=" + hex32(value) + ';');
}

inline void __fastcall text_byte(void*, void*, std::uint32_t value) noexcept {
  trace("text-byte=" + hex32(value) + ';');
}

inline std::uint16_t __fastcall word(const void*, void*) noexcept {
  trace("word;");
  return context().vector->unit_word;
}

inline std::uint8_t __fastcall mode(const void*, void*) noexcept {
  trace("mode;");
  return context().vector->action_mode;
}

inline std::int32_t render(std::uint32_t x, std::int32_t y,
                           const std::uint8_t* text,
                           std::int32_t interactive) noexcept {
  auto& state = context();
  const auto index = state.render_index++;
  const auto consumed = index < state.vector->render_sizes.size()
      ? state.vector->render_sizes[index] : 1U;
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text) - state.text_base);
  trace("render=" + hex32(x) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(offset) + ':' +
        hex32(*text) + ':' + hex32(static_cast<std::uint32_t>(interactive)) +
        ':' + hex32(consumed) + ';');
  return static_cast<std::int32_t>(consumed);
}

inline void hold(std::int32_t iterations) noexcept {
  trace("hold=" + hex32(static_cast<std::uint32_t>(iterations)) + ';');
}

inline void hover() noexcept { trace("hover;"); }

inline void set_u32(void* object, std::size_t offset,
                    std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uint32_t get_u32(const void* object,
                             std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  context().text_base =
      reinterpret_cast<std::uintptr_t>(vector.text.data());
  std::array<std::uint8_t, 0x6c> receiver{};
  set_u32(receiver.data(), 0x60U, vector.x);
  set_u32(receiver.data(), 0x64U, vector.y);
  set_u32(receiver.data(), 0x68U, vector.transition_pending);
  caocao::native::positioned_sequence_text_draw_dependencies() = {
      &configure, &lookup, &draw, &capture, &copy, &tint, &deadline, &wait,
      &cursor, &text_state, &text_shadow, &text_color, &text_tail, &word,
      &mode, &render, &hold, &hover};
  caocao::native::draw_positioned_sequence_text(
      receiver.data(), nullptr,
      reinterpret_cast<const std::uint16_t*>(vector.text.data()),
      static_cast<std::int32_t>(vector.first),
      static_cast<std::int32_t>(vector.second),
      static_cast<std::int32_t>(vector.third));
  const auto x = get_u32(receiver.data(), 0x60U);
  const auto y = get_u32(receiver.data(), 0x64U);
  const auto pending = get_u32(receiver.data(), 0x68U);
  const auto result = "name=" + vector.name + " state=" + hex32(x) + ':' +
      hex32(y) + ':' + hex32(pending) + " trace=" + context().trace;
  caocao::native::reset_positioned_sequence_text_draw_dependencies();
  return result;
}

}  // namespace positioned_sequence_text_render_test_support
