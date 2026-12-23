#include <caocao/native/action_transition_initialization.hpp>

#include <caocao/native/action_validation.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

void __fastcall default_refresh_transition_source(void*, void*) noexcept {}

std::int32_t __cdecl default_validate_action(
    std::uint8_t action, std::uint8_t source_record,
    std::uint8_t destination_record, std::int32_t show_message) noexcept {
  return static_cast<std::int32_t>(validate_action_target(
      action, source_record, destination_record, show_message));
}

void __fastcall default_prepare_visual_state(void*, void*) noexcept {}
void __fastcall default_prepare_unit_sequence(void*, void*) noexcept {}

std::uint32_t __fastcall default_compute_delay_score(
    void*, std::uint32_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall default_compute_selection_score(
    void*, void*) noexcept {
  return 0U;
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
