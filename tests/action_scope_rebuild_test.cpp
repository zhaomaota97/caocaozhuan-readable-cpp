#include <caocao/native/action_scope_rebuild.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <vector>

using namespace caocao::native;

struct ClearCall {
  std::uint32_t table;
  std::uint32_t count;
  std::uint8_t value;
};

struct ExpandCall {
  std::uint32_t index;
  std::uint8_t x;
  std::uint8_t y;
  std::uint32_t selection;
};

struct AccumulateCall {
  std::uint32_t linear_index;
  std::uint8_t delta;
};

std::array<std::uint8_t, 0x73U * 0x24U> records{};
std::array<std::uint8_t, 0x24U> unit{};
ActionRangeSelectionState selection{};
std::vector<ClearCall> clears;
std::vector<ExpandCall> expansions;
std::vector<AccumulateCall> accumulations;
std::uintptr_t seen_variant_marker = 0U;
std::uint8_t variant_result = 7U;
std::uint8_t affordable_result = 0U;

void check(bool value) {
  if (!value) std::exit(1);
}

void reset_state() {
  records.fill(0U);
  unit.fill(0U);
  unit[4] = 1U;
  selection = {};
  selection.selected_coordinate = {0x44U, 0x55U};
  selection.action_scope_flag = 0x80U;
  selection.matched_candidate = 0x22U;
  selection.chosen_action = 0x33U;
  selection.max_score = 0x44U;
  clears.clear();
  expansions.clear();
  accumulations.clear();
  seen_variant_marker = 0U;
  variant_result = 7U;
  affordable_result = 0U;
}

std::uint8_t* record(std::uint32_t index) {
  return records.data() + index * 0x24U;
}

std::uint8_t __fastcall variant(
    const std::uint32_t*, void* marker) noexcept {
  seen_variant_marker = reinterpret_cast<std::uintptr_t>(marker);
  return variant_result;
}

std::uint8_t __cdecl width() noexcept { return 3U; }
std::uint8_t __cdecl height() noexcept { return 2U; }

void __cdecl clear(
    std::uint32_t table, std::uint32_t count, std::uint8_t value) noexcept {
  clears.push_back({table, count, value});
}

const std::uint8_t* __cdecl lookup(std::uint32_t index) noexcept {
  return record(index);
}

std::uint8_t __fastcall group(const void* object, void*) noexcept {
  return static_cast<const std::uint8_t*>(object)[4] < 0x23U ? 1U : 0U;
}

std::uint8_t __fastcall configuration(
    const void* object, void*) noexcept {
  return static_cast<const std::uint8_t*>(object)[0x0C];
}

std::uint8_t __fastcall expand(
    void* object, void*, const std::uint8_t* coordinate,
    std::uint32_t value, std::uint8_t, std::uint8_t) noexcept {
  const auto byte_index = static_cast<std::uint8_t*>(object) - records.data();
  const auto index = static_cast<std::uint32_t>(byte_index) / 0x24U;
  expansions.push_back({index, coordinate[0], coordinate[1], value});
  return 1U;
}

std::uint8_t __fastcall affordable(
    const std::uint32_t*, void*) noexcept {
  return affordable_result;
}

std::uint8_t __fastcall status(const void* object, void*) noexcept {
  return static_cast<const std::uint8_t*>(object)[0x0E];
}

std::uint32_t __cdecl tile_action(
    const std::uint8_t* coordinate) noexcept {
  return (coordinate[0] == 1U && coordinate[1] == 0U) ||
                 (coordinate[0] == 2U && coordinate[1] == 1U)
             ? 1U
             : 0U;
}

void __cdecl accumulate(std::uint32_t index, std::uint8_t delta) noexcept {
  accumulations.push_back({index, delta});
}

ActionRangeSelectionState& state() noexcept { return selection; }

void install() {
  action_scope_rebuild_dependencies() = {
      &variant,
      &width,
      &height,
      &clear,
      &lookup,
      &group,
      &configuration,
      &expand,
      &affordable,
      &status,
      &tile_action,
      &accumulate,
      &state,
  };
}

void configure_opposite_unit() {
  auto* const opposite = record(5U);
  opposite[4] = 0x80U;
  opposite[6] = 1U;
  opposite[7] = 2U;
  opposite[0x0C] = 2U;

  auto* const wrong_configuration = record(6U);
  wrong_configuration[4] = 0x90U;
  wrong_configuration[0x0C] = 1U;

  auto* const same_group = record(7U);
  same_group[4] = 2U;
  same_group[0x0C] = 2U;
}

void inactive_selection_case() {
  reset_state();
  configure_opposite_unit();
  rebuild_action_scope(
      unit.data(), reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x102U)),
      0xFFU);

  check(seen_variant_marker == 0x102U);
  check(clears.size() == 2U);
  check(clears[0].table == 0U && clears[0].count == 6U &&
        clears[0].value == 0xFFU);
  check(clears[1].table == 1U && clears[1].count == 6U &&
        clears[1].value == 0U);
  check(expansions.size() == 1U);
  check(expansions[0].index == 5U);
  check(expansions[0].x == 1U && expansions[0].y == 2U);
  check(expansions[0].selection == 7U);
  check(accumulations.empty());
  check(selection.action_scope_flag == 0U);
  check(selection.max_score == 0U);
  check(selection.matched_candidate == 0xFFU);
  check(selection.selected_coordinate[0] == 0xFFU);
  check(selection.selected_coordinate[1] == 0x55U);
  check(selection.chosen_action == 0xFFU);
}

void active_selection_case() {
  reset_state();
  configure_opposite_unit();
  affordable_result = 1U;
  unit[0x0E] = 5U;
  rebuild_action_scope(unit.data(), nullptr, 0xFFU);

  check(accumulations.size() == 2U);
  check(accumulations[0].linear_index == 1U && accumulations[0].delta == 0x32U);
  check(accumulations[1].linear_index == 5U && accumulations[1].delta == 0x32U);
  check(selection.action_scope_flag == 1U);
}

void blocking_status_case() {
  reset_state();
  configure_opposite_unit();
  affordable_result = 1U;
  unit[0x0E] = 2U;
  rebuild_action_scope(unit.data(), nullptr, 0xFFU);
  check(accumulations.empty());
  check(selection.action_scope_flag == 0U);

  reset_state();
  configure_opposite_unit();
  affordable_result = 1U;
  unit[0x0E] = 4U;
  rebuild_action_scope(unit.data(), nullptr, 0xFFU);
  check(accumulations.empty());
  check(selection.action_scope_flag == 0U);
}

void no_opposite_configured_unit_case() {
  reset_state();
  rebuild_action_scope(unit.data(), nullptr, 0xFFU);
  check(expansions.empty());
  check(clears.size() == 2U);
}

int main() {
  install();
  inactive_selection_case();
  active_selection_case();
  blocking_status_case();
  no_opposite_configured_unit_case();
  reset_action_scope_rebuild_dependencies();
}
