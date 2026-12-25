#include <caocao/native/initialize_action_slot_layout.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_scores.hpp>
#include <caocao/native/action_selection_weight.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/prepare_action_choice_presentation.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004B2C50U;
constexpr std::uint32_t kActionRecordStride = 0x24U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const void* action_record(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      kActionRecordBase + static_cast<std::uint32_t>(action) *
                              kActionRecordStride);
}

std::uint32_t __fastcall default_select_action(
    void* object, void*, std::uint8_t unit_index, std::uint8_t range_mode,
    std::uint8_t interaction_mode, std::uint8_t class_index) noexcept {
  return select_unit_action(object, nullptr, unit_index, range_mode,
                            interaction_mode, class_index);
}

std::uint32_t __cdecl default_validate_action(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::uint32_t show_message) noexcept {
  return validate_action_target(action, unit, target,
                                static_cast<std::int32_t>(show_message));
}

void __fastcall default_refresh_action_candidates(
    void* object, void*, std::uint32_t mode) noexcept {
  filter_action_candidates(object, nullptr, static_cast<std::uint8_t>(mode));
}

std::uint32_t __fastcall default_initialize_candidate_visual(
    void* acting_record, void*, const void* action_record,
    std::uint32_t mode, std::uint8_t action) noexcept {
  return action_probability(acting_record, nullptr, action_record,
                            static_cast<std::uint8_t>(mode), action);
}

std::uint32_t __fastcall default_compute_delay_score(
    void* object, void*, std::uint8_t slot) noexcept {
  return calculate_action_effect_score(
      static_cast<const std::uint8_t*>(object), nullptr, slot);
}

std::uint32_t __fastcall default_compute_selection_score(
    void* object, void*) noexcept {
  return action_condition_weight(
      static_cast<const std::uint8_t*>(object), nullptr);
}

std::uint32_t __fastcall default_compute_candidate_score(
    void* object, void*, std::uint8_t slot) noexcept {
  return action_selection_weight(
      static_cast<const std::uint8_t*>(object), nullptr, slot);
}

void __fastcall default_prepare_visual_state(void* object, void*) noexcept {
  prepare_action_visual_state(
      static_cast<ActionVisualState*>(object), nullptr);
}

void __fastcall default_prepare_sequence_state(void* object, void*) noexcept {
  prepare_action_choice_presentation(object, nullptr);
}

constexpr ActionSlotLayoutDependencies kDefaultDependencies = {
    &default_select_action,
    &default_validate_action,
    &default_refresh_action_candidates,
    &default_initialize_candidate_visual,
    &default_compute_delay_score,
    &default_compute_selection_score,
    &default_compute_candidate_score,
    &default_prepare_visual_state,
    &default_prepare_sequence_state,
};

ActionSlotLayoutDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSlotLayoutDependencies& action_slot_layout_dependencies() noexcept {
  return dependencies;
}

void reset_action_slot_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_slot_layout(void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto& hooks = dependencies;

  bytes[0x0C] = static_cast<std::uint8_t>(hooks.select_action(
      reinterpret_cast<void*>(0x004B4250U), nullptr, bytes[0x01],
      bytes[0x2C9], 3U, bytes[0x00]));
  if (bytes[0x0C] == 0xFFU) return;

  if (hooks.validate_action(bytes[0x00], bytes[0x01], bytes[0x0C],
                            load_u32(object, 0x4A8U)) == 0U) {
    return;
  }

  hooks.refresh_action_candidates(object, nullptr, 1U);
  std::uint8_t index = 0U;
  while (bytes[0x0D + index] != 0xFFU) {
    const auto action = bytes[0x0D + index];
    bytes[0x0C] = action;
    const auto visual_available = hooks.initialize_candidate_visual(
        load_pointer(object, 0x08U),
        nullptr, action_record(action), 2U, bytes[0x00]);
    bytes[0x255U + index] =
        visual_available == 0U ? 0U : static_cast<std::uint8_t>(0xB8U);

    auto delay = hooks.compute_delay_score(object, nullptr, index);
    if (load_u32(object, 0x2D0U) < delay) {
      delay = hooks.compute_delay_score(object, nullptr, index);
    } else {
      delay = load_u32(object, 0x2D0U);
    }
    store_u32(object, 0x2D0U, delay);

    auto selection = hooks.compute_selection_score(object, nullptr);
    if (load_u32(object, 0x2D4U) < selection) {
      selection = hooks.compute_selection_score(object, nullptr);
    } else {
      selection = load_u32(object, 0x2D4U);
    }
    store_u32(object, 0x2D4U, selection);

    store_u32(object, 0x2D8U + static_cast<std::size_t>(index) * 4U,
              hooks.compute_candidate_score(object, nullptr, index));
    ++index;
  }

  hooks.prepare_visual_state(object, nullptr);
  hooks.prepare_sequence_state(object, nullptr);
  store_u32(object, 0x4ACU, 1U);
}

}  // namespace caocao::native
