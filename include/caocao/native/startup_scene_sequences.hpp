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
  StartupSceneNoArgEntry renderer_reset;
  StartupSceneMethodEntry close_fixed_menu;
  StartupSceneNoArgEntry pump_mouse;
  StartupSceneMethodEntry construct_context;
  StartupSceneTwoValueEntry configure_sequence;
  StartupSceneResourceEntry load_logo;
  StartupSceneHolderEntry query_holder;
  StartupSceneBindEntry bind_context;
  StartupSceneMethodEntry finalize_context;
  StartupSceneNoArgEntry present_frame;
  StartupSceneValueEntry select_surface;
  StartupSceneNoArgEntry finish_frame;
  StartupSceneBitmapEntry draw_bitmap_draw_map_viewport_border;
  StartupSceneNoArgEntry wait_tick;
  StartupSceneNoArgEntry flush_input;
  StartupSceneValueEntry queue_scene;
  StartupSceneNoArgEntry prepare_scene;
  StartupSceneNoArgEntry initialize_text;
  StartupSceneThreeValueEntry size_surface;
  StartupSceneQueryEntry query_icon;
  StartupSceneFlagEntry read_logo_loop;
  StartupSceneMethodEntry destruct_context;
  StartupSceneValueEntry control_audio;
  StartupSceneMethodValueEntry apply_global_mode;
  StartupSceneThreeValueEntry size_window_startup_scene_dependencies;
  StartupSceneMethodEntry initialize_renderer;
  StartupSceneNoArgEntry initialize_scene_startup_scene_dependencies;
  StartupSceneNoArgEntry initialize_buffers;
  StartupSceneNoArgEntry initialize_status;
  StartupSceneMethodEntry reset_message_state;
  StartupSceneValueEntry set_scene_mode;
  StartupSceneValueEntry initialize_menu;
  StartupSceneNoArgEntry bind_resources;
  StartupSceneValueEntry prepare_render;
  StartupSceneNoArgEntry start_audio;
  StartupSceneNoArgEntry configure_attract_audio;
  StartupSceneNoArgEntry present_logo;
  StartupSceneNoArgEntry configure_startup_audio;
  StartupSceneNoArgEntry present_title;
  std::uint32_t screen_first;
  std::uint32_t screen_second;
};

StartupSceneDependencies& startup_scene_dependencies() noexcept;
void reset_startup_scene_dependencies() noexcept;

// Native function 0x0042B6B2. Present the six-frame LOGO.E5 startup image,
// wait for the native loop byte 0x00497A70 to clear, then queue scene three.
void __cdecl present_startup_logo() noexcept;

// Native function 0x0042BC5F. Present LOGO.E5 resource 12 for scene one.
void __cdecl present_scene_logo() noexcept;

// Native function 0x0042BD60. Present the title surface and up to three
// icon-query-dependent slots at x = 0xBC + index * 0x64.
void __cdecl present_startup_title() noexcept;

// Native function 0x0042B95E. Execute the fixed startup scene sequence and
// return one after queueing the title path.
std::uint32_t __cdecl initialize_startup_scene_run() noexcept;

}  // namespace caocao::native
