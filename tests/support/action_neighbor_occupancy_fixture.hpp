#pragma once

#include <caocao/native/action_neighbor_occupancy.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_neighbor_occupancy_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit_index;
  std::uint32_t target;
  std::uint32_t current_x;
  std::uint32_t current_y;
  std::array<std::uint32_t, 4> neighbor_x;
  std::array<std::uint32_t, 4> neighbor_y;
  std::array<std::uint32_t, 4> occupant;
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
    std::string name;
    std::string unit_index;
    std::string target;
    std::string current_x;
    std::string current_y;
    std::array<std::string, 8> neighbor_xy;
    std::array<std::string, 4> occupant;
    if (!(row >> name >> unit_index >> target >> current_x >> current_y >>
          neighbor_xy[0] >> neighbor_xy[1] >> neighbor_xy[2] >>
          neighbor_xy[3] >> neighbor_xy[4] >> neighbor_xy[5] >>
          neighbor_xy[6] >> neighbor_xy[7] >> occupant[0] >>
          occupant[1] >> occupant[2] >> occupant[3])) {
      continue;
    }
    Vector vector{name, parse_hex(unit_index), parse_hex(target),
                  parse_hex(current_x), parse_hex(current_y), {}, {}, {}};
    for (std::size_t index = 0; index < 4; ++index) {
      vector.neighbor_x[index] = parse_hex(neighbor_xy[index * 2]);
      vector.neighbor_y[index] = parse_hex(neighbor_xy[index * 2 + 1]);
      vector.occupant[index] = parse_hex(occupant[index]);
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 2> current{};
  std::array<std::array<std::uint8_t, 2>, 4> neighbors{};
  std::uint32_t last_direction = 0;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint8_t* __fastcall capture_class_position(
    const void* record, void*) noexcept {
  context().events += "position:record=" + hex32(value(record)) + ";";
  return context().current.data();
}

inline std::uint8_t* __cdecl capture_neighbor(
    const std::uint8_t*, std::uint32_t direction) noexcept {
  context().last_direction = direction & 3U;
  context().events += "neighbor:direction=" + hex32(direction) + ";";
  return context().neighbors[context().last_direction].data();
}

inline std::uint8_t* __cdecl capture_copy(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  context().events += "copy:coordinates=" + hex32(destination[0]) + "/" +
      hex32(destination[1]) + ";";
  return destination;
}

inline std::uint32_t __cdecl capture_occupant(
    const std::uint8_t* coordinates) noexcept {
  const auto direction = context().last_direction;
  const auto result = context().vector->occupant[direction];
  context().events += "occupant:coordinates=" + hex32(coordinates[0]) + "/" +
      hex32(coordinates[1]) + ":value=" + hex32(result) + ";";
  return result;
}

inline caocao::native::ActionNeighborOccupancyDependencies dependencies() {
  return {&capture_class_position, &capture_neighbor, &capture_copy,
          &capture_occupant};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  current.current = {static_cast<std::uint8_t>(input.current_x),
                     static_cast<std::uint8_t>(input.current_y)};
  for (std::size_t index = 0; index < 4; ++index) {
    current.neighbors[index] = {
        static_cast<std::uint8_t>(input.neighbor_x[index]),
        static_cast<std::uint8_t>(input.neighbor_y[index])};
  }

  using namespace caocao::native;
  reset_action_neighbor_occupancy_dependencies();
  action_neighbor_occupancy_dependencies() = dependencies();
  const auto result = target_in_neighbor_occupancy_4402fc(
      input.unit_index, input.target);
  reset_action_neighbor_occupancy_dependencies();

  return "name=" + input.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace action_neighbor_occupancy_test_support
