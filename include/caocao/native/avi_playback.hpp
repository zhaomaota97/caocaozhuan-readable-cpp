#pragma once

#include <cstdint>

namespace caocao::native {

using AviMenuLockEntry = void(__fastcall*)(
    void* menu, void* unused_edx, std::int32_t state) noexcept;
using AviMenuEnableEntry = void(__cdecl*)(std::uint32_t disabled) noexcept;
using AviPlaybackPrepareEntry = void(__cdecl*)() noexcept;
using AviPaletteRebuildEntry = void(__cdecl*)(
    std::int32_t first, std::int32_t count) noexcept;
using AviRetryPromptEntry = std::int32_t(__cdecl*)(const char* path) noexcept;
using AviMessagePumpEntry = void(__cdecl*)() noexcept;
using AviInputCallbackEntry = void(__cdecl*)(std::uint32_t count) noexcept;
using AviMotionQueryEntry = std::uint32_t(__fastcall*)(
    void* tracker, void* unused_edx, void* window) noexcept;

void set_avi_menu_lock_entry(AviMenuLockEntry entry) noexcept;
AviMenuLockEntry get_avi_menu_lock_entry() noexcept;
void set_avi_menu_enable_entry(AviMenuEnableEntry entry) noexcept;
AviMenuEnableEntry get_avi_menu_enable_entry() noexcept;
void set_avi_playback_prepare_entry(AviPlaybackPrepareEntry entry) noexcept;
AviPlaybackPrepareEntry get_avi_playback_prepare_entry() noexcept;
void set_avi_palette_rebuild_entry(AviPaletteRebuildEntry entry) noexcept;
AviPaletteRebuildEntry get_avi_palette_rebuild_entry() noexcept;
void set_avi_retry_prompt_entry(AviRetryPromptEntry entry) noexcept;
AviRetryPromptEntry get_avi_retry_prompt_entry() noexcept;
void set_avi_message_pump_entry(AviMessagePumpEntry entry) noexcept;
AviMessagePumpEntry get_avi_message_pump_entry() noexcept;
void set_avi_input_callback_entry(AviInputCallbackEntry entry) noexcept;
AviInputCallbackEntry get_avi_input_callback_entry() noexcept;
void set_avi_motion_query_entry(AviMotionQueryEntry entry) noexcept;
AviMotionQueryEntry get_avi_motion_query_entry() noexcept;

std::uint32_t play_avi_41f4bd(
    void* player, void* window, std::uint16_t index, std::int32_t loop,
    std::int32_t wait_for_change, std::int32_t keep_open,
    std::uint32_t unused, std::uint32_t callback_count) noexcept;
void play_avi_default_callback_41f862(
    std::uint16_t index, std::int32_t loop, std::int32_t wait_for_change,
    std::int32_t keep_open, std::uint32_t callback_count) noexcept;
void play_avi_fixed_callback_41f88f(
    std::uint16_t index, std::int32_t loop, std::int32_t wait_for_change,
    std::int32_t keep_open) noexcept;

}  // namespace caocao::native
