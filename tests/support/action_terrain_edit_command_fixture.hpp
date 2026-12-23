#pragma once

#include <caocao/native/action_terrain_edit_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_terrain_edit_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t command_seed = 0;
  std::uint32_t terrain_result = 0;
  std::uint32_t mode_result = 0;
  std::uint32_t third_result = 0;
  std::uint32_t first_result = 0;
  std::uint32_t second_result = 0;
  std::uint32_t added_result = 0;
  std::uint32_t removed_result = 0;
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
    std::string values[8];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.command_seed = parse_hex(values[0]);
    vector.terrain_result = parse_hex(values[1]);
    vector.mode_result = parse_hex(values[2]);
    vector.third_result = parse_hex(values[3]);
    vector.first_result = parse_hex(values[4]);
    vector.second_result = parse_hex(values[5]);
    vector.added_result = parse_hex(values[6]);
    vector.removed_result = parse_hex(values[7]);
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
    case 0x42: return context().vector->terrain_result;
    case 0x43: return context().vector->mode_result;
    case 0x44: return context().vector->third_result;
    case 4: {
      const auto index = context().value_index++;
      return index == 0 ? context().vector->first_result
                        : context().vector->second_result;
    }
    case 0x26: {
      const auto index = context().value_index++;
      return index < 3 ? context().vector->added_result
                       : context().vector->removed_result;
    }
    default: return 0x7fffffffU;
  }
}

inline std::string receiver_name(void* receiver) {
  return reinterpret_cast<std::uintptr_t>(receiver) == 0x004b5df0U
             ? "fixed"
             : "other";
}

inline void __fastcall add_terrain(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t terrain,
    std::uint32_t added, std::uint32_t removed) noexcept {
  trace("add:" + receiver_name(receiver) + ':' + hex32(first) + ':' +
        hex32(second) + ':' + hex32(third) + ':' + hex32(terrain) + ':' +
        hex32(added) + ':' + hex32(removed));
}

inline void __fastcall remove_terrain(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t terrain, std::uint32_t added) noexcept {
  trace("remove:" + receiver_name(receiver) + ':' + hex32(first) + ':' +
        hex32(second) + ':' + hex32(terrain) + ':' + hex32(added));
}

inline caocao::native::ActionTerrainEditCommandDependencies dependencies() {
  return {&select_value, &add_terrain, &remove_terrain};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> command;
  command.fill(static_cast<std::uint8_t>(vector.command_seed));
  auto& current = context();
  current.vector = &vector;
  current.value_index = 0;
  current.events.clear();

  caocao::native::action_terrain_edit_command_dependencies() =
      dependencies();
  const auto result =
      caocao::native::dispatch_action_terrain_edit_command(command.data());
  caocao::native::reset_action_terrain_edit_command_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " command=" + hex32(fnv1a(command.data(), command.size()));
}

}  // namespace action_terrain_edit_command_test_support
