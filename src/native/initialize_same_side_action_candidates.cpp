#include <caocao/native/initialize_same_side_action_candidates.hpp>

#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_dispatch_helpers.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_scores.hpp>
#include <caocao/native/action_selection_weight.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint8_t kUnitScanCount = 0x73U;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* unit_record(std::uint8_t candidate) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecordBase + static_cast<std::uint32_t>(candidate) *
                            kUnitRecordStride);
}

std::uint32_t compose_pointer_byte(
    const void* object, std::uint8_t value) noexcept {
  return (static_cast<std::uint32_t>(
              reinterpret_cast<std::uintptr_t>(object)) &
          0xFFFFFF00U) |
      value;
}

std::uint8_t __cdecl default_configuration_class(
    const void* record) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __cdecl default_unit_side(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record)) ? 1U : 0U;
}

std::uint32_t __cdecl default_condition_matches(
    std::uint32_t action, std::uint32_t selector) noexcept {
  return action_condition_matches(action, selector);
}

std::uint32_t __fastcall default_candidate_value(
    void* unit, void*, std::uint8_t action_class, std::uint32_t source,
    std::int32_t final_adjustment) noexcept {
  return action_value_action_panel_main_render_dependencies(
      unit, nullptr, action_class, source, final_adjustment);
}

std::uint32_t __fastcall default_candidate_probability(
    const void* acting_record, void*, const void* enemy_record,
    std::uint8_t mode, std::uint8_t action) noexcept {
  return action_probability(
      acting_record, nullptr, enemy_record, mode, action);
}

std::uint32_t __fastcall default_effect_score(
    const std::uint8_t* object, void*, std::uint32_t candidate) noexcept {
  return calculate_action_effect_score(object, nullptr, candidate);
}

std::uint32_t __fastcall default_condition_weight(
    const std::uint8_t* object, void*) noexcept {
  return action_condition_weight(object, nullptr);
}

std::uint32_t __fastcall default_selection_weight(
    const std::uint8_t* object, void*, std::uint32_t candidate) noexcept {
  return action_selection_weight(object, nullptr, candidate);
}

std::uint32_t __cdecl default_unit_field_10(
    const void* unit) noexcept {
  return load_value<std::uint32_t>(unit, 0x10U);
}

void __fastcall default_apply_score_cap_500(
    std::uint32_t* unit, std::uint32_t, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(unit, nullptr, limit);
}

void __cdecl default_apply_action_properties(
    std::uint32_t action, std::uint32_t unit) noexcept {
  apply_action_properties(action, unit);
}

void __fastcall default_prepare_visual(void* object, void*) noexcept {
  prepare_action_visual_state(
      static_cast<ActionVisualState*>(object), nullptr);
}

constexpr SameSideActionCandidateDependencies kDefaultDependencies = {
    &default_configuration_class,
    &default_unit_side,
    &default_condition_matches,
    &default_candidate_value,
    &default_candidate_probability,
    &default_effect_score,
    &default_condition_weight,
    &default_selection_weight,
    &default_unit_field_10,
    &default_apply_score_cap_500,
    &default_apply_action_properties,
    &default_prepare_visual,
};

SameSideActionCandidateDependencies dependencies = kDefaultDependencies;

}  // namespace

SameSideActionCandidateDependencies&
same_side_action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_same_side_action_candidate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_same_side_action_candidates(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(object);
  const auto action = compose_pointer_byte(object, bytes[0x00U]);
  const auto* const reference =
      load_value<const void*>(object, 0x08U);

  std::uint8_t write = 0U;
  for (std::uint8_t candidate = 0U; candidate < kUnitScanCount;
       ++candidate) {
    const auto* const record = unit_record(candidate);
    if (hooks.configuration_class(record) != 2U) continue;
    if (hooks.unit_side(record) != hooks.unit_side(reference)) continue;
    if (hooks.condition_matches(action, bytes[0x0CU]) == 0U) {
      continue;
    }
    bytes[0x0DU + write] = candidate;
    ++write;
  }

  for (std::uint8_t index = 0U; bytes[0x0DU + index] != 0xFFU;
       index = static_cast<std::uint8_t>(index + 1U)) {
    const auto candidate = bytes[0x0DU + index];
    bytes[0x0CU] = candidate;
    auto* const candidate_unit = unit_record(candidate);
    const auto source = compose_pointer_byte(object, bytes[0x01U]);
    const auto value = hooks.candidate_value(
        candidate_unit, nullptr, bytes[0x00U],
        source, 0);
    store_value<std::uint32_t>(
        object, 0x84U + static_cast<std::size_t>(index) * 4U,
        0U - value);

    bytes[0x255U + index] =
        hooks.candidate_probability(
            reference, nullptr, candidate_unit, 2U, bytes[0x00U]) != 0U
        ? bytes[0x254U]
        : 0U;

    const auto first_effect = hooks.effect_score(bytes, nullptr, index);
    const auto stored_effect = load_value<std::uint32_t>(object, 0x2D0U);
    store_value<std::uint32_t>(
        object, 0x2D0U,
        stored_effect < first_effect
            ? hooks.effect_score(bytes, nullptr, index)
            : stored_effect);

    const auto first_condition = hooks.condition_weight(bytes, nullptr);
    const auto stored_condition = load_value<std::uint32_t>(object, 0x2D4U);
    store_value<std::uint32_t>(
        object, 0x2D4U,
        stored_condition < first_condition
            ? hooks.condition_weight(bytes, nullptr)
            : stored_condition);

    const auto weight = hooks.selection_weight(bytes, nullptr, index);
    store_value<std::uint32_t>(
        object, 0x2D8U + static_cast<std::size_t>(index) * 4U, weight);
  }

  hooks.prepare_visual(object, nullptr);
  for (std::uint8_t index = 0U; bytes[0x0DU + index] != 0xFFU;
       index = static_cast<std::uint8_t>(index + 1U)) {
    if (bytes[0x255U + index] == 0U) continue;
    const auto candidate = bytes[0x0DU + index];
    auto* const candidate_unit = unit_record(candidate);
    const auto field = hooks.unit_field_10(candidate_unit);
    const auto score =
        load_value<std::uint32_t>(
            object, 0x84U + static_cast<std::size_t>(index) * 4U);
    hooks.apply_score_cap_500(
        static_cast<std::uint32_t*>(candidate_unit), candidate,
        field - score);
    hooks.apply_action_properties(action, candidate);
  }

  store_value<std::uint32_t>(object, 0x4ACU, 1U);
}

}  // namespace caocao::native
