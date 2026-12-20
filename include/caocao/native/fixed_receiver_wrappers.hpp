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
  FixedReceiverMethodEntry initialize_492f90_418a30;
  FixedReceiverMethodEntry destroy_492f90_418a10;
  FixedReceiverMethodEntry initialize_4b3d08_44f8a0;
  FixedReceiverMethodEntry destroy_4b3d08_44a2fc;
  FixedReceiverMethodEntry initialize_4b5e98_45f6b0;
  FixedReceiverMethodEntry destroy_4b5e98_45f720;
  FixedReceiverMethodEntry initialize_4b69b8_4743ce;
  FixedReceiverMethodEntry destroy_4b69b0_47463f;
  FixedReceiverMethodEntry destroy_4b6cc8_40e1f0;
  FixedReceiverValueEntry invoke_42b5f0;
  FixedReceiverMethodEntry release_4af478_47f9b6;
  FixedReceiverMethodEntry release_4a1110_47f9b6;
  FixedReceiverMethodEntry release_4aab68_47f9b6;
  FixedReceiverMethodEntry release_4af4a8_47f9b6;
  FixedReceiverMethodEntry release_4ae4c8_47f9b6;
  FixedReceiverMethodEntry release_4af490_47f9b6;
  FixedReceiverMethodEntry release_4aeb50_47f9b6;
  FixedReceiverMethodEntry release_4ae4a8_47f9b6;
  FixedReceiverMethodEntry release_4aab80_47f9b6;
  FixedReceiverMethodEntry release_4aeb38_47f9b6;
  FixedReceiverMessageEntry show_message_474bd7;
  FixedReceiverNoArgEntry finish_palette_and_input_41e68f;
  FixedReceiverNoArgEntry release_renderer_surfaces_47d107;
  FixedReceiverTwoValueEntry finalize_fixed_4bcbc4_480538;
  FixedReceiverValueEntry exit_process_47f304;
  FixedReceiverMethodValueEntry update_4b6a98_475e67;
  FixedReceiverMethodValueEntry update_4b6bc0_476176;
  FixedReceiverValueEntry update_menu_4759bc;
  FixedReceiverMethodEntry clear_fixed_496f38_41a0c0;
  FixedReceiverNoArgEntry finish_window_palette_41e5c2;
  FixedReceiverNoArgEntry query_mode_three_40b922;
  FixedReceiverNoArgEntry restore_normal_window_4764b8;
  FixedReceiverMethodEntry close_fixed_dialogs_496f38_419fe2;
  FixedReceiverNoArgEntry restore_window_layout_47b4f7;
  FixedReceiverNoArgEntry hide_child_windows_4607ff;
  FixedReceiverMethodEntry close_fixed_4b69b8_474619;
  FixedReceiverMethodEntry close_cd_fixed_4b69b8_47443f;
  FixedReceiverMethodEntry stop_fixed_sound_4b69b0_474652;
  FixedReceiverValueEntry close_fixed_video_41f80d;
  FixedReceiverNoArgEntry restore_logo_42b6b2;
  FixedReceiverKillTimerEntry kill_timer;
  FixedReceiverDestroyWindowEntry destroy_window;
  FixedReceiverValueEntry exit_game_481630;
  FixedReceiverNoArgEntry compact_fixed_476870;
  FixedReceiverNoArgEntry compact_fixed_476882;
  FixedReceiverNoArgEntry pump_mouse_42c600;
  FixedReceiverFiveValueEntry configure_fixed_mci_41f862;
  FixedReceiverValueEntry initialize_scene_431290;
  FixedReceiverValueEntry destroy_runtime_42b5f0;
};

FixedReceiverWrapperDependencies&
fixed_receiver_wrapper_dependencies() noexcept;
void reset_fixed_receiver_wrapper_dependencies() noexcept;

// Native function 0x004109BF. Initialize 0x00492F90 through 0x00418A30.
std::uint32_t __cdecl initialize_fixed_492f90_4109bf() noexcept;

// Native function 0x004109E0. Destroy 0x00492F90 through 0x00418A10.
std::uint32_t __cdecl destroy_fixed_492f90_4109e0() noexcept;

// Native function 0x00449A9F. Initialize 0x004B3D08 through 0x0044F8A0.
std::uint32_t __cdecl initialize_fixed_4b3d08_449a9f() noexcept;

// Native function 0x00449C9F. Destroy 0x004B3D08 through 0x0044A2FC.
std::uint32_t __cdecl destroy_fixed_4b3d08_449c9f() noexcept;

// Native function 0x0045E66A. Initialize 0x004B5E98 through 0x0045F6B0.
std::uint32_t __cdecl initialize_fixed_4b5e98_45e66a() noexcept;

// Native function 0x0045E68B. Destroy 0x004B5E98 through 0x0045F720.
std::uint32_t __cdecl destroy_fixed_4b5e98_45e68b() noexcept;

// Native function 0x00474380. Initialize 0x004B69B8 through 0x004743CE.
std::uint32_t __cdecl initialize_fixed_4b69b8_474380() noexcept;

// Native function 0x004743BF. Destroy 0x004B69B0 through 0x0047463F.
std::uint32_t __cdecl destroy_fixed_4b69b0_4743bf() noexcept;

// Native function 0x00479155. Destroy 0x004B6CC8 through 0x0040E1F0.
std::uint32_t __cdecl destroy_fixed_4b6cc8_479155() noexcept;

// Native function 0x0042B7B7. Invoke 0x0042B5F0 with the fixed argument one.
std::uint32_t __cdecl invoke_fixed_one_42b7b7() noexcept;

// Native function 0x0042B5CD. Release the final three fixed memory holders.
std::uint32_t __cdecl release_final_memory_holders_42b5cd() noexcept;

// Native function 0x0042B57D. Release seven fixed holders and then 0x0042B5CD.
std::uint32_t __cdecl release_memory_holders_42b57d() noexcept;

// Native function 0x0042B540. Tear down the renderer and its fixed holders.
std::uint32_t __cdecl release_renderer_state_42b540(
    std::uint32_t message_value) noexcept;

// Native function 0x0042B5F0. Tear down the game runtime and preserve the mode
// argument's full-dword branch semantics.
std::uint32_t __cdecl destroy_game_runtime_42b5f0(
    std::uint32_t mode) noexcept;

// Native function 0x0042B7C6. Select the startup scene mode and tear down the
// runtime after the fixed input, sound and rendering sequences.
std::uint32_t __cdecl select_startup_scene_42b7c6(
    std::uint32_t mode) noexcept;

}  // namespace caocao::native
