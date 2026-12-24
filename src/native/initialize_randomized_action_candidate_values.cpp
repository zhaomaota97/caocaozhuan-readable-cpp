#include <caocao/native/initialize_randomized_action_candidate_values.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_priority.hpp>
#include <caocao/native/action_selection_weight.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/prepare_action_choice_presentation.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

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

const void* action_record(std::uint32_t action) noexcept {
  return reinterpret_cast<const void*>(
      kActionRecordBase + action * kActionRecordStride);
}

std::uint8_t __fastcall default_select_action(
    void* map, void*, std::uint8_t unit, std::uint8_t range_mode,
    std::uint8_t interaction_mode, std::uint8_t action_class) noexcept {
  return select_unit_action(map, nullptr, unit, range_mode,
                            interaction_mode, action_class);
}

std::uint32_t __cdecl default_validate_action(
    std::uint8_t action_class, std::uint8_t source,
    std::uint8_t candidate, std::int32_t selector) noexcept {
  return validate_action_target(action_class, source, candidate, selector);
}

void __fastcall default_filter_candidates(
    void* object, void*, std::uint8_t mode) noexcept {
  filter_action_candidates(object, nullptr, mode);
}

std::uint32_t __cdecl default_random_below(
    std::uint32_t limit) noexcept {
  return random_modulo(limit);
}

std::uint32_t __fastcall default_unit_action(
    const void* unit, void*) noexcept {
  return field_u32_add_available_actions(unit);
}

std::uint32_t __fastcall default_candidate_score(
    const void* acting_record, void*, const void* target_unit,
    const void* target_action_record, std::uint8_t action_class,
    std::int32_t deterministic) noexcept {
  return action_priority(
      acting_record, nullptr, target_unit, target_action_record,
      action_class, deterministic);
}

std::uint32_t __fastcall default_candidate_value(
    void* unit, void*, std::uint8_t action_class, std::uint32_t source,
    std::int32_t final_adjustment) noexcept {
  return action_value_action_panel_main_render_dependencies(
      unit, nullptr, action_class, source, final_adjustment);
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

void __fastcall default_prepare_visual(void* object, void*) noexcept {
  prepare_action_visual_state(
      static_cast<ActionVisualState*>(object), nullptr);
}

constexpr RandomizedActionCandidateDependencies kDefaultDependencies = {
    &default_select_action,
    &default_validate_action,
    &default_filter_candidates,
    &default_random_below,
    &default_unit_action,
    &default_candidate_score,
    &default_candidate_value,
    &default_effect_score,
    &default_condition_weight,
    &default_selection_weight,
    &default_prepare_visual,
    &prepare_action_choice_presentation,
};

RandomizedActionCandidateDependencies dependencies = kDefaultDependencies;

}  // namespace

RandomizedActionCandidateDependencies&
randomized_action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_randomized_action_candidate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_randomized_action_candidate_values(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto* const receiver = load_value<void*>(object, 0x08U);

  const auto selected = hooks.select_action(
      reinterpret_cast<void*>(kMapState), nullptr, bytes[0x01U],
      bytes[0x2C9U], 2U, bytes[0x00U]);
  bytes[0x0CU] = selected;
  if (selected == 0xFFU) return;
  if (hooks.validate_action(
          bytes[0x00U], bytes[0x01U], selected,
          static_cast<std::int32_t>(
              load_value<std::uint32_t>(object, 0x4A8U))) == 0U) {
    return;
  }

  hooks.filter_candidates(object, nullptr, 0U);
  for (std::uint8_t index = 0U; bytes[0x0DU + index] != 0xFFU;
       index = static_cast<std::uint8_t>(index + 1U)) {
    const auto candidate = bytes[0x0DU + index];
    bytes[0x0CU] = candidate;
    auto* const candidate_unit = unit_record(candidate);

    switch (static_cast<std::uint8_t>(hooks.random_below(8U))) {
      case 0U: {
        const auto action = hooks.unit_action(candidate_unit, nullptr);
        const auto score = hooks.candidate_score(
            receiver, nullptr, candidate_unit, action_record(action),
            bytes[0x00U], 0);
        store_value<std::uint32_t>(
            object, 0x84U + static_cast<std::size_t>(index) * 4U, score);
        bytes[0x255U + index] = 0x40U;
        break;
      }
      case 1U:
        bytes[0x255U + index] = 0x71U;
        break;
      case 2U:
        bytes[0x255U + index] = 0x72U;
        break;
      case 3U:
        bytes[0x255U + index] = 0x74U;
        break;
      case 4U: {
        const auto action = hooks.unit_action(candidate_unit, nullptr);
        const auto score = hooks.candidate_score(
            receiver, nullptr, candidate_unit, action_record(action),
            0x21U, 0);
        store_value<std::uint32_t>(
            object, 0x84U + static_cast<std::size_t>(index) * 4U, score);
        bytes[0x255U + index] = 0x70U;
        break;
      }
      case 5U:
        bytes[0x255U + index] = 0x6FU;
        break;
      case 6U:
        bytes[0x255U + index] = 0xAFU;
        break;
      case 7U: {
        const auto value = hooks.candidate_value(
            candidate_unit, nullptr, bytes[0x00U],
            bytes[0x01U], 0);
        store_value<std::uint32_t>(
            object, 0x84U + static_cast<std::size_t>(index) * 4U,
            0U - value);
        bytes[0x255U + index] = 0x80U;
        break;
      }
      default:
        break;
    }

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
  hooks.prepare_presentation(object, nullptr);
  store_value<std::uint32_t>(object, 0x4ACU, 1U);
}

}  // namespace caocao::native
