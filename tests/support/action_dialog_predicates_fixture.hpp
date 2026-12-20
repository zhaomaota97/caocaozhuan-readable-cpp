#pragma once

#include <caocao/native/action_dialog_predicates.hpp>
#include <caocao/native/action_equipment_panel.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_dialog_predicates_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::int32_t left;
  std::int32_t right;
  std::int32_t mode;
  std::uint8_t record_byte;
  std::uint32_t record_dword4;
  std::uint8_t field_0e_left;
  std::uint8_t field_0e_right;
  std::uint8_t field_0f_left;
  std::uint8_t field_0f_right;
  std::uint32_t predicate;
  std::int32_t action_index;
};

struct Context {
  const Vector* vector;
  std::array<std::uint8_t, 8> record;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline const std::uint8_t* __fastcall lookup_record(
    void*, void*, std::int32_t action_index) noexcept {
  auto& current = context();
  current.trace += "lookup=" + hex32(static_cast<std::uint32_t>(action_index)) +
                   ';';
  return current.record.data();
}

inline std::uint8_t nested_state_is_not_three(const void* address) noexcept {
  auto& current = context();
  current.trace += "predicate=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(address))) + ';';
  return static_cast<std::uint8_t>(current.vector->predicate);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open predicate vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 13U) {
      throw std::runtime_error("malformed predicate vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.left = static_cast<std::int32_t>(number(2));
    vector.right = static_cast<std::int32_t>(number(3));
    vector.mode = static_cast<std::int32_t>(number(4));
    vector.record_byte = static_cast<std::uint8_t>(number(5));
    vector.record_dword4 = number(6);
    vector.field_0e_left = static_cast<std::uint8_t>(number(7));
    vector.field_0e_right = static_cast<std::uint8_t>(number(8));
    vector.field_0f_left = static_cast<std::uint8_t>(number(9));
    vector.field_0f_right = static_cast<std::uint8_t>(number(10));
    vector.predicate = number(11);
    vector.action_index = static_cast<std::int32_t>(number(12));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  std::size_t table_size = 0;
  auto* const table =
      caocao::native::differential_action_equipment_table_4af4c0(table_size);
  std::vector<std::uint8_t> previous(table, table + table_size);
  std::fill(table, table + table_size, 0U);
  const auto set_record = [table](std::int32_t index, std::uint8_t field_e,
                                  std::uint8_t field_f) {
    table[static_cast<std::uint32_t>(index) * 0x46U + 0x0eU] = field_e;
    table[static_cast<std::uint32_t>(index) * 0x46U + 0x0fU] = field_f;
  };
  set_record(vector.left, vector.field_0e_left, vector.field_0f_left);
  set_record(vector.right, vector.field_0e_right, vector.field_0f_right);

  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.record.fill(0U);
  current.record[0] = vector.record_byte;
  std::memcpy(current.record.data() + 4U, &vector.record_dword4,
              sizeof(vector.record_dword4));
  caocao::native::action_dialog_predicate_dependencies() = {
      &lookup_record,
      &nested_state_is_not_three,
  };

  std::uint32_t result = 0;
  if (vector.operation == 0x4653a9U) {
    result = static_cast<std::uint32_t>(
        caocao::native::compare_action_state_values_4653a9(
            nullptr, nullptr, vector.left, vector.right, vector.mode));
  } else if (vector.operation == 0x467146U) {
    result = caocao::native::action_record_is_selectable_467146(
        nullptr, nullptr, vector.action_index);
  } else {
    throw std::runtime_error("unknown predicate operation");
  }
  caocao::native::reset_action_dialog_predicate_dependencies();

  const auto output = "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + current.trace +
      " record=" + hex32(crc32(current.record.data(), current.record.size())) +
      " equipment=" + hex32(crc32(table, table_size));
  std::copy(previous.begin(), previous.end(), table);
  return output;
}

}  // namespace action_dialog_predicates_test_support
