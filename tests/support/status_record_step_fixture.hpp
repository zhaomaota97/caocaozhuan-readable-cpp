#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_record_step_test_support {

struct Vector {
  std::string name;
  std::uint16_t template_index = 0;
  std::uint8_t template_count = 0;
  std::uint16_t x = 0;
  std::uint16_t y = 0;
  std::uint16_t width = 0;
  std::uint16_t height = 0;
  std::uint16_t state = 0;
  std::uint16_t direction = 0;
  std::uint16_t block_offset = 0;
  std::uint16_t block_value = 0;
  std::uint8_t seed = 0;
  bool expected_return = false;
};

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
    start = end + 1U;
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
    if (columns.size() != 13U) return {};
    vectors.push_back({
        columns[0],
        static_cast<std::uint16_t>(parse_hex(columns[1])),
        static_cast<std::uint8_t>(parse_hex(columns[2])),
        static_cast<std::uint16_t>(parse_hex(columns[3])),
        static_cast<std::uint16_t>(parse_hex(columns[4])),
        static_cast<std::uint16_t>(parse_hex(columns[5])),
        static_cast<std::uint16_t>(parse_hex(columns[6])),
        static_cast<std::uint16_t>(parse_hex(columns[7])),
        static_cast<std::uint16_t>(parse_hex(columns[8])),
        static_cast<std::uint16_t>(parse_hex(columns[9])),
        static_cast<std::uint16_t>(parse_hex(columns[10])),
        static_cast<std::uint8_t>(parse_hex(columns[11])),
        parse_hex(columns[12]) != 0U,
    });
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void write_word(std::size_t offset, std::uint16_t value) {
  caocao::native::set_differential_map_grid_byte(
      offset, static_cast<std::uint8_t>(value));
  caocao::native::set_differential_map_grid_byte(
      offset + 1U, static_cast<std::uint8_t>(value >> 8U));
}

inline void prepare_map(const Vector& vector) {
  using namespace caocao::native;
  for (std::size_t index = 0; index < kMapGridStorageBytes; ++index) {
    set_differential_map_grid_byte(index, 0);
  }
  write_word(2U, 10U);
  write_word(4U, 10U);
  write_word(6U, 1U);
  if (vector.block_offset + 1U < kMapGridStorageBytes) {
    write_word(vector.block_offset, vector.block_value);
  }
}

inline std::uint32_t digest(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  prepare_map(vector);

  std::array<std::uint8_t, 0x40> record{};
  for (std::size_t index = 0; index < record.size(); ++index) {
    record[index] = static_cast<std::uint8_t>(
        vector.seed + static_cast<std::uint8_t>(index * 11U));
  }
  auto store_u16 = [&record](std::size_t offset, std::uint16_t value) {
    std::memcpy(record.data() + offset, &value, sizeof(value));
  };
  store_u16(0x04U, vector.x);
  store_u16(0x06U, vector.y);
  store_u16(0x0aU, vector.width);
  store_u16(0x0cU, vector.height);
  store_u16(0x1aU, vector.template_index);
  store_u16(0x2eU, vector.state);

  std::array<std::uint8_t, 0x100> templ{};
  templ[0] = vector.template_count;
  for (std::size_t index = 1; index < templ.size(); ++index) {
    templ[index] = static_cast<std::uint8_t>(
        vector.seed * 3U + index * 17U);
  }
  const auto* template_pointer = templ.data();
  std::memcpy(record.data() + 0x34U, &template_pointer,
              sizeof(template_pointer));

  const auto returned = advance_status_record_42a4f5(
      record.data(), nullptr, vector.direction);
  auto normalized_record = record;
  std::memset(normalized_record.data() + 0x34U, 0,
              sizeof(template_pointer));
  const std::uint8_t* stored_pointer = nullptr;
  std::memcpy(&stored_pointer, record.data() + 0x34U,
              sizeof(stored_pointer));
  return "name=" + vector.name + " returned=" +
      (returned ? std::string("1") : std::string("0")) +
      " pointer=" + (stored_pointer == template_pointer ? "1" : "0") +
      " record=" + hex32(digest(normalized_record.data(),
                                normalized_record.size())) +
      " template=" + hex32(digest(templ.data(), templ.size()));
}

}  // namespace status_record_step_test_support
