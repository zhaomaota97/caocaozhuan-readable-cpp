#pragma once

#include <cstdint>

namespace caocao::native {

using StatusWorldModeSwitchEntry = void(__cdecl*)(std::uint16_t mode) noexcept;
using StatusWorldNoArgEntry = void(__cdecl*)() noexcept;
using StatusWorldIndexByteEntry = std::uint8_t(__fastcall*)(void*, void*) noexcept;
using StatusWorldContainerEntry = std::uint32_t(__cdecl*)(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using StatusWorldRecordEntry = void*(__cdecl*)(std::uint16_t) noexcept;
using StatusWorldUnpackEntry = void(__fastcall*)(
    void*, void*, const std::uint16_t*) noexcept;
using StatusWorldFieldReadEntry = std::uint16_t(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using StatusWorldFieldClearEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using StatusWorldNibbleEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using StatusWorldCreateEntry = std::uint32_t(__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t) noexcept;
using StatusWorldTextEntry = void(__cdecl*)(char*) noexcept;
using StatusWorldTitleActionEntry = std::uint32_t(__cdecl*)(
    std::uint32_t, const std::uint32_t*) noexcept;
using StatusWorldWindowEntry = void(__fastcall*)(
    void*, void*, std::int32_t) noexcept;

struct StatusWorldTransitionDependencies {
  StatusWorldIndexByteEntry read_scene_byte;
  StatusWorldContainerEntry container_extent;
  StatusWorldRecordEntry record_at;
  StatusWorldUnpackEntry unpack_unit_status;
  StatusWorldFieldReadEntry read_field;
  StatusWorldFieldClearEntry clear_field;
  StatusWorldNibbleEntry high_nibble_status_world_transition_dependencies;
  StatusWorldCreateEntry create_with_fallback;
  StatusWorldModeSwitchEntry switch_status_mode;
  StatusWorldNoArgEntry render_status_map_finish_status_world_transition;
  StatusWorldNoArgEntry restore_palette;
  StatusWorldTextEntry render_action_text;
  StatusWorldTextEntry render_notice_text;
  StatusWorldTitleActionEntry execute_title_action;
  StatusWorldWindowEntry initialize_status_windows;
};

StatusWorldTransitionDependencies& status_world_transition_dependencies() noexcept;
void reset_status_world_transition_dependencies() noexcept;

// Native function 0x0042A054. Clear the status sentinel word, unpack 128
// native unit-status records when the scene mode is one, rebuild active type
// 0x1000 records, switch to battle status, restore the palette and windows, or
// take the native inactive-mode reset path.
void __cdecl finish_status_world_transition() noexcept;

}  // namespace caocao::native
