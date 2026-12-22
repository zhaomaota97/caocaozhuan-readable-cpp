#pragma once

#include <caocao/native/dialog_pause_reveal.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_reveal_test_support {

struct Vector {
  std::string name;
  std::uint32_t active;
  std::uint32_t side;
  std::uint8_t icon_index;
  std::uint32_t record_x;
  std::uint32_t bitmap_y;
  std::uint32_t action;
};

struct Context {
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
  auto& trace = context().trace;
  trace += "lookup=" + hex_pointer(container) + ':' + hex32(offset) +
      ':' + hex32(first) + ':' + hex32(count) + ';';
  return reinterpret_cast<std::uintptr_t>(container) == 0x004AAB80U
      ? 0x11110000U + offset
      : 0x22220000U + offset;
}

inline void __cdecl magnify_bitmap(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  context().trace += "magnify=" + hex_pointer(pixels) + ':' +
      hex_pointer(output) + ':' + hex32(width) + ':' + hex32(height) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t mode) noexcept {
  context().trace += "surface=" + hex32(surface) + ':' + hex32(color) +
      ':' + hex32(mode) + ';';
}

inline void __cdecl copy_bytes(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  context().trace += "copy=" + hex_pointer(source) + ':' +
      hex_pointer(destination) + ':' + hex32(bytes) + ';';
}

inline void __cdecl tint_bitmap(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t shade) noexcept {
  context().trace += "tint=" + hex_pointer(pixels) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(shade) + ';';
}

inline void __fastcall blit_bitmap(
    void* receiver, void*, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap_header) noexcept {
  const auto header_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(bitmap_header) -
      reinterpret_cast<std::uintptr_t>(receiver));
  context().trace += "blit=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex_pointer(pixels) + ':' + hex32(header_offset) + ';';
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline void __fastcall dispatch_action(
    void*, void*, std::uint32_t side,
    std::uint32_t action) noexcept {
  context().trace += "dispatch=" + hex32(side) + ':' + hex32(action) + ';';
}

inline void __fastcall finish_transition(
    void*, void*, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t first) noexcept {
  context().trace += "finish=" + hex32(side) + ':' + hex32(first) + ':' +
      hex32(text != nullptr ? text[0] : 0U) + ':' +
      hex32(text != nullptr ? text[1] : 0U) + ';';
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
    std::string active;
    std::string side;
    std::string icon_index;
    std::string record_x;
    std::string bitmap_y;
    std::string action;
    row >> vector.name >> active >> side >> icon_index >> record_x >>
        bitmap_y >> action;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.active = std::stoul(active, nullptr, 16);
    vector.side = std::stoul(side, nullptr, 16);
    vector.icon_index = static_cast<std::uint8_t>(
        std::stoul(icon_index, nullptr, 16));
    vector.record_x = std::stoul(record_x, nullptr, 16);
    vector.bitmap_y = std::stoul(bitmap_y, nullptr, 16);
    vector.action = std::stoul(action, nullptr, 16);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& trace = context().trace;
  trace.clear();
  auto dependencies = caocao::native::dialog_pause_reveal_dependencies();
  dependencies.lookup_container = &lookup_container;
  dependencies.magnify_bitmap = &magnify_bitmap;
  dependencies.configure_surface = &configure_surface;
  dependencies.copy_bytes = &copy_bytes;
  dependencies.tint_bitmap = &tint_bitmap;
  dependencies.blit_bitmap = &blit_bitmap;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait_for_deadline = &wait_for_deadline;
  dependencies.dispatch_action = &dispatch_action;
  dependencies.finish_transition = &finish_transition;
  caocao::native::dialog_pause_reveal_dependencies() = dependencies;

  std::array<std::uint8_t, 0x90> receiver{};
  receiver.fill(0xA5U);
  store_u32(receiver.data(), 0U, vector.active);
  const auto record_offset = vector.side != 0U ? 0x30U : 4U;
  auto* const record = receiver.data() + record_offset;
  record[0x0DU] = vector.icon_index;
  store_u32(record, 0x20U, vector.record_x);
  store_u32(receiver.data(), 0x80U, vector.bitmap_y);
  const std::uint16_t text[] = {0x1234U, 0x5678U, 0U};
  caocao::native::reveal_dialog_pause_panel(
      receiver.data(), nullptr, vector.side, text, vector.action);
  caocao::native::reset_dialog_pause_reveal_dependencies();

  return "case=" + vector.name + " trace=" + trace +
      "active=" + hex32(load_u32(receiver.data(), 0U)) +
      " sideflag=" + hex32(record[0x0CU]) +
      " icon=" + hex32(record[0x0DU]) +
      " recordx=" + hex32(load_u32(record, 0x20U)) +
      " bitmapy=" + hex32(load_u32(receiver.data(), 0x80U));
}

}  // namespace dialog_pause_reveal_test_support
