#pragma once

#include <caocao/native/unit_record_comparison.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace unit_record_comparison_test_support {

struct UnitFields {
  std::uint8_t unit_class{0};
  std::uint8_t byte_two{0};
  std::uint8_t byte_three{0};
  std::uint32_t dword_four{0};
  std::uint32_t dword_eight{0};
};

struct Vector {
  std::string name;
  std::int32_t mode{0};
  UnitFields first;
  UnitFields second;
  std::int32_t expected{0};
};

inline std::uint32_t parse_hex_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::istringstream fields(line);
    std::array<std::string, 13> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    Vector vector;
    vector.name = text[0];
    vector.mode = std::stoi(text[1], nullptr, 0);
    vector.first = {
        static_cast<std::uint8_t>(std::stoul(text[2], nullptr, 0)),
        static_cast<std::uint8_t>(std::stoul(text[3], nullptr, 0)),
        static_cast<std::uint8_t>(std::stoul(text[4], nullptr, 0)),
        parse_hex_u32(text[5]), parse_hex_u32(text[6])};
    vector.second = {
        static_cast<std::uint8_t>(std::stoul(text[7], nullptr, 0)),
        static_cast<std::uint8_t>(std::stoul(text[8], nullptr, 0)),
        static_cast<std::uint8_t>(std::stoul(text[9], nullptr, 0)),
        parse_hex_u32(text[10]), parse_hex_u32(text[11])};
    vector.expected = static_cast<std::int32_t>(
        std::stoll(text[12], nullptr, 0));
    vectors.push_back(vector);
  }
  return vectors;
}

namespace detail {

inline std::string current_trace;

inline void event(const char* text, std::uint32_t value) {
  current_trace += text;
  current_trace += std::to_string(value);
  current_trace += ';';
}

inline void store_u32(std::array<std::uint8_t, 16>& record,
                      std::size_t offset, std::uint32_t value) {
  record[offset] = static_cast<std::uint8_t>(value);
  record[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  record[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  record[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::array<std::uint8_t, 16> encode(const UnitFields& fields) {
  std::array<std::uint8_t, 16> record{};
  record[0] = fields.unit_class;
  record[2] = fields.byte_two;
  record[3] = fields.byte_three;
  store_u32(record, 4U, fields.dword_four);
  store_u32(record, 8U, fields.dword_eight);
  return record;
}

inline bool __cdecl band_below_two(const std::uint8_t* unit) noexcept {
  event("b", unit[0]);
  return (unit[0] & 3U) < 2U;
}

inline bool __cdecl band_not_three(const std::uint8_t* unit) noexcept {
  event("n", unit[0]);
  return (unit[0] & 3U) != 3U;
}

inline std::uint8_t __cdecl record_state(const std::uint8_t* unit) noexcept {
  event("s", unit[0]);
  return static_cast<std::uint8_t>(unit[0] * 29U + 7U);
}

inline std::uint8_t __cdecl scaled_value(const std::uint8_t* unit) noexcept {
  event("v", unit[0] * 0x100U + unit[2]);
  return static_cast<std::uint8_t>(unit[0] * 5U + unit[2]);
}

inline std::uint32_t __cdecl formatted_quantity(
    std::uint8_t unit_class) noexcept {
  event("f", unit_class);
  return static_cast<std::uint32_t>(unit_class) * 7U + 4U;
}

inline std::uint32_t __cdecl action_cost(const std::uint8_t* unit) noexcept {
  event("c", unit[0]);
  return static_cast<std::uint32_t>(unit[0]) * 11U + 6U;
}

inline std::uint8_t __cdecl mapped_value(std::uint8_t unit_class) noexcept {
  event("m", unit_class);
  return static_cast<std::uint8_t>(unit_class * 13U + 1U);
}

inline std::uint8_t __cdecl class_count(std::uint8_t unit_class) noexcept {
  event("q", unit_class);
  return static_cast<std::uint8_t>(unit_class * 17U + 2U);
}

inline std::uint8_t __cdecl action_count(std::uint8_t unit_class) noexcept {
  event("a", unit_class);
  return static_cast<std::uint8_t>(unit_class * 19U + 3U);
}

inline std::uint32_t __cdecl condition_total(
    const std::uint8_t* unit) noexcept {
  event("t", unit[0] * 0x100U + unit[2]);
  return static_cast<std::uint32_t>(unit[0]) * 23U + unit[2];
}

inline std::uint32_t __cdecl early_state(const std::uint8_t* unit) noexcept {
  event("e", unit[0]);
  return (unit[0] & 4U) != 0U ? 1U : 0U;
}

inline caocao::native::UnitRecordComparisonDependencies dependencies() {
  return {&band_below_two, &band_not_three, &record_state, &scaled_value,
          &formatted_quantity, &action_cost, &mapped_value, &class_count,
          &action_count, &condition_total, &early_state};
}

}  // namespace detail

inline std::int32_t run(const Vector& vector) {
  const auto first = detail::encode(vector.first);
  const auto second = detail::encode(vector.second);
  detail::current_trace.clear();
  return caocao::native::compare_unit_records_with_dependencies(
      first.data(), second.data(), vector.mode, detail::dependencies());
}

inline std::string trace(const Vector& vector) {
  const auto result = run(vector);
  std::ostringstream stream;
  stream << "name=" << vector.name << " result=" << result
         << " trace=" << detail::current_trace;
  return stream.str();
}

}  // namespace unit_record_comparison_test_support
