#pragma once

#include <caocao/native/map_configuration_command.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_configuration_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t first = 0;
  std::uint32_t second = 0;
  std::uint32_t third = 0;
  std::uint32_t fourth = 0;
  std::uint32_t fifth = 0;
  std::uint32_t configuration_mode = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> columns;
    std::size_t start = 0;
    std::size_t column = 0;
    while (column < columns.size()) {
      const auto end = line.find('\t', start);
      columns[column++] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1;
    }
    if (column != columns.size()) return {};
    vectors.push_back({
        columns[0], parse_hex(columns[1]), parse_hex(columns[2]),
        parse_hex(columns[3]), parse_hex(columns[4]), parse_hex(columns[5]),
        parse_hex(columns[6]), columns[7]});
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void*, void*, std::uint32_t selector) noexcept {
  auto& current = context();
  const auto& vector = *current.vector;
  std::uint32_t value = 0;
  switch (selector) {
    case 2U: value = vector.first; break;
    case 4U:
      value = current.events.find("select:00000004:") == std::string::npos
                  ? vector.second : vector.third;
      break;
    case 0x2bU: value = vector.fourth; break;
    case 0x0dU: value = vector.fifth; break;
    default: value = 0x7fffffffU; break;
  }
  current.events += "select:" + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline bool __cdecl configuration_byte_is_three() noexcept {
  auto& current = context();
  current.events += "config:" + hex32(current.vector->configuration_mode) + ';';
  return current.vector->configuration_mode != 0U;
}

inline std::uint32_t __cdecl create_record(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t template_index) noexcept {
  context().events += "create:" + hex32(identifier) + ':' + hex32(x) + ':' +
      hex32(y) + ':' + hex32(field_08) + ':' + hex32(field_0a) + ':' +
      hex32(template_index) + ';';
  return 0xffffU;
}

inline std::int32_t __fastcall place_identity(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  const auto receiver_value = reinterpret_cast<std::uintptr_t>(receiver);
  context().events += std::string("place:") +
      (receiver_value == 0x004b5df0U ? "4b5df0" : hex32(receiver_value)) +
      ':' + hex32(identity) + ':' + hex32(x) + ':' + hex32(y) + ';';
  return 0;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  auto& hooks = map_configuration_command_dependencies();
  hooks = {&read_selector, &configuration_byte_is_three, &create_record,
           &place_identity};
  const auto result = configure_map_from_selector_stream(nullptr);
  reset_map_configuration_command_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace map_configuration_command_test_support
