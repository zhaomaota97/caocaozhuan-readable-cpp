#pragma once

#include <caocao/native/action_growth_row.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_growth_row_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{};
  std::uint32_t decrement{};
  std::uint32_t progress{};
  std::uint32_t class_index{};
  std::uint32_t row_mask{};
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
    std::array<std::string, 6> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x40> record{};
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint8_t __fastcall indexed_byte(
    const void* class_row, void*, std::int32_t index) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(class_row);
  const auto row = address < 0x004ABFA0U
      ? 0xFFFFFFFFU
      : static_cast<std::uint32_t>(
            (address - 0x004ABFA0U) / 0x1BU);
  const auto value = index >= 0 && index < 32 &&
          (current->row_mask & (1U << static_cast<unsigned>(index))) != 0U
      ? 1U
      : 0U;
  trace += "row=" + hex8(row) + ":" + hex8(static_cast<std::uint32_t>(index)) +
      ":" + hex8(value) + ";";
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __cdecl subtract(
    std::uint32_t value, std::uint32_t amount) noexcept {
  const auto result = amount < value ? value - amount : 0U;
  trace += "subtract=" + hex8(value & 0xFFU) + ":" +
      hex8(amount & 0xFFU) + ":" + hex8(result & 0xFFU) + ";";
  return static_cast<std::uint8_t>(result);
}

inline caocao::native::ActionGrowthRowDependencies dependencies() {
  return {&indexed_byte, &subtract};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::record.fill(0xA5U);
  detail::record[0x2B] = static_cast<std::uint8_t>(vector.class_index);
  detail::record[0x2C] = static_cast<std::uint8_t>(vector.progress);
  detail::trace.clear();
  const auto hooks = detail::dependencies();
  caocao::native::prepare_action_growth_row_407fe7_with_dependencies(
      detail::record.data(), nullptr, vector.selector,
      static_cast<std::int32_t>(vector.decrement), hooks);
  detail::current = nullptr;
  return "name=" + vector.name + " result=void events=" + detail::trace +
      " object=" + detail::hex_bytes(detail::record.data(), 0x40U);
}

}  // namespace action_growth_row_test_support
