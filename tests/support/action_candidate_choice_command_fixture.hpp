#pragma once

#include <caocao/native/action_candidate_choice_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_candidate_choice_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t mode_result = 0;
  std::uint32_t identity_result = 0;
  std::uint32_t first_result = 0;
  std::uint32_t second_result = 0;
  std::uint32_t third_result = 0;
  std::uint32_t payload_result = 0;
  std::uint32_t config_result = 0;
  std::uint32_t lookup_type = 0;
  std::uint32_t nested_value = 0;
  std::uint32_t commit_result = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  unsigned value_index = 0;
  std::string events;
  std::uint32_t nested_value = 0;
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
    vector.first_result = parse_hex(values[3]);
    vector.second_result = parse_hex(values[4]);
    vector.third_result = parse_hex(values[5]);
    vector.payload_result = parse_hex(values[6]);
    vector.config_result = parse_hex(values[7]);
    vector.lookup_type = parse_hex(values[8]);
    vector.nested_value = parse_hex(values[9]);
    vector.commit_result = parse_hex(values[10]);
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

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  switch (selector) {
    case 0x40: return context().vector->mode_result;
    case 2: return context().vector->identity_result;
    case 4: {
      const auto index = context().value_index++;
      switch (index) {
        case 0: return context().vector->first_result;
        case 1: return context().vector->second_result;
        default: return context().vector->third_result;
      }
    }
    case 0x2b: return context().vector->payload_result;
    default: return 0x7fffffffU;
  }
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto value = context().vector->config_result;
  trace("configuration:" + hex32(value));
  return value;
}

inline std::uint8_t __fastcall configuration_byte(
    const std::uint8_t* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = (address - 0x004b2c50U) / 0x24U;
  const auto value = static_cast<std::uint8_t>(context().vector->lookup_type);
  trace("type:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
        hex32(value));
  return value;
}

inline const std::uint32_t* __fastcall nested_value(
    std::uint8_t* record, void*, std::uint32_t index) noexcept {
  trace("nested:" +
        std::string(reinterpret_cast<std::uintptr_t>(record) == 0x00492f90U
                        ? "fixed"
                        : "other") +
        ':' + hex32(index));
  context().nested_value = context().vector->nested_value;
  return &context().nested_value;
}

inline std::int32_t __fastcall commit_candidate(
    void* receiver, void*, std::uint32_t candidate,
    std::uint8_t second, std::uint8_t third,
    std::uint8_t payload) noexcept {
  trace("commit:" +
        std::string(reinterpret_cast<std::uintptr_t>(receiver) == 0x004b5df0U
                        ? "fixed"
                        : "other") +
        ':' + hex32(candidate) + ':' + hex32(second) + ':' +
        hex32(third) + ':' + hex32(payload));
  return static_cast<std::int32_t>(context().vector->commit_result);
}

inline caocao::native::ActionCandidateChoiceCommandDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &configuration_byte,
          &nested_value,
          &commit_candidate};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.value_index = 0;
  current.events.clear();

  caocao::native::action_candidate_choice_command_dependencies() =
      dependencies();
  const auto result =
      caocao::native::dispatch_action_candidate_choice_command(command.data());
  caocao::native::reset_action_candidate_choice_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_candidate_choice_command_test_support
