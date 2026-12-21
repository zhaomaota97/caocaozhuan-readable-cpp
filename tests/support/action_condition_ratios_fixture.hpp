#pragma once

#include <caocao/native/action_condition_ratios.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_condition_ratios_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t unit_index;
  std::uint32_t value;
  std::uint32_t unit_value;
  std::uint32_t marker;
  std::uint32_t expected;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 7> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], text[1], parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x608> receiver{};
inline std::array<std::uint8_t, 0x24> receiver_value_record{};
inline std::array<std::uint8_t, 0x48> action_record{};
inline std::array<std::uint8_t, 0x24> unit{};
inline std::ostringstream trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& value) {
  trace << value << ';';
}

inline void store_u32(
    std::uint8_t* bytes, std::uint32_t offset,
    std::uint32_t value) {
  bytes[offset] = static_cast<std::uint8_t>(value);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline const void* __cdecl unit_record(std::uint32_t index) noexcept {
  event("unit-record:" + hex8(index));
  return unit.data();
}

inline std::uint32_t __fastcall value_631(
    const void* record, void*) noexcept {
  const auto role = record == receiver_value_record.data() ? 1U : 0U;
  event("value631:record=" + hex8(role) + ":" +
        hex8(role ? current->value : current->unit_value));
  return role ? current->value : current->unit_value;
}

inline std::uint32_t __fastcall value_67f(
    const void* record, void*) noexcept {
  const auto role = record == receiver_value_record.data() ? 1U : 0U;
  event("value67f:record=" + hex8(role) + ":" +
        hex8(role ? current->value : current->unit_value));
  return role ? current->value : current->unit_value;
}

inline std::uint32_t __fastcall marker(
    void* record, void*, std::int32_t value) noexcept {
  event("marker:record=" + hex8(record == action_record.data() ? 1U : 0U) +
        ":index=" + hex8(static_cast<std::uint32_t>(value)) + ":" +
        hex8(current->marker));
  return current->marker;
}

inline caocao::native::ActionConditionRatioDependencies dependencies() {
  return {&unit_record, &value_631, &value_67f, &marker};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::receiver.fill(0U);
  detail::receiver_value_record.fill(0U);
  detail::action_record.fill(0U);
  detail::unit.fill(0U);
  detail::trace.str({});
  detail::trace.clear();

  detail::receiver[1] = static_cast<std::uint8_t>(vector.unit_index);
  detail::store_u32(
      detail::receiver.data(), 0x0C,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          detail::receiver_value_record.data())));
  detail::store_u32(
      detail::receiver.data(), 0x08,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          detail::action_record.data())));

  auto hooks = detail::dependencies();
  const auto result = vector.function == "5ce6"
      ? caocao::native::action_condition_ratio_405ce6_with_dependencies(
            detail::receiver.data(), nullptr, hooks)
      : caocao::native::action_condition_marker_ratio_405d69_with_dependencies(
            detail::receiver.data(), nullptr, hooks);

  detail::current = nullptr;
  std::ostringstream result_line;
  result_line << "name=" << vector.name;
  result_line << " result=" << detail::hex8(result);
  result_line << " events=" << detail::trace.str();
  return result_line.str();
}

}  // namespace action_condition_ratios_test_support
