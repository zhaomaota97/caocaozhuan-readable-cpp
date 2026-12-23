#pragma once

#include <caocao/native/unit_detail_dialog_population.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_detail_dialog_population_test_support {

struct Vector {
  std::string name;
  std::uint32_t nested_band{};
  std::uint8_t class_index{};
  std::uint8_t cost_byte{};
  std::uint32_t measured_cost{};
  std::uint8_t availability{};
  std::uint8_t level{};
  std::uint32_t unit_index{};
  std::uint32_t quantity{};
  std::uint8_t skill_pattern{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x40> record{};
  std::array<std::uint8_t, 0x26 * 0x1b> skills{};
  std::string trace;
  unsigned band_calls = 0;
};

inline constexpr std::uintptr_t kWindowBase = 0x70000000U;
inline Fixture fixture;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xffU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) {
  if (!fixture.trace.empty()) fixture.trace += '|';
  fixture.trace += text;
}

inline const char* class_text(std::uint8_t index) noexcept {
  static std::array<std::string, 11> labels;
  static bool initialized = false;
  if (!initialized) {
    for (std::uint32_t value = 0; value < labels.size(); ++value) {
      labels[value] = "class-" + std::to_string(value);
    }
    initialized = true;
  }
  return labels[index].c_str();
}

inline void __cdecl load_record(
    void* destination, std::uint32_t unit_index) noexcept {
  const auto text = "resource-" + hex32(unit_index);
  event("L:" + hex32(unit_index));
  std::memcpy(destination, text.c_str(), text.size() + 1U);
}

inline int __stdcall set_text(
    void*, int control, const char* text) noexcept {
  event("T:" + hex32(static_cast<std::uint32_t>(control)) + ":" +
        (text ? std::string(text) : std::string("<null>")));
  return 1;
}

inline void* __stdcall get_item(void*, int control) noexcept {
  event("G:" + hex32(static_cast<std::uint32_t>(control)));
  return reinterpret_cast<void*>(kWindowBase + (control & 0xffff));
}

inline int __stdcall show_window(void* window, int command) noexcept {
  const auto control = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window) - kWindowBase);
  event("W:" + hex32(control) + ":" + std::to_string(command));
  return 1;
}

inline int __stdcall set_integer(
    void*, int control, std::uint32_t value, int is_signed) noexcept {
  event("I:" + hex32(static_cast<std::uint32_t>(control)) + ":" +
        hex32(value) + ":" + std::to_string(is_signed));
  return 1;
}

inline int __stdcall enable_window(void* window, int enabled) noexcept {
  const auto control = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window) - kWindowBase);
  event("E:" + hex32(control) + ":" + std::to_string(enabled));
  return 1;
}

inline std::uint32_t __fastcall nested_band(
    const void*, void*) noexcept {
  event("B:" + std::to_string(fixture.band_calls) + ":" +
        hex32(fixture.vector.nested_band));
  ++fixture.band_calls;
  return fixture.vector.nested_band;
}

inline std::uint8_t __fastcall state_class(
    const void*, void*) noexcept {
  event("C:" + hex8(fixture.vector.class_index));
  return fixture.vector.class_index;
}

inline std::uint32_t __fastcall action_cost(
    const void*, void*) noexcept {
  event("M:" + hex32(fixture.vector.measured_cost));
  return fixture.vector.measured_cost;
}

inline void __cdecl format_detail(
    char* output, std::uint32_t unit_index,
    std::uint8_t quantity) noexcept {
  const auto text = "detail-" + hex32(unit_index) + '-' + hex8(quantity);
  event("D:" + text);
  std::memcpy(output, text.c_str(), text.size() + 1U);
}

inline void __cdecl format_unit(
    char* output, std::uint32_t unit_index) noexcept {
  const auto text = "unit-label-" + hex32(unit_index);
  event("U:" + text);
  std::memcpy(output, text.c_str(), text.size() + 1U);
}

inline std::uint8_t __fastcall availability(
    const void*, void*) noexcept {
  event("A:" + hex8(fixture.vector.availability));
  return fixture.vector.availability;
}

inline std::uint32_t __cdecl classify(std::uint32_t index) noexcept {
  std::uint32_t result = 0;
  if (index < 0x27U) result = index / 3U;
  else if (index < 0x35U) result = index - 0x1aU;
  else result = 0x1bU;
  result &= 0xffU;
  return result;
}

inline std::uint8_t __fastcall skill_available(
    const void* row, void*, std::uint32_t level) noexcept {
  constexpr std::uintptr_t kSkillDefinitions = 0x004ABFA0U;
  const auto index = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(row) - kSkillDefinitions) / 0x1bU;
  const auto enabled = static_cast<std::uint8_t>(
      (fixture.vector.skill_pattern + index * 17U) & 1U);
  event("P:" + hex8(index) + ":" + hex8(level) + ':' + hex8(enabled));
  return enabled;
}

inline caocao::native::UnitDetailDialogPopulationDependencies dependencies() {
  return {
      &load_record,
      &set_text,
      &get_item,
      &show_window,
      &set_integer,
      &enable_window,
      &nested_band,
      &state_class,
      &action_cost,
      &format_detail,
      &format_unit,
      &availability,
      &classify,
      &skill_available,
      &class_text,
      "",
      "",
      "---",
  };
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  const auto record_name = "unit-" + hex32(vector.unit_index);
  std::memcpy(fixture.record.data(), record_name.c_str(),
              record_name.size() + 1U);
  fixture.record[0x11] = vector.level;
  fixture.record[0x12] = vector.cost_byte;
  fixture.record[0x17] = vector.availability;

  caocao::native::unit_detail_dialog_population_dependencies() =
      dependencies();
  caocao::native::fill_unit_detail_dialog(
      fixture.record.data(), nullptr,
      reinterpret_cast<void*>(kWindowBase), vector.unit_index,
      vector.quantity, 0xDEADBEEFU);
  caocao::native::reset_unit_detail_dialog_population_dependencies();
  return vector.name + '|' + fixture.trace;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  if (!std::getline(stream, line)) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 10> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    vectors.push_back({
        columns[0],
        parse_hex(columns[1]),
        static_cast<std::uint8_t>(parse_hex(columns[2])),
        static_cast<std::uint8_t>(parse_hex(columns[3])),
        parse_hex(columns[4]),
        static_cast<std::uint8_t>(parse_hex(columns[5])),
        static_cast<std::uint8_t>(parse_hex(columns[6])),
        parse_hex(columns[7]),
        parse_hex(columns[8]),
        static_cast<std::uint8_t>(parse_hex(columns[9])),
    });
  }
  return vectors;
}

}  // namespace unit_detail_dialog_population_test_support
