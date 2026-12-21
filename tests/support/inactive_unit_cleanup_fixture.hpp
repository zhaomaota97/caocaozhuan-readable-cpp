#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/inactive_unit_cleanup.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace inactive_unit_cleanup_test_support {

struct RecordConfiguration {
  std::uint8_t index = 0;
  std::uint8_t type = 0;
  std::uint32_t value = 0;
};

struct Vector {
  std::string name;
  std::vector<RecordConfiguration> records;
  std::string expected_events;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2) << value;
  return output.str();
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

inline std::vector<RecordConfiguration> parse_records(
    const std::string& value) {
  std::vector<RecordConfiguration> records;
  if (value.empty() || value == "-") return records;
  for (const auto& entry : split(value, ',')) {
    const auto fields = split(entry, ':');
    if (fields.size() != 3U) return {};
    records.push_back({
        static_cast<std::uint8_t>(parse_hex(fields[0])),
        static_cast<std::uint8_t>(parse_hex(fields[1])),
        parse_hex(fields[2])});
  }
  return records;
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
    if (columns.size() != 3U) return {};
    vectors.push_back({columns[0], parse_records(columns[1]),
                       columns[2] == "-" ? std::string{} : columns[2]});
  }
  return vectors;
}

inline void __fastcall trace_reset(
    void* unit_record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  const auto* const base =
      caocao::native::differential_unit_record_4b2c50(0U);
  const auto index = static_cast<std::size_t>(
      static_cast<const std::uint8_t*>(unit_record) - base) / 0x24U;
  context().events += "reset=" + hex2(static_cast<std::uint32_t>(index)) +
                      ':' + hex32(first) + ':' + hex32(second) + ';';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::seed_differential_unit_records_4b2c50(0U);
  for (const auto& configuration : vector.records) {
    auto* const record = caocao::native::differential_unit_record_4b2c50(
        configuration.index);
    if (record == nullptr) continue;
    record[0x0C] = configuration.type;
    std::memcpy(record + 0x10U, &configuration.value,
                sizeof(configuration.value));
  }
  caocao::native::inactive_unit_cleanup_dependencies() = {
      &trace_reset,
  };
  caocao::native::cleanup_inactive_units_44cc03();
  caocao::native::reset_inactive_unit_cleanup_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace inactive_unit_cleanup_test_support
