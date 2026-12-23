#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using ActionTransitionRefreshEntry = void(__fastcall*)(void*, void*) noexcept;
using ActionTransitionValidationEntry = std::int32_t(__cdecl*)(
    std::uint8_t, std::uint8_t, std::uint8_t, std::int32_t) noexcept;
using ActionTransitionPrepareEntry = void(__fastcall*)(void*, void*) noexcept;
using ActionTransitionDelayEntry = std::uint32_t(__fastcall*)(
    void*, std::uint32_t) noexcept;
using ActionTransitionWeightEntry = std::uint32_t(__fastcall*)(
    void*, void*) noexcept;

struct ActionTransitionState {
  std::uint8_t action;
  std::uint8_t source_record;
  std::uint8_t reserved_02[10];
  std::uint8_t destination_record;
  std::uint8_t previous_destination_record;
  std::uint8_t reserved_0e[0x254 - 0x0e];
  std::uint8_t display_duration;
  std::uint8_t previous_display_duration;
  std::uint8_t reserved_256[0x2d0 - 0x256];
  std::uint32_t delay_score;
  std::uint32_t selection_score;
  std::uint8_t reserved_2d8[0x4a8 - 0x2d8];
  std::int32_t action_resource;
  std::uint32_t completion_flags;
};

static_assert(offsetof(ActionTransitionState, destination_record) == 0x0c);
static_assert(offsetof(ActionTransitionState, previous_destination_record) == 0x0d);
static_assert(offsetof(ActionTransitionState, display_duration) == 0x254);
static_assert(offsetof(ActionTransitionState, previous_display_duration) == 0x255);
static_assert(offsetof(ActionTransitionState, delay_score) == 0x2d0);
static_assert(offsetof(ActionTransitionState, selection_score) == 0x2d4);
static_assert(offsetof(ActionTransitionState, action_resource) == 0x4a8);
static_assert(offsetof(ActionTransitionState, completion_flags) == 0x4ac);
static_assert(sizeof(ActionTransitionState) == 0x4b0);

struct ActionTransitionDependencies {
  ActionTransitionRefreshEntry refresh_transition_source;
  ActionTransitionValidationEntry validate_action;
  ActionTransitionPrepareEntry prepare_visual_state;
  ActionTransitionPrepareEntry prepare_unit_sequence;
  ActionTransitionDelayEntry compute_delay_score;
  ActionTransitionWeightEntry compute_selection_score;
};

ActionTransitionDependencies& action_transition_dependencies() noexcept;
void reset_action_transition_dependencies() noexcept;

void __fastcall initialize_action_transition_state(
    ActionTransitionState* state) noexcept;

}  // namespace caocao::native
