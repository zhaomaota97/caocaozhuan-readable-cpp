#pragma once

#include <caocao/native/action_neighbor_decision.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_neighbor_decision_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit_index;
  std::uint32_t target;
  std::uint32_t position_x;
  std::uint32_t position_y;
  std::uint32_t alternate_x;
  std::uint32_t alternate_y;
  std::uint32_t first_state;
  std::uint32_t second_state;
  std::uint32_t occupancy_result;
  std::uint32_t compare_result;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string unit_index;
    std::string target;
    std::string position_x;
    std::string position_y;
    std::string alternate_x;
    std::string alternate_y;
    std::string first_state;
    std::string second_state;
    std::string occupancy_result;
    std::string compare_result;
    if (!(row >> vector.name >> unit_index >> target >> position_x >>
          position_y >> alternate_x >> alternate_y >> first_state >>
          second_state >> occupancy_result >> compare_result)) {
      continue;
    }
    vector.unit_index = parse_hex(unit_index);
    vector.target = parse_hex(target);
    vector.position_x = parse_hex(position_x);
    vector.position_y = parse_hex(position_y);
    vector.alternate_x = parse_hex(alternate_x);
    vector.alternate_y = parse_hex(alternate_y);
    vector.first_state = parse_hex(first_state);
    vector.second_state = parse_hex(second_state);
    vector.occupancy_result = parse_hex(occupancy_result);
    vector.compare_result = parse_hex(compare_result);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* object = nullptr;
  std::uint32_t state_calls = 0;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline bool preserves_object_high(const std::uint32_t packed) {
  return (packed & 0xFFFFFF00U) ==
      (address_of(context().object) & 0xFFFFFF00U);
}

inline std::uint32_t __cdecl capture_occupancy(
    std::uint32_t packed_unit, std::uint32_t packed_target) noexcept {
  auto& current = context();
  current.events += "occupancy:first_low=" +
      hex32(packed_unit & 0xFFU) + ":first_high=" +
      hex32(preserves_object_high(packed_unit) ? 1U : 0U) +
      ":target_low=" + hex32(packed_target & 0xFFU) +
      ":target_high=" +
      hex32(preserves_object_high(packed_target) ? 1U : 0U) +
      ":result=" + hex32(current.vector->occupancy_result) + ";";
  return current.vector->occupancy_result;
}

inline std::uint32_t __cdecl capture_compare(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  auto& current = context();
  current.events += "compare:left=" + hex32(left[0]) + "/" +
      hex32(left[1]) + ":right=" + hex32(right[0]) + "/" +
      hex32(right[1]) + ":result=" +
      hex32(current.vector->compare_result) + ";";
  return current.vector->compare_result;
}

inline std::uint32_t __fastcall capture_state(
    const void*, void*) noexcept {
  auto& current = context();
  const auto call = current.state_calls++;
  const auto value = call == 0 ? current.vector->first_state
                               : current.vector->second_state;
  current.events += "state:call=" + hex32(call) + ":value=" +
      hex32(value) + ";";
  return value;
}

inline std::uint8_t* __fastcall capture_copy(
    void* destination, void*, const std::uint8_t* source) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  bytes[0] = source[0];
  bytes[1] = source[1];
  context().events += "copy:destination=" + hex32(bytes[0]) + "/" +
      hex32(bytes[1]) + ":source=" + hex32(source[0]) + "/" +
      hex32(source[1]) + ";";
  return bytes;
}

inline void __fastcall capture_set_state(
    void* object, void*, std::uint32_t state) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  if (state < 8U) bytes[0x0E] = static_cast<std::uint8_t>(state);
  context().events += "set-state:value=" + hex32(state) + ";";
}

inline caocao::native::ActionNeighborDecisionDependencies dependencies() {
  return {&capture_occupancy, &capture_compare, &capture_state,
          &capture_copy, &capture_set_state};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.state_calls = 0;
  current.events.clear();

  std::array<std::uint8_t, 0x14> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(0x40U + index);
  }
  object[4] = static_cast<std::uint8_t>(input.unit_index);
  object[6] = static_cast<std::uint8_t>(input.position_x);
  object[7] = static_cast<std::uint8_t>(input.position_y);
  object[8] = static_cast<std::uint8_t>(input.target);
  object[9] = static_cast<std::uint8_t>(input.alternate_x);
  object[10] = static_cast<std::uint8_t>(input.alternate_y);
  object[0x0E] = static_cast<std::uint8_t>(input.first_state);
  current.object = object.data();

  using namespace caocao::native;
  reset_action_neighbor_decision_dependencies();
  action_neighbor_decision_dependencies() = dependencies();
  const auto result = target_neighbor_decision_440252(object.data(), nullptr);
  reset_action_neighbor_decision_dependencies();

  current.object = nullptr;
  return "name=" + input.name + " result=" + hex32(result) +
      " events=" + current.events + "after=" + hex_bytes(object.data(), object.size());
}

}  // namespace action_neighbor_decision_test_support
