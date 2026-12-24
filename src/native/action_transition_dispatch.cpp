#include <caocao/native/action_transition_dispatch.hpp>

#include <caocao/native/action_dispatch_initialization.hpp>
#include <caocao/native/action_transition_initialization.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/apply_action_cost_preview.hpp>
#include <caocao/native/event_scene_helpers.hpp>
#include <caocao/native/initialize_action_candidate_values.hpp>
#include <caocao/native/initialize_action_slot_layout.hpp>
#include <caocao/native/initialize_action_visual_layout.hpp>
#include <caocao/native/initialize_negative_action_candidate_values.hpp>
#include <caocao/native/initialize_probabilistic_action_candidate_values.hpp>
#include <caocao/native/initialize_randomized_action_candidate_values.hpp>
#include <caocao/native/initialize_same_side_action_candidates.hpp>
#include <caocao/native/initialize_scored_probabilistic_action_candidate_values.hpp>
#include <caocao/native/initialize_selected_action_display.hpp>
#include <caocao/native/opposing_action_candidate_values.hpp>
#include <caocao/native/random_action_candidate_previews.hpp>
#include <caocao/native/randomized_action_candidate_presentation.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scene_lifecycle_reset.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionClassTable = 0x004866C0U;
constexpr std::uintptr_t kEventScene = 0x00492788U;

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

void __fastcall default_initialize_state(
    void* state, void* unused_edx, std::uint8_t action,
    std::uint8_t source) noexcept {
  initialize_action_dispatch_state(state, unused_edx, action, source);
}

std::uint8_t __fastcall default_unit_status(
    const void* unit, void*) noexcept {
  return static_cast<const std::uint8_t*>(unit)[0x0EU];
}

std::uint32_t __cdecl default_validate_action(
    std::uint8_t action, std::uint8_t source,
    std::int32_t show_message) noexcept {
  return validate_record_action(action, source, show_message);
}

std::uint8_t __cdecl default_action_class(
    const void* table, std::uint8_t action) noexcept {
  return static_cast<const std::uint8_t*>(table)[action];
}

std::uint32_t __fastcall default_load_scene(
    void* state, void* unused_edx, std::uint32_t request) noexcept {
  return load_event_scene(state, unused_edx, request);
}

void __fastcall default_terminate_scene(void* scene, void*) noexcept {
  terminate_scene_lifecycle(scene, nullptr);
}

void __fastcall default_apply_cost_preview(void* state, void*) noexcept {
  apply_action_cost_preview(state, nullptr);
}

void __fastcall default_initialize_candidates(void* state, void*) noexcept {
  initialize_action_candidate_values(state, nullptr);
}

void __fastcall default_initialize_opposing_candidates(
    void* state, void*) noexcept {
  initialize_opposing_action_candidates(state, nullptr);
}

void __fastcall default_initialize_randomized_candidates(
    void* state, void*, std::int32_t parameter) noexcept {
  initialize_probabilistic_action_candidate_values(state, nullptr, parameter);
}

void __fastcall default_initialize_scored_candidates(
    void* state, void*, std::int32_t parameter) noexcept {
  initialize_scored_probabilistic_action_candidate_values(
      state, nullptr, parameter);
}

void __fastcall default_initialize_negative_candidates(
    void* state, void*) noexcept {
  initialize_negative_action_candidate_values(state, nullptr);
}

void __fastcall default_initialize_randomized_presentation(
    void* state, void*) noexcept {
  initialize_randomized_action_candidate_values(state, nullptr);
}

void __fastcall default_initialize_slot_layout(void* state, void*) noexcept {
  initialize_action_slot_layout(state, nullptr);
}

void __fastcall default_initialize_selected_display(void* state, void*) noexcept {
  initialize_selected_action_display(state, nullptr);
}

void __fastcall default_initialize_transition_state(void* state) noexcept {
  initialize_action_transition_state(
      static_cast<ActionTransitionState*>(state));
}

void __fastcall default_initialize_visual_layout(void* state, void*) noexcept {
  initialize_action_visual_layout(state, nullptr);
}

void __fastcall default_initialize_random_previews(void* state, void*) noexcept {
  initialize_random_action_candidate_previews(state, nullptr);
}

void __fastcall default_initialize_random_presentation(
    void* state, void*) noexcept {
  initialize_randomized_action_presentation(state, nullptr);
}

void __fastcall default_initialize_same_side_candidates(
    void* state, void*) noexcept {
  initialize_same_side_action_candidates(state, nullptr);
}

constexpr ActionTransitionDispatchDependencies kDefaultDependencies = {
    &default_initialize_state,
    &default_unit_status,
    &default_validate_action,
    &default_action_class,
    &default_load_scene,
    &default_terminate_scene,
    &default_apply_cost_preview,
    &default_initialize_candidates,
    &default_initialize_opposing_candidates,
    &default_initialize_randomized_candidates,
    &default_initialize_scored_candidates,
    &default_initialize_negative_candidates,
    &default_initialize_randomized_presentation,
    &default_initialize_slot_layout,
    &default_initialize_selected_display,
    &default_initialize_transition_state,
    &default_initialize_visual_layout,
    &default_initialize_random_previews,
    &default_initialize_random_presentation,
    &default_initialize_same_side_candidates,
};

ActionTransitionDispatchDependencies dependencies = kDefaultDependencies;

} // namespace

ActionTransitionDispatchDependencies&
action_transition_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_action_transition_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall dispatch_action_transition(
    void* state, void*, std::uint8_t action, std::uint8_t source) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(state);

  hooks.initialize_state(state, nullptr, action, source);
  const auto* const unit = load_value<const void*>(state, 0x08U);
  const auto status = hooks.unit_status(unit, nullptr);
  if (hooks.validate_action(
          action, source, status == 7U ? 1 : 0) == 0U) {
    return load_value<std::uint32_t>(state, 0x4ACU);
  }

  const auto action_class = hooks.action_class(
      reinterpret_cast<const void*>(kActionClassTable), action);
  std::uint32_t scene_result = 0U;
  if (action_class >= 100U && action_class != 0xFFU) {
    scene_result = hooks.load_scene(state, nullptr, action_class);
  }
  store_value<std::uint32_t>(state, 0x4B0U, scene_result);

  switch (action) {
    case 0x00U:
    case 0x01U:
    case 0x02U:
    case 0x03U:
    case 0x04U:
    case 0x05U:
    case 0x06U:
    case 0x07U:
    case 0x08U:
    case 0x09U:
    case 0x0AU:
    case 0x0BU:
    case 0x0CU:
    case 0x0DU:
    case 0x0FU:
    case 0x10U:
    case 0x11U:
    case 0x12U:
    case 0x13U:
    case 0x14U:
    case 0x15U:
    case 0x41U:
      bytes[0x254U] = 0x40U;
      hooks.initialize_candidates(state, nullptr);
      break;
    case 0x0EU:
      bytes[0x254U] = 0x40U;
      hooks.initialize_opposing_candidates(state, nullptr);
      break;
    case 0x16U:
      bytes[0x254U] = 0x50U;
      hooks.initialize_candidates(state, nullptr);
      break;
    case 0x17U:
    case 0x18U:
      bytes[0x254U] = 0x62U;
      hooks.initialize_randomized_candidates(state, nullptr, 0);
      break;
    case 0x19U:
    case 0x1AU:
      bytes[0x254U] = 100U;
      hooks.initialize_randomized_candidates(state, nullptr, 0);
      break;
    case 0x1BU:
    case 0x1CU:
      bytes[0x254U] = 0x60U;
      hooks.initialize_randomized_candidates(state, nullptr, 0);
      break;
    case 0x1DU:
    case 0x1EU:
      bytes[0x254U] = 0x61U;
      hooks.initialize_randomized_candidates(state, nullptr, 0);
      break;
    case 0x1FU:
    case 0x20U:
      bytes[0x254U] = 0x71U;
      hooks.initialize_scored_candidates(state, nullptr, 0);
      break;
    case 0x21U:
    case 0x22U:
      bytes[0x254U] = 0x70U;
      hooks.initialize_scored_candidates(state, nullptr, 0);
      break;
    case 0x23U:
    case 0x24U:
      bytes[0x254U] = 0x72U;
      hooks.initialize_scored_candidates(state, nullptr, 0);
      break;
    case 0x25U:
      bytes[0x254U] = 0x74U;
      hooks.initialize_scored_candidates(state, nullptr, 0);
      break;
    case 0x26U:
      bytes[0x254U] = 0xFFU;
      hooks.initialize_randomized_presentation(state, nullptr);
      break;
    case 0x27U:
    case 0x28U:
    case 0x29U:
    case 0x2AU:
    case 0x2BU:
      bytes[0x254U] = 0x80U;
      hooks.initialize_negative_candidates(state, nullptr);
      break;
    case 0x2CU:
    case 0x2DU:
      bytes[0x254U] = 0x90U;
      hooks.initialize_negative_candidates(state, nullptr);
      break;
    case 0x2EU:
    case 0x2FU:
      bytes[0x254U] = 0xBFU;
      hooks.initialize_scored_candidates(state, nullptr, 1);
      break;
    case 0x30U:
      bytes[0x254U] = 0xA8U;
      hooks.initialize_randomized_candidates(state, nullptr, 1);
      break;
    case 0x31U:
    case 0x32U:
      bytes[0x254U] = 0xA2U;
      hooks.initialize_randomized_candidates(state, nullptr, 1);
      break;
    case 0x33U:
    case 0x34U:
      bytes[0x254U] = 0xA4U;
      hooks.initialize_randomized_candidates(state, nullptr, 1);
      break;
    case 0x35U:
    case 0x36U:
      bytes[0x254U] = 0xA0U;
      hooks.initialize_randomized_candidates(state, nullptr, 1);
      break;
    case 0x37U:
    case 0x38U:
      bytes[0x254U] = 0xA1U;
      hooks.initialize_randomized_candidates(state, nullptr, 1);
      break;
    case 0x39U:
      bytes[0x254U] = 0xB8U;
      hooks.initialize_slot_layout(state, nullptr);
      break;
    case 0x3AU:
    case 0x3BU:
    case 0x3CU:
      bytes[0x254U] = 0xC0U;
      hooks.initialize_selected_display(state, nullptr);
      break;
    case 0x3DU:
      bytes[0x254U] = 0xA0U;
      hooks.initialize_transition_state(state);
      break;
    case 0x3EU:
      bytes[0x254U] = 0x90U;
      hooks.initialize_visual_layout(state, nullptr);
      break;
    case 0x3FU:
      bytes[0x254U] = 0xAFU;
      hooks.initialize_transition_state(state);
      break;
    case 0x40U:
      bytes[0x254U] = 0x40U;
      hooks.initialize_random_previews(state, nullptr);
      break;
    case 0x42U:
      bytes[0x254U] = 0xFFU;
      hooks.initialize_random_presentation(state, nullptr);
      break;
    case 0x43U:
      bytes[0x254U] = 0xBFU;
      hooks.initialize_same_side_candidates(state, nullptr);
      break;
    default:
      bytes[0x254U] = 0U;
      break;
  }

  if (load_value<std::uint32_t>(state, 0x4B0U) != 0U) {
    hooks.terminate_scene(
        reinterpret_cast<void*>(kEventScene), nullptr);
  }
  hooks.apply_cost_preview(state, nullptr);
  return load_value<std::uint32_t>(state, 0x4ACU);
}

} // namespace caocao::native
