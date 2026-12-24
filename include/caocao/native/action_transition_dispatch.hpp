#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTransitionDispatchInitializationEntry = void(__fastcall*)(void*, void*, std::uint8_t, std::uint8_t) noexcept;
using ActionTransitionDispatchUnitStatusEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using ActionTransitionDispatchValidationEntry = std::uint32_t(__cdecl*)(std::uint8_t, std::uint8_t, std::int32_t) noexcept;
using ActionTransitionDispatchClassEntry = std::uint8_t(__cdecl*)(const void*, std::uint8_t) noexcept;
using ActionTransitionDispatchSceneEntry = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using ActionTransitionDispatchMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using ActionTransitionDispatchParameterEntry = void(__fastcall*)(void*, void*, std::int32_t) noexcept;
using ActionTransitionDispatchStateEntry = void(__fastcall*)(void*) noexcept;

struct ActionTransitionDispatchDependencies {
  ActionTransitionDispatchInitializationEntry initialize_state;
  ActionTransitionDispatchUnitStatusEntry unit_status;
  ActionTransitionDispatchValidationEntry validate_action;
  ActionTransitionDispatchClassEntry action_class;
  ActionTransitionDispatchSceneEntry load_scene;
  ActionTransitionDispatchMethodEntry terminate_scene;
  ActionTransitionDispatchMethodEntry apply_cost_preview;
  ActionTransitionDispatchMethodEntry initialize_candidates;
  ActionTransitionDispatchMethodEntry initialize_opposing_candidates;
  ActionTransitionDispatchParameterEntry initialize_randomized_candidates;
  ActionTransitionDispatchParameterEntry initialize_scored_candidates;
  ActionTransitionDispatchMethodEntry initialize_negative_candidates;
  ActionTransitionDispatchMethodEntry initialize_randomized_presentation;
  ActionTransitionDispatchMethodEntry initialize_slot_layout;
  ActionTransitionDispatchMethodEntry initialize_selected_display;
  ActionTransitionDispatchStateEntry initialize_transition_state;
  ActionTransitionDispatchMethodEntry initialize_visual_layout;
  ActionTransitionDispatchMethodEntry initialize_random_previews;
  ActionTransitionDispatchMethodEntry initialize_random_presentation;
  ActionTransitionDispatchMethodEntry initialize_same_side_candidates;
};

ActionTransitionDispatchDependencies&
action_transition_dispatch_dependencies() noexcept;
void reset_action_transition_dispatch_dependencies() noexcept;

// Initialize the action state, validate the source-target selection, resolve
// the action class resource when the class byte reaches 100 (except FF), route
// the action to its candidate or presentation initializer, release a loaded
// event scene after the selected branch, and apply the cost preview. Return the
// completion dword after every accepted route and the initialization value on
// validation rejection.
std::uint32_t __fastcall dispatch_action_transition(
    void* state, void* unused_edx, std::uint8_t action,
    std::uint8_t source) noexcept;

} // namespace caocao::native
