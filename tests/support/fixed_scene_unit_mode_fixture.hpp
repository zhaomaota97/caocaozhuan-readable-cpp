#pragma once

#include <caocao/native/fixed_scene_unit_mode.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace fixed_scene_unit_mode_test_support {

struct UnitConfiguration {
  std::uint8_t index = 0;
  std::uint8_t type = 0;
  std::uint32_t identity = 0;
};

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint8_t receiver_state = 0;
  std::vector<UnitConfiguration> configurations;
  std::vector<std::uint32_t> query_results;
  std::uint32_t fallback_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::size_t query_index = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& value, char delimiter) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= value.size()) {
    const auto end = value.find(delimiter, start);
    fields.push_back(value.substr(start, end == std::string::npos
                                             ? std::string::npos
                                             : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

inline std::vector<UnitConfiguration> parse_configurations(
    const std::string& value) {
  std::vector<UnitConfiguration> configurations;
  if (value.empty()) return configurations;
  for (const auto& entry : split(value, ',')) {
    const auto fields = split(entry, ':');
    if (fields.size() != 3U) return {};
    configurations.push_back({
        static_cast<std::uint8_t>(parse_hex(fields[0])),
        static_cast<std::uint8_t>(parse_hex(fields[1])),
        parse_hex(fields[2])});
  }
  return configurations;
}

inline std::vector<std::uint32_t> parse_hex_sequence(
    const std::string& value) {
  std::vector<std::uint32_t> sequence;
  if (value.empty()) return sequence;
  for (const auto& entry : split(value, ',')) sequence.push_back(parse_hex(entry));
  return sequence;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto columns = split(line, '\t');
    if (columns.size() != 6U) return {};
    vectors.push_back({columns[0],
                       parse_hex(columns[1]),
                       static_cast<std::uint8_t>(parse_hex(columns[2])),
                       parse_configurations(columns[3]),
                       parse_hex_sequence(columns[4]),
                       parse_hex(columns[5])});
  }
  return vectors;
}

inline std::uint32_t next_query_result() {
  auto& current = context();
  if (current.query_index < current.vector->query_results.size()) {
    return current.vector->query_results[current.query_index++];
  }
  return 0;
}

inline std::uint32_t __fastcall query_identity(
    void* receiver, void*, std::uint32_t identity) noexcept {
  auto& current = context();
  const auto object = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto result = next_query_result();
  current.events += "query=0044f7d0:object=" + hex32(object) +
                    ":identity=" + hex32(identity) +
                    ":result=" + hex32(result) + ';';
  return result;
}

inline std::uint32_t __fastcall query_secondary_identity(
    void* receiver, void*, std::uint32_t identity) noexcept {
  auto& current = context();
  const auto object = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto result = next_query_result();
  current.events += "query=0044f860:object=" + hex32(object) +
                    ":identity=" + hex32(identity) +
                    ":result=" + hex32(result) + ';';
  return result;
}

inline void __fastcall set_mode_five(
    void* receiver, void*, std::uint32_t value) noexcept {
  const auto object = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  context().events += "set=0044f840:object=" + hex32(object) +
                      ":value=" + hex32(value) + ';';
}

inline void __fastcall set_mode_six(
    void* receiver, void*, std::uint32_t value) noexcept {
  const auto object = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  context().events += "set=0044f880:object=" + hex32(object) +
                      ":value=" + hex32(value) + ';';
}

inline std::uint8_t __fastcall evaluate_area_mode(
    void*, void*, std::uint32_t mode, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t maximum_x,
    std::uint32_t maximum_y) noexcept {
  auto& current = context();
  const auto result = current.vector->fallback_result;
  current.events += "area=0044c8e6:mode=" + hex32(mode) +
                    ":second=" + hex32(second) +
                    ":third=" + hex32(third) +
                    ":fourth=" + hex32(fourth) +
                    ":max_x=" + hex32(maximum_x) +
                    ":max_y=" + hex32(maximum_y) +
                    ":result=" + hex32(result) + ';';
  return static_cast<std::uint8_t>(result);
}

inline void install_dependencies() {
  caocao::native::fixed_scene_unit_mode_dependencies() = {
      &query_identity,
      &set_mode_five,
      &query_secondary_identity,
      &set_mode_six,
      &evaluate_area_mode,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.query_index = 0;
  caocao::native::seed_differential_unit_records_4b2c50(0U);
  for (const auto& configuration : vector.configurations) {
    auto* const record = caocao::native::differential_unit_record_4b2c50(
        configuration.index);
    if (record == nullptr) continue;
    std::memcpy(record, &configuration.identity, sizeof(configuration.identity));
    record[0x0C] = configuration.type;
  }
  std::array<std::uint8_t, 8> receiver{};
  receiver[1] = vector.receiver_state;
  install_dependencies();
  const auto result = vector.operation == 0x0044C658U
                          ? caocao::native::evaluate_fixed_scene_unit_mode_44c658(
                                receiver.data(), nullptr)
                          : caocao::native::evaluate_fixed_scene_secondary_mode_44c74d(
                                receiver.data(), nullptr);
  caocao::native::reset_fixed_scene_unit_mode_dependencies();
  return "name=" + vector.name + " return=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace fixed_scene_unit_mode_test_support
