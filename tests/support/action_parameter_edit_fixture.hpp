#pragma once

#include <caocao/native/action_parameter_edit.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_parameter_edit_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t index_result = 0;
  std::uint32_t field_result = 0;
  std::uint32_t operation_result = 0;
  std::uint32_t value_result = 0;
  std::uint32_t config_result = 0;
  std::uint32_t identity_result = 0;
  std::uint32_t current_field = 0;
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
    std::string command_seed;
    std::string index_result;
    std::string field_result;
    std::string operation_result;
    std::string value_result;
    std::string config_result;
    std::string identity_result;
    std::string current_field;
    fields >> vector.name >> command_seed >> index_result >> field_result >>
        operation_result >> value_result >> config_result >> identity_result >>
        current_field;
    vector.command_seed = parse_hex(command_seed);
    vector.index_result = parse_hex(index_result);
    vector.field_result = parse_hex(field_result);
    vector.operation_result = parse_hex(operation_result);
    vector.value_result = parse_hex(value_result);
    vector.config_result = parse_hex(config_result);
    vector.identity_result = parse_hex(identity_result);
    vector.current_field = parse_hex(current_field);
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

inline std::string record_index(const void* record) {
  constexpr std::uintptr_t base = 0x004a1b68U;
  constexpr std::uint32_t stride = 0x48U;
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return hex32(static_cast<std::uint32_t>((address - base) / stride));
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  switch (selector) {
    case 2: return context().vector->index_result;
    case 0x23: return context().vector->field_result;
    case 0x34: return context().vector->operation_result;
    case 4: return context().vector->value_result;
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
        std::string(reinterpret_cast<std::uintptr_t>(holder) ==
                            0x004b5df0U
                        ? "fixed"
                        : "other"));
  return context().vector->identity_result;
}

inline void __fastcall store_bounded_parameter(
    void* record, void*, std::uint32_t field,
    std::uint32_t value) noexcept {
  trace("store:" + record_index(record) + ':' + hex32(field) + ':' +
        hex32(value));
}

inline void __fastcall increment_parameter(
    void* record, void*, std::uint32_t field,
    std::int32_t amount) noexcept {
  trace("increment:" + record_index(record) + ':' + hex32(field) + ':' +
        hex32(static_cast<std::uint32_t>(amount)));
}

inline std::uint32_t __fastcall read_parameter(
    const void* record, void*, std::uint32_t field) noexcept {
  trace("read:" + record_index(record) + ':' + hex32(field));
  return context().vector->current_field;
}

inline std::uint32_t __cdecl subtract_from_parameter(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto result = first > second ? first - second : 0U;
  trace("subtract:" + hex32(first) + ':' + hex32(second) + ':' +
        hex32(result));
  return result;
}

inline void __cdecl toggle_selection(std::uint32_t index) noexcept {
  trace("toggle:" + hex32(index));
}

inline caocao::native::ActionParameterEditDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &validate_identity,
          &store_bounded_parameter,
          &increment_parameter,
          &read_parameter,
          &subtract_from_parameter,
          &toggle_selection};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x2040> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  caocao::native::action_parameter_edit_dependencies() = dependencies();
  const auto result = caocao::native::apply_selected_action_parameter(
      command.data());
  caocao::native::reset_action_parameter_edit_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_parameter_edit_test_support
