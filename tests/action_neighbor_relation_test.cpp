#include <caocao/native/action_neighbor_relation.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct State {
  std::uint32_t action_index = 3;
  bool marker_present = false;
  std::array<std::array<std::uint8_t, 2>, 4> neighbors{{
      {0xFFU, 0xFFU}, {0xFFU, 0xFFU}, {0xFFU, 0xFFU}, {0xFFU, 0xFFU}}};
  std::array<std::uint8_t, 4> occupants{{0xFFU, 0xFFU, 0xFFU, 0xFFU}};
  bool self_group = false;
  bool occupant_group = false;
  std::array<std::uint8_t, 16> self{};
  std::array<std::uint8_t, 16> action{};
  std::int32_t last_direction = -1;
  std::ostringstream events;
};

State* active = nullptr;

void event(const std::string& text) {
  active->events << text << '/';
}

std::uint32_t __fastcall action_index(
    const void*, void*) noexcept {
  event("index:" + std::to_string(active->action_index));
  return active->action_index;
}

const void* __cdecl action_record(std::uint32_t index) noexcept {
  event("record:" + std::to_string(index));
  return active->action.data();
}

std::uint32_t __fastcall has_marker(
    void*, void*, std::int32_t marker) noexcept {
  event("marker:" + std::to_string(marker));
  return active->marker_present ? 1U : 0U;
}

std::uint8_t* __cdecl neighbor(
    const std::uint8_t*, std::uint32_t direction) noexcept {
  active->last_direction = static_cast<std::int32_t>(direction);
  event("neighbor:" + std::to_string(direction));
  return active->neighbors[direction].data();
}

std::uint8_t* __cdecl copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy:" + std::to_string(active->last_direction));
  return destination;
}

std::uint8_t __cdecl tile_occupant(
    const std::uint8_t* position) noexcept {
  event("occupant:" + std::to_string(position[0]) + ":" +
        std::to_string(position[1]));
  return active->occupants[active->last_direction];
}

bool __cdecl is_first_group(const void* record) noexcept {
  if (record == active->self.data()) {
    event("group:self");
    return active->self_group;
  }
  event("group:occupant");
  return active->occupant_group;
}

void install(State& state) {
  active = &state;
  reset_action_neighbor_relation_dependencies();
  auto& hooks = action_neighbor_relation_dependencies();
  hooks.action_index = &action_index;
  hooks.action_record = &action_record;
  hooks.has_marker = &has_marker;
  hooks.neighbor_coordinates = &neighbor;
  hooks.copy_pair = &copy_pair;
  hooks.tile_occupant = &tile_occupant;
  hooks.is_first_group = &is_first_group;
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << std::endl;
  return condition;
}

std::uint32_t run(State& state) {
  const std::uint8_t position[2] = {10, 10};
  return action_has_adjacent_opponent_437d59(
      state.self.data(), nullptr, position);
}

bool test_marker_short_circuit() {
  State state;
  state.marker_present = true;
  install(state);
  const auto result = run(state);
  return expect(result == 0U, "marker result") &&
      expect(state.events.str() == "index:3/record:3/marker:33/",
             "marker short circuit");
}

bool test_empty_neighbors() {
  State state;
  install(state);
  const auto result = run(state);
  const std::string expected =
      "index:3/record:3/marker:33/"
      "neighbor:0/copy:0/neighbor:1/copy:1/"
      "neighbor:2/copy:2/neighbor:3/copy:3/";
  return expect(result == 0U, "empty result") &&
      expect(state.events.str() == expected, "empty order");
}

bool test_occupants_and_groups() {
  State state;
  state.neighbors = {{{10, 9}, {11, 10}, {10, 11}, {9, 10}}};
  state.occupants = {{0xFFU, 4U, 5U, 6U}};
  state.occupant_group = true;
  install(state);
  const auto different = run(state);
  const std::string expected =
      "index:3/record:3/marker:33/"
      "neighbor:0/copy:0/occupant:10:9/"
      "neighbor:1/copy:1/occupant:11:10/group:occupant/group:self/";
  if (!expect(different == 1U, "opposite group result")) return false;
  if (!expect(state.events.str() == expected, "opposite group order"))
    return false;

  state = State{};
  state.neighbors = {{{10, 9}, {11, 10}, {10, 11}, {9, 10}}};
  state.occupants = {{0xFFU, 4U, 5U, 6U}};
  install(state);
  const auto same = run(state);
  return expect(same == 0U, "same group result");
}

std::string probe_name(const State&) {
  return {};
}

void print_probe_row(const char* name, std::uint32_t result,
                     const State& state) {
  std::cout << "name=" << name << " result=" << std::hex
            << std::setw(8) << std::setfill('0') << result << std::dec
            << " events=" << state.events.str() << std::endl;
}

State vector_state(const char* name) {
  State state;
  const std::string value(name);
  if (value == "marker") {
    state.marker_present = true;
  } else if (value == "empty") {
  } else if (value == "first_different") {
    state.neighbors = {{{10, 9}, {11, 10}, {10, 11}, {9, 10}}};
    state.occupants = {{4U, 5U, 6U, 7U}};
    state.occupant_group = true;
  } else if (value == "second_different") {
    state.neighbors = {{{0xFFU, 0xFFU}, {11, 10}, {10, 11}, {9, 10}}};
    state.occupants = {{0xFFU, 5U, 6U, 7U}};
    state.occupant_group = true;
  } else if (value == "last_different") {
    state.neighbors = {{{10, 9}, {11, 10}, {10, 11}, {9, 10}}};
    state.occupants = {{4U, 5U, 6U, 7U}};
    state.self_group = true;
    state.occupant_group = false;
  } else if (value == "same_all") {
    state.neighbors = {{{10, 9}, {11, 10}, {10, 11}, {9, 10}}};
    state.occupants = {{4U, 5U, 6U, 7U}};
  } else if (value == "high_index") {
    state.action_index = 0x1003U;
    state.neighbors = {{{10, 9}, {11, 10}, {10, 11}, {9, 10}}};
    state.occupants = {{4U, 5U, 6U, 7U}};
    state.occupant_group = true;
  }
  return state;
}

int run_probe() {
  for (const char* name : {"marker", "empty", "first_different",
                           "second_different", "last_different", "same_all",
                           "high_index"}) {
    auto state = vector_state(name);
    install(state);
    const auto result = run(state);
    print_probe_row(name, result, state);
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    return run_probe();
  }
  const bool passed =
      test_marker_short_circuit() && test_empty_neighbors() &&
      test_occupants_and_groups();
  reset_action_neighbor_relation_dependencies();
  active = nullptr;
  return passed ? 0 : 1;
}
