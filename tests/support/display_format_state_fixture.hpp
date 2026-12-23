#pragma once

#include <caocao/native/display_format_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace display_format_state_test_support {

struct Vector {
  std::string name;
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t pair_value;
};

struct Context {
  const Vector* vector = nullptr;
  std::map<std::uintptr_t, std::uint32_t> state;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::uint32_t hex_value(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 4> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(start, separator - start);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    result.push_back({fields[0], hex_value(fields[1]),
                      hex_value(fields[2]), hex_value(fields[3])});
  }
  return result;
}

inline void __cdecl initialize_surfaces() noexcept {
  context().trace += "surfaces;";
}

inline void __cdecl read_dimensions(
    std::uint32_t* width, std::uint32_t* height) noexcept {
  *width = context().vector->width;
  *height = context().vector->height;
  context().trace += "dimensions=" + hex32(*width) + ':' + hex32(*height) + ';';
}

inline void* __fastcall initialize_pair(
    std::uint32_t* pair, void*, std::uint32_t value) noexcept {
  (void)value;
  pair[0] = context().vector->pair_value;
  pair[1] = context().vector->pair_value;
  context().trace += "pair=" + hex32(context().vector->pair_value) + ';';
  return pair;
}

inline void __cdecl set_surface_mode(std::uint32_t value) noexcept {
  context().trace += "mode=" + hex32(value) + ';';
}

inline void __cdecl store_global(
    std::uintptr_t address, std::uint32_t value) noexcept {
  context().state[address] = value;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.state.clear();
  current.trace.clear();
  display_format_state_dependencies() = {
      &initialize_surfaces,
      &read_dimensions,
      &initialize_pair,
      &set_surface_mode,
      &store_global,
  };
  initialize_display_format_state();
  reset_display_format_state_dependencies();

  constexpr std::array<std::uintptr_t, 13> addresses = {
      0x004BCC38U, 0x004BCC08U, 0x004BCC0CU, 0x004BCC20U,
      0x004BCC24U, 0x004BCC28U, 0x004BCC2CU, 0x004BCC1CU,
      0x004BCC18U, 0x0048ECE0U, 0x004BCC3CU, 0x004BCC34U,
      0x004BCC30U};
  std::string state;
  current.state[0x004BCC08U] = vector.pair_value;
  current.state[0x004BCC0CU] = vector.pair_value;
  for (const auto address : addresses) {
    state += hex32(address) + ':' + hex32(current.state[address]) + ';';
  }
  return vector.name + '|' + current.trace + "state=" + state;
}

}  // namespace display_format_state_test_support
