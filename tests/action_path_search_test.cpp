#include <caocao/native/action_path_search.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct Node {
  std::uint8_t x = 0xFF;
  std::uint8_t y = 0xFF;
  std::uint8_t tile_value = 0xFF;
  std::uint8_t action_code = 0xFF;
  std::uint8_t occupant = 0xFF;
  std::array<std::array<std::uint8_t, 2>, 4> neighbors{};
  std::array<std::uint8_t, 4> opponents{};
};

struct State {
  std::string name;
  std::uint8_t start_x = 0;
  std::uint8_t start_y = 0;
  std::uint8_t destination_x = 0;
  std::uint8_t destination_y = 0;
  std::uint8_t budget = 0;
  std::uint8_t finalize_mode = 0;
  std::uint8_t object_unit = 0;
  std::uint8_t object_flags = 0;
  std::uint8_t self_group = 0;
  std::array<Node, 8> nodes{};
  std::size_t node_count = 0;
  std::array<std::uint8_t, 16> path{};
  std::array<std::uint8_t, 256> action_costs{};
  std::uint8_t last_direction = 0;
  bool last_direction_valid = false;
  std::ostringstream events;
};

State* active = nullptr;

void reset_events(State& state) {
  state.events.str({});
  state.events.clear();
  state.last_direction_valid = false;
}

void add_node(State& state, std::uint8_t x, std::uint8_t y,
              std::uint8_t tile_value, std::uint8_t action_code,
              std::uint8_t occupant,
              std::array<std::array<std::uint8_t, 2>, 4> neighbors,
              std::array<std::uint8_t, 4> opponents) {
  auto& item = state.nodes[state.node_count++];
  item.x = x;
  item.y = y;
  item.tile_value = tile_value;
  item.action_code = action_code;
  item.occupant = occupant;
  item.neighbors = neighbors;
  item.opponents = opponents;
}

const Node* find_node(const std::uint8_t* coordinates) {
  for (std::size_t index = 0; index < active->node_count; ++index) {
    const auto& item = active->nodes[index];
    if (item.x == coordinates[0] && item.y == coordinates[1]) return &item;
  }
  return nullptr;
}

std::uint32_t __fastcall mask_entry(
    const void* object, void*, std::uint32_t mask) noexcept {
  const auto flags = static_cast<const std::uint8_t*>(object)[0x0D];
  active->events << "mask:" << (mask & 0xFFU) << ':';
  return (flags & (mask & 0xFFU)) == (mask & 0xFFU) ? 1U : 0U;
}

bool __cdecl group_entry(const void* record) noexcept {
  active->events << "group:" << ((record == active) ? active->self_group : 0)
                 << ':';
  return active->self_group != 0;
}

std::uint8_t* __cdecl buffer_entry() noexcept {
  active->events << "buffer:";
  return active->path.data();
}

std::uint8_t __cdecl occupant_entry(
    const std::uint8_t* coordinates) noexcept {
  const auto* const item = find_node(coordinates);
  const auto value = item == nullptr ? 0xFFU : item->occupant;
  active->events << "occupant:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << '='
                 << static_cast<unsigned>(value) << ':';
  return value;
}

std::uint8_t* __cdecl copy_entry(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  active->events << "copy:" << static_cast<unsigned>(source[0]) << ':'
                 << static_cast<unsigned>(source[1]) << ':';
  return destination;
}

std::uint32_t __cdecl equal_entry(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  const auto equal = left[0] == right[0] && left[1] == right[1];
  active->events << "equal:" << static_cast<unsigned>(left[0]) << ':'
                 << static_cast<unsigned>(left[1]) << ':'
                 << static_cast<unsigned>(right[0]) << ':'
                 << static_cast<unsigned>(right[1]) << '=' << equal << ':';
  return equal ? 1U : 0U;
}

const std::uint8_t* __cdecl neighbor_entry(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  static constexpr std::uint8_t kEmpty[2] = {0xFF, 0xFF};
  const auto byte_direction = static_cast<std::uint8_t>(direction);
  active->last_direction = byte_direction;
  active->last_direction_valid = true;
  active->events << "neighbor:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << ':'
                 << static_cast<unsigned>(byte_direction) << ':';
  const auto* const item = find_node(coordinates);
  return item == nullptr ? kEmpty : item->neighbors[byte_direction].data();
}

std::uint32_t __fastcall opponent_entry(
    const void*, void*, const std::uint8_t* coordinates) noexcept {
  const auto direction = active->last_direction_valid
      ? active->last_direction : 0xFFU;
  std::uint8_t value = 0;
  for (std::size_t index = 0; index < active->node_count; ++index) {
    auto& item = active->nodes[index];
    if (item.neighbors[direction][0] == coordinates[0] &&
        item.neighbors[direction][1] == coordinates[1]) {
      value = item.opponents[direction];
      break;
    }
  }
  active->events << "opponent:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << '='
                 << static_cast<unsigned>(value) << ':';
  active->last_direction_valid = false;
  return value;
}

std::uint8_t __cdecl tile_value_entry(
    const std::uint8_t* coordinates) noexcept {
  const auto* const item = find_node(coordinates);
  const auto value = item == nullptr ? 0xFFU : item->tile_value;
  active->events << "buffer:";
  return value;
}

std::uint8_t __cdecl action_code_entry(
    const std::uint8_t* coordinates) noexcept {
  const auto* const item = find_node(coordinates);
  const auto value = item == nullptr ? 0xFFU : item->action_code;
  active->events << "action:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << '='
                 << static_cast<unsigned>(value) << ':';
  return value;
}

std::uint8_t __fastcall cost_entry(
    const void*, void*, std::uint8_t action) noexcept {
  const auto value = active->action_costs[action];
  active->events << "cost:" << static_cast<unsigned>(action) << '='
                 << static_cast<unsigned>(value) << ':';
  return value;
}

void __cdecl finalize_entry(
    const std::uint8_t* coordinates, std::uint32_t amount,
    std::uint8_t unit) noexcept {
  active->events << "finalize:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << ':'
                 << amount << ':' << static_cast<unsigned>(unit) << ':';
}

void install(State& state) {
  active = &state;
  reset_action_path_search_dependencies();
  auto& hooks = action_path_search_dependencies();
  hooks.mask_is_set = &mask_entry;
  hooks.group_is_first = &group_entry;
  hooks.path_buffer = &buffer_entry;
  hooks.tile_occupant = &occupant_entry;
  hooks.copy_pair = &copy_entry;
  hooks.coordinates_equal = &equal_entry;
  hooks.neighbor_coordinates = &neighbor_entry;
  hooks.has_adjacent_opponent = &opponent_entry;
  hooks.tile_value = &tile_value_entry;
  hooks.action_code = &action_code_entry;
  hooks.action_cost = &cost_entry;
  hooks.finalize_area = &finalize_entry;
}

State make_state(const std::string& name) {
  State state;
  state.name = name;
  state.path.fill(0xAA);
  state.action_costs.fill(0xFF);
  state.object_flags = 0x80;
  constexpr std::array<std::array<std::uint8_t, 2>, 4> kNoNeighbors = {{
      {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}}};
  constexpr std::array<std::uint8_t, 4> kNoOpponents = {{0, 0, 0, 0}};

  if (name == "direct") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 5; state.destination_y = 4;
    state.budget = 4; state.finalize_mode = 1; state.object_unit = 9;
    state.action_costs[2] = 1;
    add_node(state, 5, 5, 5, 0, 0xFF,
             {{{5, 4}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             {{1, 0, 0, 0}});
    add_node(state, 5, 4, 1, 2, 7, kNoNeighbors, kNoOpponents);
  } else if (name == "cannot_leave") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 9; state.destination_y = 9;
    state.budget = 2; state.finalize_mode = 1; state.object_unit = 9;
    state.object_flags = 0;
    state.action_costs[3] = 2;
    add_node(state, 5, 5, 5, 0, 0xFF,
             {{{5, 4}, {6, 5}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             {{1, 0, 0, 0}});
    add_node(state, 5, 4, 1, 2, 7, kNoNeighbors, kNoOpponents);
    add_node(state, 6, 5, 4, 3, 0xFF, kNoNeighbors, kNoOpponents);
  } else if (name == "budget") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 6; state.destination_y = 5;
    state.budget = 3; state.object_unit = 9;
    state.action_costs[4] = 4; state.action_costs[5] = 2;
    add_node(state, 5, 5, 8, 0, 0xFF,
             {{{4, 5}, {6, 5}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             kNoOpponents);
    add_node(state, 4, 5, 2, 4, 0xFF, kNoNeighbors, kNoOpponents);
    add_node(state, 6, 5, 3, 5, 0xFF, kNoNeighbors, kNoOpponents);
  } else if (name == "tie") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 9; state.destination_y = 9;
    state.budget = 5; state.object_unit = 9;
    state.action_costs[6] = 1; state.action_costs[7] = 0;
    add_node(state, 5, 5, 8, 0, 0xFF,
             {{{4, 5}, {6, 5}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             kNoOpponents);
    add_node(state, 4, 5, 4, 6, 0xFF, kNoNeighbors, kNoOpponents);
    add_node(state, 6, 5, 4, 7, 0xFF, kNoNeighbors, kNoOpponents);
  } else if (name == "reverse") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 6; state.destination_y = 4;
    state.budget = 10; state.finalize_mode = 1; state.object_unit = 9;
    state.action_costs[8] = 1; state.action_costs[9] = 1;
    add_node(state, 5, 5, 8, 0, 0xFF,
             {{{5, 4}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             kNoOpponents);
    add_node(state, 5, 4, 4, 8, 0xFF,
             {{{0xFF, 0xFF}, {6, 4}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             kNoOpponents);
    add_node(state, 6, 4, 2, 9, 2, kNoNeighbors, kNoOpponents);
  } else if (name == "no_route") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 9; state.destination_y = 9;
    state.budget = 5; state.finalize_mode = 1; state.object_unit = 9;
    state.action_costs[10] = 1; state.action_costs[11] = 1;
    add_node(state, 5, 5, 1, 0, 0xFF,
             {{{4, 5}, {6, 5}, {0xFF, 0xFF}, {0xFF, 0xFF}}},
             kNoOpponents);
    add_node(state, 4, 5, 1, 10, 0xFF, kNoNeighbors, kNoOpponents);
    add_node(state, 6, 5, 2, 11, 0xFF, kNoNeighbors, kNoOpponents);
  } else if (name == "mode_zero") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 9; state.destination_y = 9;
    state.budget = 5; state.object_unit = 9;
    add_node(state, 5, 5, 1, 0, 0xFF, kNoNeighbors, kNoOpponents);
  } else if (name == "at_destination") {
    state.start_x = 5; state.start_y = 5;
    state.destination_x = 5; state.destination_y = 5;
    state.budget = 5; state.finalize_mode = 1; state.object_unit = 9;
    add_node(state, 5, 5, 1, 0, 0xFF, kNoNeighbors, kNoOpponents);
  }
  return state;
}

std::uint8_t run(State& state) {
  install(state);
  reset_events(state);
  const std::uint8_t current[2] = {state.start_x, state.start_y};
  const std::uint8_t destination[2] = {
      state.destination_x, state.destination_y};
  std::array<std::uint8_t, 16> object{};
  object[4] = state.object_unit;
  object[0x0D] = state.object_flags;
  const auto* const result = action_search_path_437e2e(
      object.data(), nullptr, destination, current,
      state.budget, state.finalize_mode);
  return result[0];
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << std::endl;
  return condition;
}

bool test_scenarios() {
  auto direct = make_state("direct");
  if (!expect(run(direct) == 2U, "direct result")) return false;
  if (!expect(direct.path[1] == 0xAAU, "direct path length")) return false;
  if (!expect(direct.events.str().find("finalize:") == std::string::npos,
              "direct must not finalize on destination")) return false;

  auto cannot_leave = make_state("cannot_leave");
  if (!expect(run(cannot_leave) == 0U, "cannot-leave result")) return false;
  if (!expect(cannot_leave.path[1] == 3U, "cannot-leave path")) return false;
  if (!expect(cannot_leave.events.str().find("equal:5:4:9:9=0:buffer:") ==
                   std::string::npos,
              "cannot-leave must skip destination tile")) return false;
  if (!expect(cannot_leave.events.str().find("finalize:6:5:10:9:") !=
                   std::string::npos, "cannot-leave finalize")) return false;

  auto budget = make_state("budget");
  if (!expect(run(budget) == 3U, "budget result")) return false;
  if (!expect(budget.events.str().find("cost:4=4:") != std::string::npos,
              "budget first cost")) return false;
  if (!expect(budget.events.str().find("cost:5=2:") != std::string::npos,
              "budget second cost")) return false;

  auto tie = make_state("tie");
  if (!expect(run(tie) == 0U, "tie first direction")) return false;
  if (!expect(tie.path[1] == 2U, "tie path")) return false;

  auto reverse = make_state("reverse");
  if (!expect(run(reverse) == 3U, "reverse first direction")) return false;
  if (!expect(reverse.path[1] == 2U, "reverse second direction")) return false;
  if (!expect(reverse.path[2] == 0xAAU, "reverse path length")) return false;
  if (!expect(reverse.events.str().find("finalize:") == std::string::npos,
              "reverse must not finalize on destination")) return false;

  auto no_route = make_state("no_route");
  if (!expect(run(no_route) == 0U, "no-route result")) return false;
  if (!expect(no_route.events.str().find("finalize:5:5:10:9:") !=
                   std::string::npos, "no-route finalize")) return false;

  auto mode_zero = make_state("mode_zero");
  if (!expect(run(mode_zero) == 0U, "mode-zero result")) return false;
  if (!expect(mode_zero.events.str().find("finalize:") ==
                   std::string::npos, "mode-zero finalize")) return false;

  auto at_destination = make_state("at_destination");
  if (!expect(run(at_destination) == 0xFFU, "at-destination result")) {
    return false;
  }
  return expect(at_destination.events.str().find("neighbor:") ==
                    std::string::npos, "at-destination loop");
}

void print_probe_row(State& state) {
  const auto result = run(state);
  std::cout << "name=" << state.name << " result="
            << std::hex << std::setw(8) << std::setfill('0')
            << static_cast<unsigned>(result) << std::dec << " path=";
  for (const auto value : state.path) {
    std::cout << std::hex << std::setw(2) << std::setfill('0')
              << static_cast<unsigned>(value);
  }
  std::cout << std::dec << " events=" << state.events.str() << std::endl;
}

int run_probe() {
  for (const char* name : {"direct", "cannot_leave", "budget", "tie",
                           "reverse", "no_route", "mode_zero",
                           "at_destination"}) {
    auto state = make_state(name);
    print_probe_row(state);
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    return run_probe();
  }
  const bool passed = test_scenarios();
  reset_action_path_search_dependencies();
  active = nullptr;
  return passed ? 0 : 1;
}
