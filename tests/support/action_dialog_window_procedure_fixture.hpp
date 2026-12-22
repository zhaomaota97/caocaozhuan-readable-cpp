#pragma once

#include <caocao/native/action_dialog_window_procedure.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <malloc.h>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_window_procedure_test_support {

struct Vector {
  std::string name;
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam_offset{0};
  std::uint32_t front_result{0};
  std::uint32_t back_result{0};
  bool capture_matches{false};
  std::uint32_t hit_result{0};
  std::uint32_t paint_result{0};
  std::uint32_t sizing_result{0};
  std::uint32_t begin_result{0};
  std::uint32_t update_result{0};
  std::uint32_t send_result{0};
  std::uint32_t notify_code{0};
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

inline std::uint32_t offset32(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void* pointer_at(std::uint32_t offset) {
  if (offset == 0U) return nullptr;
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(context().receiver) + offset);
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
    std::array<std::string, 13> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.message = parse_hex(values[0]);
    vector.wparam = parse_hex(values[1]);
    vector.lparam_offset = parse_hex(values[2]);
    vector.front_result = parse_hex(values[3]);
    vector.back_result = parse_hex(values[4]);
    vector.capture_matches = parse_hex(values[5]) != 0U;
    vector.hit_result = parse_hex(values[6]);
    vector.paint_result = parse_hex(values[7]);
    vector.sizing_result = parse_hex(values[8]);
    vector.begin_result = parse_hex(values[9]);
    vector.update_result = parse_hex(values[10]);
    vector.send_result = parse_hex(values[11]);
    vector.notify_code = parse_hex(values[12]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t pointer_or_constant(std::uint32_t value) {
  if (value < 0x10000U) return value;
  return offset32(reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)));
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline void __fastcall initialize(void* receiver, void*) noexcept {
  event("initialize=" + hex32(offset32(receiver)));
}

inline std::uint32_t __fastcall dispatch_window(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  const auto offset = offset32(subobject);
  const auto result = offset == 0x0cU ? context().vector->front_result
                                      : context().vector->back_result;
  event("window=" + hex32(offset) + ':' + hex32(offset32(window)) + ':' +
        hex32(message) + ':' + hex32(wparam) + ':' +
        hex32(pointer_or_constant(lparam)) + ':' + hex32(result));
  return result;
}

inline void __fastcall prepare(void* subobject, void*, void* value) noexcept {
  event("prepare=" + hex32(offset32(subobject)) + ':' + hex32(offset32(value)));
}

inline void __fastcall store(void* subobject, void*, std::uint32_t value) noexcept {
  event("store=" + hex32(offset32(subobject)) + ':' + hex32(value));
}

inline void __fastcall finish(void* subobject, void*) noexcept {
  event("finish=" + hex32(offset32(subobject)));
}

inline void __fastcall close(void* receiver, void*, std::uint8_t mode) noexcept {
  event("close=" + hex32(offset32(receiver)) + ':' + hex32(mode));
}

inline std::uint32_t __fastcall begin_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept {
  event("begin-mouse=" + hex32(offset32(subobject)) + ':' + hex32(argument) +
        ':' + hex32(low_parameter & 0xffffU));
  return context().vector->begin_result;
}

inline void __cdecl reset() noexcept {
  event("reset");
}

inline std::uint32_t __fastcall paint(
    void* subobject, void*, std::uint32_t lparam) noexcept {
  const auto lparam_pointer = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(lparam));
  event("paint=" + hex32(offset32(subobject)) + ':' +
        hex32(offset32(lparam_pointer)));
  return context().vector->paint_result;
}

inline std::uint32_t __fastcall sizing(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  event("sizing=" + hex32(offset32(subobject)) + ':' + hex32(wparam) + ':' +
        hex32(offset32(reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(lparam)))));
  return context().vector->sizing_result;
}

inline void __fastcall step(void* subobject, void*, std::int32_t delta) noexcept {
  event("step=" + hex32(offset32(subobject)) + ':' + hex32(
      static_cast<std::uint32_t>(delta)));
}

inline void __fastcall notify(
    void* subobject, void*, std::uint32_t code, void* window) noexcept {
  event("notify=" + hex32(offset32(subobject)) + ':' + hex32(code) + ':' +
        hex32(offset32(window)));
}

inline std::uint32_t __fastcall update_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept {
  event("update-mouse=" + hex32(offset32(subobject)) + ':' +
        hex32(argument) + ':' + hex32(low_parameter & 0xffffU));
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
  event("hit=" + hex32(offset32(subobject)));
  return static_cast<std::uint8_t>(context().vector->hit_result);
}

inline void __fastcall decrement(void* subobject, void*) noexcept {
  event("decrement=" + hex32(offset32(subobject)));
}

inline std::uint32_t __fastcall color(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  event("color=" + hex32(offset32(subobject)) + ':' + hex32(wparam) + ':' +
        hex32(offset32(reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(lparam)))));
  return 1;
}

inline void __fastcall left_up(void* subobject, void*, std::uint8_t selection) noexcept {
  event("left-up=" + hex32(offset32(subobject)) + ':' + hex32(selection));
}

inline void __fastcall right_up(void* subobject, void*, std::uint8_t selection) noexcept {
  event("right-up=" + hex32(offset32(subobject)) + ':' + hex32(selection));
}

inline std::uintptr_t __stdcall send(
    void* window, std::uint32_t message, std::uintptr_t,
    std::intptr_t) noexcept {
  event("send=" + hex32(offset32(window)) + ':' + hex32(message));
  return context().vector->send_result;
}

inline std::intptr_t __stdcall end_dialog(void* window, std::intptr_t result) noexcept {
  event("end-dialog=" + hex32(offset32(window)) + ':' +
        hex32(static_cast<std::uint32_t>(result)));
  return result;
}

inline caocao::native::ActionDialogWindowProcedureDependencies dependencies() {
  return {&initialize,
          &dispatch_window,
          &prepare,
          &store,
          &finish,
          &close,
          &begin_mouse,
          &reset,
          &paint,
          &sizing,
          &step,
          &notify,
          &update_mouse,
          &get_capture,
          &increment,
          &hit_test,
          &decrement,
          &color,
          &left_up,
          &right_up,
          &send,
          &end_dialog};
}

inline void write32(std::uint8_t* object, std::size_t offset,
                    std::uint32_t value) {
  object[offset] = static_cast<std::uint8_t>(value);
  object[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline Output run(const Vector& vector) {
  auto* const object = static_cast<std::uint8_t*>(_aligned_malloc(0x5000, 0x10000));
  if (object == nullptr) return {};
  std::memset(object, 0xa5, 0x5000);
  auto& state = context();
  state.vector = &vector;
  state.receiver = object;
  state.events.clear();
  const auto window = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object) + 0x300U);
  write32(object, 0U, window);
  write32(object, 4U, window);
  write32(object, 0x400U,
          static_cast<std::uint32_t>(
              reinterpret_cast<std::uintptr_t>(object) + 0x800U));
  write32(object, 0x408U, vector.notify_code);
  const auto lparam = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object) + vector.lparam_offset);
  using namespace caocao::native;
  action_dialog_window_procedure_dependencies() = dependencies();
  const auto result = action_dialog_window_procedure_46aa02(
      object, nullptr, pointer_at(0x300U), vector.message, vector.wparam,
      vector.message == 0x4eU ? static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object) + 0x400U)
                              : lparam);
  reset_action_dialog_window_procedure_dependencies();
  Output output{state.events, result};
  _aligned_free(object);
  return output;
}

}  // namespace action_dialog_window_procedure_test_support
