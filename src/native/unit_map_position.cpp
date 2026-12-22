#include <caocao/native/unit_map_position.hpp>

#include <caocao/native/action_candidate_lookup.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_occupancy_marker.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

std::uint8_t __fastcall default_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_store_state(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_default_store_record_byte_0c(record, value);
}

void __fastcall default_refresh_image(
    void* record, void*, std::uint32_t state) noexcept {
  refresh_action_image(record, nullptr, state);
}

std::uint32_t __fastcall default_action_class(
    const void* record, void*) noexcept {
  return action_class_default_action_class(record, nullptr);
}

void __fastcall default_refresh_action_map(
    void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

constexpr UnitMapPositionDependencies kDefaultDependencies = {
    &default_state,
    &default_store_state,
    &default_refresh_image,
    &set_configuration_pair,
    &default_action_class,
    &nearest_action_candidate,
    &copy_record_prefix,
    &write_unit_occupancy_marker,
    &default_refresh_action_map,
};

UnitMapPositionDependencies dependencies = kDefaultDependencies;

}  // namespace

UnitMapPositionDependencies& unit_map_position_dependencies() noexcept {
  return dependencies;
}

void reset_unit_map_position_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall apply_unit_map_position(
    void* record, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state, std::uint32_t skip_state_update) noexcept {
  auto& hooks = unit_map_position_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(record);

  if (skip_state_update != 0U) return 1U;

  const auto state = hooks.state(record, nullptr);
  if (state == 1U) {
    hooks.store_state(record, nullptr, 2U);
    hooks.refresh_image(record, nullptr, image_state);

    std::array<std::uint8_t, 2> pair{};
    hooks.store_pair(pair.data(), x, y);
    const auto action_class = hooks.action_class(record, nullptr);
    std::array<std::uint8_t, 2> candidate{};
    const auto* const selected = reinterpret_cast<const std::uint8_t*>(
        hooks.nearest_candidate(
            reinterpret_cast<std::uint16_t*>(candidate.data()),
            static_cast<std::uint32_t>(pair[0]) |
                (static_cast<std::uint32_t>(pair[1]) << 8U),
            action_class));
    hooks.copy_pair(pair.data(), selected);
    x = pair[0];
    y = pair[1];
  } else if (hooks.state(record, nullptr) == 2U) {
    hooks.write_occupancy(bytes + 6, 0xFFU);
    hooks.refresh_action_map(record, nullptr);
  }

  bytes[6] = x;
  bytes[7] = y;
  hooks.write_occupancy(bytes + 6, bytes[4]);
  hooks.refresh_action_map(record, nullptr);
  return 1U;
}

}  // namespace caocao::native
