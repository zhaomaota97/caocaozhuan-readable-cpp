#include <caocao/native/action_tile_walk.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace caocao::native;

struct State {
  std::uint8_t marker = 7;
  std::uint8_t selected = 0xFFU;
  std::array<std::uint8_t, 512> candidates{};
  std::size_t candidate_cursor = 0;
  std::vector<std::uint8_t> range_appends;
  std::size_t range_append_cursor = 0;
  std::ostringstream events;
};

State* active = nullptr;

void event(const std::string& text) {
  active->events << text << '/';
}

void append_impl(std::uint8_t value, bool emit_event) {
  active->candidates[active->candidate_cursor++] = value;
  if (emit_event) event("append:" + std::to_string(value));
}

std::uint8_t __cdecl write_tile(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint32_t flags, std::uint8_t blocked) noexcept {
  event("tile:" + std::to_string(x) + ":" + std::to_string(y) + ":" +
        std::to_string(marker) + ":" + std::to_string(flags) + ":" +
        std::to_string(blocked));
  if (active->range_append_cursor < active->range_appends.size()) {
    append_impl(active->range_appends[active->range_append_cursor++], true);
  }
  return 0;
}

void __cdecl write_direct(
    const std::uint8_t*, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept {
  event("direct:" + std::to_string(marker) + ":" + std::to_string(flags) +
        ":" + std::to_string(blocked));
}

void __cdecl write_diagonal(
    const std::uint8_t*, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept {
  event("diagonal:" + std::to_string(marker) + ":" + std::to_string(flags) +
        ":" + std::to_string(blocked));
}

void __cdecl write_map(
    std::uint8_t marker, std::uint32_t flags,
    std::uint32_t blocked) noexcept {
  event("sweep:" + std::to_string(marker) + ":" + std::to_string(flags) +
        ":" + std::to_string(blocked));
}

void __cdecl reset_candidates(bool reset) noexcept {
  if (!reset) return;
  active->candidates.fill(0xFFU);
  active->candidate_cursor = 0;
  event("reset");
}

std::uintptr_t __cdecl append_candidate(std::uint8_t value) noexcept {
  append_impl(value, true);
  return active->candidate_cursor;
}

const std::uint8_t* __cdecl candidate_list() noexcept {
  return active->candidates.data();
}

std::uint8_t __cdecl selected_candidate() noexcept {
  return active->selected;
}

void install(State& state) {
  active = &state;
  state.candidates.fill(0xFFU);
  reset_action_tile_walk_dependencies();
  auto& hooks = action_tile_walk_dependencies();
  hooks.write_range_tile = &write_tile;
  hooks.write_direct_neighbors = &write_direct;
  hooks.write_diagonal_neighbors = &write_diagonal;
  hooks.write_entire_map = &write_map;
  hooks.append_candidate = &append_candidate;
  hooks.reset_candidates = &reset_candidates;
  hooks.secondary_candidates = &candidate_list;
  hooks.selected_candidate = &selected_candidate;
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << std::endl;
  return condition;
}

std::uint8_t expand(State& state, std::uint32_t mode,
                    std::uint8_t flags, std::uint8_t blocked) {
  std::array<std::uint8_t, 16> object{};
  object[4] = state.marker;
  const std::uint8_t position[2] = {10, 10};
  return action_expand_range_shape_436586(
      object.data(), nullptr, position, mode, flags, blocked);
}

std::string shape_events(
    const std::string& control,
    const std::vector<std::pair<int, int>>& offsets) {
  std::ostringstream stream;
  if (!control.empty()) stream << control << '/';
  for (const auto [x, y] : offsets) {
    stream << "tile:" << (10 + x) << ':' << (10 + y)
           << ":7:0:1/";
  }
  return stream.str();
}

struct Shape {
  std::string control;
  std::vector<std::pair<int, int>> offsets;
};

Shape expected_shape(std::uint32_t mode) {
  switch (mode) {
    case 0:
      return {"direct:7:0:1", {}};
    case 1:
      return {"direct:7:0:1/diagonal:7:0:1", {}};
    case 2:
      return {"diagonal:7:0:1", {{-2, 0}, {2, 0}, {0, -2}, {0, 2}}};
    case 3:
      return {"diagonal:7:0:1",
              {{-1, -2}, {-1, 2}, {0, -2}, {0, 2}, {1, -2}, {1, 2},
               {2, -1}, {-2, -1}, {2, 0}, {-2, 0}, {2, 1}, {-2, 1},
               {-3, 0}, {3, 0}, {0, -3}, {0, 3}}};
    case 4:
      return {"diagonal:7:0:1",
              {{-1, -2}, {-1, 2}, {0, -2}, {0, 2}, {1, -2}, {1, 2},
               {2, -1}, {-2, -1}, {2, 0}, {-2, 0}, {2, 1}, {-2, 1},
               {-1, -3}, {-1, 3}, {0, -3}, {0, 3}, {1, -3}, {1, 3},
               {3, -1}, {-3, -1}, {3, 0}, {-3, 0}, {3, 1}, {-3, 1},
               {-2, -2}, {2, 2}, {2, -2}, {-2, 2},
               {-4, 0}, {4, 0}, {0, -4}, {0, 4}}};
    case 5:
      return {"direct:7:0:1", {{-2, 0}, {2, 0}, {0, -2}, {0, 2}}};
    case 6:
      return {"direct:7:0:1/diagonal:7:0:1",
              {{-2, 0}, {2, 0}, {0, -2}, {0, 2}}};
    case 7: {
      std::vector<std::pair<int, int>> offsets;
      for (int y = -4; y <= 4; ++y) {
        for (int x = -4; x <= 4; ++x) {
          if (std::abs(x) + std::abs(y) == 4) offsets.emplace_back(x, y);
        }
      }
      return {"", offsets};
    }
    case 8: {
      std::vector<std::pair<int, int>> offsets;
      for (int radius = 4; radius <= 5; ++radius) {
        for (int y = -radius; y <= radius; ++y) {
          for (int x = -radius; x <= radius; ++x) {
            if (std::abs(x) + std::abs(y) == radius)
              offsets.emplace_back(x, y);
          }
        }
      }
      return {"", offsets};
    }
    case 9:
      return {"", {{-2, 0}, {2, 0}, {0, -2}, {0, 2}}};
    case 10:
      return {"sweep:7:0:1", {}};
    case 11:
      return {"", {}};
    case 12:
      return {"direct:7:0:1/diagonal:7:0:1",
              {{-1, -2}, {-1, 2}, {0, -2}, {0, 2}, {1, -2}, {1, 2},
               {2, -1}, {-2, -1}, {2, 0}, {-2, 0}, {2, 1}, {-2, 1},
               {-3, 0}, {3, 0}, {0, -3}, {0, 3}}};
    case 13:
      return {"direct:7:0:1/diagonal:7:0:1",
              {{-1, -2}, {-1, 2}, {0, -2}, {0, 2}, {1, -2}, {1, 2},
               {2, -1}, {-2, -1}, {2, 0}, {-2, 0}, {2, 1}, {-2, 1},
               {-1, -3}, {-1, 3}, {0, -3}, {0, 3}, {1, -3}, {1, 3},
               {3, -1}, {-3, -1}, {3, 0}, {-3, 0}, {3, 1}, {-3, 1},
               {-2, -2}, {2, 2}, {2, -2}, {-2, 2},
               {-4, 0}, {4, 0}, {0, -4}, {0, 4}}};
    case 14:
      return {"", {{-3, -1}, {3, -1}, {-1, -3}, {-1, 3},
                   {-3, 0}, {3, 0}, {0, -3}, {0, 3},
                   {-3, 1}, {3, 1}, {1, -3}, {1, 3}}};
    case 15:
      return {"", {{-2, -3}, {-2, 3}, {-3, -2}, {3, -2},
                   {-1, -3}, {-1, 3}, {-3, -1}, {3, -1},
                   {0, -3}, {0, 3}, {-3, 0}, {3, 0},
                   {1, -3}, {1, 3}, {-3, 1}, {3, 1},
                   {2, -3}, {2, 3}, {-3, 2}, {3, 2}}};
    default:
      return {};
  }
}

bool test_shapes() {
  for (std::uint32_t mode = 0; mode <= 15; ++mode) {
    State state;
    install(state);
    const auto result = expand(state, mode, 0, 1);
    const auto shape = expected_shape(mode);
    if (!expect(result == 0xFFU, "blocked shape returns FF")) return false;
    if (!expect(state.events.str() ==
                    shape_events(shape.control, shape.offsets),
                "range shape order")) return false;
  }
  return true;
}

bool test_control_paths() {
  State state;
  install(state);
  const auto invalid = expand(state, 0xFFU, 1, 0);
  if (!expect(invalid == 0xFFU, "invalid mode result")) return false;
  if (!expect(state.events.str().empty(), "invalid mode has no side effects"))
    return false;

  state = State{};
  install(state);
  (void)expand(state, 0x85U, 0, 1);
  const auto high_bit_shape = expected_shape(5);
  if (!expect(state.events.str() ==
                  shape_events(high_bit_shape.control, high_bit_shape.offsets),
              "mode high bit ignored")) return false;

  state = State{};
  install(state);
  (void)expand(state, 0, 1, 1);
  if (!expect(state.events.str() == "tile:10:10:7:1:1/direct:7:1:1/",
              "center precedes shape")) return false;
  return true;
}

bool test_candidate_return() {
  State state;
  state.selected = 5;
  state.range_appends = {5};
  install(state);
  const auto hit = expand(state, 11, 1, 0);
  if (!expect(hit == 5, "candidate hit")) return false;
  if (!expect(state.events.str() ==
                  "reset/tile:10:10:7:1:0/append:5/append:255/",
              "candidate hit order")) return false;

  state = State{};
  state.selected = 6;
  state.range_appends = {5};
  install(state);
  const auto miss = expand(state, 11, 1, 0);
  return expect(miss == 5U, "candidate miss preserves last candidate") &&
      expect(state.events.str() ==
                 "reset/tile:10:10:7:1:0/append:5/append:255/",
             "candidate miss order");
}

std::string candidate_bytes(const State& state) {
  std::ostringstream stream;
  for (std::size_t index = 0; index < state.candidates.size(); ++index) {
    if (state.candidates[index] == 0xFFU) break;
    if (index != 0) stream << ':';
    stream << static_cast<unsigned>(state.candidates[index]);
  }
  return stream.str();
}

void print_probe_row(const char* name, std::uint8_t result,
                     const State& state) {
  std::cout << "name=" << name << " result=" << std::hex
            << std::setw(8) << std::setfill('0')
            << static_cast<unsigned>(result) << std::dec << " events="
            << state.events.str() << " candidates=" << candidate_bytes(state)
            << std::endl;
}

int run_probe() {
  for (std::uint32_t mode = 0; mode <= 15; ++mode) {
    State state;
    install(state);
    const auto result = expand(state, mode, 0, 1);
    const auto name = "shape" + std::to_string(mode);
    print_probe_row(name.c_str(), result, state);
  }

  State state;
  install(state);
  auto result = expand(state, 0, 1, 1);
  print_probe_row("center", result, state);

  state = State{};
  install(state);
  result = expand(state, 0x85U, 0, 1);
  print_probe_row("highbit", result, state);

  state = State{};
  install(state);
  result = expand(state, 0xFFU, 1, 0);
  print_probe_row("invalid", result, state);

  state = State{};
  state.selected = 5;
  state.range_appends = {5};
  install(state);
  result = expand(state, 11, 1, 0);
  print_probe_row("candidate_hit", result, state);

  state = State{};
  state.selected = 6;
  state.range_appends = {5};
  install(state);
  result = expand(state, 11, 1, 0);
  print_probe_row("candidate_miss", result, state);
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    return run_probe();
  }
  const bool passed =
      test_shapes() && test_control_paths() && test_candidate_return();
  reset_action_tile_walk_dependencies();
  active = nullptr;
  return passed ? 0 : 1;
}
