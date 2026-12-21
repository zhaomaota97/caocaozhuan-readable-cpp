#pragma once

#include <caocao/native/action_mode_choice.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_mode_choice_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode{};
  std::uint8_t initial{};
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
  if (!stream) throw std::runtime_error("cannot open action mode vectors");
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
    if (fields.size() != 3U) {
      throw std::runtime_error("bad action mode vector");
    }
    vectors.push_back(Vector{
        fields[0],
        parse_u32(fields[1]),
        static_cast<std::uint8_t>(parse_u32(fields[2])),
    });
  }
  return vectors;
}

inline std::uint32_t* __fastcall reset(void*, void*) noexcept {
  context().trace += "reset;";
  return reinterpret_cast<std::uint32_t*>(0x12345678U);
}

inline std::uint32_t __cdecl title(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  context().trace += "title=" + hex(mode, 8) + ":format=" +
      hex(arguments[0], 8) + ":value=" + hex(arguments[1], 8) + ';';
  return 1;
}

inline std::string run(const Vector& vector) {
  context() = Context{};
  std::array<std::uint8_t, 8> object{};
  object[5] = vector.initial;
  auto& deps = caocao::native::action_mode_choice_dependencies();
  deps.reset_selected_record = &reset;
  deps.run_title_action = &title;
  caocao::native::choose_action_mode_43fbd0(
      object.data(), nullptr, vector.mode);
  return "name=" + vector.name + " trace=" + context().trace +
      "field5=" + hex(object[5], 2);
}

}  // namespace action_mode_choice_test_support
