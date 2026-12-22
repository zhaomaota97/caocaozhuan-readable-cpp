#include <caocao/native/action_unit_region_commit.hpp>

#include <caocao/native/action_unit_selection_commit.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

std::uintptr_t __fastcall default_initialize_position(void* object) noexcept {
  return pointer_self(object);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

std::uint8_t __cdecl default_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile(coordinates);
}

const void* __cdecl default_unit_record(std::uint8_t unit_index) noexcept {
  return differential_unit_record(unit_index);
}

std::uint8_t __fastcall default_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_unit_state(
    const void* record, void*) noexcept {
  return byte_if_at_most_three(record);
}

std::uint32_t __fastcall default_unit_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint32_t __fastcall default_commit_selection(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  return commit_action_unit_selection(
      receiver, nullptr, identity, selector, configuration_identity, x, y);
}

constexpr ActionUnitRegionCommitDependencies kDefaultDependencies = {
    &default_initialize_position,
    &default_map_width,
    &default_map_height,
    &default_occupant,
    &default_unit_record,
    &default_configuration,
    &default_unit_state,
    &default_unit_identity,
    &default_commit_selection,
};

ActionUnitRegionCommitDependencies dependencies = kDefaultDependencies;

std::uint8_t clamped_byte_end(
    std::uint32_t requested, std::uint8_t dimension) noexcept {
  const auto maximum = static_cast<std::uint32_t>(dimension) - 1U;
  const auto byte_requested = static_cast<std::uint8_t>(requested);
  return static_cast<std::uint8_t>(
      maximum < byte_requested ? maximum : byte_requested);
}

bool state_matches(std::uint8_t selector, std::uint8_t state) noexcept {
  switch (selector) {
    case 0:
    case 1:
    case 2:
    case 3:
      return selector == state;
    case 4:
      return state == 0U || state == 1U;
    case 5:
      return state == 2U || state == 3U;
    case 6:
      return true;
    default:
      return false;
  }
}

}  // namespace

ActionUnitRegionCommitDependencies&
action_unit_region_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_region_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall commit_action_units_in_region(
    void* receiver, void*, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t commit_selector,
    std::uint32_t configuration_identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, 2> coordinates{};
  (void)hooks.initialize_position(coordinates.data());

  const auto final_x = clamped_byte_end(x_end, hooks.map_width());
  const auto final_y = clamped_byte_end(y_end, hooks.map_height());
  const auto filter = static_cast<std::uint8_t>(state_selector);

  auto row = static_cast<std::uint8_t>(y_start);
  for (;;) {
    auto column = static_cast<std::uint8_t>(x_start);
    for (;;) {
      coordinates[0] = column;
      coordinates[1] = row;
      const auto occupant = hooks.occupant(coordinates.data());
      if (occupant != 0xFFU) {
        const auto* const record = hooks.unit_record(occupant);
        if (hooks.configuration(record, nullptr) == 2U &&
            state_matches(
                filter, hooks.unit_state(record, nullptr))) {
          (void)hooks.commit_selection(
              receiver, nullptr, hooks.unit_identity(record, nullptr),
              commit_selector, configuration_identity, x, y);
        }
      }
      if (column == final_x) break;
      ++column;
    }
    if (row == final_y) break;
    ++row;
  }
}

}  // namespace caocao::native
