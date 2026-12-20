#pragma once

#include <caocao/native/window_message_dispatch.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_message_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t message = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
};

struct Context {
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) throw std::runtime_error("cannot open dispatch vectors");
  std::string line;
  if (std::getline(stream, line).fail()) {
    throw std::runtime_error("dispatch vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 4U) throw std::runtime_error("bad dispatch vector");
    vectors.push_back(
        {fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
         parse_hex(fields[3])});
  }
  return vectors;
}

inline void __fastcall base_entry(
    void*, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().events += "base=" + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(lparam) + ';';
}

inline void __fastcall notify_entry(
    void*, void*, std::uint32_t first, std::uint32_t second) noexcept {
  context().events += "notify=" + hex32(first) + ':' +
      hex32(second) + ';';
}

inline void __fastcall mouse_entry(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  const auto high_matches =
      (x & 0xffff0000U) ==
              (static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(object)) &
               0xffff0000U)
          ? '1'
          : '0';
  context().events += "mouse=" + hex32(x & 0xffffU) + ':' +
      hex32(y) + ":hi=" + high_matches + ';';
}

inline void __fastcall command_entry(
    void*, void*, std::uint32_t identifier,
    std::uint32_t code) noexcept {
  context().events += "command=" + hex32(identifier) + ':' +
      hex32(code) + ';';
}

inline std::string run(const Vector& vector) {
  std::array<void*, 16> vtable{};
  vtable[0x04U / 4U] = reinterpret_cast<void*>(&base_entry);
  vtable[0x28U / 4U] = reinterpret_cast<void*>(&notify_entry);
  vtable[0x2cU / 4U] = reinterpret_cast<void*>(&mouse_entry);
  vtable[0x30U / 4U] = reinterpret_cast<void*>(&command_entry);
  caocao::native::WindowMessageDispatchObject object{vtable.data()};
  context().events.clear();
  caocao::native::dispatch_window_message_470686(
      &object, nullptr, vector.message, vector.wparam, vector.lparam);
  return "name=" + vector.name + " events=" + context().events;
}

}  // namespace window_message_dispatch_test_support
