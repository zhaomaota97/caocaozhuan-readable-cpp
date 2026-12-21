#pragma once

#include <caocao/native/action_growth_accumulator.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_growth_accumulator_test_support {

struct Vector {
  std::string name;
  std::uint32_t row{};
  std::uint32_t progress{};
  std::uint32_t index{};
  std::uint32_t lookup{};
  std::uint32_t tier{};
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

inline void event(const std::string& value) { trace += value + ';'; }

inline std::uint8_t __fastcall indexed(
    const void* object, void*, std::uint32_t index) noexcept {
  const auto row = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(object) - 0x004ABFA0U) / 0x1BU);
  const auto value = (current->lookup + row * 3U + index * 5U) & 0xFFU;
  event("row:" + hex8(row) + ":" + hex8(index) + ":" + hex8(value));
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __fastcall tier(
    const void* object, void*, std::uint32_t index) noexcept {
  const auto value = (current->tier + index * 11U) & 0xFFU;
  event("tier:" + hex8(
      reinterpret_cast<std::uintptr_t>(object) ==
          reinterpret_cast<std::uintptr_t>(record.data()) ? 1U : 0U) +
      ":" + hex8(index) + ":" + hex8(value));
  return static_cast<std::uint8_t>(value);
}

inline std::uint32_t __cdecl subtract(
    std::uint32_t value, std::uint32_t amount) noexcept {
  const auto result = amount < value ? value - amount : 0U;
  event("subtract:" + hex8(value) + ":" + hex8(amount) + ":" +
        hex8(result));
  return result;
}

inline caocao::native::ActionGrowthAccumulatorDependencies dependencies() {
  return {&indexed, &tier, &subtract};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::record.fill(0U);
  detail::trace.clear();
  detail::record[0x2B] = static_cast<std::uint8_t>(vector.row);
  detail::record[0x2C] = static_cast<std::uint8_t>(vector.progress);
  const auto hooks = detail::dependencies();
  const auto result =
      caocao::native::calculate_action_growth_4089cb_with_dependencies(
          detail::record.data(), nullptr, vector.index, hooks);
  detail::current = nullptr;
  return "name=" + vector.name + " result=" +
      detail::hex8(static_cast<std::uint32_t>(result)) +
      " events=" + detail::trace;
}

}  // namespace action_growth_accumulator_test_support
