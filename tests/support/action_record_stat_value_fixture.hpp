#pragma once

#include <caocao/native/action_record_stat_value.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_stat_value_test_support {

struct Vector {
  std::string name;
  std::uint32_t action = 0;
  std::uint8_t unit = 0;
  std::uint32_t class_code = 0;
  std::uint32_t condition_class = 0;
  std::uint32_t band_below_two = 0;
  std::uint8_t value_15 = 0;
  std::uint8_t scaled_value = 0;
  std::uint32_t early_flag = 0;
  std::uint32_t branch_class = 0;
  std::uint8_t value_16 = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

inline std::string action_from_entry(const void* entry) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry));
  return hex8((address - 0x004A1140U) / 0x19U);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 11U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]),
        static_cast<std::uint8_t>(parse_hex(fields[2])), parse_hex(fields[3]),
        parse_hex(fields[4]), parse_hex(fields[5]),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        static_cast<std::uint8_t>(parse_hex(fields[7])), parse_hex(fields[8]),
        parse_hex(fields[9]),
        static_cast<std::uint8_t>(parse_hex(fields[10]))});
  }
  return result;
}

inline std::uint32_t condition_class(std::uint32_t action) noexcept {
  context().events += "class:" + hex8(action) + ':' +
      hex8(context().vector->condition_class) + ';';
  return context().vector->condition_class;
}

inline std::uint32_t __fastcall band(const void* entry, void*) noexcept {
  context().events += "band:" + action_from_entry(entry) + ':' +
      hex8(context().vector->band_below_two) + ';';
  return context().vector->band_below_two;
}

inline std::uint8_t __fastcall value_15(
    const void* entry, void*) noexcept {
  context().events += "value15:" + action_from_entry(entry) + ':' +
      hex8(context().vector->value_15) + ';';
  return context().vector->value_15;
}

inline std::uint8_t __fastcall scaled(
    const void* entry, void*, std::uint32_t unit) noexcept {
  context().events += "scaled:" + action_from_entry(entry) + ':' +
      hex8(unit) + ':' + hex8(context().vector->scaled_value) + ';';
  return context().vector->scaled_value;
}

inline std::uint32_t __fastcall early(const void* entry, void*) noexcept {
  context().events += "early:" + action_from_entry(entry) + ':' +
      hex8(context().vector->early_flag) + ';';
  return context().vector->early_flag;
}

inline std::uint32_t branch(std::uint32_t action) noexcept {
  context().events += "branch:" + hex8(action) + ':' +
      hex8(context().vector->branch_class) + ';';
  return context().vector->branch_class;
}

inline std::uint8_t __fastcall value_16(
    const void* entry, void*) noexcept {
  context().events += "value16:" + action_from_entry(entry) + ':' +
      hex8(context().vector->value_16) + ';';
  return context().vector->value_16;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::action_record_stat_value_dependencies() = {
      &condition_class, &band, &value_15, &scaled, &early, &branch, &value_16};
  const auto result = caocao::native::action_record_stat_value_461e1b(
      static_cast<std::int32_t>(vector.action), vector.unit,
      vector.class_code);
  caocao::native::reset_action_record_stat_value_dependencies();
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + current.events;
}

}  // namespace action_record_stat_value_test_support
