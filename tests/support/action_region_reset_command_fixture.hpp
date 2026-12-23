#pragma once

#include <caocao/native/action_region_reset_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_region_reset_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t mode_result = 0;
  std::uint32_t identity_result = 0;
  std::uint32_t x_start_result = 0;
  std::uint32_t y_start_result = 0;
  std::uint32_t x_end_result = 0;
  std::uint32_t y_end_result = 0;
  std::uint32_t state_result = 0;
  std::uint32_t side_result = 0;
  std::uint32_t config_result = 0;
  std::uint32_t validated_identity = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  unsigned value_index = 0;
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
    std::string values[11];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.mode_result = parse_hex(values[1]);
    vector.identity_result = parse_hex(values[2]);
    vector.x_start_result = parse_hex(values[3]);
    vector.y_start_result = parse_hex(values[4]);
    vector.x_end_result = parse_hex(values[5]);
    vector.y_end_result = parse_hex(values[6]);
    vector.state_result = parse_hex(values[7]);
    vector.side_result = parse_hex(values[8]);
    vector.config_result = parse_hex(values[9]);
    vector.validated_identity = parse_hex(values[10]);
    std::getline(fields, vector.expected);
    while (!vector.expected.empty() &&
           (vector.expected.front() == ' ' ||
            vector.expected.front() == '\t')) {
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

inline const char* receiver_kind(std::uintptr_t receiver) {
  return receiver == 0x004b5df0U ? "fixed" : "other";
}

inline std::uint32_t __fastcall select_value(
    void* command, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector) + ':' +
        std::string(command != nullptr ? "command" : "other"));
  switch (selector) {
    case 0x2c: return context().vector->mode_result;
    case 2: return context().vector->identity_result;
    case 4: {
      const auto index = context().value_index++;
      switch (index) {
        case 0: return context().vector->x_start_result;
        case 1: return context().vector->y_start_result;
        case 2: return context().vector->x_end_result;
        default: return context().vector->y_end_result;
      }
    }
    case 3: return context().vector->state_result;
    case 0x26: return context().vector->side_result;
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
  trace(std::string("identity:") +
        receiver_kind(reinterpret_cast<std::uintptr_t>(holder)));
  return context().vector->validated_identity;
}

inline std::uint32_t __fastcall reset_single_unit(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept {
  trace(std::string("single:") +
        receiver_kind(reinterpret_cast<std::uintptr_t>(receiver)) + ':' +
        hex32(identity & 0xffffU) + ':' + hex32(first) + ':' +
        hex32(second & 0xffffU));
  return 1U;
}

inline void __fastcall reset_unit_region(
    void* receiver, void*, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state, std::uint32_t side,
    std::uint32_t second) noexcept {
  trace(std::string("region:") +
        receiver_kind(reinterpret_cast<std::uintptr_t>(receiver)) + ':' +
        hex32(x_start & 0xffU) + ':' + hex32(y_start & 0xffU) + ':' +
        hex32(x_end & 0xffU) + ':' + hex32(y_end & 0xffU) + ':' +
        hex32(state & 0xffU) + ':' + hex32(side & 0xffffU) + ':' +
        hex32(second));
}

inline caocao::native::ActionRegionResetCommandDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &validate_identity,
          &reset_single_unit,
          &reset_unit_region};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.value_index = 0;
  current.events.clear();

  caocao::native::action_region_reset_command_dependencies() = dependencies();
  const auto result =
      caocao::native::dispatch_action_region_reset_command(command.data());
  caocao::native::reset_action_region_reset_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_region_reset_command_test_support
