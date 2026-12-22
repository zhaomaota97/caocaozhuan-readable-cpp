#pragma once

#include <cstdint>

namespace caocao::native {

using FixedReceiverMethodEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using FixedReceiverValueEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using FixedReceiverNoArgEntry = std::uint32_t(__cdecl*)() noexcept;
using FixedReceiverMessageEntry = std::uint32_t(__cdecl*)(
    const char* format, std::uint32_t value) noexcept;
using FixedReceiverTwoValueEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using FixedReceiverMethodValueEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using FixedReceiverKillTimerEntry = std::uint32_t(__stdcall*)(
    void* window, std::uint32_t timer_id) noexcept;
using FixedReceiverDestroyWindowEntry = std::uint32_t(__stdcall*)(
    void* window) noexcept;
using FixedReceiverFiveValueEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept;

struct FixedReceiverWrapperDependencies {
  FixedReceiverMethodEntry initialize_fixed_receiver_wrapper_dependencies_slot_1;
  FixedReceiverMethodEntry destroy_fixed_receiver_wrapper_dependencies_slot_1;
  FixedReceiverMethodEntry initialize_fixed_receiver_wrapper_dependencies_slot_2;
  FixedReceiverMethodEntry destroy_fixed_receiver_wrapper_dependencies_slot_2;
  FixedReceiverMethodEntry initialize_fixed_receiver_wrapper_dependencies_slot_3;
  FixedReceiverMethodEntry destroy_fixed_receiver_wrapper_dependencies_slot_3;
  FixedReceiverMethodEntry initialize_fixed_receiver_wrapper_dependencies_slot_4;
  FixedReceiverMethodEntry destroy_fixed_receiver_wrapper_dependencies_slot_4;
  FixedReceiverMethodEntry destroy_fixed_receiver_wrapper_dependencies_slot_5;
  FixedReceiverValueEntry invoke;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_1;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_2;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_3;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_4;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_5;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_6;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_7;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_8;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_9;
  FixedReceiverMethodEntry release_fixed_receiver_wrapper_dependencies_slot_10;
  FixedReceiverMessageEntry show_message;
  FixedReceiverNoArgEntry finish_palette_and_input;
  FixedReceiverNoArgEntry release_renderer_surfaces;
  FixedReceiverTwoValueEntry finalize_fixed_fixed_receiver_wrapper_dependencies;
  FixedReceiverValueEntry exit_process;
  FixedReceiverMethodValueEntry update_fixed_receiver_wrapper_dependencies_slot_1;
  FixedReceiverMethodValueEntry update_fixed_receiver_wrapper_dependencies_slot_2;
  FixedReceiverValueEntry update_menu;
  FixedReceiverMethodEntry clear_fixed_fixed_receiver_wrapper_dependencies;
  FixedReceiverNoArgEntry finish_window_palette;
  FixedReceiverNoArgEntry query_mode_three;
  FixedReceiverNoArgEntry restore_normal_window;
  FixedReceiverMethodEntry close_fixed_dialogs;
  FixedReceiverNoArgEntry restore_window_layout;
  FixedReceiverNoArgEntry hide_child_windows;
  FixedReceiverMethodEntry close_fixed_fixed_receiver_wrapper_dependencies;
  FixedReceiverMethodEntry close_cd_fixed;
  FixedReceiverMethodEntry stop_fixed_sound;
  FixedReceiverValueEntry close_fixed_video;
  FixedReceiverNoArgEntry restore_logo;
  FixedReceiverKillTimerEntry kill_timer;
  FixedReceiverDestroyWindowEntry destroy_window;
  FixedReceiverValueEntry exit_game;
  FixedReceiverNoArgEntry compact_fixed_fixed_receiver_wrapper_dependencies_slot_1;
  FixedReceiverNoArgEntry compact_fixed_fixed_receiver_wrapper_dependencies_slot_2;
  FixedReceiverNoArgEntry pump_mouse;
  FixedReceiverFiveValueEntry configure_fixed_mci;
  FixedReceiverValueEntry initialize_scene_fixed_receiver_wrapper_dependencies;
  FixedReceiverValueEntry destroy_runtime;
};

FixedReceiverWrapperDependencies&
fixed_receiver_wrapper_dependencies() noexcept;
void reset_fixed_receiver_wrapper_dependencies() noexcept;

// Native function 0x004109BF. Initialize 0x00492F90 through 0x00418A30.
std::uint32_t __cdecl initialize_fixed_run_slot_1() noexcept;

// Native function 0x004109E0. Destroy 0x00492F90 through 0x00418A10.
std::uint32_t __cdecl destroy_fixed_run_slot_1() noexcept;

// Native function 0x00449A9F. Initialize 0x004B3D08 through 0x0044F8A0.
std::uint32_t __cdecl initialize_fixed_run_slot_2() noexcept;

// Native function 0x00449C9F. Destroy 0x004B3D08 through 0x0044A2FC.
std::uint32_t __cdecl destroy_fixed_run_slot_2() noexcept;

// Native function 0x0045E66A. Initialize 0x004B5E98 through 0x0045F6B0.
std::uint32_t __cdecl initialize_fixed_run_slot_3() noexcept;

// Native function 0x0045E68B. Destroy 0x004B5E98 through 0x0045F720.
std::uint32_t __cdecl destroy_fixed_run_slot_3() noexcept;

// Native function 0x00474380. Initialize 0x004B69B8 through 0x004743CE.
std::uint32_t __cdecl initialize_fixed_run_slot_4() noexcept;

// Native function 0x004743BF. Destroy 0x004B69B0 through 0x0047463F.
std::uint32_t __cdecl destroy_fixed_run_slot_4() noexcept;

// Native function 0x00479155. Destroy 0x004B6CC8 through 0x0040E1F0.
std::uint32_t __cdecl destroy_fixed_run_slot_5() noexcept;

// Native function 0x0042B7B7. Invoke 0x0042B5F0 with the fixed argument one.
std::uint32_t __cdecl invoke_fixed_one() noexcept;

// Native function 0x0042B5CD. Release the final three fixed memory holders.
std::uint32_t __cdecl release_final_memory_holders() noexcept;

// Native function 0x0042B57D. Release seven fixed holders and then 0x0042B5CD.
std::uint32_t __cdecl release_memory_holders() noexcept;

// Native function 0x0042B540. Tear down the renderer and its fixed holders.
std::uint32_t __cdecl release_renderer_state(
    std::uint32_t message_value) noexcept;

// Native function 0x0042B5F0. Tear down the game runtime and preserve the mode
// argument's full-dword branch semantics.
std::uint32_t __cdecl destroy_game_runtime(
    std::uint32_t mode) noexcept;

// Native function 0x0042B7C6. Select the startup scene mode and tear down the
// runtime after the fixed input, sound and rendering sequences.
std::uint32_t __cdecl select_startup_scene(
    std::uint32_t mode) noexcept;

}  // namespace caocao::native
