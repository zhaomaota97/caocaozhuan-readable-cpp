#include <caocao/native/opposing_action_candidate_values.hpp>

#include <caocao/native/action_attack_effect_presentation.hpp>
#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_dispatch_helpers.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_priority.hpp>
#include <caocao/native/action_selection_weight.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/prepare_action_choice_presentation.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kActionRecordTable = 0x004A1B68U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint8_t kUnitRecordCount = 0x73U;
constexpr std::size_t kSelectedRecord = 0x0CU;
constexpr std::size_t kCandidates = 0x0DU;
constexpr std::size_t kCandidateValues = 0x84U;
constexpr std::size_t kCandidateClasses = 0x255U;
constexpr std::size_t kMaximumEffect = 0x2D0U;
constexpr std::size_t kMaximumCondition = 0x2D4U;
constexpr std::size_t kSelectionValues = 0x2D8U;
constexpr std::size_t kEmptyCandidateMarker = 0x2C8U;
constexpr std::size_t kCompletion = 0x4ACU;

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

void* record_at(void* table, std::uint8_t index) noexcept {
  return static_cast<std::uint8_t*>(table) +
         static_cast<std::size_t>(index) * kUnitRecordStride;
}

const void* action_record(const void* table, std::uint32_t index) noexcept {
  return static_cast<const std::uint8_t*>(table) + index * kActionRecordStride;
}

std::uint8_t __fastcall default_configuration_class(
    const void* record, void*) noexcept {
  return configuration_byte_12(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_unit_side(
    const void* record, void*) noexcept {
  return record_byte_04_is_below_23(
             static_cast<const std::uint8_t*>(record))
      ? 1U
      : 0U;
}

std::uint32_t __cdecl default_condition_matches(
    std::uint8_t action, std::uint8_t candidate) noexcept {
  return action_condition_matches(action, candidate);
}

std::uint32_t __fastcall default_action_record_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint32_t __fastcall default_action_priority(
    const void* acting_record, void*, const void* target_record,
    const void* target_action_record, std::uint8_t action,
    std::int32_t deterministic) noexcept {
  return action_priority(acting_record, nullptr, target_record,
                         target_action_record, action, deterministic);
}

std::uint32_t __fastcall default_effect_score(
    void* state, void*, std::uint8_t candidate) noexcept {
  return calculate_action_effect_score(
      static_cast<const std::uint8_t*>(state), nullptr, candidate);
}

std::uint32_t __fastcall default_condition_weight(
    void* state, void*) noexcept {
  return action_condition_weight(static_cast<const std::uint8_t*>(state),
                                 nullptr);
}

std::uint32_t __fastcall default_selection_weight(
    void* state, void*, std::uint8_t index) noexcept {
  return action_selection_weight(static_cast<const std::uint8_t*>(state),
                                 nullptr, index);
}

void __fastcall default_present_attack_effect(void* state, void*) noexcept {
  present_action_attack_effect(static_cast<std::uint8_t*>(state), nullptr);
}

void __fastcall default_prepare_visual(void* state, void*) noexcept {
  prepare_action_visual_state(static_cast<ActionVisualState*>(state), nullptr);
}

void __fastcall default_prepare_choice(void* state, void*) noexcept {
  prepare_action_choice_presentation(state, nullptr);
}

OpposingActionCandidateDependencies make_default_dependencies() noexcept {
  return {
    &default_configuration_class,
    &default_unit_side,
    &default_condition_matches,
    &default_action_record_index,
    &default_action_priority,
    &default_effect_score,
    &default_condition_weight,
    &default_selection_weight,
    &default_present_attack_effect,
    &default_prepare_visual,
    &default_prepare_choice,
    reinterpret_cast<void*>(kUnitRecordTable),
    reinterpret_cast<void*>(kActionRecordTable),
  };
}

OpposingActionCandidateDependencies dependencies = make_default_dependencies();

} // namespace

OpposingActionCandidateDependencies&
opposing_action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_opposing_action_candidate_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __fastcall initialize_opposing_action_candidates(
    void* state, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(state);
  const auto* const reference = load_value<const void*>(state, 0x08U);
  std::uint8_t candidate_count = 0U;

  for (std::uint8_t index = 0U; index < kUnitRecordCount; ++index) {
    const void* const record = record_at(hooks.unit_record_table, index);
    if (hooks.configuration_class(record, nullptr) != 2U) continue;
    const auto record_side = hooks.unit_side(record, nullptr);
    const auto reference_side = hooks.unit_side(reference, nullptr);
    if (record_side == reference_side) {
      continue;
    }
    if (hooks.condition_matches(bytes[0U], index) == 0U) continue;
    bytes[kCandidates + candidate_count] = index;
    ++candidate_count;
  }

  if (candidate_count == 0U) {
    bytes[kCandidates] = bytes[0x01U];
    bytes[kSelectedRecord] = bytes[kCandidates];
    store_value<std::uint32_t>(state, kCandidateValues, 0U);
    bytes[kEmptyCandidateMarker] = 0U;

    const auto first_effect = hooks.effect_score(state, nullptr, 0U);
    const auto stored_effect = load_value<std::uint32_t>(state, kMaximumEffect);
    store_value<std::uint32_t>(
        state, kMaximumEffect,
        stored_effect < first_effect
            ? hooks.effect_score(state, nullptr, 0U)
            : stored_effect);
    hooks.present_attack_effect(state, nullptr);
  } else {
    for (std::uint8_t index = 0U; bytes[kCandidates + index] != 0xFFU;
         ++index) {
      const auto candidate = bytes[kCandidates + index];
      bytes[kSelectedRecord] = candidate;
      const void* const record = record_at(hooks.unit_record_table, candidate);
      const auto action_index = hooks.action_record_index(record, nullptr);
      const auto score = hooks.action_priority(
          reference, nullptr, record,
          action_record(hooks.action_record_table, action_index), bytes[0U], 0);
      store_value<std::uint32_t>(
          state, kCandidateValues + static_cast<std::size_t>(index) * 4U,
          score);
      bytes[kCandidateClasses + index] = score == 0U ? 0U : 0x40U;

      const auto first_effect = hooks.effect_score(state, nullptr, index);
      const auto stored_effect =
          load_value<std::uint32_t>(state, kMaximumEffect);
      store_value<std::uint32_t>(
          state, kMaximumEffect,
          stored_effect < first_effect
              ? hooks.effect_score(state, nullptr, index)
              : stored_effect);

      const auto first_condition = hooks.condition_weight(state, nullptr);
      const auto stored_condition =
          load_value<std::uint32_t>(state, kMaximumCondition);
      store_value<std::uint32_t>(
          state, kMaximumCondition,
          stored_condition < first_condition
              ? hooks.condition_weight(state, nullptr)
              : stored_condition);

      store_value<std::uint32_t>(
          state, kSelectionValues + static_cast<std::size_t>(index) * 4U,
          hooks.selection_weight(state, nullptr, index));
    }
    hooks.prepare_visual(state, nullptr);
  }

  hooks.prepare_choice(state, nullptr);
  store_value<std::uint32_t>(state, kCompletion, 1U);
}

} // namespace caocao::native
