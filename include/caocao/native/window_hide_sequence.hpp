#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

using FixedWindowHandleEntry = void*(*)(std::uint32_t index) noexcept;
using FixedWindowSelectSurfaceEntry = void(__cdecl*)(
    std::int32_t surface_index) noexcept;

struct FixedWindowHideDependencies {
  FixedWindowHandleEntry window_handle;
  SendMessageEntry send_message;
  ShowWindowEntry show_window;
  FixedWindowSelectSurfaceEntry select_surface;
};

FixedWindowHideDependencies& fixed_window_hide_dependencies() noexcept;
void reset_fixed_window_hide_dependencies() noexcept;

// Native function 0x004607FF. Visit all 0x15 handles beginning at fixed dword
// table 0x004B5FD0. Index two receives WM_COMMAND 0x111 with WPARAM 0x9CBD;
// every other window is hidden with ShowWindow(...,0). Finally select surface
// zero. Return values are intentionally ignored by the native caller.
void __cdecl hide_fixed_window_sequence_4607ff() noexcept;

}  // namespace caocao::native
