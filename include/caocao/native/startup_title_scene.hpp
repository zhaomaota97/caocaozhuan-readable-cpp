#pragma once

#include <cstdint>

namespace caocao::native {

using TitleSceneNoArgEntry = void(__cdecl*)() noexcept;
using TitleSceneTextEntry = void(__cdecl*)(const std::uint32_t*) noexcept;
using TitleSceneMenuLoadEntry = void(__cdecl*)(
    void* text, std::uint32_t first, std::uint32_t second) noexcept;
using TitleSceneMenuReplaceEntry = std::uint32_t(__cdecl*)(
    void* text, void* unused, std::uint32_t mode) noexcept;
using TitleSceneMenuDrawEntry = void(__cdecl*)(std::uint8_t* text) noexcept;
using TitleSceneMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using TitleSceneMethodValueEntry = void(__fastcall*)(
    void*, void*, std::uint32_t value) noexcept;
using TitleSceneStringLengthEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using TitleScenePredicateEntry = bool(__cdecl*)() noexcept;
using TitleSceneSizeEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;
using TitleSceneCursorUpdateEntry = void(__cdecl*)(std::int32_t index) noexcept;
using TitleSceneTextValueEntry = void(__fastcall*)(
    void*, void*, std::uint32_t value) noexcept;
using TitleSceneDrawWindowEntry = void(__fastcall*)(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept;
using TitleSceneMoveTextEntry = void(__fastcall*)(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept;
using TitleSceneProcessTextEntry = std::uint32_t(__cdecl*)(
    void* object, const std::uint8_t* text) noexcept;
using TitleSceneObjectByteEntry = std::uint8_t(__fastcall*)(void*, void*) noexcept;
using TitleSceneDelayEntry = void(__cdecl*)(std::int32_t amount) noexcept;
using TitleSceneAudioConfigEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept;

struct StartupTitleSceneDependencies {
  TitleSceneTextEntry format_text_42f190;
  TitleSceneNoArgEntry pump_mouse_42c600;
  TitleSceneNoArgEntry drain_renderer_input_42c557;
  TitleSceneMenuLoadEntry load_menu_474b59;
  TitleSceneMenuReplaceEntry replace_menu_474af0;
  TitleSceneMenuDrawEntry draw_menu_42f433;
  TitleSceneNoArgEntry post_left_click;
};

struct TitleSceneExitDependencies {
  TitleSceneNoArgEntry pump_mouse_42c600;
  TitleSceneNoArgEntry control_audio_4759bc_zero;
  TitleSceneMethodEntry close_fixed_menu_474619;
  TitleSceneMethodEntry stop_sound_474652;
  TitleSceneNoArgEntry drain_renderer_input_42c557;
  TitleSceneMethodValueEntry configure_text_40ed36;
  TitleSceneMethodValueEntry configure_text_40ec84;
  TitleSceneNoArgEntry finish_scene_41e68f;
  TitleSceneAudioConfigEntry configure_audio_41f862;
  TitleSceneNoArgEntry initialize_text_41e222;
};

struct TitleSceneDrawDependencies {
  TitleSceneStringLengthEntry measure_text_47fc5a;
  TitleScenePredicateEntry editor_mode_40b922;
  TitleSceneSizeEntry window_width_455e44;
  TitleSceneSizeEntry window_height_455e6b;
  TitleSceneCursorUpdateEntry update_cursor_42b81b;
  TitleSceneNoArgEntry drain_input_42c557;
  TitleSceneMethodEntry show_cursor_426066;
  TitleSceneNoArgEntry post_left_click;
  TitleSceneNoArgEntry retain_frame_41e5db;
  TitleSceneDrawWindowEntry draw_window_4735bb;
  TitleSceneTextValueEntry configure_state_40ed36;
  TitleSceneTextValueEntry configure_shadow_40ed0a;
  TitleSceneTextValueEntry configure_color_40ec84;
  TitleSceneTextValueEntry configure_tail_color_40ecbc;
  TitleSceneMoveTextEntry move_text_40ebd7;
  TitleSceneProcessTextEntry process_text_40fa1a;
  TitleSceneNoArgEntry release_frame_41e5f6;
  TitleSceneObjectByteEntry action_byte_41c330;
  TitleSceneDelayEntry delay_42c646;
  TitleSceneMethodEntry pop_window_473623;
  TitleSceneNoArgEntry wait_cursor_42c600;
};

StartupTitleSceneDependencies& startup_title_scene_dependencies() noexcept;
void reset_startup_title_scene_dependencies() noexcept;
TitleSceneExitDependencies& title_scene_exit_dependencies() noexcept;
void reset_title_scene_exit_dependencies() noexcept;
TitleSceneDrawDependencies& title_scene_draw_dependencies() noexcept;
void reset_title_scene_draw_dependencies() noexcept;

std::uint32_t& title_scene_available_48e7d0() noexcept;

// Native function 0x0042F699. Format the title string, quiesce mouse input and
// dispatch one of the three native menu update modes before posting a click.
std::uint32_t __cdecl execute_title_menu_action_42f699(
    std::uint32_t mode, const std::uint32_t* format_arguments) noexcept;

// Native function 0x0042F433. Lay out the native two-byte title string into
// one or more 0x30-pixel rows, install the dialog window and text state, draw
// the string, wait for the title interaction and pop the dialog layer.
void __cdecl draw_title_menu_42f433(std::uint8_t* text) noexcept;

// Native function 0x0042F754. Tear down and reconfigure the visual/audio state
// when the fixed title-scene availability flag is nonzero.
void __cdecl exit_title_scene_42f754(std::uint32_t mode) noexcept;

}  // namespace caocao::native
