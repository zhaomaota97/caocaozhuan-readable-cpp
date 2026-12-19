#include <caocao/native/action_tile_walk.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct State {
  std::uint8_t width = 4;
  std::uint8_t height = 3;
  std::uint8_t occupant = 0xFFU;
  std::uint8_t marker_unit = 3;
  std::uint8_t occupant_unit = 5;
  bool marker_group = false;
  bool occupant_group = false;
  std::uint32_t occupant_value = 1;
  std::uintptr_t next_candidate_pointer = 0xABCD0001U;
  std::array<std::uint8_t, 2> neighbor{0xFFU, 0xFFU};
  bool valid_neighbors = true;
  std::ostringstream events;
};

State* active = nullptr;

void event(const std::string& text) {
  active->events << text << '/';
}

std::uint8_t map_width() noexcept { return active->width; }
std::uint8_t map_height() noexcept { return active->height; }

std::uintptr_t write_range(std::uint32_t index, std::uint8_t value) noexcept {
  event("range:" + std::to_string(index) + ":" +
        std::to_string(value));
  return 0x11110000U + index;
}

std::uintptr_t write_visibility(
    std::uint32_t index, std::uint8_t value) noexcept {
  event("visibility:" + std::to_string(index) + ":" +
        std::to_string(value));
  return 0x22220000U + index;
}

std::uintptr_t write_blocked(
    std::uint32_t index, std::uint8_t value) noexcept {
  event("blocked:" + std::to_string(index) + ":" +
        std::to_string(value));
  return 0x33330000U + index;
}

std::uint8_t occupant(const std::uint8_t* coordinates) noexcept {
  event("occupant:" + std::to_string(coordinates[0]) + ":" +
        std::to_string(coordinates[1]));
  return active->occupant;
}

bool group(const void* record) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  constexpr std::uintptr_t base = 0x004B2C50U;
  constexpr std::uintptr_t stride = 0x24U;
  return (address - base) / stride == active->marker_unit
      ? active->marker_group
      : active->occupant_group;
}

std::uint32_t value(const void*) noexcept {
  event("value");
  return active->occupant_value;
}

std::uintptr_t append(std::uint8_t candidate) noexcept {
  event("append:" + std::to_string(candidate));
  return active->next_candidate_pointer++;
}

const std::uint8_t* neighbor(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  event("neighbor:" + std::to_string(direction));
  if (!active->valid_neighbors) {
    active->neighbor = {0xFFU, 0xFFU};
  } else if (direction == 0U) {
    active->neighbor = {position[0], static_cast<std::uint8_t>(position[1] - 1U)};
  } else if (direction == 1U) {
    active->neighbor = {static_cast<std::uint8_t>(position[0] + 1U), position[1]};
  } else if (direction == 2U) {
    active->neighbor = {position[0], static_cast<std::uint8_t>(position[1] + 1U)};
  } else {
    active->neighbor = {static_cast<std::uint8_t>(position[0] - 1U), position[1]};
  }
  return active->neighbor.data();
}

std::uint8_t* copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

std::uint8_t __cdecl write_range_tile(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint32_t flags, std::uint8_t blocked) noexcept {
  event("range-call:" + std::to_string(x) + ":" +
        std::to_string(y) + ":" + std::to_string(marker) + ":" +
        std::to_string(flags) + ":" + std::to_string(blocked));
  return 0;
}

void install(State& state) {
  active = &state;
  reset_action_tile_walk_dependencies();
  auto& hooks = action_tile_walk_dependencies();
  hooks.map_width = &map_width;
  hooks.map_height = &map_height;
  hooks.write_range_cell = &write_range;
  hooks.write_visibility_cell = &write_visibility;
  hooks.write_blocked_cell = &write_blocked;
  hooks.tile_occupant = &occupant;
  hooks.unit_is_first_group = &group;
  hooks.unit_value = &value;
  hooks.append_candidate = &append;
  hooks.neighbor_coordinates = &neighbor;
  hooks.copy_pair = &copy_pair;
  hooks.write_range_tile = &write_range_tile;
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << std::endl;
  return condition;
}

bool test_range_tile() {
  State state;
  install(state);
  state.occupant = 0xFFU;
  if (!expect(action_write_range_tile_437a04(4, 0, 7, 0, 0) == 4,
              "x bounds")) return false;
  if (!expect(state.events.str().empty(), "no x side effects"))
    return false;
  if (!expect(action_write_range_tile_437a04(1, 3, 7, 0, 0) == 3,
              "y bounds")) return false;
  if (!expect(state.events.str().empty(), "no y side effects"))
    return false;

  (void)action_write_range_tile_437a04(2, 1, 0x21, 0, 0);
  if (!expect(state.events.str() ==
                  "range:6:33/visibility:6:33/occupant:2:1/",
              "empty tile order")) return false;

  state.events.str("");
  state.occupant = 5;
  state.occupant_group = true;
  state.occupant_value = 9;
  if (!expect(action_write_range_tile_437a04(2, 1, 3, 0, 0) == 1,
              "candidate return byte")) return false;
  if (!expect(state.events.str() ==
                  "range:6:3/visibility:6:3/occupant:2:1/value/append:5/",
              "opposite group candidate")) return false;

  state.events.str("");
  state.occupant_group = false;
  (void)action_write_range_tile_437a04(2, 1, 3, 1, 0);
  if (!expect(state.events.str() ==
                  "range:6:3/visibility:6:3/occupant:2:1/value/append:5/",
              "flag one accepts same group")) return false;

  state.events.str("");
  state.occupant_group = true;
  (void)action_write_range_tile_437a04(2, 1, 3, 1, 0);
  if (!expect(state.events.str() ==
                  "range:6:3/visibility:6:3/occupant:2:1/",
              "flag one rejects opposite group")) return false;

  state.events.str("");
  state.occupant_group = false;
  (void)action_write_range_tile_437a04(2, 1, 3, 0x80U, 0);
  if (!expect(state.events.str() == "occupant:2:1/",
              "flag 0x80 suppresses maps")) return false;

  state.events.str("");
  if (!expect(action_write_range_tile_437a04(2, 1, 3, 0, 1) == 6,
              "blocked callback return")) return false;
  if (!expect(state.events.str() ==
                  "range:6:3/visibility:6:3/blocked:6:1/",
              "blocked map path")) return false;
  return true;
}

bool test_direct_neighbors() {
  State state;
  state.width = 5;
  state.height = 5;
  state.occupant = 0xFFU;
  install(state);
  const std::uint8_t origin[2] = {2, 2};
  action_write_direct_neighbors_437bfa(origin, 0, 0, 6);
  const std::string expected =
      "neighbor:0/range-call:2:1:6:0:0/"
      "neighbor:1/range-call:3:2:6:0:0/"
      "neighbor:2/range-call:2:3:6:0:0/"
      "neighbor:3/range-call:1:2:6:0:0/";
  if (!expect(state.events.str() == expected, "direct order"))
    return false;

  state.events.str("");
  state.valid_neighbors = false;
  action_write_direct_neighbors_437bfa(origin, 0, 0, 6);
  return expect(state.events.str() ==
                    "neighbor:0/neighbor:1/neighbor:2/neighbor:3/",
                "direct sentinel");
}

bool test_diagonal_neighbors() {
  State state;
  state.width = 5;
  state.height = 5;
  state.occupant = 0xFFU;
  install(state);
  const std::uint8_t origin[2] = {2, 2};
  action_write_diagonal_neighbors_437c7a(origin, 0, 0, 6);
  const std::string expected =
      "range-call:3:1:6:0:0/"
      "range-call:3:3:6:0:0/"
      "range-call:1:3:6:0:0/"
      "range-call:1:1:6:0:0/";
  return expect(state.events.str() == expected, "diagonal order");
}

bool test_entire_map() {
  State state;
  state.width = 3;
  state.height = 2;
  install(state);
  action_write_entire_map_437ce9(7, 0x101U, 0x100U);
  const std::string expected =
      "range-call:0:0:7:1:0/"
      "range-call:1:0:7:1:0/"
      "range-call:2:0:7:1:0/"
      "range-call:0:1:7:1:0/"
      "range-call:1:1:7:1:0/"
      "range-call:2:1:7:1:0/";
  if (!expect(state.events.str() == expected, "entire map order"))
    return false;

  state.events.str("");
  state.width = 0;
  action_write_entire_map_437ce9(7, 0, 0);
  if (!expect(state.events.str().empty(), "zero width"))
    return false;

  state.events.str("");
  state.width = 2;
  state.height = 0;
  action_write_entire_map_437ce9(7, 0, 0);
  return expect(state.events.str().empty(), "zero height");
}

void print_probe_row(const char* name, std::uint8_t result,
                     const State& state) {
  std::cout << "name=" << name << " result="
            << std::hex << std::setw(8) << std::setfill('0')
            << static_cast<unsigned>(result) << std::dec << " events="
            << state.events.str() << std::endl;
}

int run_probe() {
  State state;
  install(state);
  state.occupant = 0xFFU;
  print_probe_row("x_bounds",
                  action_write_range_tile_437a04(4, 0, 7, 0, 0), state);

  state = State{};
  install(state);
  state.occupant = 0xFFU;
  print_probe_row("y_bounds",
                  action_write_range_tile_437a04(1, 3, 7, 0, 0), state);

  state = State{};
  install(state);
  state.occupant = 0xFFU;
  print_probe_row("empty",
                  action_write_range_tile_437a04(2, 1, 0x21, 0, 0), state);

  state = State{};
  install(state);
  state.occupant = 5;
  state.occupant_group = true;
  state.occupant_value = 9;
  print_probe_row("candidate",
                  action_write_range_tile_437a04(2, 1, 3, 0, 0), state);

  state = State{};
  install(state);
  state.occupant = 5;
  state.occupant_value = 9;
  print_probe_row("same",
                  action_write_range_tile_437a04(2, 1, 3, 1, 0), state);

  state = State{};
  install(state);
  state.occupant = 5;
  state.occupant_group = true;
  state.occupant_value = 9;
  print_probe_row("reject",
                  action_write_range_tile_437a04(2, 1, 3, 1, 0), state);

  state = State{};
  install(state);
  state.occupant = 0xFFU;
  print_probe_row("hidden",
                  action_write_range_tile_437a04(2, 1, 3, 0x80U, 0), state);

  state = State{};
  install(state);
  (void)action_write_range_tile_437a04(2, 1, 3, 0, 1);
  print_probe_row("blocked", 1, state);

  state = State{};
  state.width = 5;
  state.height = 5;
  state.occupant = 0xFFU;
  install(state);
  const std::uint8_t origin[2] = {2, 2};
  action_write_direct_neighbors_437bfa(origin, 0, 0, 6);
  print_probe_row("direct", 0, state);

  state = State{};
  state.width = 5;
  state.height = 5;
  state.occupant = 0xFFU;
  state.valid_neighbors = false;
  install(state);
  action_write_direct_neighbors_437bfa(origin, 0, 0, 6);
  print_probe_row("direct_invalid", 0, state);

  state = State{};
  state.width = 5;
  state.height = 5;
  state.occupant = 0xFFU;
  install(state);
  action_write_diagonal_neighbors_437c7a(origin, 0, 0, 6);
  print_probe_row("diagonal", 0, state);

  state = State{};
  state.width = 3;
  state.height = 2;
  install(state);
  action_write_entire_map_437ce9(7, 0x101U, 0x100U);
  print_probe_row("sweep", 0, state);

  state = State{};
  state.width = 0;
  state.height = 0;
  install(state);
  action_write_entire_map_437ce9(7, 0x101U, 0x100U);
  print_probe_row("sweep_empty", 0, state);
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    return run_probe();
  }
  const bool passed =
      test_range_tile() && test_direct_neighbors() &&
      test_diagonal_neighbors() && test_entire_map();
  reset_action_tile_walk_dependencies();
  active = nullptr;
  return passed ? 0 : 1;
}
