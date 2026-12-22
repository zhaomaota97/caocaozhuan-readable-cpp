#include <caocao/native/action_unit_region_reset.hpp>

#include <caocao/native/action_unit_configuration.hpp>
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

std::uint32_t __fastcall default_reset_unit_state(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept {
  return reset_action_unit_state(
      receiver, nullptr, identity, first, second);
}

constexpr ActionUnitRegionResetDependencies kDefaultDependencies = {
    &default_initialize_position,
    &default_map_width,
    &default_map_height,
    &default_occupant,
    &default_unit_record,
    &default_configuration,
    &default_unit_state,
    &default_unit_identity,
    &default_reset_unit_state,
};

ActionUnitRegionResetDependencies dependencies = kDefaultDependencies;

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

ActionUnitRegionResetDependencies&
action_unit_region_reset_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_region_reset_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall reset_action_units_in_region(
    void* receiver, void*, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, 2> coordinates{};
  (void)hooks.initialize_position(coordinates.data());

  const auto final_x = clamped_byte_end(x_end, hooks.map_width());
  const auto final_y = clamped_byte_end(y_end, hooks.map_height());
  const auto selector = static_cast<std::uint8_t>(state_selector);

  auto y = static_cast<std::uint8_t>(y_start);
  for (;;) {
    auto x = static_cast<std::uint8_t>(x_start);
    for (;;) {
      coordinates[0] = x;
      coordinates[1] = y;
      const auto occupant = hooks.occupant(coordinates.data());
      if (occupant != 0xFFU) {
        const auto* const record = hooks.unit_record(occupant);
        if (hooks.configuration(record, nullptr) == 2U) {
          const auto state = hooks.unit_state(record, nullptr);
          if (state_matches(selector, state)) {
            (void)hooks.reset_unit_state(
                receiver, nullptr, hooks.unit_identity(record, nullptr),
                first, second);
          }
        }
      }
      if (x == final_x) break;
      ++x;
    }
    if (y == final_y) break;
    ++y;
  }
}

}  // namespace caocao::native
