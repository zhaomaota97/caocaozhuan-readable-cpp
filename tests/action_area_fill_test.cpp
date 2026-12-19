#include <caocao/native/action_area_fill.hpp>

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
  std::uint8_t action_code = 0;
  std::uint8_t occupant = 0xFF;
  std::array<std::array<std::uint8_t, 2>, 4> neighbors{};
};

struct State {
  std::string name;
  std::uint8_t start_x = 2;
  std::uint8_t start_y = 2;
  std::int32_t amount = 10;
  std::uint8_t unit = 3;
  std::uint8_t unit_stat = 1;
  std::uint8_t action_class = 0;
  std::uint8_t unit_x = 9;
  std::uint8_t unit_y = 9;
  std::array<Node, 4> nodes{};
  std::size_t node_count = 0;
  std::array<std::uint8_t, 256> block{};
  std::ostringstream events;
};

State* active = nullptr;

const Node* find_node(std::uint8_t x, std::uint8_t y) {
  for (std::size_t index = 0; index < active->node_count; ++index) {
    const auto& item = active->nodes[index];
    if (item.x == x && item.y == y) return &item;
  }
  return nullptr;
}

void add_node(State& state, std::uint8_t x, std::uint8_t y,
              std::uint8_t occupant,
              std::array<std::array<std::uint8_t, 2>, 4> neighbors) {
  auto& item = state.nodes[state.node_count++];
  item.x = x;
  item.y = y;
  item.action_code = 2;
  item.occupant = occupant;
  item.neighbors = neighbors;
}

std::uint8_t __cdecl action_code_entry(
    const std::uint8_t* coordinates) noexcept {
  const auto* const item = find_node(coordinates[0], coordinates[1]);
  const auto value = item == nullptr ? 0xFFU : item->action_code;
  active->events << "code:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << '='
                 << static_cast<unsigned>(value) << ':';
  return value;
}

std::uint8_t* __cdecl block_entry() noexcept {
  active->events << "block:";
  return active->block.data();
}

std::uint8_t __cdecl width_entry() noexcept {
  return 16;
}

const void* __cdecl unit_entry(std::uint8_t) noexcept {
  return active;
}

std::uint32_t __fastcall stat_entry(const void*, void*) noexcept {
  active->events << "stat:" << static_cast<unsigned>(active->unit_stat) << ':';
  return active->unit_stat;
}

std::uint8_t __cdecl occupant_entry(
    const std::uint8_t* coordinates) noexcept {
  const auto* const item = find_node(coordinates[0], coordinates[1]);
  const auto value = item == nullptr ? 0xFFU : item->occupant;
  active->events << "occupant:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << '='
                 << static_cast<unsigned>(value) << ':';
  return value;
}

std::uintptr_t __fastcall unit_coordinates_entry(
    const void*, void*) noexcept {
  static std::array<std::uint8_t, 2> coordinates{};
  coordinates[0] = active->unit_x;
  coordinates[1] = active->unit_y;
  active->events << "unit:" << static_cast<unsigned>(active->unit_x) << ':'
                 << static_cast<unsigned>(active->unit_y) << ':';
  return reinterpret_cast<std::uintptr_t>(coordinates.data());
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

std::uint8_t __fastcall class_entry(const void*, void*) noexcept {
  active->events << "class:" << static_cast<unsigned>(active->action_class)
                 << ':';
  return active->action_class;
}

const std::uint8_t* __cdecl neighbor_entry(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  static constexpr std::uint8_t kEmpty[2] = {0xFF, 0xFF};
  const auto* const item = find_node(coordinates[0], coordinates[1]);
  const auto byte_direction = static_cast<std::uint8_t>(direction);
  active->events << "neighbor:" << static_cast<unsigned>(coordinates[0]) << ':'
                 << static_cast<unsigned>(coordinates[1]) << ':'
                 << static_cast<unsigned>(byte_direction) << ':';
  return item == nullptr ? kEmpty : item->neighbors[byte_direction].data();
}

void install(State& state) {
  active = &state;
  reset_action_area_fill_dependencies();
  auto& hooks = action_area_fill_dependencies();
  hooks.action_code = &action_code_entry;
  hooks.block_buffer = &block_entry;
  hooks.map_width = &width_entry;
  hooks.unit_record = &unit_entry;
  hooks.unit_stat = &stat_entry;
  hooks.tile_occupant = &occupant_entry;
  hooks.unit_coordinates = &unit_coordinates_entry;
  hooks.coordinates_equal = &equal_entry;
  hooks.action_class = &class_entry;
  hooks.neighbor_coordinates = &neighbor_entry;
  hooks.recurse = &action_fill_block_area_438178;
}

State make_state(const std::string& name) {
  State state;
  state.name = name;
  constexpr std::array<std::array<std::uint8_t, 2>, 4> kNoNeighbors = {{
      {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}}};
  add_node(state, 2, 2, 0xFF, kNoNeighbors);
  if (name == "below_threshold") {
    state.amount = 8;
  } else if (name == "add_empty") {
    state.amount = 20;
  } else if (name == "existing_nonzero") {
    state.amount = 10;
    state.block[2 + 2 * 16] = 3;
  } else if (name == "occupied_other") {
    state.nodes[0].occupant = 4;
  } else if (name == "occupied_same") {
    state.nodes[0].occupant = 4;
    state.unit_x = 2;
    state.unit_y = 2;
  } else if (name == "stat_ff") {
    state.unit_stat = 0xFF;
  } else if (name == "class15") {
    state.action_class = 15;
  } else if (name == "class16") {
    state.action_class = 16;
  } else if (name == "recursive") {
    state.amount = 20;
    state.nodes[0].neighbors = {{{2, 3}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}}};
    add_node(state, 2, 3, 0xFF, kNoNeighbors);
  }
  return state;
}

std::array<std::uint8_t, 256> run(State& state) {
  install(state);
  const std::uint8_t coordinates[2] = {state.start_x, state.start_y};
  action_fill_block_area_438178(coordinates, state.amount, state.unit);
  return state.block;
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << std::endl;
  return condition;
}

bool test_scenarios() {
  auto below = make_state("below_threshold");
  (void)run(below);
  if (!expect(below.events.str().empty(), "below threshold events")) return false;
  if (!expect(below.block[2 + 2 * 16] == 0, "below threshold write")) return false;

  auto empty = make_state("add_empty");
  (void)run(empty);
  if (!expect(empty.block[2 + 2 * 16] == 20, "empty add")) return false;

  auto existing = make_state("existing_nonzero");
  (void)run(existing);
  if (!expect(existing.block[2 + 2 * 16] == 3, "existing cell")) return false;

  auto other = make_state("occupied_other");
  (void)run(other);
  if (!expect(other.block[2 + 2 * 16] == 0, "other occupant")) return false;

  auto same = make_state("occupied_same");
  (void)run(same);
  if (!expect(same.block[2 + 2 * 16] == 10, "same occupant")) return false;

  auto stat_ff = make_state("stat_ff");
  (void)run(stat_ff);
  if (!expect(stat_ff.events.str().find("occupant:") == std::string::npos,
              "stat ff occupant")) return false;

  auto class15 = make_state("class15");
  (void)run(class15);
  if (!expect(class15.events.str().find("neighbor:") == std::string::npos,
              "class15 recursion")) return false;

  auto recursive = make_state("recursive");
  (void)run(recursive);
  if (!expect(recursive.block[2 + 2 * 16] == 20, "recursive root")) return false;
  if (!expect(recursive.block[2 + 3 * 16] == 10, "recursive child")) return false;
  return true;
}

void print_probe_row(State& state) {
  const auto block = run(state);
  std::cout << "name=" << state.name << " block=";
  for (const auto value : block) {
    std::cout << std::hex << std::setw(2) << std::setfill('0')
              << static_cast<unsigned>(value);
  }
  std::cout << std::dec << " events=" << state.events.str() << std::endl;
}

int run_probe() {
  for (const char* name : {"below_threshold", "add_empty", "existing_nonzero",
                           "occupied_other", "occupied_same", "stat_ff",
                           "class15", "class16", "recursive"}) {
    auto state = make_state(name);
    print_probe_row(state);
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") return run_probe();
  const bool passed = test_scenarios();
  reset_action_area_fill_dependencies();
  active = nullptr;
  return passed ? 0 : 1;
}
