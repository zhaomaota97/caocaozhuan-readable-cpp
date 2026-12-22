#pragma once

#include <caocao/native/native_window_procedures.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace native_window_procedures_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t window;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t default_result;
  std::uint32_t game_result;
};

struct Context {
  const Vector* vector;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uintptr_t __stdcall default_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  current.trace += "default=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) +
      ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return current.vector->default_result;
}

inline std::uintptr_t __cdecl game_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  current.trace += "game=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) +
      ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return current.vector->game_result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open window proc vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 8U) {
      throw std::runtime_error("malformed window proc vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    vectors.push_back({
        fields[0], number(1), number(2), number(3), number(4), number(5),
        number(6), number(7)});
  }
  return vectors;
}

inline std::uintptr_t invoke(const Vector& vector) {
  const auto window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      vector.window));
  const auto wparam = static_cast<std::uintptr_t>(vector.wparam);
  const auto lparam = static_cast<std::intptr_t>(vector.lparam);
  switch (vector.operation) {
    case 0x00460295U: return caocao::native::window_proc_invoke_slot_1(
        window, vector.message, wparam, lparam);
    case 0x004602e0U: return caocao::native::window_proc_invoke_slot_2(
        window, vector.message, wparam, lparam);
    case 0x0046032bU: return caocao::native::window_proc_invoke_slot_3(
        window, vector.message, wparam, lparam);
    case 0x00460376U: return caocao::native::window_proc_invoke_slot_4(
        window, vector.message, wparam, lparam);
    case 0x00460511U: return caocao::native::window_proc_invoke_slot_5(
        window, vector.message, wparam, lparam);
    case 0x0046055cU: return caocao::native::window_proc_invoke_slot_6(
        window, vector.message, wparam, lparam);
    case 0x004605a7U: return caocao::native::window_proc_invoke_slot_7(
        window, vector.message, wparam, lparam);
    case 0x004605f2U: return caocao::native::window_proc_invoke_slot_8(
        window, vector.message, wparam, lparam);
    case 0x0046063dU: return caocao::native::window_proc_invoke_slot_9(
        window, vector.message, wparam, lparam);
    case 0x00460688U: return caocao::native::window_proc_invoke_slot_10(
        window, vector.message, wparam, lparam);
    case 0x004606d3U: return caocao::native::window_proc_invoke_slot_11(
        window, vector.message, wparam, lparam);
    case 0x0046071eU: return caocao::native::window_proc_invoke_slot_12(
        window, vector.message, wparam, lparam);
    case 0x00460769U: return caocao::native::window_proc_invoke_slot_13(
        window, vector.message, wparam, lparam);
    case 0x004607b4U: return caocao::native::window_proc_invoke_slot_14(
        window, vector.message, wparam, lparam);
    default: throw std::runtime_error("unknown window procedure operation");
  }
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  caocao::native::native_window_procedure_dependencies() = {
      &default_window_proc,
      &game_window_proc,
  };
  const auto result = invoke(vector);
  caocao::native::reset_native_window_procedure_dependencies();
  return "name=" + vector.name + " ret=" +
      hex32(static_cast<std::uint32_t>(result)) + " trace=" + current.trace;
}

}  // namespace native_window_procedures_test_support
