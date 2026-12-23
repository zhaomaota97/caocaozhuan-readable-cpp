#pragma once

#include <caocao/native/action_unit_progress_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_progress_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t action_index_result = 0;
  std::uint32_t amount_result = 0;
  std::uint32_t config_result = 0;
  std::uint32_t validated_identity = 0;
  std::uint32_t unit_index_result = 0;
  std::uint32_t configured_value = 0;
  std::uint32_t action_x_result = 0;
  std::uint32_t action_y_result = 0;
  std::uint32_t grow_result = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string values[10];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.action_index_result = parse_hex(values[1]);
    vector.amount_result = parse_hex(values[2]);
    vector.config_result = parse_hex(values[3]);
    vector.validated_identity = parse_hex(values[4]);
    vector.unit_index_result = parse_hex(values[5]);
    vector.configured_value = parse_hex(values[6]);
    vector.action_x_result = parse_hex(values[7]);
    vector.action_y_result = parse_hex(values[8]);
    vector.grow_result = parse_hex(values[9]);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::string record_offset(
    const void* record, std::uintptr_t base) noexcept {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record) - base));
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  switch (selector) {
    case 2: return context().vector->action_index_result;
    case 4: return context().vector->amount_result;
    default: return 0x7fffffffU;
  }
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto value = context().vector->config_result;
  trace("configuration:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall validate_identity(
    const void* holder, void*) noexcept {
  trace("identity:" +
        std::string(reinterpret_cast<std::uintptr_t>(holder) == 0x004b5df0U
                        ? "fixed"
                        : "other"));
  return context().vector->validated_identity;
}

inline std::uint8_t __fastcall find_unit(
    const std::uint16_t* record, void*) noexcept {
  trace("find:" + record_offset(record, 0x004a1b68U));
  return static_cast<std::uint8_t>(context().vector->unit_index_result);
}

inline std::uint32_t __fastcall configuration_field_10(
    const void* record, void*) noexcept {
  trace("configured:" + record_offset(record, 0x004b2c50U));
  return context().vector->configured_value;
}

inline std::uint32_t __fastcall action_x(
    const void* record, void*) noexcept {
  trace("x:" + record_offset(record, 0x004a1b68U));
  return context().vector->action_x_result;
}

inline std::uint32_t __fastcall action_y(
    const void* record, void*) noexcept {
  trace("y:" + record_offset(record, 0x004a1b68U));
  return context().vector->action_y_result;
}

inline std::uint8_t __fastcall grow_progress(
    void* record, void*, std::uint8_t amount,
    std::int32_t rebuild) noexcept {
  trace("grow:" + record_offset(record, 0x004a1b68U) + ':' +
        hex32(amount) + ':' + hex32(static_cast<std::uint32_t>(rebuild)));
  return static_cast<std::uint8_t>(context().vector->grow_result);
}

inline void __fastcall apply_cap_500(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  trace("cap500:" + record_offset(record, 0x004b2c50U) + ':' +
        hex32(limit));
}

inline void __fastcall apply_cap_250(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  trace("cap250:" + record_offset(record, 0x004b2c50U) + ':' +
        hex32(limit));
}

inline void __cdecl refresh_selection(std::uint32_t action_index) noexcept {
  trace("refresh:" + hex32(action_index));
}

inline caocao::native::ActionUnitProgressCommandDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &validate_identity,
          &find_unit,
          &configuration_field_10,
          &action_x,
          &action_y,
          &grow_progress,
          &apply_cap_500,
          &apply_cap_250,
          &refresh_selection};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  caocao::native::action_unit_progress_command_dependencies() =
      dependencies();
  const auto result = caocao::native::dispatch_action_unit_progress_command(
      command.data());
  caocao::native::reset_action_unit_progress_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_unit_progress_command_test_support
