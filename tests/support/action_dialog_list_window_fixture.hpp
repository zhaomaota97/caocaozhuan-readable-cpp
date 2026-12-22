#pragma once

#include <caocao/native/action_dialog_list_window.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <malloc.h>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_list_window_test_support {

struct Vector {
  std::string name;
  std::uint32_t message{};
  std::uint32_t wparam{};
  std::uint32_t lparam{};
  std::uint32_t primary_result{};
  bool capture_matches{};
  std::uint32_t hit_result{};
  std::uint32_t begin_result{};
  std::uint32_t paint_result{};
  std::uint32_t sizing_result{};
  std::uint32_t update_result{};
  std::string expected;
};

struct Context {
  const Vector* vector{};
  const void* receiver{};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t offset32(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint32_t pointer_or_constant(std::uint32_t value) {
  if (context().vector->message == 0x20U ||
      context().vector->message == 0x200U) {
    return value;
  }
  if (value < 0x10000U) return value;
  return offset32(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(value)));
}

inline void* pointer_at(std::uint32_t offset) {
  if (offset == 0U) return nullptr;
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(context().receiver) + offset);
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::array<std::string, 10> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.message = parse_hex(values[0]);
    vector.wparam = parse_hex(values[1]);
    vector.lparam = parse_hex(values[2]);
    vector.primary_result = parse_hex(values[3]);
    vector.capture_matches = parse_hex(values[4]) != 0U;
    vector.hit_result = parse_hex(values[5]);
    vector.begin_result = parse_hex(values[6]);
    vector.paint_result = parse_hex(values[7]);
    vector.sizing_result = parse_hex(values[8]);
    vector.update_result = parse_hex(values[9]);
    std::getline(fields, vector.expected);
    const auto first = vector.expected.find_first_not_of(" \t");
    vector.expected.erase(0, first == std::string::npos
                                 ? vector.expected.size()
                                 : first);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t __fastcall dispatch_primary(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  event("window=" + hex32(offset32(subobject)) + ':' +
        hex32(offset32(window)) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(pointer_or_constant(lparam)) + ':' +
        hex32(context().vector->primary_result));
  return context().vector->primary_result;
}

inline void __fastcall finalize(void* receiver, void*) noexcept {
  event("finalize=" + hex32(offset32(receiver)));
}

inline std::uint32_t __fastcall begin_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low, std::uint32_t high) noexcept {
  event("begin-mouse=" + hex32(offset32(subobject)) + ':' +
        hex32(argument) + ':' + hex32(low & 0xffffU) + ':' +
        hex32(high & 0xffffU));
  return context().vector->begin_result;
}

inline void __cdecl reset() noexcept {
  event("reset");
}

inline void __fastcall store(void* subobject, void*, std::uint32_t value) noexcept {
  event("store-parent=" + hex32(offset32(subobject)) + ':' + hex32(value));
}

inline void __fastcall step(void* subobject, void*, std::int32_t delta) noexcept {
  event("step=" + hex32(offset32(subobject)) + ':' + hex32(
      static_cast<std::uint32_t>(delta)));
}

inline std::intptr_t __stdcall end_dialog(void* window, std::intptr_t result) noexcept {
  event("end-dialog=" + hex32(offset32(window)) + ':' + hex32(
      static_cast<std::uint32_t>(result)));
  return result;
}

inline void __fastcall notify(
    void* subobject, void*, std::uint32_t code, void* window) noexcept {
  event("notify=" + hex32(offset32(subobject)) + ':' + hex32(code) + ':' +
        hex32(offset32(window)));
}

inline std::uint32_t __fastcall paint(
    void* subobject, void*, std::uint32_t lparam) noexcept {
  event("paint=" + hex32(offset32(subobject)) + ':' +
        hex32(pointer_or_constant(lparam)));
  return context().vector->paint_result;
}

inline std::uint32_t __fastcall sizing(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  event("sizing=" + hex32(offset32(subobject)) + ':' + hex32(wparam) + ':' +
        hex32(pointer_or_constant(lparam)));
  return context().vector->sizing_result;
}

inline std::uint32_t __fastcall update_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low, std::uint32_t high) noexcept {
  event("update-mouse=" + hex32(offset32(subobject)) + ':' +
        hex32(argument) + ':' + hex32(low & 0xffffU) + ':' +
        hex32(high & 0xffffU));
  return context().vector->update_result;
}

inline void* __stdcall get_capture() noexcept {
  event("get-capture");
  return pointer_at(context().vector->capture_matches ? 0x300U : 0x380U);
}

inline void __fastcall increment(void* subobject, void*) noexcept {
  event("increment=" + hex32(offset32(subobject)));
}

inline std::uint8_t __fastcall hit_test(void* subobject, void*) noexcept {
  event("hit-test=" + hex32(offset32(subobject)));
  return static_cast<std::uint8_t>(context().vector->hit_result);
}

inline void __fastcall left_up(
    void* subobject, void*, std::uint8_t selection) noexcept {
  event("left-up=" + hex32(offset32(subobject)) + ':' + hex32(selection));
}

inline void __fastcall right_up(
    void* subobject, void*, std::uint8_t selection) noexcept {
  event("right-up=" + hex32(offset32(subobject)) + ':' + hex32(selection));
}

inline void __fastcall decrement(void* subobject, void*) noexcept {
  event("decrement=" + hex32(offset32(subobject)));
}

inline std::uint32_t __fastcall color(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  event("color=" + hex32(offset32(subobject)) + ':' + hex32(wparam) + ':' +
        hex32(pointer_or_constant(lparam)));
  return 1U;
}

inline caocao::native::ActionDialogListWindowDependencies dependencies() {
  return {&dispatch_primary,
          &finalize,
          &begin_mouse,
          &reset,
          &store,
          &step,
          &end_dialog,
          &notify,
          &paint,
          &sizing,
          &update_mouse,
          &get_capture,
          &increment,
          &hit_test,
          &left_up,
          &right_up,
          &decrement,
          &color};
}

inline void write32(std::uint8_t* object, std::size_t offset,
                    std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  auto* const object = static_cast<std::uint8_t*>(
      _aligned_malloc(0x2000, 0x10000));
  if (object == nullptr) return {};
  std::memset(object, 0xa5, 0x2000);
  auto& state = context();
  state.vector = &vector;
  state.receiver = object;
  state.events.clear();
  const auto window = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object) + 0x300U);
  write32(object, 0U, window);
  write32(object, 8U, 0U);
  write32(object, 0x6a0U, 0U);
  using namespace caocao::native;
  action_dialog_list_window_dependencies() = dependencies();
  const auto result = handle_action_dialog_list_message(
      object, nullptr, pointer_at(0x300U), vector.message, vector.wparam,
      vector.message == 0x20U || vector.message == 0x200U
          ? vector.lparam
          : static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(object) + vector.lparam));
  reset_action_dialog_list_window_dependencies();
  const auto output = state.events + "result=" + hex32(result);
  _aligned_free(object);
  return output;
}

}  // namespace action_dialog_list_window_test_support
