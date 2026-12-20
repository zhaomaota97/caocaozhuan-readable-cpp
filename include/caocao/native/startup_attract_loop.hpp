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
  AttractLoopMethodEntry begin_loop_frame_417966;
  AttractLoopMethodEntry commit_loop_frame_417980;
  AttractLoopNoArgEntry render_loop_background_4607ff;
  AttractLoopMethodEntry layout_loop_overlay_41023c;
  AttractLoopQueryEntry run_dialog_flow_41bf67;
  AttractLoopNoArgEntry prepare_scene_41e5c2;
  AttractLoopNoArgEntry finish_scene_41e68f;
  AttractLoopMethodQueryEntry query_loop_active_417ed2;
  AttractLoopMethodEntry close_fixed_menu_474619;
  AttractLoopNoArgEntry initialize_start_menu_40bba8;
  AttractLoopQueryEntry poll_loop_input_42c223;
  AttractLoopMethodEntry clear_input_473179;
  AttractLoopQueryEntry prepare_title_42c0a2;
  AttractLoopValueEntry set_scene_mode_42c858;
  AttractLoopValueEntry reset_audio_4759bc;
  AttractLoopNoArgEntry present_title_42bd60;
  std::uint32_t game_window;
};

struct TitlePrepareDependencies {
  AttractLoopMethodEntry construct_context_4032b0;
  StartupSceneMethodValueEntry set_configuration_byte_418d60;
  StartupSceneMethodValueEntry set_status_byte_42c410;
  AttractLoopMethodEntry close_fixed_menu_474619;
  AttractLoopMethodEntry stop_sound_474652;
  AttractLoopMethodTwoValueEntry configure_sound_47467a;
  AttractLoopNoArgEntry prepare_scene_41e5c2;
  AttractLoopNoArgEntry finish_scene_41e68f;
  AttractLoopNoArgEntry renderer_reset_47b4f7;
  AttractLoopNoArgEntry resume_audio_4764b8;
  AttractLoopNoArgEntry pump_mouse_42c600;
  AttractLoopTwoValueEntry configure_sequence_41e050;
  StartupSceneResourceEntry load_logo_41fb35;
  StartupSceneHolderEntry query_holder_47fa40;
  StartupSceneBindEntry bind_context_41fc89;
  AttractLoopMethodEntry finalize_context_4192c5;
  AttractLoopValueEntry select_surface_47cae3;
  AttractLoopNoArgEntry present_frame_41e5db;
  StartupSceneBitmapEntry draw_bitmap_47e09b;
  AttractLoopFlagEntry read_logo_loop_497a70;
  AttractLoopNoArgEntry wait_tick_41e5f6;
  AttractLoopNoArgEntry flush_input_41e405;
  StartupSceneMethodValueEntry set_deadline_403340;
  AttractLoopNoArgEntry wait_for_deadline_42c4e0;
  AttractLoopResultEntry run_title_scene_42f699;
  AttractLoopMethodEntry destruct_context_4032d0;
};

AttractLoopDependencies& attract_loop_dependencies() noexcept;
void reset_attract_loop_dependencies() noexcept;
TitlePrepareDependencies& title_prepare_dependencies() noexcept;
void reset_title_prepare_dependencies() noexcept;

// Native fixed-global attract transition state at 0x004ABF9C.
std::uint32_t& attract_transition_state_4abf9c() noexcept;

// Native function 0x0042BF8A. Run the attract/title loop until the native
// dialog, activation and input state selects an exit path.
void __cdecl run_startup_attract_loop_42bf8a() noexcept;

// Native function 0x0042C0A2. Tear down the current menu/audio state, present
// LOGO resource 7, wait out the native loop flag, run title scene one and return
// the preserved scene result.
std::uint32_t __cdecl prepare_startup_title_42c0a2() noexcept;

}  // namespace caocao::native
