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

struct MouseInputDependencies {
  ShowCursorEntry show_cursor;
  SetCursorPositionEntry set_cursor_position;
  SetCursorEntry set_cursor;
  GetClientRectangleEntry get_client_rectangle;
  PumpWindowMessageEntry pump_window_message;
};

MouseInputDependencies& mouse_input_dependencies() noexcept;
void reset_mouse_input_dependencies() noexcept;

void __fastcall show_tracker_cursor_426066(void* object) noexcept;
void __fastcall hide_tracker_cursor_42608c(void* object) noexcept;
void __fastcall update_mouse_button_state_4260b2(
    void* object, std::uint32_t identifier, std::int32_t message,
    std::uint32_t coordinates) noexcept;
void __fastcall position_cursor_from_client_point_426241(
    void* object, void* window,
    const NativeWindowPoint* client_point) noexcept;
void __fastcall apply_active_window_cursor_4262e3(void* object) noexcept;
std::uint32_t __fastcall cursor_window_state_4263c5(
    void* object, void* window) noexcept;
void* __fastcall cursor_position_inside_window_4264c1(
    void* object, void* window) noexcept;

}  // namespace caocao::native
