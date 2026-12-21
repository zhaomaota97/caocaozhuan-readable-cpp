#pragma once

#include <caocao/native/action_tile_sound.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_tile_sound_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{};
  std::uint32_t coordinates{};
  std::uint8_t action_code{};
  std::int32_t expected_sound{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action tile sound vectors");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 5U) {
      throw std::runtime_error("bad action tile sound vector");
    }
    Vector value;
    value.name = fields[0];
    value.selector = parse_u32(fields[1]);
    value.coordinates = parse_u32(fields[2]);
    value.action_code = static_cast<std::uint8_t>(parse_u32(fields[3]));
    value.expected_sound = fields[4] == "none"
        ? -1
        : static_cast<std::int32_t>(parse_u32(fields[4]));
    vectors.push_back(value);
  }
  return vectors;
}

inline std::uint8_t __cdecl action_code(
    const std::uint8_t* coordinates) noexcept {
  const auto packed = static_cast<std::uint32_t>(coordinates[0]) |
      (static_cast<std::uint32_t>(coordinates[1]) << 8U);
  context().trace += "action=" + hex(packed, 4) + ';';
  return context().vector->action_code;
}

inline void __fastcall play_sound(
    void* state, std::int32_t sound, std::int32_t restart) noexcept {
  context().trace += "sound=" +
      hex(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(state)), 8) +
      ':' + hex(static_cast<std::uint32_t>(sound), 2) + ':' +
      hex(static_cast<std::uint32_t>(restart), 8) + ';';
}

inline std::string run(const Vector& vector) {
  context() = Context{&vector, {}};
  auto& deps = caocao::native::action_tile_sound_dependencies();
  deps.action_code_at_tile = &action_code;
  deps.play_sound_reset = &play_sound;
  caocao::native::play_action_tile_sound_43f38b(
      vector.selector, vector.coordinates);
  return "name=" + vector.name + " trace=" + context().trace;
}

}  // namespace action_tile_sound_test_support
