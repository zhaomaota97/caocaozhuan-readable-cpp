#pragma once

#include <caocao/native/hex_map_surface.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace hex_map_surface_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t state_byte = 0U;
  std::uint32_t allocator_null = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  const void* state = nullptr;
  std::string trace;
  std::array<std::uint8_t, 0x640> buffer{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(2) << std::hex
         << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uintptr_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << (value & 0xFFFFFFFFU);
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 3U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2])});
  }
  return vectors;
}

inline void __fastcall rebuild(void* receiver, void*) noexcept {
  const auto state = static_cast<std::uint8_t*>(receiver);
  context().trace += "rebuild:";
  context().trace += receiver == context().state ? "MATCH" : "MISMATCH";
  context().trace += ":" + hex8(state[0]) + "/";
}

inline void* __fastcall allocate(
    void* receiver, void*, std::uint32_t requested, std::uint32_t second,
    std::uint32_t third) noexcept {
  context().trace += "alloc:" +
      hex32(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
      hex8(requested >> 8) + hex8(requested) + ":" + hex8(second) +
      ":" + hex8(third) + "/";
  return context().vector->allocator_null == 0U
      ? context().buffer.data() : nullptr;
}

inline void __cdecl fill(
    void* buffer, std::uint32_t count, std::uint32_t value) noexcept {
  auto& current = context();
  current.trace += "fill:";
  if (buffer == nullptr) current.trace += "NULL";
  else if (buffer == current.buffer.data()) current.trace += "BUFFER";
  else current.trace += "MISMATCH";
  current.trace += ":" + hex8(count >> 8) + hex8(count) + ":" +
      hex8(value) + "/";
  if (buffer != nullptr) {
    auto* const bytes = static_cast<std::uint8_t*>(buffer);
    for (std::uint32_t index = 0U; index < count; ++index) {
      bytes[index] = static_cast<std::uint8_t>(value);
    }
  }
}

inline void __cdecl refresh() noexcept {
  context().trace += "refresh/";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.buffer.fill(0U);
  std::uint8_t state[1] = {
      static_cast<std::uint8_t>(vector.state_byte)};
  current.state = state;

  reset_hex_map_surface_dependencies();
  hex_map_surface_dependencies() = {
      &rebuild,
      &allocate,
      &fill,
      &refresh,
  };
  initialize_hex_map_surface(state);
  current.trace += "filled:" +
      (vector.allocator_null == 0U
           ? hex8(current.buffer.front()) + ":" +
               hex8(current.buffer.back())
           : std::string("NULL")) + "/";
  reset_hex_map_surface_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  return output;
}

}  // namespace hex_map_surface_test_support
