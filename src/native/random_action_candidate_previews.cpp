#include <caocao/native/random_action_candidate_previews.hpp>

#include <caocao/native/action_attack_effect_presentation.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_priority.hpp>
#include <caocao/native/action_selection_weight.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/prepare_action_choice_presentation.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kActionRecordTable = 0x004A1B68U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::size_t kSelectedRecord = 0x0CU;
constexpr std::size_t kCandidates = 0x0DU;
constexpr std::size_t kCandidateValue = 0x84U;
constexpr std::size_t kCandidateClass = 0x255U;
constexpr std::size_t kMaximumEffect = 0x2D0U;
constexpr std::size_t kMaximumCondition = 0x2D4U;
constexpr std::size_t kSelectionValue = 0x2D8U;
constexpr std::size_t kCompletion = 0x4ACU;
constexpr std::size_t kSceneResult = 0x4B0U;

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

std::uint8_t __fastcall default_select_action(
    void* map, void*, std::uint8_t unit, std::uint8_t range_mode,
    std::uint8_t interaction_mode, std::uint8_t action) noexcept {
  return select_unit_action(map, nullptr, unit, range_mode, interaction_mode,
                            action);
}

void __fastcall default_filter_candidates(
    void* state, void*, std::uint8_t mode) noexcept {
  filter_action_candidates(state, nullptr, mode);
}

std::uint32_t __fastcall default_record_value(
    const void* record, void*) noexcept {
  return field_u32_invoke_slot_5(record);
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

std::uint32_t __fastcall default_condition_weight(void* state, void*) noexcept {
  return action_condition_weight(static_cast<const std::uint8_t*>(state),
                                 nullptr);
}

std::uint32_t __fastcall default_selection_weight(
    void* state, void*, std::uint8_t candidate) noexcept {
  return action_selection_weight(static_cast<const std::uint8_t*>(state),
                                 nullptr, candidate);
}

void __fastcall default_present_attack_effect(void* state, void*) noexcept {
  present_action_attack_effect(static_cast<std::uint8_t*>(state), nullptr);
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record) + 6U;
}

std::uint64_t __cdecl default_tile_origin(std::uint32_t packed) noexcept {
  return tile_origin_pixels(static_cast<std::uint16_t>(packed));
}

void __fastcall default_present_scene(
    void*, void*, std::int32_t x, std::int32_t y) noexcept {
  present_scene_event(nullptr, nullptr, x, y);
}

void __fastcall default_prepare_visual(void* state, void*) noexcept {
  prepare_action_visual_state(static_cast<ActionVisualState*>(state), nullptr);
}

void __fastcall default_prepare_choice(void* state, void*) noexcept {
  prepare_action_choice_presentation(state, nullptr);
}

RandomActionCandidatePreviewDependencies make_default_dependencies() noexcept {
  return {
      &default_select_action,
      &default_filter_candidates,
      &random_modulo,
      &default_record_value,
      &default_action_record_index,
      &default_action_priority,
      &default_effect_score,
      &default_condition_weight,
      &default_selection_weight,
      &default_present_attack_effect,
      &default_coordinates,
      &default_tile_origin,
      &default_present_scene,
      &default_prepare_visual,
      &default_prepare_choice,
      reinterpret_cast<void*>(kUnitRecordTable),
      reinterpret_cast<void*>(kActionRecordTable),
  };
}

RandomActionCandidatePreviewDependencies dependencies =
    make_default_dependencies();

} // namespace

RandomActionCandidatePreviewDependencies&
random_action_candidate_preview_dependencies() noexcept {
  return dependencies;
}

void reset_random_action_candidate_preview_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __fastcall initialize_random_action_candidate_previews(
    void* state, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(state);
  const auto selected_action = hooks.select_action(
      reinterpret_cast<void*>(kMapState), nullptr, bytes[0x01U],
      bytes[0x2C9U], 2U, bytes[0x00U]);
  if (selected_action == 0xFFU) return;

  bytes[kSelectedRecord] = bytes[0x01U];
  hooks.filter_candidates(state, nullptr, 0U);
  bytes[kCandidates] = selected_action;

  std::uint8_t candidate_count = 0U;
  while (bytes[kCandidates + 1U + candidate_count] != 0xFFU) {
    ++candidate_count;
  }
  bytes[kCandidates] = bytes[0x01U];
  hooks.present_attack_effect(state, nullptr);

  std::array<std::uint8_t, 0x1CU> candidates{};
  for (std::uint8_t index = 0U; index < candidate_count; ++index) {
    candidates[index] = bytes[kCandidates + 1U + index];
  }
  candidates[candidate_count] = 0xFFU;
  for (std::size_t index = 0U; index < 5U; ++index) {
    bytes[kCandidates + index] = 0xFFU;
  }

  const auto* const source_coordinates =
      hooks.coordinates(record_at(hooks.unit_record_table, bytes[0x01U]),
                        nullptr);
  std::uint16_t coordinate_word = 0U;
  std::memcpy(&coordinate_word, source_coordinates, sizeof(coordinate_word));
  const auto packed = static_cast<std::uint32_t>(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(source_coordinates)) &
      0xFFFF0000U) |
      coordinate_word;
  const auto origin = hooks.tile_origin(packed);
  hooks.present_scene(
      nullptr, nullptr,
      static_cast<std::int32_t>(static_cast<std::uint32_t>(origin) + 0x18U),
      static_cast<std::int32_t>(
          static_cast<std::uint32_t>(origin >> 32U) + 0x18U));
  store_value<std::uint32_t>(state, kSceneResult, 0U);

  std::uint8_t attempts = 0U;
  while (attempts < 5U) {
    const auto random_index = static_cast<std::uint8_t>(
        hooks.random_modulo(candidate_count));
    const auto candidate = candidates[random_index];
    bytes[kCandidates] = candidate;
    bytes[kSelectedRecord] = candidate;

    const void* const record =
        record_at(hooks.unit_record_table, candidate);
    if (hooks.record_value(record, nullptr) == 0U) {
      --candidate_count;
      candidates[random_index] = candidates[candidate_count];
      candidates[candidate_count] = 0xFFU;
      if (candidate_count == 0U) break;
      continue;
    }

    ++attempts;
    const auto action_index = hooks.action_record_index(record, nullptr);
    const auto score = hooks.action_priority(
        load_value<const void*>(state, 0x08U), nullptr, record,
        action_record(hooks.action_record_table, action_index), bytes[0U], 0);
    store_value<std::uint32_t>(state, kCandidateValue, score);
    bytes[kCandidateClass] = score == 0U ? 0U : 0x40U;

    const auto first_effect = hooks.effect_score(state, nullptr, 0U);
    const auto stored_effect = load_value<std::uint32_t>(state, kMaximumEffect);
    store_value<std::uint32_t>(
        state, kMaximumEffect,
        stored_effect < first_effect
            ? hooks.effect_score(state, nullptr, 0U)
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
        state, kSelectionValue,
        hooks.selection_weight(state, nullptr, 0U));
    hooks.prepare_visual(state, nullptr);
    hooks.prepare_choice(state, nullptr);
  }

  store_value<std::uint32_t>(state, kCompletion, 1U);
}

} // namespace caocao::native
