#pragma once

#include <caocao/native/status_record_word_accessors.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_record_word_accessors_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint16_t state = 0U;
  std::uint16_t field_04 = 0U;
  std::uint16_t field_06 = 0U;
  std::uint16_t field_0a = 0U;
  std::uint16_t field_0c = 0U;
  std::uint16_t write_first = 0U;
  std::uint16_t write_2c = 0U;
  std::uint16_t write_state = 0U;
  std::uint8_t pattern = 0U;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex4(std::uint16_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(4) << std::hex
         << value;
  return output.str();
}

inline void write_word(std::array<std::uint8_t, 0x40>& record,
                       std::size_t offset, std::uint16_t value) {
  record[offset] = static_cast<std::uint8_t>(value);
  record[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
}

inline std::uint32_t digest(const std::array<std::uint8_t, 0x40>& record) {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : record) hash = (hash ^ byte) * 16777619U;
  return hash;
}

inline std::string describe_read(std::uint32_t result, void* record) {
  const auto pointer = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const bool high_matches =
      (result & 0xffff0000U) == (pointer & 0xffff0000U);
  return hex4(static_cast<std::uint16_t>(result)) + '/' +
         (high_matches ? '1' : '0');
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 10U) return {};
    vectors.push_back({
        fields[0],
        static_cast<std::uint16_t>(parse_hex(fields[1])),
        static_cast<std::uint16_t>(parse_hex(fields[2])),
        static_cast<std::uint16_t>(parse_hex(fields[3])),
        static_cast<std::uint16_t>(parse_hex(fields[4])),
        static_cast<std::uint16_t>(parse_hex(fields[5])),
        static_cast<std::uint16_t>(parse_hex(fields[6])),
        static_cast<std::uint16_t>(parse_hex(fields[7])),
        static_cast<std::uint16_t>(parse_hex(fields[8])),
        static_cast<std::uint8_t>(parse_hex(fields[9])),
    });
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x40> record{};
  record.fill(vector.pattern);
  write_word(record, 0x30U, vector.state);
  write_word(record, 0x04U, vector.field_04);
  write_word(record, 0x06U, vector.field_06);
  write_word(record, 0x0aU, vector.field_0a);
  write_word(record, 0x0cU, vector.field_0c);

  auto* const pointer = record.data();
  const auto state = read_status_record_state(pointer);
  const auto field_04 = read_status_record_field_04(pointer);
  const auto field_06 = read_status_record_field_06(pointer);
  const auto field_0a = read_status_record_field_0a(pointer);
  const auto field_0c = read_status_record_field_0c(pointer);

  write_status_record_first_word(pointer, vector.write_first);
  write_status_record_field_2c(pointer, vector.write_2c);
  write_status_record_state(pointer, vector.write_state);

  std::ostringstream output;
  output << vector.name
         << " ret30=" << describe_read(state, pointer)
         << " ret04=" << describe_read(field_04, pointer)
         << " ret06=" << describe_read(field_06, pointer)
         << " ret0a=" << describe_read(field_0a, pointer)
         << " ret0c=" << describe_read(field_0c, pointer)
         << " digest=" << hex8(digest(record));
  return output.str();
}

}  // namespace status_record_word_accessors_test_support
