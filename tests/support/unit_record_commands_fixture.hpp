#pragma once

#include <caocao/native/unit_record_commands.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_record_commands_test_support {

struct Vector {
  std::string name;
  std::string entry;
  bool mode{false};
  std::array<std::uint32_t, 3> selectors{};
};

struct Context {
  const Vector* vector{nullptr};
  void* stream{nullptr};
  std::size_t read_index{0};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) {
    return {};
  }
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 6U) continue;
    Vector value;
    value.name = fields[0];
    value.entry = fields[1];
    value.mode = parse_u32(fields[2]) != 0U;
    value.selectors[0] = parse_u32(fields[3]);
    value.selectors[1] = parse_u32(fields[4]);
    value.selectors[2] = parse_u32(fields[5]);
    vectors.push_back(value);
  }
  return vectors;
}

inline void append_record_argument(
    const char* label, const void* record, std::uint32_t value) {
  auto& current = context();
  current.trace += label;
  current.trace += '=' + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex32(value) + ';';
}

inline std::uint32_t __fastcall read_selector(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& current = context();
  if (current.stream != stream || current.read_index >= 3U) {
    current.trace += "stream-error;";
    return 0x8000U;
  }
  const auto value = current.vector->selectors[current.read_index++];
  current.trace += "select-" + hex32(selector) + '=' + hex32(value) + ';';
  return value;
}

inline bool __cdecl mode_is_current() noexcept {
  auto& current = context();
  current.trace += current.vector->mode ? "mode=1;" : "mode=0;";
  return current.vector->mode;
}

inline void __cdecl apply_effect(
    std::uint32_t first, std::int32_t second,
    std::uint32_t third) noexcept {
  auto& current = context();
  current.trace += "effect:" + hex32(first) + ':' +
      hex32(static_cast<std::uint32_t>(second)) + ':' + hex32(third) + ';';
}

inline void __fastcall store_clamped_value(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("store", record, value);
}

inline void __fastcall add_to_clamped_value(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("add", record, value);
}

inline void __fastcall subtract_from_clamped_value(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("subtract", record, value);
}

inline void __fastcall set_configuration_byte_06(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("byte06", record, value);
}

inline void __fastcall set_configuration_byte_12(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("byte12", record, value);
}

inline void __fastcall add_loyalty(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("loyalty-add", record, value);
}

inline void __fastcall subtract_loyalty(
    void* record, void*, std::uint32_t value) noexcept {
  append_record_argument("loyalty-subtract", record, value);
}

inline std::string run(const Vector& vector) {
  auto& state = context();
  state = Context{};
  state.vector = &vector;
  state.stream = &state;
  caocao::native::reset_unit_record_command_dependencies();
  auto& hooks = caocao::native::unit_record_command_dependencies();
  hooks.read_selector = &read_selector;
  hooks.mode_is_current = &mode_is_current;
  hooks.apply_effect = &apply_effect;
  hooks.store_clamped_value = &store_clamped_value;
  hooks.add_to_clamped_value = &add_to_clamped_value;
  hooks.subtract_from_clamped_value = &subtract_from_clamped_value;
  hooks.set_configuration_byte_06 = &set_configuration_byte_06;
  hooks.set_configuration_byte_12 = &set_configuration_byte_12;
  hooks.add_loyalty = &add_loyalty;
  hooks.subtract_loyalty = &subtract_loyalty;
  std::uint32_t result = 0;
  if (vector.entry == "effect") {
    result = caocao::native::apply_unit_effect_command(state.stream);
  } else if (vector.entry == "value") {
    result = caocao::native::apply_unit_value_command(state.stream);
  } else {
    state.trace += "unknown-entry;";
  }
  caocao::native::reset_unit_record_command_dependencies();
  std::string output = "name=";
  output.append(vector.name);
  output.append("|result:");
  output.append(hex32(result));
  output.append("|trace:");
  output.append(state.trace);
  return output;
}

}  // namespace unit_record_commands_test_support
