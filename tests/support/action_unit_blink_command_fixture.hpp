#pragma once

#include <caocao/native/action_unit_blink_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_blink_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t identity_result = 0;
  std::uint32_t configuration_result = 0;
  std::uint32_t match_index = 0;
  std::uint32_t match_type = 0;
  std::uint32_t coordinate = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint16_t coordinate = 0;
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
    std::string values[6];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.identity_result = parse_hex(values[1]);
    vector.configuration_result = parse_hex(values[2]);
    vector.match_index = parse_hex(values[3]);
    vector.match_type = parse_hex(values[4]);
    vector.coordinate = parse_hex(values[5]);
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

inline std::uint32_t record_index(const void* record) {
  return static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(record) - 0x004b2c50U) / 0x24U);
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  return selector == 2U ? context().vector->identity_result : 0x7fffffffU;
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto value = context().vector->configuration_result;
  trace("configuration:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall record_identity(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  trace("identity:" + hex32(index));
  return index == context().vector->match_index
             ? context().vector->identity_result & 0xffffU
             : 0x12340000U | index;
}

inline std::uint8_t __fastcall configuration_byte(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto value = static_cast<std::uint8_t>(context().vector->match_type);
  trace("type:" + hex32(index) + ':' + hex32(value));
  return value;
}

inline const std::uint16_t* __fastcall record_position(
    const void* record, void*) noexcept {
  trace("position:" + hex32(record_index(record)));
  context().coordinate =
      static_cast<std::uint16_t>(context().vector->coordinate);
  return &context().coordinate;
}

inline void __fastcall focus_position(
    void* receiver, void*, std::uint32_t x, std::uint32_t y) noexcept {
  trace("focus:" +
        std::string(reinterpret_cast<std::uintptr_t>(receiver) == 0x004b4250U
                        ? "fixed"
                        : "other") +
        ':' + hex32(static_cast<std::uint8_t>(x)) + ':' +
        hex32(static_cast<std::uint8_t>(y)));
}

inline void __fastcall prepare_record(void* record, void*) noexcept {
  trace("prepare:" + hex32(record_index(record)));
}

inline void __fastcall select_unit(
    void* receiver, void*, std::uint32_t index) noexcept {
  trace("unit:" +
        std::string(reinterpret_cast<std::uintptr_t>(receiver) == 0x004b4250U
                        ? "fixed"
                        : "other") +
        ':' + hex32(static_cast<std::uint8_t>(index)));
}

inline void __fastcall draw_record(void* record, void*) noexcept {
  trace("draw:" + hex32(record_index(record)));
}

inline void __fastcall delay(
    void* receiver, void*, std::uint32_t milliseconds) noexcept {
  trace("delay:" +
        std::string(reinterpret_cast<std::uintptr_t>(receiver) == 0x004b1b18U
                        ? "fixed"
                        : "other") +
        ':' + hex32(milliseconds));
}

inline void __cdecl tick() noexcept { trace("tick"); }

inline void __fastcall finish(void* receiver, void*) noexcept {
  trace("finish:" +
        std::string(reinterpret_cast<std::uintptr_t>(receiver) == 0x004b4250U
                        ? "fixed"
                        : "other"));
}

inline caocao::native::ActionUnitBlinkCommandDependencies dependencies() {
  return {&select_value,       &configuration_is_three, &record_identity,
          &configuration_byte, &record_position,          &focus_position,
          &prepare_record,     &select_unit,              &draw_record,
          &delay,              &tick,                     &finish};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.coordinate = 0;

  caocao::native::action_unit_blink_command_dependencies() = dependencies();
  const auto result =
      caocao::native::dispatch_action_unit_blink_command(command.data());
  caocao::native::reset_action_unit_blink_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_unit_blink_command_test_support
