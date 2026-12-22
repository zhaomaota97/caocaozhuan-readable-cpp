#pragma once

#include <caocao/native/dialog_pause_text_panel.hpp>

#include <array>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_text_panel_test_support {

struct Vector {
  std::string name;
  std::uint32_t side;
  std::uint32_t use_action_mode;
  std::uint8_t action_mode;
  std::vector<std::uint8_t> text;
  std::vector<std::uint8_t> consumed;
};

struct Context {
  const Vector* vector{nullptr};
  std::size_t render_call{0U};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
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

inline std::string hex_pointer(const void* pointer) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::uintptr_t __fastcall lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  context().trace += "lookup=" + hex_pointer(container) + ':' +
      hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return reinterpret_cast<std::uintptr_t>(container) == 0x004AAB68U
      ? 0x11110000U + offset
      : 0x22220000U + offset;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().trace += "draw=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex_pointer(bitmap) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "surface=" + hex32(surface) + ':' + hex32(color) +
      ':' + hex32(tail) + ';';
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __cdecl draw_rectangle(
    std::int32_t x1, std::int32_t y1, std::int32_t x2,
    std::int32_t y2, std::int32_t mode) noexcept {
  context().trace += "rect=" + hex32(static_cast<std::uint32_t>(x1)) +
      ':' + hex32(static_cast<std::uint32_t>(y1)) + ':' +
      hex32(static_cast<std::uint32_t>(x2)) + ':' +
      hex32(static_cast<std::uint32_t>(y2)) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ';';
}

inline std::uint32_t __cdecl send_window_message() noexcept {
  context().trace += "message;";
  return 0U;
}

inline void __fastcall set_text_state(
    void*, void*, std::uint8_t value) noexcept {
  context().trace += "text-state=" + hex32(value) + ';';
}

inline void __fastcall set_text_color(
    void*, void*, std::uint8_t value) noexcept {
  context().trace += "text-color=" + hex32(value) + ';';
}

inline std::int32_t __cdecl render_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  auto& current = context();
  const auto word = static_cast<std::uint32_t>(text[0]) |
      (static_cast<std::uint32_t>(text[1]) << 8U);
  current.trace += "render=" + hex32(x) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(word) + ':' +
      hex32(static_cast<std::uint32_t>(interactive)) + ';';
  const auto index = std::min(
      current.render_call, current.vector->consumed.size() - 1U);
  ++current.render_call;
  return current.vector->consumed[index];
}

inline void __fastcall show_cursor(void*) noexcept {
  context().trace += "cursor;";
}

inline void __cdecl delay(std::int32_t amount) noexcept {
  context().trace += "delay=" +
      hex32(static_cast<std::uint32_t>(amount)) + ';';
}

inline std::uint8_t __fastcall action_mode(
    const void*, void*) noexcept {
  context().trace += "mode=" + hex32(context().vector->action_mode) + ';';
  return context().vector->action_mode;
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  if (text.size() % 2U != 0U) throw std::runtime_error("odd byte string");
  std::vector<std::uint8_t> bytes;
  for (std::size_t index = 0U; index < text.size(); index += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string header;
  std::getline(stream, header);
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string side;
    std::string use_mode;
    std::string mode;
    std::string text;
    std::string consumed;
    row >> vector.name >> side >> use_mode >> mode >> text >> consumed;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.side = std::stoul(side, nullptr, 16);
    vector.use_action_mode = std::stoul(use_mode, nullptr, 16);
    vector.action_mode = static_cast<std::uint8_t>(
        std::stoul(mode, nullptr, 16));
    vector.text = parse_bytes(text);
    vector.consumed = parse_bytes(consumed);
    if (vector.text.empty() || vector.consumed.empty())
      throw std::runtime_error("empty pause text vector");
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {&vector, 0U, std::string()};
  auto dependencies = caocao::native::dialog_pause_text_panel_dependencies();
  dependencies.lookup_container = &lookup_container;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.configure_surface = &configure_surface;
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;
  dependencies.draw_rectangle = &draw_rectangle;
  dependencies.send_window_message = &send_window_message;
  dependencies.set_text_state = &set_text_state;
  dependencies.set_text_color = &set_text_color;
  dependencies.render_text = &render_text;
  dependencies.show_cursor = &show_cursor;
  dependencies.delay = &delay;
  dependencies.action_mode = &action_mode;
  caocao::native::dialog_pause_text_panel_dependencies() = dependencies;

  std::array<std::uint8_t, 0x88> receiver{};
  receiver.fill(0xA5U);
  const auto side_offset = vector.side != 0U ? 0x2CU : 0U;
  const auto base = 0x10100000U + vector.side * 0x2000U;
  const auto header = 0x20200000U + vector.side * 0x2000U;
  store_u32(receiver.data(), side_offset + 0x1CU, base);
  store_u32(receiver.data(), side_offset + 0x20U, header);
  store_u32(receiver.data(), 0x68U, 0x00000120U);
  store_u32(receiver.data(), 0x70U, 0x00000040U);
  auto text = vector.text;
  if (text.size() < 2U) text.push_back(0U);
  caocao::native::draw_dialog_pause_text_panel(
      receiver.data(), nullptr, vector.side,
      reinterpret_cast<const std::uint16_t*>(text.data()),
      vector.use_action_mode);
  caocao::native::reset_dialog_pause_text_panel_dependencies();

  return "case=" + vector.name + " trace=" + current.trace +
      " side=" + hex32(vector.side) +
      " base=" + hex32(load_u32(receiver.data(), side_offset + 0x1CU)) +
      " header=" + hex32(load_u32(receiver.data(), side_offset + 0x20U)) +
      " first=" + hex32(text[0]) +
      " renders=" + hex32(static_cast<std::uint32_t>(current.render_call));
}

}  // namespace dialog_pause_text_panel_test_support
