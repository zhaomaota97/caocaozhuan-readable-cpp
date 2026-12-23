#include <caocao/native/action_route_restore.hpp>

#include <caocao/native/action_path_search.hpp>
#include <caocao/native/action_range_propagation.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint8_t kNoResult = 0xFFU;

const ActionRouteRestoreDependencies kDefaultDependencies = {
    &propagate_action_range,
    &action_search_path,
    &differential_unit_record,
    &set_action_route_activity,
    &action_range_selection_state,
};

ActionRouteRestoreDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRouteRestoreDependencies& action_route_restore_dependencies() noexcept {
  return dependencies;
}

void reset_action_route_restore_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall restore_action_route(
    void* unit, void* unused_edx, std::uint8_t budget) noexcept {
  auto& hooks = action_route_restore_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  auto* const coordinate = bytes + 6U;

  auto reachable = static_cast<std::uint8_t>(hooks.range(
      unit, unused_edx, coordinate, budget, 8U,
      kNoResult, kNoResult, 1));
  if (reachable != kNoResult) {
    hooks.mark_activity(1U);
    (void)hooks.range(
        unit, unused_edx, coordinate, budget, 4U,
        kNoResult, kNoResult, 1);
    return;
  }

  reachable = static_cast<std::uint8_t>(hooks.range(
      unit, unused_edx, coordinate, 0xFFU, 8U,
      kNoResult, kNoResult, 1));
  if (reachable == kNoResult) {
    auto* const selection = &hooks.selection_state();
    selection->selected_coordinate[0] = coordinate[0];
    selection->selected_coordinate[1] = coordinate[1];
    return;
  }

  const auto* const target_record = hooks.unit_record(reachable);
  const std::uint8_t target[2] = {
      target_record[6], target_record[7]};
  auto relation = static_cast<std::uint8_t>(hooks.range(
      unit, unused_edx, target, 0xFFU, 2U,
      coordinate[0], coordinate[1], 1));
  bool compatible = relation == 1U;
  if (!compatible) {
    relation = static_cast<std::uint8_t>(hooks.range(
        unit, unused_edx, target, 0xFFU, 2U,
        coordinate[0], coordinate[1], 0));
    compatible = relation != kNoResult;
  }
  if (!compatible) return;

  (void)hooks.path(
      unit, unused_edx, target, coordinate, budget, 1U);
  (void)hooks.range(
      unit, unused_edx, coordinate, budget, 4U,
      kNoResult, kNoResult, 1);
}

}  // namespace caocao::native
