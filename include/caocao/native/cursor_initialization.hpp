#pragma once

#include <cstdint>

namespace caocao::native {

using CursorInitializationClientToScreenEntry = std::int32_t(__stdcall*)(
    void* window, void* point) noexcept;
using CursorInitializationSetCursorPosEntry = std::int32_t(__stdcall*)(
    std::int32_t x, std::int32_t y) noexcept;
using CursorInitializationSetCursorEntry = void*(__stdcall*)(void* cursor) noexcept;

struct CursorInitializationDependencies {
  void* const* cursor_table;
  CursorInitializationClientToScreenEntry client_to_screen;
  CursorInitializationSetCursorPosEntry set_cursor_position;
  CursorInitializationSetCursorEntry set_cursor;
};

CursorInitializationDependencies&
cursor_initialization_dependencies() noexcept;
void reset_cursor_initialization_dependencies() noexcept;

// Native function 0x00425FE0. Initialize the game-window, zero, extent and
// 320-by-240 point fields, convert that point to screen coordinates, move the
// pointer there and install the first handle from the fixed cursor table. The
// function returns the complete SetCursor result.
void* __fastcall initialize_cursor_position_425fe0(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
