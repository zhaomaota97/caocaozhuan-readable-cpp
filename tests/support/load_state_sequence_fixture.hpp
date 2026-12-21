#pragma once

#include <caocao/native/load_state_sequence.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace load_state_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode = 0;
  std::uint32_t load_result = 0;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    if (!(row >> vector.name >> std::hex >> vector.mode >> vector.load_result)) {
      continue;
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t __cdecl read_mode() noexcept {
  context().events += "mode:" + hex32(context().vector->mode) + ';';
  return static_cast<std::uint8_t>(context().vector->mode);
}

inline std::uint32_t __cdecl load_dialog() noexcept {
  context().events += "load;";
  return context().vector->load_result;
}

inline void __cdecl enable_menu(std::uint32_t value) noexcept {
  context().events += "menu:" + hex32(value) + ';';
}

inline void __fastcall clear_status(void* object, void*) noexcept {
  context().events += "clear:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ';';
}

inline void __cdecl release_and_fade() noexcept {
  context().events += "fade;";
}

inline void __fastcall close_status(void* object, void*) noexcept {
  context().events += "close:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ';';
}

inline void __fastcall store_condition(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "store:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(value) + ';';
}

inline caocao::native::LoadStateSequenceDependencies dependencies() {
  return {
      &read_mode,
      &load_dialog,
      &enable_menu,
      &clear_status,
      &release_and_fade,
      &close_status,
      &store_condition,
  };
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  caocao::native::reset_load_state_sequence_dependencies();
  caocao::native::load_state_sequence_dependencies() = dependencies();
  const auto result = caocao::native::finish_load_state_41a3f9();
  caocao::native::reset_load_state_sequence_dependencies();
  return "name=" + input.name + " events=" + current.events + "result=" +
      hex32(result);
}

}  // namespace load_state_sequence_test_support
