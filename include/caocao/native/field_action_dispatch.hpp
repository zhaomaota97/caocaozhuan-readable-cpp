#pragma once

#include <cstdint>

namespace caocao::native {

using FieldActionMaskQuery = std::uint32_t(__fastcall*)(
    void*, void*, std::uint8_t) noexcept;
using FieldActionCompletionQuery = std::uint32_t(__fastcall*)(
    void*, void*, std::uint8_t) noexcept;
using FieldActionReadEntry = std::uint8_t(__cdecl*)(void*) noexcept;
using FieldActionStartEntry = void(__fastcall*)(
    void*, void*, std::uint8_t) noexcept;
using FieldActionStopSoundEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using FieldActionTitleModeEntry = std::uint32_t(__cdecl*)(
    std::uint32_t) noexcept;

struct FieldActionDispatchState {
  std::uint8_t before_completion[0x0D];
  std::uint8_t completion_mask;
  std::uint8_t before_block_mask[0x10];
  std::uint8_t block_mask;
};

struct FieldActionDispatchDependencies {
  FieldActionMaskQuery query_mask;
  FieldActionCompletionQuery query_completion;
  FieldActionReadEntry read_action;
  FieldActionStartEntry start_action;
  FieldActionStopSoundEntry stop_sound;
  FieldActionTitleModeEntry set_title_mode;
};

FieldActionDispatchDependencies& field_action_dispatch_dependencies() noexcept;
void reset_field_action_dispatch_dependencies() noexcept;

// Dispatches every selected field action until the global completion bit is
// set or no action remains. A set block bit closes audio and returns to title
// mode without reading a field action.
void __fastcall dispatch_field_actions(
    FieldActionDispatchState* state) noexcept;

}  // namespace caocao::native

