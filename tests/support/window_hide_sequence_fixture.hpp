#pragma once

#include <caocao/native/window_hide_sequence.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_hide_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t window_base = 0;
  std::intptr_t return_value = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void* window_handle(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->window_base + index * 0x10U));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  context().trace += "send:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" + hex32(message) + ":" +
      hex32(static_cast<std::uint32_t>(wparam)) + ":" +
      hex32(static_cast<std::uint32_t>(lparam)) + ";";
  return context().vector->return_value;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().trace += "show:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" +
      hex32(static_cast<std::uint32_t>(command)) + ";";
  return 1;
}

inline void __cdecl select_surface(std::int32_t index) noexcept {
  context().trace += "select:" +
      hex32(static_cast<std::uint32_t>(index)) + ";";
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window hide vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("window hide vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::string name;
    std::string base;
    std::string result;
    if (!std::getline(row, name, '\t') || !std::getline(row, base, '\t') ||
        !std::getline(row, result, '\t')) {
      throw std::runtime_error("malformed window hide vector row");
    }
    vectors.push_back({name, parse_hex(base),
                       static_cast<std::intptr_t>(parse_hex(result))});
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  reset_fixed_window_hide_dependencies();
  auto& dependencies = fixed_window_hide_dependencies();
  dependencies.window_handle = &window_handle;
  dependencies.send_message = &send_message;
  dependencies.show_window = &show_window;
  dependencies.select_surface = &select_surface;
  hide_fixed_window_sequence_4607ff();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace window_hide_sequence_test_support
