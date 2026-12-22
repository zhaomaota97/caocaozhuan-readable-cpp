#pragma once

#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

using ShowCursorEntry = std::int32_t(__stdcall*)(std::int32_t) noexcept;
using SetCursorPositionEntry = std::int32_t(__stdcall*)(
    std::int32_t, std::int32_t) noexcept;
using SetCursorEntry = void*(__stdcall*)(void*) noexcept;
using GetClientRectangleEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using PumpWindowMessageEntry = void(__cdecl*)() noexcept;
using ProcessRendererInputEntry = void(__cdecl*)(std::int32_t) noexcept;
using CursorWindowStateEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;
using WaitForTimingEntry = void(__cdecl*)() noexcept;
using WaitForTimingReadyEntry = bool(__cdecl*)() noexcept;
using RunCursorHoldEntry = void(__cdecl*)(std::int32_t) noexcept;
using CursorTileEntry = std::uint8_t*(__cdecl*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using FillBytesEntry = void(__cdecl*)(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept;
using CursorOverlayBackupEntry = std::uint8_t*(__cdecl*)() noexcept;
using CopyBytesEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t count) noexcept;

struct MouseInputDependencies {
  ShowCursorEntry show_cursor;
  SetCursorPositionEntry set_cursor_position;
  SetCursorEntry set_cursor;
  GetClientRectangleEntry get_client_rectangle;
  PumpWindowMessageEntry pump_window_message;
  ProcessRendererInputEntry process_renderer_input;
  CursorWindowStateEntry cursor_window_state;
  WaitForTimingEntry wait_for_timing;
  WaitForTimingReadyEntry wait_for_timing_ready;
  RunCursorHoldEntry run_cursor_hold;
  CursorTileEntry cursor_tile;
  FillBytesEntry fill_bytes;
  CursorOverlayBackupEntry cursor_overlay_backup;
  CopyBytesEntry copy_bytes;
};

MouseInputDependencies& mouse_input_dependencies() noexcept;
void reset_mouse_input_dependencies() noexcept;

void __fastcall show_tracker_cursor(void* object) noexcept;
void __fastcall hide_tracker_cursor(void* object) noexcept;
void __fastcall update_mouse_button_state(
    void* object, std::uint32_t identifier, std::int32_t message,
    std::uint32_t coordinates) noexcept;
void __fastcall position_cursor_from_client_point(
    void* object, void* window,
    const NativeWindowPoint* client_point) noexcept;
void __fastcall apply_active_window_cursor(void* object) noexcept;
std::uint32_t __fastcall cursor_window_state_4263c5(
    void* object, void* window) noexcept;
void* __fastcall cursor_position_inside_window(
    void* object, void* window) noexcept;
std::uint8_t __fastcall cursor_tile_value(void* object) noexcept;
void __fastcall fill_cursor_overlay(
    void* object, std::uint8_t value) noexcept;
void __fastcall fill_cursor_overlay_rectangle(
    void* object, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint8_t value) noexcept;
void __fastcall save_and_clear_cursor_overlay(void* object) noexcept;
void __fastcall restore_cursor_overlay(void* object) noexcept;
void __cdecl update_game_window_cursor(
    std::int32_t cursor_index) noexcept;
void __cdecl drain_renderer_messages_before_delay() noexcept;
void __cdecl drain_renderer_messages_after_delay() noexcept;
void __cdecl start_global_timing_delay(
    std::int32_t amount) noexcept;
std::uint32_t __cdecl cursor_interaction_code_42c56b() noexcept;
void __cdecl wait_for_cursor_interaction_end() noexcept;
void __cdecl run_cursor_hold_iterations(
    std::int32_t iterations) noexcept;
void __cdecl begin_hover_toggle_wait() noexcept;
void __cdecl wait_for_delay_or_cursor_state() noexcept;
void __cdecl wait_for_optional_delay(
    std::int32_t amount) noexcept;
void __cdecl run_cursor_hold_scaled_by_thirty(
    std::int32_t amount) noexcept;
std::int32_t __cdecl poll_cursor_with_one_tick_retries(
    std::int32_t retries) noexcept;
std::int32_t __cdecl wait_for_cursor_press() noexcept;

}  // namespace caocao::native
