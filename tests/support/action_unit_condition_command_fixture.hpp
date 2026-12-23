#pragma once

#include <caocao/native/action_unit_condition_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_condition_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t action_index_result = 0;
  std::uint32_t selector_result = 0;
  std::uint32_t first_mode_result = 0;
  std::uint32_t second_mode_result = 0;
  std::uint32_t validated_identity = 0;
  std::uint32_t unit_index_result = 0;
  std::uint32_t condition_0_result = 0;
  std::uint32_t condition_1_result = 0;
  std::uint32_t condition_2_result = 0;
  std::uint32_t condition_seed = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t mode_calls = 0;
  std::uint32_t last_condition_index = 0;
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
    std::string values[11];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.action_index_result = parse_hex(values[1]);
    vector.selector_result = parse_hex(values[2]);
    vector.first_mode_result = parse_hex(values[3]);
    vector.second_mode_result = parse_hex(values[4]);
    vector.validated_identity = parse_hex(values[5]);
    vector.unit_index_result = parse_hex(values[6]);
    vector.condition_0_result = parse_hex(values[7]);
    vector.condition_1_result = parse_hex(values[8]);
    vector.condition_2_result = parse_hex(values[9]);
    vector.condition_seed = parse_hex(values[10]);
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
    case 3: return context().vector->selector_result;
    default: return 0x7fffffffU;
  }
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto* const vector = context().vector;
  const auto call = context().mode_calls++;
  const auto value = call == 0U ? vector->first_mode_result
                                : vector->second_mode_result;
  trace("mode:" + hex32(value));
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

inline void __fastcall store_condition_selector(
    void* record, void*, std::uint32_t value) noexcept {
  trace("store:" + record_offset(record, 0x004a1b68U) + ':' +
        hex32(value & 0xffU));
}

inline std::uint8_t* __fastcall copy_condition(
    const void* record, void*, std::uint8_t* output,
    std::uint32_t index) noexcept {
  const auto seed = context().vector->condition_seed +
                    static_cast<std::uint8_t>(index * 3U);
  trace("copy:" + record_offset(record, 0x004a1b68U) + ':' +
        hex32(index) + ':' + hex32(seed & 0xffU));
  context().last_condition_index = index;
  output[0] = static_cast<std::uint8_t>(seed);
  output[1] = static_cast<std::uint8_t>(seed + 1U);
  output[2] = static_cast<std::uint8_t>(seed + 2U);
  return output;
}

inline std::uint32_t __fastcall evaluate_condition(
    const void* record, void*, std::uint32_t condition) noexcept {
  trace("evaluate:" + record_offset(record, 0x004a1b68U) + ':' +
        hex32(condition & 0xffU));
  switch (condition & 0xffU) {
    default:
      switch (context().last_condition_index) {
        case 0: return context().vector->condition_0_result;
        case 1: return context().vector->condition_1_result;
        case 2: return context().vector->condition_2_result;
        default: return 0U;
      }
  }
}

inline void __fastcall clear_condition(
    void* record, void*, std::uint32_t index) noexcept {
  trace("clear:" + record_offset(record, 0x004a1b68U) + ':' +
        hex32(index & 0xffU));
}

inline std::uint8_t __fastcall find_unit(
    const std::uint16_t* record, void*) noexcept {
  trace("find:" + record_offset(record, 0x004a1b68U));
  return static_cast<std::uint8_t>(context().vector->unit_index_result);
}

inline void __fastcall prepare_movement_image(void* record, void*) noexcept {
  trace("prepare:" + record_offset(record, 0x004b2c50U));
}

inline void __fastcall refresh_action_map(void* record, void*) noexcept {
  trace("refresh-map:" + record_offset(record, 0x004b2c50U));
}

inline void __cdecl refresh_selection(std::uint32_t action_index) noexcept {
  trace("refresh-selection:" + hex32(action_index));
}

inline caocao::native::ActionUnitConditionCommandDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &validate_identity,
          &store_condition_selector,
          &copy_condition,
          &evaluate_condition,
          &clear_condition,
          &find_unit,
          &prepare_movement_image,
          &refresh_action_map,
          &refresh_selection};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.mode_calls = 0;
  current.last_condition_index = 0;

  caocao::native::action_unit_condition_command_dependencies() =
      dependencies();
  const auto result =
      caocao::native::dispatch_action_unit_condition_command(command.data());
  caocao::native::reset_action_unit_condition_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_unit_condition_command_test_support
