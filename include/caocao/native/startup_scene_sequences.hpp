#pragma once

#include <cstdint>

namespace caocao::native {

using StartupSceneNoArgEntry = void(__cdecl*)() noexcept;
using StartupSceneValueEntry = void(__cdecl*)(std::uint32_t value) noexcept;
using StartupSceneTwoValueEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using StartupSceneThreeValueEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using StartupSceneMethodEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using StartupSceneMethodValueEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using StartupSceneResourceEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, const char* name) noexcept;
using StartupSceneHolderEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using StartupSceneBindEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t index,
    std::uint32_t data) noexcept;
using StartupSceneBitmapEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t data) noexcept;
using StartupSceneQueryEntry = std::uint32_t(__cdecl*)(
    std::uint32_t index) noexcept;
using StartupSceneFlagEntry = std::uint32_t(__cdecl*)() noexcept;

struct StartupSceneDependencies {
  StartupSceneNoArgEntry renderer_reset_47b4f7;
  StartupSceneMethodEntry close_fixed_menu_474619;
  StartupSceneNoArgEntry pump_mouse_42c600;
  StartupSceneMethodEntry construct_context_4032b0;
  StartupSceneTwoValueEntry configure_sequence_41e050;
  StartupSceneResourceEntry load_logo_41fb35;
  StartupSceneHolderEntry query_holder_47fa40;
  StartupSceneBindEntry bind_context_41fc89;
  StartupSceneMethodEntry finalize_context_4192c5;
  StartupSceneNoArgEntry present_frame_41e5db;
  StartupSceneValueEntry select_surface_47cae3;
  StartupSceneNoArgEntry finish_frame_41e68f;
  StartupSceneBitmapEntry draw_bitmap_47e09b;
  StartupSceneNoArgEntry wait_tick_41e5f6;
  StartupSceneNoArgEntry flush_input_41e405;
  StartupSceneValueEntry queue_scene_42c540;
  StartupSceneNoArgEntry prepare_scene_41e5c2;
  StartupSceneNoArgEntry initialize_text_41e222;
  StartupSceneThreeValueEntry size_surface_47d1f1;
  StartupSceneQueryEntry query_icon_41a284;
  StartupSceneFlagEntry read_logo_loop_497a70;
  StartupSceneMethodEntry destruct_context_4032d0;
  StartupSceneValueEntry control_audio_4759bc;
  StartupSceneMethodValueEntry apply_global_mode_40be00;
  StartupSceneThreeValueEntry size_window_47ec82;
  StartupSceneMethodEntry initialize_renderer_48044d;
  StartupSceneNoArgEntry initialize_scene_42c89c;
  StartupSceneNoArgEntry initialize_buffers_42bac8;
  StartupSceneNoArgEntry initialize_status_42ba29;
  StartupSceneMethodEntry reset_message_state_425c48;
  StartupSceneValueEntry set_scene_mode_42c858;
  StartupSceneValueEntry initialize_menu_42b81b;
  StartupSceneNoArgEntry bind_resources_42bc2b;
  StartupSceneValueEntry prepare_render_47fb05;
  StartupSceneNoArgEntry start_audio_475967;
  StartupSceneNoArgEntry configure_attract_audio_42bf54;
  StartupSceneNoArgEntry present_logo_42bc5f;
  StartupSceneNoArgEntry configure_startup_audio_42bf1e;
  StartupSceneNoArgEntry present_title_42bd60;
  std::uint32_t screen_first;
  std::uint32_t screen_second;
};

StartupSceneDependencies& startup_scene_dependencies() noexcept;
void reset_startup_scene_dependencies() noexcept;

// Native function 0x0042B6B2. Present the six-frame LOGO.E5 startup image,
// wait for the native loop byte 0x00497A70 to clear, then queue scene three.
void __cdecl present_startup_logo_42b6b2() noexcept;

// Native function 0x0042BC5F. Present LOGO.E5 resource 12 for scene one.
void __cdecl present_scene_logo_42bc5f() noexcept;

// Native function 0x0042BD60. Present the title surface and up to three
// icon-query-dependent slots at x = 0xBC + index * 0x64.
void __cdecl present_startup_title_42bd60() noexcept;

// Native function 0x0042B95E. Execute the fixed startup scene sequence and
// return one after queueing the title path.
std::uint32_t __cdecl initialize_startup_scene_42b95e() noexcept;

}  // namespace caocao::native
