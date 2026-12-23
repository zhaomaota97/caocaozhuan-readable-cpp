#pragma once

#include <caocao/native/action_unit_map_entry_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_map_entry_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t mode_result = 0;
  std::uint32_t identity_result = 0;
  std::uint32_t index_result = 0;
  std::uint32_t predicate_result = 0;
  std::uint32_t configuration_type_result = 0;
  std::uint32_t entry_x = 0;
  std::uint32_t entry_y = 0;
  std::uint32_t entry_flags = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x10> map_entry{};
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
    std::string values[9];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.mode_result = parse_hex(values[1]);
    vector.identity_result = parse_hex(values[2]);
    vector.index_result = parse_hex(values[3]);
    vector.predicate_result = parse_hex(values[4]);
    vector.configuration_type_result = parse_hex(values[5]);
    vector.entry_x = parse_hex(values[6]);
    vector.entry_y = parse_hex(values[7]);
    vector.entry_flags = parse_hex(values[8]);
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

inline std::string offset(const void* record, std::uintptr_t base) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record) - base));
}

inline std::string fixed(const void* pointer, std::uintptr_t expected) {
  return reinterpret_cast<std::uintptr_t>(pointer) == expected
             ? "fixed"
             : "other";
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  trace("select:" + hex32(selector));
  const auto* const vector = context().vector;
  switch (selector) {
    case 0x40: return vector->mode_result;
    case 2: return vector->identity_result;
    case 4: return vector->index_result;
    default: return 0x7fffffffU;
  }
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  const auto value = context().vector->predicate_result;
  trace("mode:" + hex32(value & 0xffU));
  return value;
}

inline std::int32_t __fastcall place_selected_identity(
    void* receiver, void*, std::uint32_t identity, std::uint32_t first,
    std::uint32_t second) noexcept {
  trace("place:" + fixed(receiver, 0x004b5df0U) + ':' + hex32(identity) +
        ':' + hex32(first) + ':' + hex32(second));
  return 0;
}

inline std::uint8_t __fastcall configuration_type(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(
      context().vector->configuration_type_result);
  trace("type:" + offset(record, 0x004b2c50U) + ':' + hex32(value));
  return value;
}

inline std::uint8_t* __fastcall lookup_map_entry(
    void* record, void*, std::uint32_t index) noexcept {
  trace("lookup:" + fixed(record, 0x00492f90U) + ':' + hex32(index));
  return context().map_entry.data();
}

inline std::uint32_t __fastcall apply_map_position(
    void* record, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_flags, std::uint32_t skip_state_update) noexcept {
  trace("position:" + offset(record, 0x004b2c50U) + ':' + hex32(x) + ':' +
        hex32(y) + ':' + hex32(image_flags) + ':' +
        hex32(skip_state_update));
  return 1;
}

inline void __fastcall play_sound_reset(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  trace("sound:" + fixed(state, 0x004b69b0U) + ':' +
        hex32(static_cast<std::uint32_t>(sound)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline void __fastcall set_map_origin(
    void* state, void*, std::uint8_t x, std::uint8_t y) noexcept {
  trace("origin:" + fixed(state, 0x004b4250U) + ':' + hex32(x) + ':' +
        hex32(y));
}

inline void __fastcall refresh_action_map(void* record, void*) noexcept {
  trace("refresh:" + offset(record, 0x004b2c50U));
}

inline void __fastcall initialize_map(void* state, void*) noexcept {
  trace("initialize:" + fixed(state, 0x004b3d08U));
}

inline void __fastcall set_timing_deadline(
    void* state, void*, std::uint32_t amount) noexcept {
  trace("deadline:" + fixed(state, 0x004b1b18U) + ':' + hex32(amount));
}

inline void __cdecl wait_for_timing() noexcept {
  trace("wait");
}

inline caocao::native::ActionUnitMapEntryCommandDependencies dependencies() {
  return {&select_value,
          &configuration_is_three,
          &place_selected_identity,
          &configuration_type,
          &lookup_map_entry,
          &apply_map_position,
          &play_sound_reset,
          &set_map_origin,
          &refresh_action_map,
          &initialize_map,
          &set_timing_deadline,
          &wait_for_timing};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.map_entry.fill(0);
  current.map_entry[4] = static_cast<std::uint8_t>(vector.entry_x);
  current.map_entry[5] = static_cast<std::uint8_t>(vector.entry_y);
  current.map_entry[8] = static_cast<std::uint8_t>(vector.entry_flags);
  current.map_entry[9] = static_cast<std::uint8_t>(vector.entry_flags >> 8);
  current.map_entry[10] = static_cast<std::uint8_t>(vector.entry_flags >> 16);
  current.map_entry[11] = static_cast<std::uint8_t>(vector.entry_flags >> 24);

  caocao::native::action_unit_map_entry_command_dependencies() =
      dependencies();
  const auto result =
      caocao::native::dispatch_action_unit_map_entry_command(command.data());
  caocao::native::reset_action_unit_map_entry_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_unit_map_entry_command_test_support
