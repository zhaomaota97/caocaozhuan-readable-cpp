#pragma once

#include <caocao/native/action_chance.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_chance_test_support {
namespace detail {

constexpr std::uint32_t kClassStride = 0x3CU;
constexpr std::uint32_t kClassTableRows = 0x100U;
constexpr std::uint32_t kUnitRecordSize = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t first_class = 0;
  std::uint32_t second_class = 0;
  std::uint32_t tile_code = 0;
  std::uint32_t table_value = 0;
};

struct State {
  const Vector* vector = nullptr;
  const void* unit_record = nullptr;
  std::uint32_t class_call = 0;
  std::array<std::uint8_t, kClassTableRows * kClassStride> table{};
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    result.push_back(text.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-chance vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("action-chance vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 6U) {
      throw std::runtime_error("malformed action-chance row: " + line);
    }
    vectors.push_back({
        fields[0], parse_number(fields[1]), parse_number(fields[2]),
        parse_number(fields[3]), parse_number(fields[4]),
        parse_number(fields[5])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline std::uint32_t __fastcall hook_unit_class(
    const void* unit_record, void*) noexcept {
  if (unit_record != active->unit_record) return 0xDEADBEEFU;
  const auto value = active->class_call++ == 0U
      ? active->vector->first_class : active->vector->second_class;
  event("class:" + hex8(static_cast<std::uint8_t>(value)));
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __cdecl hook_tile_action_code(
    const std::uint8_t* coordinates) noexcept {
  const auto* const expected = static_cast<const std::uint8_t*>(
      active->unit_record) + 6U;
  if (coordinates != expected) return 0xEEU;
  const auto value = static_cast<std::uint8_t>(active->vector->tile_code);
  event("tile:" + hex8(value));
  return value;
}

inline void install_dependencies() {
  using namespace caocao::native;
  reset_action_chance_dependencies();
  auto& hooks = action_chance_dependencies();
  hooks.unit_class = &hook_unit_class;
  hooks.tile_action_code = &hook_tile_action_code;
  hooks.class_table = active->table.data();
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  state.table.fill(0xA5U);
  const auto second_class =
      static_cast<std::uint8_t>(vector.second_class);
  const auto tile_code = static_cast<std::uint8_t>(vector.tile_code);
  state.table[static_cast<std::uint32_t>(second_class) *
                  detail::kClassStride +
              tile_code] = static_cast<std::uint8_t>(vector.table_value);

  std::array<std::uint8_t, detail::kUnitRecordSize> unit{};
  state.unit_record = unit.data();
  detail::install_dependencies();
  const auto result = unit_chance_stat_43f84d(unit.data(), nullptr);

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_chance_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_chance_test_support
