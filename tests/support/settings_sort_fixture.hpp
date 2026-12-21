#pragma once

#include <caocao/native/settings_sort.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_sort_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t index = 0;
  std::uint32_t kind = 0;
  std::uint32_t window = 0;
  std::uint32_t left_unit = 0;
  std::uint32_t right_unit = 0;
  std::uint32_t mode = 0;
  std::uint32_t send_result = 0;
  std::uint32_t item_parameter = 0;
  std::uint32_t left_id = 0;
  std::uint32_t right_id = 0;
  std::uint32_t left_rank = 0;
  std::uint32_t right_rank = 0;
  std::uint32_t left_byte_2c = 0;
  std::uint32_t right_byte_2c = 0;
  std::uint32_t left_byte_2d = 0;
  std::uint32_t right_byte_2d = 0;
  std::uint32_t left_field_10 = 0;
  std::uint32_t right_field_10 = 0;
  std::uint32_t left_field_14 = 0;
  std::uint32_t right_field_14 = 0;
  std::array<std::uint32_t, 7> left_scores{};
  std::array<std::uint32_t, 7> right_scores{};
  std::array<std::uint32_t, 5> left_stats{};
  std::array<std::uint32_t, 5> right_stats{};
};

inline const Vector* current = nullptr;
inline std::string events;
inline const std::uint8_t* record_base = nullptr;
inline const std::uint8_t* unit_base = nullptr;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void append(const std::string& event) {
  events += event;
  events += ';';
}

inline char side(const void* pointer, const std::uint8_t* base,
                 std::uint32_t stride) {
  return static_cast<const std::uint8_t*>(pointer) == base ? 'L' : 'R';
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  append("send=" + hex32(pointer_value(window)) + ':' + hex32(message) +
         ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
         hex32(static_cast<std::uint32_t>(lparam)));
  return static_cast<std::intptr_t>(current->send_result);
}

inline std::uintptr_t __cdecl item_parameter() noexcept {
  append("parameter=" + hex32(current->item_parameter));
  return static_cast<std::uintptr_t>(current->item_parameter);
}

inline std::uint8_t __fastcall find_unit(
    const std::uint16_t* record, void*) noexcept {
  const auto is_left = reinterpret_cast<const void*>(record) == record_base;
  append(std::string("find=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_unit : current->right_unit));
  return static_cast<std::uint8_t>(
      is_left ? current->left_unit : current->right_unit);
}

inline std::uint16_t __fastcall identity(
    const std::uint8_t* record, void*) noexcept {
  const auto is_left = record == record_base;
  append(std::string("identity=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_id : current->right_id));
  return static_cast<std::uint16_t>(
      is_left ? current->left_id : current->right_id);
}

inline std::uint32_t __fastcall rank(const void* record, void*) noexcept {
  const auto is_left = record == record_base;
  append(std::string("rank=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_rank : current->right_rank));
  return is_left ? current->left_rank : current->right_rank;
}

inline std::uint8_t __fastcall byte_2c(
    const std::uint8_t* record, void*) noexcept {
  const auto is_left = record == record_base;
  append(std::string("byte2c=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_byte_2c : current->right_byte_2c));
  return static_cast<std::uint8_t>(
      is_left ? current->left_byte_2c : current->right_byte_2c);
}

inline std::uint8_t __fastcall byte_2d(
    const std::uint8_t* record, void*) noexcept {
  const auto is_left = record == record_base;
  append(std::string("byte2d=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_byte_2d : current->right_byte_2d));
  return static_cast<std::uint8_t>(
      is_left ? current->left_byte_2d : current->right_byte_2d);
}

inline std::uint32_t __fastcall field_10(const void* unit, void*) noexcept {
  const auto is_left = unit == unit_base;
  append(std::string("field10=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_field_10 : current->right_field_10));
  return is_left ? current->left_field_10 : current->right_field_10;
}

inline std::uint32_t __fastcall field_14(const void* unit, void*) noexcept {
  const auto is_left = unit == unit_base;
  append(std::string("field14=") + (is_left ? 'L' : 'R') + ':' +
         hex32(is_left ? current->left_field_14 : current->right_field_14));
  return is_left ? current->left_field_14 : current->right_field_14;
}

inline const void* __fastcall unit_record(
    std::uint8_t index, void*) noexcept {
  return unit_base + (index == current->right_unit ? 0x24U : 0U);
}

template <std::size_t Index>
inline std::uint32_t __fastcall score(const void* record, void*) noexcept {
  const auto is_left = record == record_base;
  const auto value = is_left ? current->left_scores[Index]
                             : current->right_scores[Index];
  append("score" + std::to_string(Index) + '=' + (is_left ? 'L' : 'R') +
         ':' + hex32(value));
  return value;
}

template <std::size_t Index>
inline std::uint32_t __fastcall stat(const void* unit, void*) noexcept {
  const auto is_left = unit == unit_base;
  const auto value = is_left ? current->left_stats[Index]
                             : current->right_stats[Index];
  append("stat" + std::to_string(Index) + '=' + (is_left ? 'L' : 'R') +
         ':' + hex32(value));
  return value;
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::array<std::uint8_t, 0x20> object{};
  std::array<std::uint32_t, 4> kind_table{};
  kind_table[vector.index] = vector.kind;
  const auto kind_table_value = pointer_value(kind_table.data());
  std::memcpy(object.data() + 0x10, &vector.window, 4);
  std::memcpy(object.data() + 0x18, &kind_table_value, 4);
  std::array<std::uint8_t, 0x20> records{};
  std::array<std::uint8_t, 2U * 0x24U> units{};
  record_base = records.data();
  unit_base = units.data();

  settings_sort_dependencies() = {
      &send_message,
      &item_parameter,
      &find_unit,
      &identity,
      &rank,
      &byte_2c,
      &byte_2d,
      &field_10,
      &field_14,
      &unit_record,
      {
          &score<0>, &score<1>, &score<2>, &score<3>,
          &score<4>, &score<5>, &score<6>,
      },
      {
          &stat<0>, &stat<1>, &stat<2>, &stat<3>, &stat<4>,
      },
  };

  std::int32_t result = 0;
  if (vector.function == 0x00479DA1U) {
    result = get_settings_sort_spacing_479da1(
        object.data(), nullptr, vector.index);
  } else {
    result = compare_settings_action_records_479f91(
        records.data(), records.data() + 0x10U, vector.mode);
  }

  const auto output = "name=" + vector.name + " trace=" + events +
                      " result=" +
                      hex32(static_cast<std::uint32_t>(result));
  reset_settings_sort_dependencies();
  current = nullptr;
  record_base = nullptr;
  unit_base = nullptr;
  return output;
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
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 46U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.function = parse_word(fields[1]);
    vector.index = parse_word(fields[2]);
    vector.kind = parse_word(fields[3]);
    vector.window = parse_word(fields[4]);
    vector.left_unit = parse_word(fields[5]);
    vector.right_unit = parse_word(fields[6]);
    vector.mode = parse_word(fields[7]);
    vector.send_result = parse_word(fields[8]);
    vector.item_parameter = parse_word(fields[9]);
    vector.left_id = parse_word(fields[10]);
    vector.right_id = parse_word(fields[11]);
    vector.left_rank = parse_word(fields[12]);
    vector.right_rank = parse_word(fields[13]);
    vector.left_byte_2c = parse_word(fields[14]);
    vector.right_byte_2c = parse_word(fields[15]);
    vector.left_byte_2d = parse_word(fields[16]);
    vector.right_byte_2d = parse_word(fields[17]);
    vector.left_field_10 = parse_word(fields[18]);
    vector.right_field_10 = parse_word(fields[19]);
    vector.left_field_14 = parse_word(fields[20]);
    vector.right_field_14 = parse_word(fields[21]);
    for (std::size_t index = 0; index < vector.left_scores.size(); ++index) {
      vector.left_scores[index] = parse_word(fields[22U + index]);
      vector.right_scores[index] = parse_word(fields[29U + index]);
    }
    for (std::size_t index = 0; index < vector.left_stats.size(); ++index) {
      vector.left_stats[index] = parse_word(fields[36U + index]);
      vector.right_stats[index] = parse_word(fields[41U + index]);
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace settings_sort_test_support
