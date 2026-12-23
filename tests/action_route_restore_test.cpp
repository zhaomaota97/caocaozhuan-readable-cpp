#include <caocao/native/action_route_restore.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdlib>
#include <vector>

using namespace caocao::native;

struct RangeCall {
  std::uint32_t budget;
  std::uint32_t flags;
  std::uint8_t x;
  std::uint8_t y;
  std::int32_t adjacency;
};

std::vector<RangeCall> ranges;
std::vector<std::uint8_t> results;
std::vector<std::array<std::uint8_t, 2>> paths;
std::array<std::uint8_t, 0x24> target{};
ActionRangeSelectionState selection{};

void check(bool value) {
  if (!value) std::exit(1);
}

void reset_state() {
  ranges.clear();
  results.clear();
  paths.clear();
  target.fill(0U);
  selection = {};
  set_action_route_activity(0U);
}

std::array<std::uint8_t, 0x24> unit() {
  std::array<std::uint8_t, 0x24> value{};
  value[6] = 2U;
  value[7] = 3U;
  return value;
}

std::uint8_t __fastcall range(
    void*, void*, const std::uint8_t*, std::uint32_t budget,
    std::uint32_t flags, std::uint8_t x, std::uint8_t y,
    std::int32_t adjacency) noexcept {
  ranges.push_back({budget, flags, x, y, adjacency});
  if (results.empty()) return 0xFFU;
  const auto value = results.front();
  results.erase(results.begin());
  return value;
}

std::uint8_t* __fastcall path(
    const void*, void*, const std::uint8_t* destination,
    const std::uint8_t*, std::uint8_t, std::uint8_t) noexcept {
  paths.push_back({destination[0], destination[1]});
  static std::array<std::uint8_t, 2> output{};
  return output.data();
}

std::uint8_t* unit_record(std::uint32_t index) noexcept {
  return index == 5U ? target.data() : nullptr;
}

void mark(std::uint8_t value) noexcept { set_action_route_activity(value); }
ActionRangeSelectionState& state() noexcept { return selection; }

void install() {
  action_route_restore_dependencies() = {
      &range, &path, &unit_record, &mark, &state};
}

void direct_case() {
  reset_state();
  auto value = unit();
  results = {7U, 0xFFU};
  restore_action_route(value.data(), nullptr, 9U);
  check(ranges.size() == 2U);
  check(ranges[0].flags == 8U && ranges[1].flags == 4U);
  check(action_route_activity() == 1U);
}

void fallback_case() {
  reset_state();
  auto value = unit();
  results = {0xFFU, 0xFFU};
  restore_action_route(value.data(), nullptr, 6U);
  check(ranges[1].budget == 0xFFU);
  check(selection.selected_coordinate[0] == 2U);
  check(selection.selected_coordinate[1] == 3U);
  check(action_route_activity() == 0U);
}

void path_case() {
  reset_state();
  auto value = unit();
  target[6] = 8U;
  target[7] = 9U;
  results = {0xFFU, 5U, 1U, 0xFFU};
  restore_action_route(value.data(), nullptr, 12U);
  check(ranges.size() == 4U);
  check(ranges[2].flags == 2U);
  check(ranges[2].x == 2U && ranges[2].y == 3U);
  check(paths.size() == 1U);
  check(paths[0][0] == 8U && paths[0][1] == 9U);
  check(ranges[3].flags == 4U);
}

void secondary_adjacency_case() {
  reset_state();
  auto value = unit();
  target[6] = 6U;
  target[7] = 9U;
  results = {0xFFU, 5U, 0xFFU, 1U, 0xFFU};
  restore_action_route(value.data(), nullptr, 12U);
  check(ranges.size() == 5U);
  check(ranges[2].adjacency == 1);
  check(ranges[3].adjacency == 0);
  check(ranges[4].flags == 4U);
  check(paths.size() == 1U);
}

int main() {
  install();
  direct_case();
  fallback_case();
  path_case();
  secondary_adjacency_case();
  reset_action_route_restore_dependencies();
}
