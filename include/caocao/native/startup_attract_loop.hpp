#pragma once

#include <caocao/native/startup_scene_sequences.hpp>

#include <cstdint>

namespace caocao::native {

using AttractLoopMethodEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using AttractLoopNoArgEntry = void(__cdecl*)() noexcept;
using AttractLoopValueEntry = void(__cdecl*)(std::uint32_t value) noexcept;
using AttractLoopTwoValueEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using AttractLoopQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using AttractLoopMethodQueryEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using AttractLoopMethodTwoValueEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using AttractLoopResultEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using AttractLoopFlagEntry = std::uint32_t(__cdecl*)() noexcept;

struct AttractLoopDependencies {
  AttractLoopMethodEntry begin_loop_frame;
  AttractLoopMethodEntry commit_loop_frame;
  AttractLoopNoArgEntry render_loop_background;
  AttractLoopMethodEntry layout_loop_overlay;
  AttractLoopQueryEntry run_dialog_flow;
  AttractLoopNoArgEntry prepare_scene;
  AttractLoopNoArgEntry finish_scene;
  AttractLoopMethodQueryEntry query_loop_active;
  AttractLoopMethodEntry close_fixed_menu;
  AttractLoopNoArgEntry initialize_start_menu;
  AttractLoopQueryEntry poll_loop_input;
  AttractLoopMethodEntry clear_input;
  AttractLoopQueryEntry prepare_title;
  AttractLoopValueEntry set_scene_mode;
  AttractLoopValueEntry reset_audio;
  AttractLoopNoArgEntry present_title;
  std::uint32_t game_window;
};

struct TitlePrepareDependencies {
  AttractLoopMethodEntry construct_context;
  StartupSceneMethodValueEntry set_configuration_byte;
  StartupSceneMethodValueEntry set_status_byte_42c410;
  AttractLoopMethodEntry close_fixed_menu;
  AttractLoopMethodEntry stop_sound_474652;
  AttractLoopMethodTwoValueEntry configure_sound;
  AttractLoopNoArgEntry prepare_scene;
  AttractLoopNoArgEntry finish_scene;
  AttractLoopNoArgEntry renderer_reset;
  AttractLoopNoArgEntry resume_audio;
  AttractLoopNoArgEntry pump_mouse_42c600;
  AttractLoopTwoValueEntry configure_sequence;
  StartupSceneResourceEntry load_logo;
  StartupSceneHolderEntry query_holder_47fa40;
  StartupSceneBindEntry bind_context;
  AttractLoopMethodEntry finalize_context;
  AttractLoopValueEntry select_surface_47cae3;
  AttractLoopNoArgEntry present_frame;
  StartupSceneBitmapEntry draw_bitmap_47e09b;
  AttractLoopFlagEntry read_logo_loop;
  AttractLoopNoArgEntry wait_tick_41e5f6;
  AttractLoopNoArgEntry flush_input;
  StartupSceneMethodValueEntry set_deadline_403340;
  AttractLoopNoArgEntry wait_for_deadline_42c4e0;
  AttractLoopResultEntry run_title_scene;
  AttractLoopMethodEntry destruct_context;
};

AttractLoopDependencies& attract_loop_dependencies() noexcept;
void reset_attract_loop_dependencies() noexcept;
TitlePrepareDependencies& title_prepare_dependencies() noexcept;
void reset_title_prepare_dependencies() noexcept;

// Native fixed-global attract transition state at 0x004ABF9C.
std::uint32_t& attract_transition_state_4abf9c() noexcept;

// Native function 0x0042BF8A. Run the attract/title loop until the native
// dialog, activation and input state selects an exit path.
void __cdecl run_startup_attract_loop() noexcept;

// Native function 0x0042C0A2. Tear down the current menu/audio state, present
// LOGO resource 7, wait out the native loop flag, run title scene one and return
// the preserved scene result.
std::uint32_t __cdecl prepare_startup_title() noexcept;

}  // namespace caocao::native
