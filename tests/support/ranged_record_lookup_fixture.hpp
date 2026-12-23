#pragma once

#include <caocao/native/ranged_record_lookup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace ranged_record_lookup_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t count = 0U;
  std::uint32_t remaining = 0U;
  std::uint32_t value = 0U;
};

inline std::uint32_t invalid_calls = 0U;

inline void __cdecl record_invalid_parameter() noexcept {
  ++invalid_calls;
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    if (fields.size() != 4U) return {};
    vectors.push_back(
        {fields[0], parse_word(fields[1]), parse_word(fields[2]),
         parse_word(fields[3])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline void set_record(
    RangedRecord& record, std::uint32_t value, std::int32_t lower,
    std::int32_t upper) noexcept {
  record = {value, lower, upper, 0U, 0U};
}

inline std::string run(const Vector& vector) {
  std::array<RangedRecord, 8> storage{};
  RangedRecord* const records = storage.data() + 2U;
  set_record(records[-2], 0xA1A1A1A1U, -0x100, 0x100);
  set_record(records[-1], 0xB2B2B2B2U, -0x200, 0x200);
  set_record(records[0], 0xC3C3C3C3U, 0, 10);
  set_record(records[1], 0xD4D4D4D4U, 10, 20);
  set_record(records[2], 0xE5E5E5E5U, 20, 30);
  set_record(records[3], 0xF6F6F6F6U, 30, 40);
  set_record(records[4], 0x17171717U, 40, 50);
  set_record(records[5], 0x28282828U, 50, 60);
  RangedRecordTable table{0U, 1U, 2U, vector.count, records};
  std::int32_t first_index = 0x5A5A5A5AU;
  std::int32_t boundary = 0x6B6B6B6BU;
  invalid_calls = 0U;
  reset_invalid_parameter_dependencies();
  invalid_parameter_dependencies() = &record_invalid_parameter;
  RangedRecord* const result = find_ranged_record(
      &table, static_cast<std::int32_t>(vector.remaining),
      static_cast<std::int32_t>(vector.value), &first_index, &boundary);
  reset_invalid_parameter_dependencies();
  const auto expected = records + first_index;
  std::string output = vector.name;
  output.push_back(' ');
  output.append(std::to_string(invalid_calls));
  output.push_back(' ');
  output.append(hex8(static_cast<std::uint32_t>(first_index)));
  output.push_back(' ');
  output.append(hex8(static_cast<std::uint32_t>(boundary)));
  output.push_back(' ');
  output.push_back(result == expected ? '1' : '0');
  return output;
}

}  // namespace ranged_record_lookup_test_support
