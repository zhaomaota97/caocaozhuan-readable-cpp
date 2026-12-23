#include <caocao/native/action_move_commit.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <vector>

using namespace caocao::native;

namespace {

std::array<std::uint8_t, 0x24> unit{};
ActionRangeSelectionState selection{};
std::uint8_t configuration = 2U;
bool has_route_mask = false;
std::vector<std::uint8_t> route{};
std::vector<std::array<std::uint8_t, 2>> neighbors{};
std::size_t neighbor_index = 0U;
std::vector<std::uint32_t> advances{};
std::uint32_t panel_calls = 0U;
std::array<std::uint8_t, 2> camera_center{};
std::uint32_t begin_calls = 0U;
std::uint32_t bits = 0U;
std::uint32_t refresh_calls = 0U;
std::uint32_t map_calls = 0U;

void check(bool value) {
  if (!value) std::exit(1);
}

void reset_state() {
  unit.fill(0U);
  unit[6] = 1U;
  unit[7] = 1U;
  configuration = 2U;
  has_route_mask = false;
  route = {0xFFU};
  neighbors.clear();
  neighbor_index = 0U;
  advances.clear();
  panel_calls = 0U;
  camera_center = {};
  begin_calls = 0U;
  bits = 0U;
  refresh_calls = 0U;
  map_calls = 0U;
  selection = {};
}

std::uint8_t __fastcall configuration_type(const void*, void*) noexcept {
  return configuration;
}

ActionRangeSelectionState& selection_state() noexcept { return selection; }

std::uint32_t __fastcall mask_is_set(
    const void*, void*, std::uint32_t mask) noexcept {
  return mask == 0x80U && has_route_mask ? 1U : 0U;
}

std::uint32_t __cdecl coordinates_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

std::uint8_t* __fastcall search_path(
    const void*, void*, const std::uint8_t*, const std::uint8_t*,
    std::uint8_t, std::uint8_t) noexcept {
  return route.data();
}

const std::uint8_t* __cdecl neighbor(
    const std::uint8_t*, std::uint32_t) noexcept {
  static const std::array<std::uint8_t, 2> missing{0xFFU, 0xFFU};
  if (neighbor_index >= neighbors.size()) return missing.data();
  return neighbors[neighbor_index++].data();
}

void __fastcall update_panel(
    void*, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  ++panel_calls;
  check(mode == 0U && unit_index == 0xFFU && selected_index == 0xFFU);
}

void __fastcall center_camera(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  camera_center = {x, y};
}

void __fastcall begin_move(void*, void*) noexcept { ++begin_calls; }

void __fastcall advance(void*, void*, std::uint8_t direction) noexcept {
  advances.push_back(direction);
}

void __fastcall set_bits(void*, std::uint32_t value) noexcept {
  bits = value;
}

std::uint32_t __fastcall refresh_record(void*, void*) noexcept {
  ++refresh_calls;
  return 0U;
}

void __fastcall refresh_map(void*, void*) noexcept { ++map_calls; }

void install() {
  action_move_commit_dependencies() = {
      &configuration_type,
      &selection_state,
      &mask_is_set,
      &coordinates_equal,
      &search_path,
      &neighbor,
      &update_panel,
      &center_camera,
      &begin_move,
      &advance,
      &set_bits,
      &refresh_record,
      &refresh_map,
  };
}

void backend_guards() {
  reset_state();
  configuration = 1U;
  selection.selected_coordinate = {8U, 9U};
  commit_selected_action_route(unit.data(), nullptr);
  check(panel_calls == 0U && begin_calls == 0U);

  reset_state();
  selection.selected_coordinate = {0xFFU, 9U};
  commit_selected_action_route(unit.data(), nullptr);
  check(panel_calls == 0U);

  reset_state();
  selection.selected_coordinate = {1U, 1U};
  commit_selected_action_route(unit.data(), nullptr);
  check(panel_calls == 0U && begin_calls == 0U);

  reset_state();
  selection.selected_coordinate = {8U, 9U};
  route = {0xFFU};
  commit_selected_action_route(unit.data(), nullptr);
  check(panel_calls == 0U);
}

void direct_route_commit() {
  reset_state();
  selection.selected_coordinate = {4U, 1U};
  route = {1U, 1U, 1U};
  neighbors = {{{2U, 1U}}, {{3U, 1U}}, {{4U, 1U}}};
  commit_selected_action_route(unit.data(), nullptr);
  check(panel_calls == 1U && begin_calls == 1U);
  check(advances.size() == 3U);
  check(advances[0] == 1U && advances[1] == 1U && advances[2] == 1U);
  check(unit[6] == 4U && unit[7] == 1U);
  check(bits == 4U);
  check(refresh_calls == 1U && map_calls == 1U);
  check(camera_center[0] == 0U && camera_center[1] == 0U);
}

void scrolling_route_commit() {
  reset_state();
  has_route_mask = true;
  selection.selected_coordinate = {2U, 2U};
  route = {1U, 2U};
  neighbors = {{{2U, 1U}}, {{2U, 2U}}};
  commit_selected_action_route(unit.data(), nullptr);
  check(panel_calls == 0U && begin_calls == 1U);
  check(camera_center[0] == 1U && camera_center[1] == 1U);
  check(advances.size() == 2U && advances[0] == 1U && advances[1] == 2U);
  check(bits == 0U);
}

}  // namespace

int main() {
  install();
  backend_guards();
  direct_route_commit();
  scrolling_route_commit();
  reset_action_move_commit_dependencies();
}
