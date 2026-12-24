#pragma once

#include <cstdint>

namespace caocao::native {

using GameWindowDefaultEntry = std::uintptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
using GameWindowSizeEntry = void(__cdecl*)(
    void*, std::uintptr_t, std::uint32_t) noexcept;
using GameWindowPredicateEntry = std::int32_t(__cdecl*)() noexcept;
using GameWindowReadFieldEntry = std::uint32_t(__cdecl*)(
    const void*) noexcept;
using GameWindowWindowEntry = void(__cdecl*)(void*) noexcept;
using GameWindowPlacementEntry = void(__cdecl*)(void*, void*) noexcept;
using GameWindowNoArgumentEntry = void(__cdecl*)() noexcept;
using GameWindowRepaintEntry = void(__cdecl*)(
    void*, std::uintptr_t) noexcept;
using GameWindowMouseEntry = void(__fastcall*)(
    void*, void*, void*, std::uint32_t, std::uintptr_t) noexcept;
using GameWindowEventEntry = std::uint32_t(__cdecl*)(
    void*, std::uint32_t, std::uint32_t) noexcept;
using GameWindowMatchEntry = void(__cdecl*)(
    std::uint32_t, std::uint32_t) noexcept;
using GameWindowLongEntry = std::int32_t(__stdcall*)(
    void*, std::int32_t) noexcept;
using GameWindowVisibleEntry = std::int32_t(__stdcall*)(void*) noexcept;
using GameWindowShowEntry = std::int32_t(__stdcall*)(
    void*, std::int32_t) noexcept;
using GameWindowSendEntry = std::intptr_t(__stdcall*)(
    std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
using GameWindowProcedureEntry = std::uintptr_t(__cdecl*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;

struct GameWindowProcedureDependencies {
  GameWindowDefaultEntry default_window_proc;
  GameWindowSizeEntry handle_window_size;
  GameWindowPredicateEntry configuration_byte_is_three;
  GameWindowReadFieldEntry configuration_height;
  GameWindowWindowEntry center_fixed_video_overlay;
  GameWindowPlacementEntry choose_window_placement;
  GameWindowWindowEntry suspend_audio_and_preserve_layout;
  GameWindowWindowEntry preserve_window_layout_extents;
  GameWindowWindowEntry resume_audio_and_preserve_layout;
  GameWindowNoArgumentEntry destroy_fixed_run_slot_two;
  GameWindowRepaintEntry repaint_window;
  GameWindowMouseEntry update_mouse_button_state;
  GameWindowEventEntry dispatch_application_event;
  GameWindowMatchEntry match_fixed_string;
  GameWindowLongEntry get_window_long;
  GameWindowVisibleEntry is_window_visible;
  GameWindowShowEntry show_window;
  GameWindowSendEntry send_fixed_child_message;
  GameWindowProcedureEntry game_window_proc;
  void* persistent_child_window;
  std::uint32_t* persistent_child_hidden_flag;
};

GameWindowProcedureDependencies&
game_window_procedure_dependencies() noexcept;
void reset_game_window_procedure_dependencies() noexcept;

// Route the main game-window message procedure. The implementation preserves
// native ordering: size notifications call the sizing handler before
// DefWindowProc, mouse activation can return two, erase returns zero, placement
// returns zero, notifications populate the fixed control-text pointer, command
// events return the application dispatcher result directly, and every
// nonterminal path reaches the game window procedure in native order.
std::uintptr_t __stdcall route_game_main_window_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
std::uintptr_t __stdcall route_game_main_window_message_with_hooks(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const GameWindowProcedureDependencies& hooks) noexcept;

}  // namespace caocao::native
