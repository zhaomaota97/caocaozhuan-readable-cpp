#pragma once

#include <cstdint>

namespace caocao::native {

using SelectedActionDirectionEntry = std::uint8_t(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using SelectedActionByteEntry = std::uint8_t(__fastcall*)(void*, void*) noexcept;
using SelectedActionPrepareEntry = void(__fastcall*)(void*, void*) noexcept;
using SelectedActionResourceHandleEntry = std::int32_t(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using SelectedActionResourceLoadEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;
using SelectedActionRecordAddEntry = std::uint8_t(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using SelectedActionRenderEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using SelectedActionSoundEntry = void(__fastcall*)(
    void*, void*, std::int32_t, std::int32_t) noexcept;
using SelectedActionDeadlineEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using SelectedActionWaitEntry = void(__cdecl*)() noexcept;
using SelectedActionWeatherEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using SelectedActionValueEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t*, void*, std::uint32_t) noexcept;
using SelectedActionConditionEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t*, void*) noexcept;

struct SelectedActionDisplayDependencies {
  SelectedActionDirectionEntry direction_index;
  SelectedActionByteEntry current_direction;
  SelectedActionPrepareEntry prepare_visual;
  SelectedActionResourceHandleEntry resource_handle;
  SelectedActionResourceLoadEntry load_resource;
  SelectedActionRecordAddEntry add_record;
  SelectedActionRenderEntry render_scene;
  SelectedActionPrepareEntry destroy_scene;
  SelectedActionSoundEntry play_sound;
  SelectedActionDeadlineEntry set_deadline;
  SelectedActionWaitEntry wait_for_timing;
  SelectedActionWeatherEntry update_weather;
  SelectedActionValueEntry effect_score;
  SelectedActionConditionEntry condition_weight;
};

SelectedActionDisplayDependencies&
selected_action_display_dependencies() noexcept;
void reset_selected_action_display_dependencies() noexcept;

// Select display metadata for action classes 3A, 3B and 3C, prepare the action
// visual, then either load and render the displayed MEFF.E5 record or play the
// alternate sound/weather path. Both branches query effect and condition once
// and publish dword one at +0x4AC.
void __fastcall initialize_selected_action_display(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
