#pragma once

#include <caocao/native/action_dialog_mouse.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_mouse_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation{0};
  std::uint32_t parameter{0};
  std::uint32_t receiver28{0};
  std::uint32_t window{0};
  std::uint32_t style{0};
  std::uint32_t parent{0};
  std::uint32_t parent_style{0};
  std::uint32_t owner_result{0};
  std::uint32_t hit_result{0};
  bool capture_matches{false};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t result{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::array<std::string, 10> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.operation = parse_hex(values[0]);
    vector.parameter = parse_hex(values[1]);
    vector.receiver28 = parse_hex(values[2]);
    vector.window = parse_hex(values[3]);
    vector.style = parse_hex(values[4]);
    vector.parent = parse_hex(values[5]);
    vector.parent_style = parse_hex(values[6]);
    vector.owner_result = parse_hex(values[7]);
    vector.hit_result = parse_hex(values[8]);
    vector.capture_matches = parse_hex(values[9]) != 0U;
    vectors.push_back(vector);
  }
  return vectors;
}

inline void* pointer_at(std::uint32_t offset) {
  if (offset == 0U) return nullptr;
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(context().receiver) + offset);
}

inline std::uint32_t offset32(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  const auto& vector = *context().vector;
  const auto offset = offset32(window);
  std::uint32_t style = 0;
  if (offset == vector.window) {
    style = vector.style;
  } else if (offset == vector.parent) {
    style = vector.parent_style;
  }
  context().events += "style=" + hex32(offset) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' + hex32(style) + ';';
  return static_cast<std::int32_t>(style);
}

inline void* __stdcall get_parent(void* window) noexcept {
  const auto& vector = *context().vector;
  const auto offset = offset32(window);
  const auto parent = offset == vector.window ? vector.parent : 0U;
  context().events += "parent=" + hex32(offset) + ':' + hex32(parent) + ';';
  return pointer_at(parent);
}

inline void* __cdecl find_dialog_owner(std::int32_t window) noexcept {
  const auto owner = context().vector->owner_result == 0U ? 0U : 0x2000U;
  const auto window_pointer = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(window)));
  context().events += "owner=" + hex32(offset32(window_pointer)) + ':' +
      hex32(owner) + ';';
  return pointer_at(owner);
}

inline std::uint8_t __fastcall hit_test_controls(void*, void*) noexcept {
  const auto hit = static_cast<std::uint8_t>(context().vector->hit_result);
  context().events += "hit=" + hex32(hit) + ';';
  return hit;
}

inline void __fastcall invoke_selection(
    void* receiver, void*, std::uint8_t selection) noexcept {
  context().events += "virtual=" + hex32(offset32(receiver)) + ':' +
      hex32(selection) + ';';
}

inline void* __stdcall get_capture() noexcept {
  const auto& vector = *context().vector;
  const auto captured = vector.capture_matches ? vector.window : 0x1800U;
  context().events += "get-capture=" + hex32(captured) + ';';
  return pointer_at(captured);
}

inline void* __stdcall set_capture(void* window) noexcept {
  context().events += "set-capture=" + hex32(offset32(window)) + ';';
  return window;
}

inline std::int32_t __stdcall release_capture() noexcept {
  context().events += "release-capture;";
  return 1;
}

inline caocao::native::ActionDialogMouseDependencies dependencies() {
  return {&get_window_long, &get_parent, &find_dialog_owner,
          &hit_test_controls, &invoke_selection, &get_capture,
          &set_capture, &release_capture};
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) =
      reinterpret_cast<std::uintptr_t>(object.data()) + vector.window;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x2cU) = vector.receiver28;

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_mouse_dependencies() = dependencies();
  std::uint32_t result = 0;
  if (vector.operation == 0U) {
    result = can_begin_action_dialog_mouse_46a77f(object.data(), nullptr);
  } else if (vector.operation == 1U) {
    result = begin_action_dialog_mouse_46a7e8(
        object.data(), nullptr, 0xdeadbeefU, vector.parameter);
  } else {
    result = update_action_dialog_mouse_46a852(
        object.data(), nullptr, 0xdeadbeefU, vector.parameter);
  }
  reset_action_dialog_mouse_dependencies();
  return {state.events, result};
}

}  // namespace action_dialog_mouse_test_support
