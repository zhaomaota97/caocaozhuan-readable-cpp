#pragma once

#include <caocao/native/action_dialog_window_routing.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_window_routing_test_support {

struct Vector {
  std::string name;
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t primary_result{0};
  std::uint32_t secondary_result{0};
  std::uint32_t source{0};
  std::uint32_t marker{0};
  std::int32_t send_result{0};
};

struct Output {
  std::string events;
  std::uint32_t result{0};
  std::uint32_t state{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t offset = 0;
    while (true) {
      const auto tab = line.find('\t', offset);
      fields.push_back(line.substr(offset, tab - offset));
      if (tab == std::string::npos) break;
      offset = tab + 1;
    }
    if (fields.size() != 8U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.message = parse_hex(fields[1]);
    vector.wparam = parse_hex(fields[2]);
    vector.primary_result = parse_hex(fields[3]);
    vector.secondary_result = parse_hex(fields[4]);
    vector.source = parse_hex(fields[5]);
    vector.marker = parse_hex(fields[6]);
    vector.send_result = static_cast<std::int32_t>(parse_hex(fields[7]));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;
inline std::uint32_t receiver_base = 0;

inline void append(const std::string& text) { events += text + ';'; }

inline std::uint32_t normalized_lparam(const void* lparam) {
  return current->message == 0x4eU ? current->source
      : static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(lparam));
}

inline void __fastcall initialize(void*, void*) noexcept {
  append("initialize");
}

inline std::int32_t __fastcall dispatch(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, void* lparam) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(subobject) - receiver_base);
  const bool primary = offset == 0x0cU;
  const auto result = static_cast<std::int32_t>(
      primary ? current->primary_result : current->secondary_result);
  append(std::string(primary ? "primary:" : "secondary:") + hex32(offset) +
         ':' + hex32(message) + ':' +
         hex32(static_cast<std::uint32_t>(wparam)) + ':' +
         hex32(normalized_lparam(lparam)) + ":window=" +
         hex32(static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(window))) + ":result=" +
         hex32(static_cast<std::uint32_t>(result)));
  return result;
}

inline void __fastcall store(
    void* subobject, void*, std::uint32_t value) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(subobject) - receiver_base);
  append("store:" + hex32(offset) + ':' + hex32(value - receiver_base));
}

inline void __fastcall toggle(
    void*, void*, std::uint32_t mode) noexcept {
  append("toggle:" + hex32(mode));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  append("send:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)));
  return current->send_result;
}

inline std::int32_t __stdcall end_dialog(
    void* dialog, std::int32_t result) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(dialog) - receiver_base);
  append("end:" + hex32(offset) + ':' +
      hex32(static_cast<std::uint32_t>(result)));
  return 1;
}

inline caocao::native::ActionDialogWindowRoutingDependencies dependencies() {
  return {&initialize, &dispatch, &dispatch, &store, &toggle, &send_message,
          &end_dialog};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  current = &vector;
  events.clear();
  alignas(8) std::array<std::uint8_t, 0x700> receiver;
  receiver.fill(0xa5U);
  receiver_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver.data()));
  const auto dialog = static_cast<std::uint32_t>(receiver_base + 0x20U);
  const std::uint32_t primary_vtable = 0x7100000cU;
  const std::uint32_t secondary_vtable = 0x710006a0U;
  std::memcpy(receiver.data(), &dialog, sizeof(dialog));
  std::memcpy(receiver.data() + 0x0c, &primary_vtable,
              sizeof(primary_vtable));
  std::memcpy(receiver.data() + 0x6a0, &secondary_vtable,
              sizeof(secondary_vtable));

  alignas(8) std::array<std::uint8_t, 0x10> lparam{};
  const auto source = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.source));
  std::memcpy(lparam.data(), &source, sizeof(source));
  std::memcpy(lparam.data() + 8, &vector.marker, sizeof(vector.marker));
  void* const lparam_value = vector.message == 0x4eU
      ? lparam.data()
      : reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(0x13572468U));

  using namespace caocao::native;
  action_dialog_window_routing_dependencies() = dependencies();
  const auto result = route_action_dialog_window_message_46b7ce(
      receiver.data(), nullptr, reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(0x51000000U)),
      vector.message, static_cast<std::uintptr_t>(vector.wparam),
      lparam_value);
  reset_action_dialog_window_routing_dependencies();
  return {events, result,
          fnv1a(receiver.data() + 4, receiver.size() - 4)};
}

}  // namespace action_dialog_window_routing_test_support
