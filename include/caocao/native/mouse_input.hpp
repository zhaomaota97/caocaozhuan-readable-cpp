#pragma once

#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

using ShowCursorEntry = std::int32_t(__stdcall*)(std::int32_t) noexcept;
using SetCursorPositionEntry = std::int32_t(__stdcall*)(
    std::int32_t, std::int32_t) noexcept;
using SetCursorEntry = void*(__stdcall*)(void*) noexcept;

struct MouseInputDependencies {
  ShowCursorEntry show_cursor;
  SetCursorPositionEntry set_cursor_position;
  SetCursorEntry set_cursor;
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

}  // namespace caocao::native
