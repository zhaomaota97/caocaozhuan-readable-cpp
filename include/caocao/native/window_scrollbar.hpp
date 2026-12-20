#pragma once

#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

using ScrollbarPumpEntry = void (__cdecl*)() noexcept;
using ScrollbarCursorPositionEntry = NativeWindowPoint* (__cdecl*)(
    void* tracker, void* window) noexcept;
using ScrollbarCursorStateEntry = std::uint32_t (__fastcall*)(
    void* tracker, void* window) noexcept;
using ScrollbarPollEntry = void (__fastcall*)(void* tracker, void*) noexcept;
using ScrollbarInteractionEntry = std::uint32_t (__fastcall*)(
    void* tracker, void*) noexcept;
using ScrollbarProgressEntry = std::uint32_t (__fastcall*)(
    void* object, void*) noexcept;
using ScrollbarClampEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::uint32_t position) noexcept;
using ScrollbarBandEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t mode) noexcept;
using ScrollbarThumbEntry = void (__fastcall*)(
    void* object, void*, std::int32_t position) noexcept;
using ScrollbarVoidObjectEntry = void (__fastcall*)(void*) noexcept;
using ScrollbarWaitEntry = void (__cdecl*)() noexcept;
using ScrollbarFieldEntry = std::uint32_t (__cdecl*)(void* tracker) noexcept;

struct WindowScrollbarDependencies {
  ScrollbarPumpEntry pump_message;
  ScrollbarCursorPositionEntry cursor_position;
  ScrollbarCursorStateEntry cursor_state;
  ScrollbarPollEntry poll_cursor;
  ScrollbarInteractionEntry interaction_state;
  ScrollbarProgressEntry progress;
  ScrollbarClampEntry clamped_progress;
  ScrollbarBandEntry draw_band;
  ScrollbarThumbEntry refresh_thumb;
  ScrollbarVoidObjectEntry show_cursor;
  ScrollbarWaitEntry wait_for_interaction_end;
  ScrollbarFieldEntry cursor_x;
  ScrollbarFieldEntry cursor_y;
};

WindowScrollbarDependencies& window_scrollbar_dependencies() noexcept;
void reset_window_scrollbar_dependencies() noexcept;

// Native function 0x00425BC2. Pump one message and refresh the shared cursor
// tracker from the active game window.
void __fastcall poll_scrollbar_cursor_425bc2(
    void* tracker, void*) noexcept;

// Native function 0x00425C0D. Return the current interaction code for the
// shared cursor tracker and active game window.
std::uint32_t __fastcall scrollbar_interaction_state_425c0d(
    void* tracker, void*) noexcept;

// Native function 0x0047371D. Track click, drag, page and arrow movement for
// the fixed scrollbar object and refresh its thumb position.
std::uint32_t __fastcall update_scrollbar_pointer_47371d(
    void* object, void*) noexcept;

}  // namespace caocao::native
