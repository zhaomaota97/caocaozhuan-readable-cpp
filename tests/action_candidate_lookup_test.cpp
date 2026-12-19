#include <caocao/native/action_candidate_lookup.hpp>

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Point {
  std::uint8_t x;
  std::uint8_t y;
};

struct Vector {
  std::string name;
  std::uint8_t width;
  std::uint8_t height;
  std::uint16_t target;
  bool blocked_all;
  bool target_blocked;
  std::vector<Point> empty;
  std::uint16_t expected;
};

struct State {
  const Vector* vector = nullptr;
  std::uint8_t neighbor_scratch[2] = {0, 0};
  std::ostringstream events;
};

State* active = nullptr;

bool contains(const std::vector<Point>& points, std::uint8_t x,
              std::uint8_t y) {
  for (const auto& point : points) {
    if (point.x == x && point.y == y) return true;
  }
  return false;
}

std::string hex2(std::uint8_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<unsigned>(value);
  return output.str();
}

std::uint8_t* __fastcall initialize_output(
    std::uint8_t* coordinate, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  coordinate[0] = static_cast<std::uint8_t>(first);
  coordinate[1] = static_cast<std::uint8_t>(second);
  active->events << "initout:" << first << ':' << second << ':';
  return coordinate;
}

std::uint8_t* __fastcall initialize_scratch(
    std::uint8_t* coordinate, void*) noexcept {
  active->events << "scratch:";
  return coordinate;
}

std::uint8_t* __cdecl neighbor_coordinates(
    const std::uint8_t* coordinate, std::uint32_t direction) noexcept {
  active->events << "neighbor:" << hex2(coordinate[0]) << hex2(coordinate[1])
                 << ':' << direction << ':';
  auto x = coordinate[0];
  auto y = coordinate[1];
  if (x == 0xFFU) {
    active->neighbor_scratch[0] = 0xFFU;
    active->neighbor_scratch[1] = 0xFFU;
    return active->neighbor_scratch;
  }
  if (direction == 0U) {
    ++x;
  } else if (direction == 1U) {
    --x;
  } else if (direction == 2U) {
    ++y;
  } else {
    --y;
  }
  if (x >= active->vector->width || y >= active->vector->height) {
    x = 0xFFU;
    y = 0xFFU;
  }
  active->neighbor_scratch[0] = x;
  active->neighbor_scratch[1] = y;
  return active->neighbor_scratch;
}

std::uint8_t* __fastcall copy_coordinate(
    std::uint8_t* destination, void*,
    const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  active->events << "copy:" << hex2(source[0]) << hex2(source[1]) << ':';
  return destination;
}

std::uint8_t __cdecl tile_occupant(
    const std::uint8_t* coordinate) noexcept {
  const auto x = coordinate[0];
  const auto y = coordinate[1];
  active->events << "occupant:" << hex2(x) << hex2(y) << ':';
  if (x == 0xFFU || x >= active->vector->width ||
      y >= active->vector->height) {
    return 0xFFU;
  }
  const auto listed = contains(active->vector->empty, x, y);
  return active->vector->blocked_all ? (listed ? 0xFFU : 1U)
                                     : (listed ? 1U : 0xFFU);
}

std::uint8_t __cdecl tile_action_code(
    const std::uint8_t* coordinate) noexcept {
  const auto x = coordinate[0];
  const auto y = coordinate[1];
  const auto target_x = static_cast<std::uint8_t>(active->vector->target);
  const auto target_y = static_cast<std::uint8_t>(active->vector->target >> 8);
  const auto value = active->vector->target_blocked &&
          x == target_x && y == target_y ? 0x77U : 1U;
  active->events << "action:" << hex2(x) << hex2(y) << ':' << value << ':';
  return value;
}

std::uint8_t __fastcall indexed_class_byte(
    const void* class_row, void*, std::uint32_t index) noexcept {
  const auto row = (reinterpret_cast<std::uintptr_t>(class_row) - 0x004AE4E0U) /
                   0x3CU;
  const auto result = index == 0x77U ? 0xFFU : 1U;
  active->events << "class:" << row << ':' << index << ':' << unsigned(result)
                 << ':';
  return result;
}

std::uint8_t __cdecl map_width() noexcept {
  return active->vector->width;
}

std::uint8_t __cdecl map_height() noexcept {
  return active->vector->height;
}

std::uint16_t execute(const Vector& vector, std::string& events) {
  State state;
  state.vector = &vector;
  active = &state;
  reset_candidate_lookup_dependencies();
  auto& hooks = candidate_lookup_dependencies();
  hooks.initialize_output = &initialize_output;
  hooks.initialize_scratch = &initialize_scratch;
  hooks.neighbor_coordinates = &neighbor_coordinates;
  hooks.copy_coordinate = &copy_coordinate;
  hooks.tile_occupant = &tile_occupant;
  hooks.tile_action_code = &tile_action_code;
  hooks.indexed_class_byte = &indexed_class_byte;
  hooks.map_width = &map_width;
  hooks.map_height = &map_height;

  std::uint16_t output = 0;
  const auto* const returned = nearest_action_candidate_43f040(
      &output, vector.target, 3U);
  const auto returned_correctly = returned == &output;
  const auto result = returned_correctly ? output : 0xFFFFU;
  events = state.events.str();
  events += "return:";
  events += returned_correctly ? "output:" : "mismatch:";
  reset_candidate_lookup_dependencies();
  active = nullptr;
  return result;
}

std::vector<Vector> probe_vectors() {
  return {
      {"target", 8, 6, 0x0202, false, false, {}, 0x0202},
      {"class-block", 8, 6, 0x0202, false, true, {}, 0x0203},
      {"neighbor", 8, 6, 0x0202, false, false, {{2, 2}}, 0x0203},
      {"chain", 8, 6, 0x0202, false, false,
       {{2, 2}, {3, 2}, {1, 2}, {2, 3}, {2, 1}}, 0x0204},
      {"full-search", 8, 6, 0x0202, true, false, {{6, 5}}, 0x0506},
      {"distance-tie", 8, 6, 0x0202, true, false, {{6, 5}, {5, 6}}, 0x0506},
      {"none", 8, 6, 0x0202, true, false, {}, 0xFFFF},
      {"invalid-target", 8, 6, 0xFFFF, true, false, {{1, 1}}, 0x0101},
  };
}

void print_row(const Vector& vector) {
  std::string events;
  const auto result = execute(vector, events);
  std::cout << "name=" << vector.name << " result=" << hex2(result >> 8)
            << hex2(result) << " events=" << events << '\n';
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << '\n';
  return condition;
}

bool run_checks() {
  for (const auto& vector : probe_vectors()) {
    std::string events;
    const auto result = execute(vector, events);
    if (!expect(result == vector.expected, vector.name.c_str())) return false;
    if (!expect(!events.empty(), "dependency trace")) return false;
  }
  return true;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    for (const auto& vector : probe_vectors()) print_row(vector);
    return 0;
  }
  return run_checks() ? 0 : 1;
}
