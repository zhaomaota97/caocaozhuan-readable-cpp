#pragma once

#include <caocao/native/unit_position_marker.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_position_marker_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t record_seed = 0U;
  std::uint32_t unit_index = 0U;
  std::uint32_t x = 0U;
  std::uint32_t y = 0U;
  std::string expected;
};

struct Context {
  void* record = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = columns[1];
    vector.record_seed = parse_hex(columns[2]);
    vector.unit_index = parse_hex(columns[3]);
    vector.x = parse_hex(columns[4]);
    vector.y = parse_hex(columns[5]);
    vector.expected = columns[6];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline void __cdecl write_occupancy(
    const std::uint8_t* coordinate, std::uint8_t unit_index) noexcept {
  const auto* const record = static_cast<const std::uint8_t*>(context().record);
  const auto label = coordinate == record + 6 ? "coordinate" : "other";
  trace("write:" + std::string(label) + ':' + hex32(unit_index) + ':' +
        hex32(coordinate[0]) + ':' + hex32(coordinate[1]));
}

inline void __fastcall refresh_action_map(void* receiver, void*) noexcept {
  trace(std::string("refresh:") +
        (receiver == context().record ? "record" : "other"));
}

inline caocao::native::UnitPositionMarkerDependencies dependencies() {
  return {&write_occupancy, &refresh_action_map};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> record;
  record.fill(static_cast<std::uint8_t>(vector.record_seed));
  record[4] = static_cast<std::uint8_t>(vector.unit_index);
  record[6] = static_cast<std::uint8_t>(vector.x);
  record[7] = static_cast<std::uint8_t>(vector.y);
  auto& current = context();
  current.record = record.data();
  current.events.clear();

  caocao::native::unit_position_marker_dependencies() = dependencies();
  if (vector.operation == "refresh") {
    caocao::native::refresh_unit_position_marker(record.data(), nullptr);
  } else if (vector.operation == "clear") {
    caocao::native::clear_unit_position_marker(record.data(), nullptr);
  } else {
    throw std::runtime_error("unknown unit position marker operation");
  }
  caocao::native::reset_unit_position_marker_dependencies();

  return "name=" + vector.name + " record=" +
         hex_bytes(record.data(), record.size()) + " events=" +
         current.events;
}

}  // namespace unit_position_marker_test_support
