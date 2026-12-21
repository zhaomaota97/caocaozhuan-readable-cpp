#pragma once

#include <caocao/native/unit_status_transfer.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_status_transfer_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint8_t seed = 0;
  std::uint8_t destination_fill = 0;
  bool expected_return = false;
};

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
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

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto columns = split(line, '\t');
    if (columns.size() != 5U) return {};
    vectors.push_back({columns[0], parse_hex(columns[1]),
                       static_cast<std::uint8_t>(parse_hex(columns[2])),
                       static_cast<std::uint8_t>(parse_hex(columns[3])),
                       parse_hex(columns[4]) != 0U});
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x40> source{};
  std::array<std::uint8_t, 0x40> destination{};
  destination.fill(vector.destination_fill);
  for (std::size_t index = 0; index < source.size(); ++index) {
    source[index] = static_cast<std::uint8_t>(
        vector.seed + static_cast<std::uint8_t>(index * 13U));
  }

  bool returned_correctly = false;
  if (vector.operation == 0x0042A5C3U) {
    const auto* const returned = caocao::native::unpack_unit_status_42a5c3(
        destination.data(), nullptr,
        reinterpret_cast<const std::uint16_t*>(source.data()));
    returned_correctly = returned ==
        reinterpret_cast<const std::uint16_t*>(source.data()) + 0x12;
  } else {
    const auto* const returned = caocao::native::pack_unit_status_42a766(
        source.data(), nullptr,
        reinterpret_cast<std::uint16_t*>(destination.data()));
    returned_correctly = returned ==
        reinterpret_cast<const std::uint16_t*>(destination.data()) + 0x12;
  }

  return "name=" + vector.name + " returned=" +
      (returned_correctly ? std::string("1") : std::string("0")) +
      " destination=" + hex_bytes(destination.data(), destination.size()) +
      " source=" + hex_bytes(source.data(), source.size());
}

}  // namespace unit_status_transfer_test_support
