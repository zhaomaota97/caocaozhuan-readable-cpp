#pragma once

#include <caocao/native/settings_dialog.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_mode_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam{0};
  std::uint32_t dispatch_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::uint8_t* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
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
  return static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(pointer) - context().receiver);
}

inline void __fastcall set_mode(
    void* receiver, void*, std::uint32_t mode) noexcept {
  context().events += "mode=" + hex32(offset32(receiver)) + ':' +
      hex32(mode) + ';';
}

inline std::uint32_t __fastcall dispatch_base(
    void* receiver, void*, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  context().events += "dispatch=" + hex32(offset32(receiver)) + ':' +
      hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return context().vector->dispatch_result;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes,
                           std::size_t count) noexcept {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  std::array<std::uint8_t, 0x40> receiver;
  receiver.fill(0xa5U);
  std::array<void*, 2> vtable = {nullptr, &dispatch_base};
  const auto vtable_address = vtable.data();
  std::memcpy(receiver.data(), &vtable_address, sizeof(vtable_address));
  auto& current = context();
  current.vector = &vector;
  current.receiver = receiver.data();
  current.events.clear();
  using namespace caocao::native;
  settings_mode_command_dependencies() = {&set_mode};
  const auto result = dispatch_settings_mode_command(
      receiver.data(), nullptr, vector.message, vector.wparam, vector.lparam);
  reset_settings_mode_command_dependencies();
  current.events += "return=" + hex32(result) + ';';
  return {current.events, fnv1a(receiver.data() + 4U, receiver.size() - 4U)};
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string message;
    std::string wparam;
    std::string lparam;
    std::string dispatch_result;
    fields >> vector.name >> message >> wparam >> lparam >> dispatch_result;
    vector.message = parse_hex(message);
    vector.wparam = parse_hex(wparam);
    vector.lparam = parse_hex(lparam);
    vector.dispatch_result = parse_hex(dispatch_result);
    result.push_back(vector);
  }
  return result;
}

}  // namespace settings_mode_command_test_support
