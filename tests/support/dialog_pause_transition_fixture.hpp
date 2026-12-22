#pragma once

#include <caocao/native/dialog_pause_transition.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_transition_test_support {

struct Vector {
  std::string name;
  std::uint32_t left;
  std::uint32_t right;
  std::uint32_t top;
  std::uint32_t bottom;
  std::uint32_t secondary_left;
  std::uint32_t secondary_top;
  std::uint8_t state_byte;
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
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

inline void add(Context& current, const char* name) {
  current.trace += name;
  current.trace.push_back(';');
}

inline void add_value(Context& current, const char* name,
                      std::uint32_t value) {
  current.trace += name;
  current.trace += hex32(value);
  current.trace.push_back(';');
}

inline void* __fastcall construct_resource(void*, void*) noexcept {
  add(context(), "construct");
  return nullptr;
}

inline std::uint32_t __fastcall close_resource(void*) noexcept {
  add(context(), "close");
  return 1U;
}

inline std::uint32_t __fastcall destroy_resource(void*) noexcept {
  add(context(), "destroy");
  return 1U;
}

inline void __cdecl retain_frame() noexcept {
  add(context(), "retain");
}

inline void __cdecl release_frame() noexcept {
  add(context(), "release");
}

inline void __fastcall draw_background(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style, std::uint32_t mode) noexcept {
  auto& current = context();
  current.trace += "background=" + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ':' + hex32(style) +
      ':' + hex32(mode) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  auto& current = context();
  current.trace += "surface=" + hex32(state) + ':' + hex32(color) +
      ':' + hex32(tail) + ';';
}

inline void __cdecl draw_line(
    std::int32_t x1, std::int32_t y1, std::int32_t x2,
    std::int32_t y2, std::uint32_t pattern) noexcept {
  auto& current = context();
  current.trace += "line=" + hex32(static_cast<std::uint32_t>(x1)) +
      ':' + hex32(static_cast<std::uint32_t>(y1)) + ':' +
      hex32(static_cast<std::uint32_t>(x2)) + ':' +
      hex32(static_cast<std::uint32_t>(y2)) + ':' +
      hex32(pattern) + ';';
}

inline std::uint32_t __fastcall forward_audio(
    void*, void*, std::uint32_t track) noexcept {
  add_value(context(), "audio", track);
  return 0U;
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  add_value(context(), "deadline", amount);
}

inline void __cdecl wait_for_deadline() noexcept {
  add(context(), "wait");
}

inline void __fastcall draw_record(
    void*, void*, std::uint32_t side, std::uint32_t shade) noexcept {
  add_value(context(), "record", side);
  add_value(context(), "shade", shade);
}

inline void __fastcall draw_panel(
    void*, void*, std::uint32_t side, std::uint32_t state) noexcept {
  add_value(context(), "panel", side);
  add_value(context(), "panel-state", state);
}

inline void __fastcall draw_centered_label(void*, void*) noexcept {
  add(context(), "label");
}

inline bool __fastcall load_resource(
    void*, void*, const char* path) noexcept {
  auto& current = context();
  current.trace += "load=";
  current.trace += path;
  current.trace.push_back(';');
  return true;
}

inline std::uint32_t __fastcall lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(container));
  auto& current = context();
  current.trace += "lookup=" + hex32(address) + ':' + hex32(offset) +
      ':' + hex32(first) + ':' + hex32(count) + ';';
  return address == 0x004AAB68U ? 0x12340000U : 0x56780000U;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, std::uint8_t* output) noexcept {
  auto& current = context();
  current.trace += "decode=" + hex32(static_cast<std::uint32_t>(index)) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(output))) + ';';
  return 0x100U;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "draw=" + hex32(static_cast<std::uint32_t>(x)) +
      ':' + hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(width) + ':' + hex32(static_cast<std::uint32_t>(height)) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ';';
}

inline void __cdecl capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "capture=" + hex32(static_cast<std::uint32_t>(x)) +
      ':' + hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(width) + ':' + hex32(static_cast<std::uint32_t>(height)) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ';';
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
    std::string left;
    std::string right;
    std::string top;
    std::string bottom;
    std::string secondary_left;
    std::string secondary_top;
    std::string state;
    row >> vector.name >> left >> right >> top >> bottom >>
        secondary_left >> secondary_top >> state;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.left = std::stoul(left, nullptr, 16);
    vector.right = std::stoul(right, nullptr, 16);
    vector.top = std::stoul(top, nullptr, 16);
    vector.bottom = std::stoul(bottom, nullptr, 16);
    vector.secondary_left = std::stoul(secondary_left, nullptr, 16);
    vector.secondary_top = std::stoul(secondary_top, nullptr, 16);
    vector.state_byte = static_cast<std::uint8_t>(
        std::stoul(state, nullptr, 16));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {&vector, std::string()};
  caocao::native::global_state_4b0770()[4] = vector.state_byte;

  auto dependencies = caocao::native::dialog_pause_transition_dependencies();
  dependencies.construct_resource = &construct_resource;
  dependencies.close_resource = &close_resource;
  dependencies.destroy_resource = &destroy_resource;
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;
  dependencies.draw_background = &draw_background;
  dependencies.configure_primary_surface = &configure_surface;
  dependencies.draw_line = &draw_line;
  dependencies.forward_audio = &forward_audio;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait_for_deadline = &wait_for_deadline;
  dependencies.draw_record = &draw_record;
  dependencies.draw_panel = &draw_panel;
  dependencies.draw_centered_label = &draw_centered_label;
  dependencies.load_resource = &load_resource;
  dependencies.lookup_container = &lookup_container;
  dependencies.decode_resource = &decode_resource;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.capture_bitmap = &capture_bitmap;
  caocao::native::dialog_pause_transition_dependencies() = dependencies;

  std::array<std::uint8_t, 0x88> receiver{};
  receiver.fill(0xA5U);
  store_u32(receiver.data(), 0x68U, vector.left);
  store_u32(receiver.data(), 0x6CU, vector.right);
  store_u32(receiver.data(), 0x70U, vector.top);
  store_u32(receiver.data(), 0x74U, vector.bottom);
  store_u32(receiver.data(), 0x78U, vector.secondary_left);
  store_u32(receiver.data(), 0x80U, vector.secondary_top);
  caocao::native::run_dialog_pause_transition(receiver.data(), nullptr);
  caocao::native::reset_dialog_pause_transition_dependencies();

  return "case=" + vector.name + " trace=" + current.trace +
      "field64=" + hex32(receiver[0x64]) +
      " field68=" + hex32(load_u32(receiver.data(), 0x68U)) +
      " field6c=" + hex32(load_u32(receiver.data(), 0x6CU)) +
      " field70=" + hex32(load_u32(receiver.data(), 0x70U)) +
      " field74=" + hex32(load_u32(receiver.data(), 0x74U)) +
      " field78=" + hex32(load_u32(receiver.data(), 0x78U)) +
      " field80=" + hex32(load_u32(receiver.data(), 0x80U));
}

}  // namespace dialog_pause_transition_test_support
