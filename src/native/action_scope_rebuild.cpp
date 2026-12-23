#include <caocao/native/action_scope_rebuild.hpp>

#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_selection.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_forwarders.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionBlockContainer = 0x004AAB68U;
constexpr std::uint32_t kActionTableSpan = 0x0640U;
constexpr std::uint32_t kUnitCount = 0x73U;
constexpr std::uint8_t kEmpty = 0xFFU;
constexpr std::uint8_t kSelectionStatusTwo = 2U;
constexpr std::uint8_t kSelectionStatusFour = 4U;

std::uint8_t* action_table(std::uint32_t table) noexcept {
  const auto base = static_cast<std::uintptr_t>(container_initial_probe(
      reinterpret_cast<void*>(kActionBlockContainer)));
  return reinterpret_cast<std::uint8_t*>(base + table * kActionTableSpan);
}

std::uint8_t __fastcall default_variant(
    const std::uint32_t* unit, void*, std::uint32_t) noexcept {
  return action_record_variant(unit, nullptr);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

void __cdecl default_clear_table(
    std::uint32_t table, std::uint32_t count, std::uint8_t value) noexcept {
  fill_u32(action_table(table), count, value);
}

const std::uint8_t* __cdecl default_unit_record(
    std::uint32_t index) noexcept {
  return differential_unit_record(index);
}

std::uint8_t __fastcall default_unit_group(
    const void* unit, void*) noexcept {
  return record_byte_04_is_below_23(
             static_cast<const std::uint8_t*>(unit)) ? 1U : 0U;
}

std::uint8_t __fastcall default_configuration(
    const void* unit, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(unit));
}

std::uint8_t __fastcall default_expand(
    void* unit, void* unused_edx, const std::uint8_t* coordinate,
    std::uint32_t selection, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape(
      unit, unused_edx, coordinate, selection, flags, blocked);
}

std::uint8_t __fastcall default_affordable(
    const std::uint32_t* unit, void* unused_edx) noexcept {
  return action_is_affordable(unit, unused_edx);
}

std::uint8_t __fastcall default_status(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_status(unit);
}

std::uint32_t __cdecl default_tile_action(
    const std::uint8_t* coordinate) noexcept {
  return classify_tile_action(coordinate);
}

void __cdecl default_accumulate(
    std::uint32_t linear_index, std::uint8_t delta) noexcept {
  auto* const table = action_table(1U);
  table[linear_index] = static_cast<std::uint8_t>(
      table[linear_index] + delta);
}

constexpr ActionScopeRebuildDependencies kDefaultDependencies = {
    &default_variant,
    &default_map_width,
    &default_map_height,
    &default_clear_table,
    &default_unit_record,
    &default_unit_group,
    &default_configuration,
    &default_expand,
    &default_affordable,
    &default_status,
    &default_tile_action,
    &default_accumulate,
    &action_range_selection_state,
};

ActionScopeRebuildDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionScopeRebuildDependencies&
action_scope_rebuild_dependencies() noexcept {
  return dependencies;
}

void reset_action_scope_rebuild_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall rebuild_action_scope(
    void* unit, void* unused_edx, std::uint32_t selection) noexcept {
  auto& hooks = action_scope_rebuild_dependencies();
  auto& state = hooks.selection_state();
  const auto map_width = hooks.map_width();
  const auto map_height = hooks.map_height();
  const auto map_size = static_cast<std::uint32_t>(map_width) * map_height;
  const auto variant = hooks.variant(
      static_cast<const std::uint32_t*>(unit), nullptr, selection);

  state.action_scope_flag = 0U;
  hooks.clear_table(0U, map_size, kEmpty);

  const auto unit_group = hooks.unit_group(unit, nullptr);
  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    const auto* const record = hooks.unit_record(index);
    if (hooks.unit_group(record, nullptr) == unit_group) continue;
    if (hooks.configuration(record, nullptr) != 2U) continue;

    const auto coordinate = reinterpret_cast<const std::uint8_t*>(
        pointer_offset_default_coordinates(record));
    (void)hooks.expand(
        const_cast<std::uint8_t*>(record), unused_edx, coordinate,
        variant, 0U, 0U);
  }

  hooks.clear_table(1U, map_size, 0U);
  if (hooks.affordable(
          static_cast<const std::uint32_t*>(unit), nullptr) != 0U) {
    const auto status = hooks.status(unit, nullptr);
    if (status != kSelectionStatusTwo && status != kSelectionStatusFour) {
      for (std::uint32_t y = 0U; y < map_height; ++y) {
        for (std::uint32_t x = 0U; x < map_width; ++x) {
          const std::uint8_t coordinate[2] = {
              static_cast<std::uint8_t>(x),
              static_cast<std::uint8_t>(y)};
          if (hooks.tile_action(coordinate) == 0U) continue;
          hooks.accumulate(y * map_width + x, 0x32U);
        }
      }
      state.action_scope_flag |= 1U;
    }
  }

  state.max_score = 0U;
  state.matched_candidate = kEmpty;
  state.selected_coordinate[0] = kEmpty;
  state.chosen_action = kEmpty;
}

}  // namespace caocao::native
