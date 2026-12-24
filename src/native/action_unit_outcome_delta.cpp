#include <caocao/native/action_unit_outcome_delta.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kMapState = 0x004B4250U;

std::uint8_t default_action_class(const void* action) noexcept {
  return static_cast<const std::uint8_t*>(action)[0x0CU];
}

std::uint32_t __fastcall default_is_active(const void* unit, void*) noexcept {
  return byte_is_zero(unit);
}

std::uint8_t __fastcall default_record_digit(const void* action, void*) noexcept {
  return record_byte_2d(static_cast<const std::uint8_t*>(action));
}

template <typename T>
T load_value(const void* object, std::uint32_t offset) noexcept {
  return *reinterpret_cast<const T*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

template <typename T>
void store_value(void* object, std::uint32_t offset, T value) noexcept {
  *reinterpret_cast<T*>(static_cast<std::uint8_t*>(object) + offset) = value;
}

constexpr ActionUnitOutcomeDeltaDependencies kDefaultDependencies = {
    &default_action_class,
    &action_code_at_tile,
    &classify_tile_action,
    &action_score_limit_500,
    &mapped_value,
    &record_has_marker,
    &record_marker_value,
    &action_score_limit_250,
    &default_is_active,
    &action_score_with_floor,
    &set_map_origin,
    &draw_action_unit_card,
    &default_record_digit,
    &set_action_digit,
    &set_action_secondary_digit,
};

ActionUnitOutcomeDeltaDependencies dependencies = kDefaultDependencies;

std::uint32_t scaled_score(std::uint32_t score, std::uint32_t multiplier,
                           std::uint32_t divisor) noexcept {
  return (score * multiplier) / divisor;
}

}  // namespace

ActionUnitOutcomeDeltaDependencies&
action_unit_outcome_delta_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_outcome_delta_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_action_unit_outcome_delta(void* unit, void*) noexcept {
  auto& hooks = dependencies;
  const auto action_index = load_value<std::uint32_t>(unit, 0U);
  void* const action = reinterpret_cast<void*>(
      kActionRecordBase + action_index * kActionRecordStride);

  std::uint32_t attack_delta = 0U;
  std::uint32_t movement_delta = 0U;
  std::uint32_t primary_extra = 0U;
  std::uint32_t first_secondary_extra = 0U;
  std::uint32_t second_secondary_extra = 0U;

  if (hooks.action_class(action) != 2U) return;

  const auto* const coordinates =
      static_cast<const std::uint8_t*>(unit) + 6U;
  const auto tile_action = hooks.action_code(coordinates);
  if (hooks.action_range(coordinates) != 0U) {
    const auto score = hooks.score_500(action, nullptr);
    const auto multiplier = hooks.weight(tile_action);
    attack_delta = scaled_score(score, multiplier, 100U);
  }

  if (hooks.marker_present(action, nullptr, 0x12) != 0U) {
    const auto score = hooks.score_500(action, nullptr);
    const auto divisor = static_cast<std::uint32_t>(
        hooks.marker_value(action, nullptr, 0x12));
    attack_delta += score / divisor;
  }
  if (attack_delta != 0U) {
    const auto field = load_value<std::uint32_t>(unit, 0x10U);
    if (field + attack_delta > hooks.score_500(action, nullptr)) {
      attack_delta = hooks.score_500(action, nullptr) - field;
    }
  }

  if (hooks.marker_present(action, nullptr, 0x13) != 0U) {
    movement_delta = static_cast<std::uint32_t>(
        hooks.marker_value(action, nullptr, 0x13));
    const auto field = load_value<std::uint32_t>(unit, 0x14U);
    if (field + movement_delta > hooks.score_250(action, nullptr)) {
      movement_delta = hooks.score_250(action, nullptr) - field;
    }
  }

  if (hooks.is_active(unit, nullptr) != 0U) {
    if (hooks.marker_present(action, nullptr, 0x15) != 0U) {
      primary_extra = scaled_score(
          hooks.score_with_floor(action, nullptr),
          static_cast<std::uint32_t>(
              hooks.marker_value(action, nullptr, 0x15)),
          10U);
    }
    if (hooks.marker_present(action, nullptr, 0x16) != 0U) {
      first_secondary_extra = scaled_score(
          hooks.score_with_floor(action, nullptr),
          static_cast<std::uint32_t>(
              hooks.marker_value(action, nullptr, 0x16)),
          10U);
    }
    if (hooks.marker_present(action, nullptr, 0x17) != 0U) {
      second_secondary_extra = scaled_score(
          hooks.score_with_floor(action, nullptr),
          static_cast<std::uint32_t>(
              hooks.marker_value(action, nullptr, 0x17)),
          10U);
    }
  }

  if (attack_delta != 0U || movement_delta != 0U ||
      primary_extra != 0U || first_secondary_extra != 0U ||
      second_secondary_extra != 0U) {
    hooks.set_map_origin(
        reinterpret_cast<void*>(kMapState), nullptr,
        static_cast<const std::uint8_t*>(unit)[6U],
        static_cast<const std::uint8_t*>(unit)[7U]);
    hooks.draw_card(
        static_cast<const std::uint8_t*>(unit)[4U], 0xFFU,
        static_cast<std::int32_t>(0U - attack_delta),
        static_cast<std::int32_t>(0U - movement_delta),
        primary_extra, first_secondary_extra, second_secondary_extra, 1);
  }

  store_value(unit, 0x10U,
              load_value<std::uint32_t>(unit, 0x10U) + attack_delta);
  store_value(unit, 0x14U,
              load_value<std::uint32_t>(unit, 0x14U) + movement_delta);
  hooks.set_action_digit(
      action, nullptr,
      static_cast<std::uint32_t>(hooks.record_digit(action, nullptr)) +
          primary_extra,
      1);
  hooks.set_secondary_digit(
      action, nullptr, 0U,
      static_cast<std::int32_t>(first_secondary_extra));
  hooks.set_secondary_digit(
      action, nullptr, 1U,
      static_cast<std::int32_t>(second_secondary_extra));
}

}  // namespace caocao::native
