#include <caocao/native/action_transition_initialization.hpp>

#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/prepare_action_choice_presentation.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

void __fastcall default_refresh_transition_source(
    void* camera, void* unused_edx) noexcept {
  prepare_map_origin_motion(camera, unused_edx);
}

std::int32_t __cdecl default_validate_action(
    std::uint8_t action, std::uint8_t source_record,
    std::uint8_t destination_record, std::int32_t show_message) noexcept {
  return static_cast<std::int32_t>(validate_action_target(
      action, source_record, destination_record, show_message));
}

void __fastcall default_prepare_visual_state(
    void* state, void* unused_edx) noexcept {
  prepare_action_visual_state(
      static_cast<ActionVisualState*>(state), unused_edx);
}
void __fastcall default_prepare_unit_sequence(
    void* state, void* unused_edx) noexcept {
  prepare_action_choice_presentation(state, unused_edx);
}

std::uint32_t __fastcall default_compute_delay_score(
    void* state, std::uint32_t selector) noexcept {
  return calculate_action_effect_score(
      static_cast<const std::uint8_t*>(state), nullptr, selector);
}

std::uint32_t __fastcall default_compute_selection_score(
    void* state, void* unused_edx) noexcept {
  return action_condition_weight(
      static_cast<const std::uint8_t*>(state), unused_edx);
}

constexpr ActionTransitionDependencies kDefaultDependencies = {
    &default_refresh_transition_source,
    &default_validate_action,
    &default_prepare_visual_state,
    &default_prepare_unit_sequence,
    &default_compute_delay_score,
    &default_compute_selection_score,
};

ActionTransitionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTransitionDependencies& action_transition_dependencies() noexcept {
  return dependencies;
}

void reset_action_transition_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_transition_state(
    ActionTransitionState* state) noexcept {
  auto& hooks = action_transition_dependencies();

  state->previous_destination_record = state->source_record;
  state->destination_record = state->previous_destination_record;
  hooks.refresh_transition_source(
      reinterpret_cast<void*>(0x004B4250U), nullptr);

  if (!hooks.validate_action(
          state->action, state->source_record,
          state->destination_record, state->action_resource)) {
    return;
  }

  state->previous_display_duration = state->display_duration;
  hooks.prepare_visual_state(state, nullptr);
  hooks.prepare_unit_sequence(state, nullptr);
  state->delay_score = hooks.compute_delay_score(state, 0U);
  state->selection_score = hooks.compute_selection_score(state, nullptr);
  state->completion_flags = 1U;
}

}  // namespace caocao::native
