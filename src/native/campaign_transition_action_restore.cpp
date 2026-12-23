#include <caocao/native/campaign_transition_action_restore.hpp>

#include <caocao/native/action_candidate_lookup.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_coordinate_placement.hpp>
#include <caocao/native/unit_map_position.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeFailure = 0xFFFFFFFFU;

std::uint8_t __fastcall default_configuration_type(
    const void* unit, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(unit));
}

std::uint8_t __fastcall default_read_status(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_status(unit);
}

std::uint8_t __fastcall default_read_branch(
    const void* unit, void*) noexcept {
  return field_u8_default_branch(unit);
}

std::uint8_t __fastcall default_read_unit_byte_04(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_is_friendly(unit);
}

void __fastcall default_clear_branch_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(unit), mask);
}

void __fastcall default_set_branch_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  set_byte_bits(unit, mask);
}

void __fastcall default_store_status(
    void* unit, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven(unit, value);
}

void __fastcall default_store_target(
    void* unit, void*, std::uint32_t value) noexcept {
  set_record_byte_0f(static_cast<std::uint8_t*>(unit), value);
}

void __fastcall default_refresh_action_map(void* unit, void*) noexcept {
  refresh_action_map(unit, nullptr);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

void __fastcall default_complete_unit_update(void* unit, void*) noexcept {
  using Entry = void (__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0043AD1CU))(
      unit, nullptr);
}

constexpr CampaignTransitionActionRestoreDependencies kDefaultDependencies = {
    &find_configured_unit_by_identity,
    &default_configuration_type,
    &place_unit_coordinate_if_available,
    &apply_unit_map_position,
    &default_read_status,
    &default_read_branch,
    &copy_word,
    &default_clear_branch_bits,
    &default_set_branch_bits,
    &default_store_status,
    &default_map_width,
    &default_map_height,
    &action_occupant_at_tile,
    &action_class_default_action_class,
    &nearest_action_candidate,
    &copy_record_prefix,
    &default_complete_unit_update,
    &forward_packed_pair,
    &default_store_target,
    &default_read_unit_byte_04,
    &select_unit_action_image,
    &default_refresh_action_map,
};

CampaignTransitionActionRestoreDependencies dependencies =
    kDefaultDependencies;

}  // namespace

CampaignTransitionActionRestoreDependencies&
campaign_transition_action_restore_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_action_restore_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall restore_campaign_transition_action_unit(
    void* receiver, void*, std::uint32_t action, std::uint32_t x,
    std::uint32_t y, std::uint32_t target) noexcept {
  (void)receiver;
  auto& hooks = campaign_transition_action_restore_dependencies();
  auto* const unit = hooks.find_unit(action);
  if (reinterpret_cast<std::uintptr_t>(unit) == kNativeFailure) return -1;

  auto byte_x = static_cast<std::uint8_t>(x);
  auto byte_y = static_cast<std::uint8_t>(y);
  if (hooks.configuration_type(unit, nullptr) == 3U) {
    hooks.place_coordinate(unit, nullptr, byte_x, byte_y);
    (void)hooks.apply_position(
        unit, nullptr, byte_x, byte_y, 0U, 0U);
    return -1;
  }

  if (byte_x >= hooks.map_width() || byte_y >= hooks.map_height()) return -1;

  const auto saved_status = hooks.read_status(unit, nullptr);
  const auto saved_branch = hooks.read_branch(unit, nullptr);
  std::uint16_t saved_coordinate_word = 0U;
  (void)hooks.copy_coordinate_word(unit, &saved_coordinate_word);

  hooks.clear_branch_bits(unit, nullptr, 6U);
  hooks.set_branch_bits(unit, nullptr, 0x80U);
  hooks.store_status(unit, nullptr, 0U);

  std::array<std::uint8_t, 2> coordinate{byte_x, byte_y};
  if (hooks.tile_occupant(coordinate.data()) != 0xFFU) {
    const auto action_class = hooks.action_class(unit, nullptr);
    std::uint16_t candidate = 0U;
    const auto* const nearest = hooks.nearest_candidate(
        &candidate,
        static_cast<std::uint32_t>(coordinate[0]) |
            (static_cast<std::uint32_t>(coordinate[1]) << 8U),
        action_class);
    std::array<std::uint8_t, 2> adjusted{};
    (void)hooks.copy_pair(
        adjusted.data(), reinterpret_cast<const std::uint8_t*>(nearest));
    byte_x = adjusted[0];
    byte_y = adjusted[1];
  }

  hooks.place_coordinate(unit, nullptr, byte_x, byte_y);
  hooks.complete_unit_update(unit, nullptr);
  hooks.store_status(unit, nullptr, saved_status);
  hooks.clear_branch_bits(unit, nullptr, 0x80U);
  hooks.set_branch_bits(unit, nullptr, saved_branch & 0xF7U);
  (void)hooks.forward_saved_coordinate(
      unit, nullptr,
      reinterpret_cast<const std::uint8_t*>(&saved_coordinate_word));

  if (target != 0xFFFFU && target < 4U) {
    hooks.store_target(unit, nullptr, target);
    hooks.select_action_image(
        hooks.read_unit_byte_04(unit, nullptr), 0xFFU);
    hooks.refresh_action_map(unit, nullptr);
  }
  return 1;
}

}  // namespace caocao::native
