#pragma once

#include <caocao/native/action_tile_sound.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_pointer_sound_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{};
};

struct Context {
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
  if (!stream) throw std::runtime_error("cannot open action pointer vectors");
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
    if (fields.size() != 2U) {
      throw std::runtime_error("bad action pointer sound vector");
    }
    vectors.push_back(Vector{fields[0], parse_u32(fields[1])});
  }
  return vectors;
}

inline void __cdecl dispatch(
    std::uint32_t selector, std::uint32_t coordinates) noexcept {
  context().trace += "dispatch=" + hex(selector & 0xffU, 2) + ':' +
      hex(coordinates & 0xffffU, 4) + ';';
}

inline std::string run(const Vector& vector) {
  context() = Context{};
  auto& deps = caocao::native::action_pointer_sound_dependencies();
  deps.dispatch_action_sound = &dispatch;
  caocao::native::play_action_sound_43f4d3(vector.selector);
  return "name=" + vector.name + " trace=" + context().trace;
}

}  // namespace action_pointer_sound_test_support
