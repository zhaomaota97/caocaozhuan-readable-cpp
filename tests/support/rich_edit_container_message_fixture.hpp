#pragma once

#include <caocao/native/rich_edit_container_message.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <malloc.h>
#include <sstream>
#include <string>
#include <vector>

namespace rich_edit_container_message_test_support {

struct Vector {
  std::string name;
  std::uint32_t message{};
  std::uint32_t wparam{};
  std::uint32_t notify_window{};
  std::uint32_t notify_code{};
  std::uint32_t primary_result{};
  std::uint32_t secondary_result{};
  std::uint32_t send_result{};
  std::string expected;
};

struct Context {
  const Vector* vector{};
  const void* receiver{};
  const void* notification{};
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

inline std::uint32_t receiver_offset(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t pointer_or_constant(std::uint32_t value) {
  if (value < 0x10000U) return value;
  return receiver_offset(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(value)));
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
    fields >> vector.name >> std::hex >> vector.message >> vector.wparam >>
        vector.notify_window >> vector.notify_code >>
        vector.primary_result >> vector.secondary_result >>
        vector.send_result;
    std::getline(fields, vector.expected);
    const auto first = vector.expected.find_first_not_of(" \t");
    vector.expected.erase(0, first == std::string::npos
                                 ? vector.expected.size()
                                 : first);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void __fastcall initialize(void* receiver, void*) noexcept {
  event("initialize=" + hex32(receiver_offset(receiver)));
}

inline std::uint32_t __fastcall dispatch(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  const bool primary = receiver_offset(subobject) == 0x5cU;
  event(std::string(primary ? "primary=" : "secondary=") +
        hex32(receiver_offset(subobject)) + ':' +
        hex32(receiver_offset(window)) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(pointer_or_constant(lparam)) +
        ':' + hex32(primary ? context().vector->primary_result
                            : context().vector->secondary_result));
  return primary ? context().vector->primary_result
                 : context().vector->secondary_result;
}

inline void __fastcall switch_mode(
    void* receiver, void*, std::uint32_t mode) noexcept {
  event("switch=" + hex32(receiver_offset(receiver)) + ':' +
        hex32(mode & 0xffU));
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  event("send=" + hex32(pointer_value(window)) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam) + ':' +
        hex32(context().vector->send_result));
  return static_cast<std::int32_t>(context().vector->send_result);
}

inline std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  event("end=" + hex32(receiver_offset(window)) + ':' + hex32(
      static_cast<std::uint32_t>(result)));
  return result;
}

inline caocao::native::RichEditContainerMessageDependencies dependencies() {
  return {&initialize, &dispatch, &dispatch, &switch_mode,
          &send_message, &end_dialog};
}

inline void write32(void* object, std::size_t offset,
                    std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  auto* const object = static_cast<std::uint8_t*>(
      _aligned_malloc(0x2000, 0x10000));
  if (object == nullptr) return {};
  std::memset(object, 0xa5, 0x2000);
  auto& state = context();
  state.vector = &vector;
  state.receiver = object;
  state.notification = object + 0x800U;
  state.events.clear();
  write32(object, 0x50U, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object) + 0x300U));
  auto* const notification = object + 0x800U;
  write32(notification, 0U, vector.notify_window);
  write32(notification, 8U, vector.notify_code);

  using namespace caocao::native;
  rich_edit_container_message_dependencies() = dependencies();
  const auto result = handle_rich_edit_container_message(
      object, nullptr,
      reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) +
                              0x300U),
      vector.message, vector.wparam,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(notification)));
  reset_rich_edit_container_message_dependencies();
  const auto output = state.events + "result=" + hex32(result);
  _aligned_free(object);
  return output;
}

}  // namespace rich_edit_container_message_test_support
